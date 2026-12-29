# ADR 0001: Start with a modular monolith

- **Status:** Accepted
- **Date:** 2026-12-29

## Context

The product vision spans discovery, ingestion, media processing, federation, network adapters, legacy access, and agent interoperability. Implementing these as separate services immediately would create operational complexity before stable domain boundaries or workloads exist.

## Decision

Begin with a modular C17 codebase and explicit internal interfaces. Keep core logic independent of deployment-specific adapters. Use process isolation for risky parsers or extensions when they are introduced. Split components into services only when measured scale, fault isolation, or independent deployment justifies it.

## Consequences

- Early development and testing remain straightforward.
- Module boundaries can evolve as real use cases emerge.
- The project must resist giant source files and hidden global state.
- Security isolation cannot rely on an in-process plugin ABI.
- Distributed deployment remains a supported architectural goal, but is not imposed on the first milestone.
