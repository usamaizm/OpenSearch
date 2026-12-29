# Roadmap

The roadmap is milestone-driven. Each milestone should produce a working, testable capability before the next layer is added.

## Milestone 0 — Foundation

- [x] Establish C17 build, CLI skeleton, tests, and cross-platform CI.
- [x] Document engineering principles and modular-monolith direction.
- [x] Create a draft pull request without changing main.

## Milestone 1 — Local discovery vertical slice

- [x] Import a local plain-text file or basic HTML file.
- [x] Extract text and an HTML title without executing document content.
- [x] Persist searchable content in a local SQLite FTS5 index.
- [x] Search with ranked results, snippets, and source paths.
- [x] Replace a document's previous indexed content transactionally.
- [ ] Add recursive directory ingestion and bulk import.
- [ ] Add explicit document metadata, stable source identifiers, and richer provenance.
- [ ] Add repeatable performance and memory benchmarks.
- [ ] Expand malformed-input, encoding, and adversarial-document tests.

## Milestone 2 — Responsible web discovery

- [ ] HTTP fetcher with timeouts, size limits, redirect policy, and clear errors.
- [ ] Robots policy, rate limits, conditional requests, and source attribution.
- [ ] URL canonicalization and duplicate detection.
- [ ] Crawl scheduling with explicit per-host budgets.

## Milestone 3 — Cross-format evidence

- [ ] Pluggable document extraction for formats beyond plain text and basic HTML.
- [ ] Provenance graph and source independence tracking.
- [ ] Freshness, contradictions, and uncertainty in result presentation.

## Milestone 4 — Federation, privacy, and agents

- [ ] Federated query protocol and independently operated indexes.
- [ ] Privacy-preserving access and explicit trust boundaries.
- [ ] Agent/tool discovery with scoped authorization and auditability.

## Milestone 5 — Universal access and resilient networks

- [ ] Text-first web and terminal interfaces.
- [ ] Offline synchronization and community-node operation.
- [ ] Carefully scoped legacy gateways and tested compatibility profiles.

## Research track

Quantum networking, post-quantum cryptography, specialized radio/optical transports, and other future technologies remain research topics behind optional interfaces. They do not block delivery of the core discovery system.
