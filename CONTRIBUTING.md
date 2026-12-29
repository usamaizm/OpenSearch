# Contributing

Thank you for considering a contribution.

## Before starting

- Open an issue for substantial features or architectural changes so the scope can be discussed first.
- Prefer small, reviewable pull requests with one clear purpose.
- Do not add dependencies without explaining the need, maintenance status, platform support, and license.
- Do not claim compatibility with hardware, browsers, protocols, or platforms that have not been tested.

## Development setup

Requirements: CMake 3.20+, and a C17-capable compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

For a stricter local check, enable sanitizers on supported GCC/Clang builds:

```sh
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DOPENSEARCH_ENABLE_SANITIZERS=ON
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

## Code expectations

- Target C17 in the core unless a documented decision approves otherwise.
- Keep interfaces small and explicit; document ownership and lifetime for allocated data.
- Check input lengths, arithmetic overflow, allocation failures, and I/O errors.
- Avoid hidden global state, unbounded queues, silent error recovery, and unnecessary copies.
- Keep untrusted network content out of privileged execution paths.
- Add tests for behavior and regression cases. Parsers and protocol handlers require fuzzing plans before production use.
- Use clear names, consistent formatting, and compiler warnings. Do not suppress warnings without documenting why.

## Pull requests

A pull request should include:
- What changed and why.
- Tests run and their results.
- Relevant performance or memory impact for hot paths.
- Security and privacy implications.
- Documentation updates for user-visible behavior or public interfaces.

By submitting a contribution, you agree that it is provided under the repository's Apache-2.0 license, subject to applicable law.
