#include "text_extract.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OPENSEARCH_MAX_DOCUMENT_BYTES (16U * 1024U * 1024U)

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} text_buffer;

static int buffer_append(text_buffer *buffer, char value)
{
    if (buffer->length + 1U >= buffer->capacity) {
        size_t next_capacity = buffer->capacity == 0U ? 256U : buffer->capacity * 2U;
        char *next = (char *)realloc(buffer->data, next_capacity);
        if (next == NULL) return 0;
        buffer->data = next;
        buffer->capacity = next_capacity;
    }
    buffer->data[buffer->length++] = value;
    buffer->data[buffer->length] = '\0';
    return 1;
}

static char *copy_string(const char *source, size_t length)
{
    char *copy = (char *)malloc(length + 1U);
    if (copy != NULL) {
        (void)memcpy(copy, source, length);
        copy[length] = '\0';
    }
    return copy;
}

static int ascii_equal(const char *left, const char *right, size_t length)
{
    for (size_t i = 0U; i < length; ++i) {
        if (tolower((unsigned char)left[i]) != tolower((unsigned char)right[i])) return 0;
    }
    return 1;
}

static char *path_title(const char *path)
{
    const char *name = strrchr(path, '/');
#ifdef _WIN32
    const char *windows_name = strrchr(path, '\\');
    if (windows_name != NULL && (name == NULL || windows_name > name)) name = windows_name;
#endif
    name = name == NULL ? path : name + 1;
    return copy_string(name, strlen(name));
}

static int append_entity(text_buffer *buffer, const char *entity, size_t length)
{
    if (length == 3U && memcmp(entity, "amp", 3U) == 0) return buffer_append(buffer, '&');
    if (length == 2U && memcmp(entity, "lt", 2U) == 0) return buffer_append(buffer, '<');
    if (length == 2U && memcmp(entity, "gt", 2U) == 0) return buffer_append(buffer, '>');
    if (length == 4U && memcmp(entity, "quot", 4U) == 0) return buffer_append(buffer, '"');
    if (length == 4U && memcmp(entity, "apos", 4U) == 0) return buffer_append(buffer, '\'');
    if (length == 4U && memcmp(entity, "nbsp", 4U) == 0) return buffer_append(buffer, ' ');
    if (!buffer_append(buffer, '&')) return 0;
    for (size_t i = 0U; i < length; ++i) if (!buffer_append(buffer, entity[i])) return 0;
    return buffer_append(buffer, ';');
}

static int html_to_text(const char *input, size_t length, char **out_text, char **out_title)
{
    text_buffer body = {0};
    text_buffer title = {0};
    int in_title = 0;
    int in_ignored = 0;
    int pending_space = 0;

    for (size_t i = 0U; i < length; ++i) {
        char ch = input[i];
        if (ch == '<') {
            size_t start = i + 1U;
            size_t end = start;
            int closing = 0;
            while (end < length && input[end] != '>') ++end;
            if (end == length) break;
            while (start < end && isspace((unsigned char)input[start])) ++start;
            if (start < end && input[start] == '/') { closing = 1; ++start; }
            size_t name_end = start;
            while (name_end < end && isalpha((unsigned char)input[name_end])) ++name_end;
            size_t name_length = name_end - start;
            if (name_length == 6U && ascii_equal(input + start, "script", 6U)) in_ignored = closing ? 0 : 1;
            if (name_length == 5U && ascii_equal(input + start, "style", 5U)) in_ignored = closing ? 0 : 1;
            if (name_length == 5U && ascii_equal(input + start, "title", 5U)) in_title = closing ? 0 : 1;
            if ((name_length == 1U && (tolower((unsigned char)input[start]) == 'p' ||
                 tolower((unsigned char)input[start]) == 'h' ||
                 tolower((unsigned char)input[start]) == 'd' ||
                 tolower((unsigned char)input[start]) == 'l')) ||
                (name_length == 2U && (ascii_equal(input + start, "br", 2U) ||
                 ascii_equal(input + start, "li", 2U))) ||
                (name_length == 3U && ascii_equal(input + start, "div", 3U))) pending_space = 1;
            i = end;
            continue;
        }
        if (in_ignored) continue;
        if (ch == '&') {
            size_t end = i + 1U;
            while (end < length && end - i <= 12U && input[end] != ';' &&
                   !isspace((unsigned char)input[end]) && input[end] != '&') ++end;
            if (end < length && input[end] == ';') {
                if (!append_entity(&body, input + i + 1U, end - i - 1U)) goto fail;
                if (in_title && !append_entity(&title, input + i + 1U, end - i - 1U)) goto fail;
                i = end;
                continue;
            }
        }
        if (isspace((unsigned char)ch)) { pending_space = 1; continue; }
        if (pending_space && body.length > 0U && !buffer_append(&body, ' ')) goto fail;
        if (!buffer_append(&body, ch)) goto fail;
        if (in_title && !buffer_append(&title, ch)) goto fail;
        pending_space = 0;
    }
    if (body.data == NULL) body.data = copy_string("", 0U);
    if (title.data == NULL) title.data = copy_string("", 0U);
    if (body.data == NULL || title.data == NULL) goto fail;
    *out_text = body.data;
    *out_title = title.data;
    return 1;
fail:
    free(body.data);
    free(title.data);
    return 0;
}

int opensearch_read_document(const char *path, char **out_title, char **out_body,
                             char *error, size_t error_capacity)
{
    FILE *file;
    long file_size;
    char *input;
    char *fallback_title;
    size_t read_size;
    size_t path_length;

    if (path == NULL || out_title == NULL || out_body == NULL) return 0;
    *out_title = NULL;
    *out_body = NULL;
    if (error != NULL && error_capacity > 0U) error[0] = '\0';
    file = fopen(path, "rb");
    if (file == NULL) {
        if (error != NULL && error_capacity > 0U) (void)snprintf(error, error_capacity, "Cannot open '%s'.", path);
        return 0;
    }
    if (fseek(file, 0L, SEEK_END) != 0 || (file_size = ftell(file)) < 0L ||
        (unsigned long)file_size > (unsigned long)OPENSEARCH_MAX_DOCUMENT_BYTES ||
        fseek(file, 0L, SEEK_SET) != 0) {
        (void)fclose(file);
        if (error != NULL && error_capacity > 0U) (void)snprintf(error, error_capacity, "File is too large or cannot be read.");
        return 0;
    }
    input = (char *)malloc((size_t)file_size + 1U);
    if (input == NULL) { (void)fclose(file); return 0; }
    read_size = fread(input, 1U, (size_t)file_size, file);
    (void)fclose(file);
    if (read_size != (size_t)file_size || memchr(input, '\0', read_size) != NULL) {
        free(input);
        if (error != NULL && error_capacity > 0U) (void)snprintf(error, error_capacity, "File is not valid text or could not be read completely.");
        return 0;
    }
    input[read_size] = '\0';
    fallback_title = path_title(path);
    if (fallback_title == NULL) { free(input); return 0; }
    path_length = strlen(path);
    if ((path_length >= 5U && (ascii_equal(path + path_length - 5U, ".html", 5U))) ||
        (path_length >= 4U && ascii_equal(path + path_length - 4U, ".htm", 4U))) {
        char *parsed_title = NULL;
        if (!html_to_text(input, read_size, out_body, &parsed_title)) {
            free(fallback_title); free(input); return 0;
        }
        *out_title = parsed_title[0] == '\0' ? fallback_title : parsed_title;
        if (parsed_title[0] != '\0') free(fallback_title);
    } else {
        *out_title = fallback_title;
        *out_body = input;
        input = NULL;
    }
    free(input);
    return 1;
}
