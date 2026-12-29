# Security Policy

Security is a core architectural requirement. This project is early-stage and is not yet suitable for handling sensitive production workloads.

## Reporting a vulnerability

Please do not publish exploitable details in a public issue. Use GitHub's private vulnerability reporting feature for this repository if it is enabled. If it is unavailable, contact the repository owner through a private channel listed on the GitHub profile and include:
- A concise description and impact.
- Affected commit, version, or component.
- Reproduction steps or a proof of concept, where safe.
- Any suggested mitigation.

Please allow maintainers reasonable time to investigate and coordinate a fix before public disclosure.

## Security design commitments

- No implicit trust based solely on network location.
- Least-privilege access and narrowly scoped, expiring credentials for privileged operations.
- Public anonymous search remains possible; authentication is required for private resources and sensitive actions, not ordinary public search.
- Treat crawled pages, documents, media metadata, model output, plugins, and remote nodes as untrusted input.
- Isolate risky parsers and extensions; a plugin ABI is not a security sandbox.
- Prevent server-side request forgery and unintended access to loopback, link-local, private, and metadata-service addresses.
- Make gateway trust boundaries explicit. A legacy gateway must never imply end-to-end security if it terminates the secure connection.
- Use signed releases and dependency provenance as the project matures.
- Design for cryptographic agility and a transition to standardized post-quantum cryptography. Do not invent cryptographic algorithms or silently downgrade security.

## Current limitations

The initial skeleton has no network-facing services, authentication system, crawler, plugin runtime, or production security controls. These policies describe design requirements, not a claim that those controls have already been implemented.
