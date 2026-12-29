# Roadmap

This roadmap is directional. A milestone is complete only when its acceptance criteria and tests are published.

## Milestone 0 — Foundation (current)

- [x] Establish a C17 build and minimal executable.
- [x] Add a small unit-test target and CI.
- [x] Document architecture, engineering principles, contribution expectations, and security policy.
- [ ] Decide and document the long-term project name before broad promotion.
- [ ] Add reproducible developer and release workflows across supported compilers.

## Milestone 1 — Local discovery vertical slice

- Define a versioned resource and metadata model.
- Import a small, user-provided corpus of local text/HTML documents.
- Extract text safely and preserve source metadata.
- Build a persistent local index with deterministic tests.
- Implement a text-first search interface and stable, bounded API.
- Establish baseline relevance, latency, memory, and indexing benchmarks.

**Exit criteria:** a user can index a small local corpus, search it, inspect provenance, and reproduce the results without a cloud account or AI service.

## Milestone 2 — Responsible web discovery

- Add a polite, configurable crawler with robots policy, rate limits, conditional requests, and SSRF defenses.
- Add RSS/Atom and sitemap ingestion.
- Implement deduplication, freshness tracking, canonical URLs, and incremental recrawling.
- Publish crawl coverage and resource-budget metrics.
- Add adversarial fixtures for spam, duplicates, malformed content, and hostile documents.

**Exit criteria:** a bounded crawl can be run safely and repeatably with transparent scope and resource use.

## Milestone 3 — Evidence and cross-format discovery

- Add document and code ingestion, then selected image/audio/video capabilities.
- Preserve page, section, timestamp, symbol, and dataset-field locations.
- Build source provenance and evidence relationships.
- Support comparisons, contradictions, and temporal changes.
- Keep expensive inference optional.

## Milestone 4 — Federation, privacy, and agents

- Define federation contracts and operator-controlled sharing.
- Add local-first privacy controls and private-index boundaries.
- Add stable developer APIs and evaluate MCP/OpenAPI integration.
- Add agent/tool discovery with explicit authorization and isolation.
- Add import/export and migration paths.

## Milestone 5 — Universal access and resilient networks

- Add terminal and low-bandwidth interfaces, then tested legacy gateways.
- Add offline packages, local caches, and store-and-forward behavior.
- Integrate selected community mesh, satellite, radio, and delay-tolerant gateways where legal and technically supported.
- Develop emergency-information discovery with authoritative-source provenance and clear limits.

## Research track — Future technologies

Investigate post-quantum cryptographic migration, quantum-network interfaces, specialized compute backends, and emerging optical or space links. Research does not become a production dependency without an interoperable implementation, threat model, operational owner, and measured benefit.

## Quality gates for every milestone

- Automated tests and reproducible builds.
- Security review appropriate to the attack surface.
- Documented platform and protocol compatibility.
- Resource and performance measurements.
- Explicit limitations and migration considerations.
