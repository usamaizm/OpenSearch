# Engineering Principles

These principles guide implementation choices and code review.

## Build the smallest complete slice

Prefer a working vertical slice over a large set of empty modules. Add abstractions when a real use case demonstrates their value. Start as a modular codebase; split processes or services when isolation, deployment, or measured scale requires it.

## Resource discipline

- Bound memory, queues, concurrency, response sizes, and work per request.
- Apply backpressure rather than allowing unbounded accumulation.
- Make optional expensive processing schedulable and interruptible.
- Measure CPU, peak memory, disk I/O, bandwidth, latency, and useful discoveries.
- Preserve a useful baseline on modest hardware; do not make AI inference or a GPU mandatory.

## C and portability

- The initial core targets ISO C17 with extensions disabled.
- Keep the server core distinct from constrained retro clients. A 286, 6502-based computer, or early browser is not expected to run the indexing backend.
- Define supported compiler and operating-system combinations through CI and real testing.
- Document ownership, lifetime, error handling, thread-safety, and integer bounds.
- Use sanitizers, static analysis, fuzzing, and dependency audits as components mature.

## Interfaces and dependencies

- Keep public interfaces small, versioned deliberately, and documented.
- Avoid premature ABI promises.
- Prefer mature open standards and maintained dependencies.
- Evaluate every dependency for security, license, platform support, maintenance, and resource cost.
- Do not introduce multiple libraries for the same job without a measured reason.

## Evidence and quality

- Benchmarks must be reproducible and disclose hardware, corpus, configuration, and methodology.
- Separate source provenance from semantic relationships and claims.
- Copies and repeated claims are not independent corroboration.
- Distinguish “not found” from “not indexed,” “not accessible,” and “not investigated.”
- Do not claim universal coverage, compatibility, or superiority without evidence.

## Security and privacy

- Treat remote content as hostile input.
- Keep discovery separate from permission to download, execute, or invoke a tool.
- Minimize telemetry and make personalization local-first and controllable.
- Do not silently downgrade transport security.
- Keep private indexes private unless their operators explicitly authorize federation.
