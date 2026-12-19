# README — SearchEngineC++

A C++17 inverted-index and TF-IDF ranked search engine with both an
interactive CLI (`src/main.cpp`) and a Crow HTTP web interface
(`src/web_server.cpp`).

[![CI](https://github.com/Arvind826688/SearchEngineC--/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Arvind826688/SearchEngineC--/actions/workflows/ci.yml)
![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![License](https://img.shields.io/badge/license-MIT-green)

**Status:** Available — fixed, tested (6 engine test groups + CLI smoke tests),
and continuously verified by CI (build + tests + web-server build + live HTTP
smoke on every push). Licensed under MIT.

## Key Capabilities

- **Inverted Index & TF-IDF Ranking** (`include/search_engine.h`,
  `src/search_engine.cpp`, `src/indexer.cpp`): indexes documents and ranks
  query results with TF-IDF scores (smoothed IDF `ln(1 + N/(1+df))`, scores
  are always positive). Posting lists are deduplicated and sorted;
  per-document term frequencies are precomputed at index time, so queries are
  fast.
- **Phrase search**: wrap a query in double quotes (`"quick brown"`) for
  exact, case-insensitive phrase matching.
- **CLI**: interactive loop over `./data/` documents with real file names,
  `:quit` to exit, and a helpful error when the data folder is missing.
- **Web interface**: multithreaded Crow HTTP endpoint `GET /search?q=...` on
  port `8080` with HTML-escaped output.
- **Deterministic results**: score-descending order with a name-ascending
  tie-break.

## Architecture

```mermaid
flowchart LR
    Data["./data/ Documents"] --> Utils["Utils (utils.cpp)"]
    Utils --> Engine["SearchEngine (Inverted Index + TF-IDF)"]
    CLI["CLI (src/main.cpp)"] --> Engine
    Web["Crow HTTP Server :8080 (src/web_server.cpp)"] --> Engine
```

## Quick Start

### Prerequisites
- `g++` with C++17 support, `make`
- Crow headers for the `web_server` target (see below)

### Build & Run the CLI
```bash
make search_engine
mkdir -p data          # put .txt documents here
./search_engine
```

### Build & Run the Web Server
```bash
git clone --depth 1 --branch "v1.0+5" https://github.com/CrowCpp/Crow crow
make web_server CROW_INCLUDE=-Icrow/include
./web_server           # then open http://localhost:8080/search?q=your+query
```

## Testing

```bash
make test              # builds & runs engine unit tests + CLI smoke tests
```

CI builds the CLI, runs the full test suite, additionally compiles the Crow
web server against a pinned Crow checkout, and smoke-tests `GET /search?q=`.
Details: [spec-ci.md](spec-ci.md).

## Scoring model (summary)

| Query kind | Scoring |
|---|---|
| Words | `score(doc) = Σ_terms tf(term, doc) × ln(1 + N/(1+df(term)))` |
| `"quoted phrase"` | exact case-insensitive substring match, score 1.0 |

Details and design rationale: [spec-engine.md](spec-engine.md).

## Project Documentation

| Document | Purpose |
|---|---|
| [plan.md](plan.md) | Objectives, scope, requirements, milestones |
| [roadmap.md](roadmap.md) | Future work, in scope |
| [changelog.md](changelog.md) | Version history (Keep a Changelog) |
| [spec-engine.md](spec-engine.md) | Index, tokenizer, TF-IDF & phrase scoring |
| [spec-backend.md](spec-backend.md) | CLI & web server surfaces, build system |
| [spec-data.md](spec-data.md) | In-memory data model & memory envelope |
| [spec-ux.md](spec-ux.md) | CLI & web interaction design |
| [spec-delivery.md](spec-delivery.md) | Build, packaging, release process |
| [spec-ci.md](spec-ci.md) | CI pipeline design |
| [spec-errors.md](spec-errors.md) | Error handling model |
| [spec-i18n.md](spec-i18n.md) | Localization & encoding posture |
| [spec-visual.md](spec-visual.md) | Output & presentation standards |
| [spec-start.md](spec-start.md) | Getting-started guide |
| [security.md](security.md) | Threat model & web-server hardening |
| [privacy-policy.md](privacy-policy.md) | Data handling & privacy |
| [terms-of-service.md](terms-of-service.md) | Usage terms |
| [research-log.md](research-log.md) | Research sources & findings |
| [glossary.md](glossary.md) | Terminology |
| [decisions.md](decisions.md) | Architecture decision records |
| [commits.md](commits.md) | Commit conventions & history |
| [play-listing.md](play-listing.md) | Hands-on scenarios |

## Tech Stack
- C++17, `Makefile`, Crow HTTP microframework, POSIX threads.

## License
MIT — see [LICENSE](LICENSE).
