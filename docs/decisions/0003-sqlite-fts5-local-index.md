# ADR 0003: SQLite FTS5 for the first local index

- Status: Accepted for the initial local-search vertical slice
- Date: 2026-12-29

## Context

The first end-to-end milestone needs a persistent local index with ranked full-text retrieval, transactional updates, a stable C API, and minimal operational complexity. Building a bespoke inverted index before measuring real workloads would create unnecessary correctness and maintenance risk.

## Decision

Use SQLite with FTS5 for the initial local index.

- SQLite is linked through its C API and discovered with CMake's FindSQLite3.
- The initial FTS5 table stores source path, title, and extracted body text.
- FTS5's unicode61 tokenizer provides the initial tokenization behavior.
- Search uses FTS5 ranking and snippets; result records retain the indexed source path.
- Index updates replace a document in a transaction.
- The executable checks FTS5 availability when opening or creating an index; a SQLite build without FTS5 fails clearly rather than silently falling back.

## Consequences

Positive:
- Persistent, transactional storage without a separate database server.
- A mature C API and straightforward self-hosted/offline operation.
- Ranked retrieval and snippets are available without a custom index implementation.
- The schema can evolve while the project learns from actual workloads.

Tradeoffs:
- FTS5 must be enabled in the linked SQLite build.
- SQLite is not a distributed index or a substitute for future federation.
- Initial ranking and tokenization are baseline behavior, not a claim of universal relevance.
- A future scale or workload study may justify another index backend behind a stable project-owned interface.

## Scope

This decision covers the first local-search implementation only. It does not commit the entire future platform to SQLite or prohibit alternative, independently benchmarked backends.
