# ADR 0002: Use C17 as the initial core language baseline

- **Status:** Accepted
- **Date:** 2026-12-29

## Context

The project values portability, explicit resource control, and broad compiler availability. It also has ambitions for low-resource environments, though modern server components and very old client hardware have different constraints.

## Decision

Use ISO C17 for the initial core, with language extensions disabled in the build. Consider newer standards selectively after compiler support and portability are tested. Do not require the modern backend to compile on 8-bit or 16-bit legacy machines; those systems are clients or gateway endpoints with their own constrained implementations.

## Consequences

- The initial core can target modern GCC, Clang, and MSVC toolchains.
- Portability claims must be backed by CI and real-device testing.
- Memory ownership, bounds, error handling, and concurrency contracts require explicit documentation.
- Third-party libraries must be evaluated rather than adopted by default.
