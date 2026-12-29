# OpenSearch

> **Working title.** The project name is provisional and will be revisited before a wider public launch.

OpenSearch is an open-source effort to build a universal discovery platform: a system for finding, understanding, and connecting information across the web, documents, media, code, datasets, archives, federated indexes, and other networks.

The ambition is broad. The engineering approach will be incremental, measurable, privacy-conscious, and grounded in open standards.

## Principles

- **Open by design:** open source, documented interfaces, interoperable formats, and user-controlled data.
- **Useful discovery:** retrieval should expose provenance, freshness, uncertainty, and meaningful relationships—not just a ranked list.
- **One core, many ways to use it:** hosted and self-hosted deployments share the same core and data model.
- **Accessible everywhere:** server-rendered, text-first, low-bandwidth interfaces are first-class; JavaScript is an enhancement, not a requirement for basic search.
- **Resilient by architecture:** support federation, local indexes, offline operation, and intermittent links without assuming one central service is always available.
- **Secure by default:** least privilege, explicit trust boundaries, isolated untrusted processing, and cryptographic agility.
- **Resource-aware:** useful operation on modest hardware, with expensive analysis optional and bounded.
- **Evidence over hype:** publish benchmarks and compatibility results; do not claim exhaustive coverage or superiority without evidence.

## Current status

The repository includes a C17 command-line application and a first offline local-search vertical slice. It can index one plain-text or basic HTML file at a time into a SQLite FTS5 database and search that database with ranked results and source paths.

This is not yet a web crawler, directory importer, network search engine, federated network, or agent platform. HTML extraction is intentionally lightweight; it is not a browser-grade HTML parser. FTS5 must be available in the linked SQLite build.

## Build

Requirements:
- CMake 3.20 or newer
- A C17-capable compiler (GCC, Clang, or MSVC)
- SQLite 3.9 or newer, compiled with FTS5 enabled

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Index a document and search it:

```sh
./build/opensearch index ./local-index.db ./notes.txt
./build/opensearch index ./local-index.db ./article.html
./build/opensearch search ./local-index.db "discovery platform" 10
```

The database is local to the machine. Indexing the same path replaces its previous indexed content. The initial CLI accepts one file per command; recursive directory ingestion and bulk import are later work.

On multi-configuration generators (for example, Visual Studio), select the configuration when building and testing:

```sh
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## Architecture at a glance

The intended system is a modular platform, not a monolith of unrelated search products:

1. **Discovery core** — retrieval, indexing, investigation planning, and evidence.
2. **Universal ingestion** — web resources, documents, media, code, structured data, and permitted local sources.
3. **Connectivity adapters** — conventional IP networks, proxies, privacy networks, mesh, satellite, radio gateways, optical links, and delay-tolerant transports where practical.
4. **Federation and distributed infrastructure** — independently operated indexes, community nodes, and peer-to-peer discovery.
5. **Agent and developer interoperability** — documented APIs and established protocols, with authorization kept separate from discovery.
6. **Universal access** — accessible web, terminal, mobile, low-bandwidth, offline, and carefully scoped legacy gateways.
7. **Security, privacy, preservation, and governance** — cross-cutting requirements, not optional add-ons.

See [the architecture overview](docs/architecture/overview.md), [the roadmap](docs/roadmap.md), and [the engineering principles](docs/engineering-principles.md).

## Scope and realism

No single node can crawl, retain, or understand the entire Internet. Some resources are private, transient, blocked, unindexed, or unavailable by design. The goal is broad, incremental, permission-aware discovery with transparent coverage limits—not a promise of omniscience.

Legacy devices are primarily **clients** of a capable hosted or self-hosted node. They should not be expected to run the modern indexing backend. Compatibility will be claimed only for devices and protocols that are actually tested.

Experimental technologies—including quantum networking—belong behind optional interfaces until useful, interoperable implementations exist. Quantum entanglement does not provide faster-than-light information transfer.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) before opening a pull request. Security issues should be reported according to [SECURITY.md](SECURITY.md).

## License

The project is currently distributed under the Apache License 2.0; see [LICENSE](LICENSE). Third-party dependencies will be evaluated individually for license compatibility and documented before adoption.
