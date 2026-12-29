# Architecture Overview

## Architectural shape

OpenSearch is intended to be a universal discovery network built around one shared discovery core and replaceable adapters. It is not a promise to implement every protocol, media processor, and network technology in one release.

The first implementation should remain a **modular monolith**. Module boundaries and data contracts come before process boundaries. Separate services only when there is a concrete operational or security reason.

## Major domains

### 1. Discovery core

Owns query handling, retrieval, ranking, query planning, and investigation budgets. A future question-driven investigation loop may select follow-up probes according to expected information value, cost, and uncertainty reduction.

### 2. Ingestion and perception

Accepts permitted sources through crawlers, imports, feeds, APIs, local files, and federation. Processing is progressive: inexpensive metadata and text extraction first; OCR, transcription, embeddings, or deeper analysis only when useful and allowed.

### 3. Evidence and provenance

Tracks where a resource came from, its versions and transformations, and relationships among claims and sources. Keep the source/provenance graph distinct from the semantic/evidence graph. Avoid a universal opaque trust score.

### 4. Connectivity adapters

Use the host operating system's network stack for ordinary IP connectivity. Add adapters or gateways for transports that do not expose ordinary IP. Candidate environments include Ethernet, Wi-Fi, cellular, satellite, community mesh, radio packet networks, optical links, and delay/disruption-tolerant networks. Each adapter must document actual capabilities and constraints.

### 5. Federation and distributed infrastructure

Allow independently operated nodes to maintain local indexes and choose what they publish, query, or replicate. Federation must not turn private resources public by default. Local search should continue when upstream services are unavailable.

### 6. Agent and developer interoperability

Expose documented APIs and integrate established protocols where appropriate. Discovering an agent or tool must not automatically authorize execution. Tool invocation requires explicit policy, scoped credentials, isolation, and auditability.

### 7. Universal access

Provide server-rendered HTML and compact text responses as baseline interfaces. Progressive enhancement may add richer web, mobile, and desktop experiences. Terminal, BBS, dial-up, and legacy-browser gateways are separate access adapters with explicit security limitations.

### 8. Security, privacy, preservation, and governance

These are cross-cutting concerns. Apply least privilege, explicit trust boundaries, provenance, data minimization, retention controls, migration/export, and transparent governance across hosted, self-hosted, and community deployments.

## Hosted and self-hosted

Both deployment models use the same core, data model, APIs, and security architecture. Hosted operation may provide managed crawling, storage, and operations; self-hosted operation must remain independently useful without a mandatory account or cloud dependency. Deployment profiles tune resource budgets and enabled adapters, not artificial feature tiers.

## Resource and hardware model

Modern servers perform indexing and expensive analysis. Older devices are lightweight clients or connect through gateways. The system must negotiate response formats and budgets without invasive device fingerprinting. A gateway that terminates encryption is a visible trust boundary, not end-to-end encryption.

## Future and experimental systems

Quantum computing, quantum networking, and post-quantum cryptography are distinct areas. Keep experimental quantum-network interfaces optional and provider-neutral. No known quantum mechanism enables controllable faster-than-light information transfer. Interplanetary operation therefore requires local caches and delay/disruption-tolerant, store-and-forward designs.

## Not in the initial milestone

The foundation does not implement crawling, ranking, persistent indexing, distributed consensus, federation, authentication, agent execution, media inference, or alternative-radio control. These require separate designs, threat models, and measurable acceptance criteria.
