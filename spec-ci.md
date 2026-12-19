# Spec — CI (spec-ci)

Continuous integration design and the definition of green.

## 1. Pipeline (`.github/workflows/ci.yml`)

```yaml
triggers:  push → main, pull_request → main, workflow_dispatch
permissions: contents: read

jobs:
  build-test (ubuntu-latest, g++ C++17)
    - checkout
    - g++ --version
    - Build CLI:            make search_engine
    - Tests + CLI smoke:    bash run_tests.sh
    - Fetch Crow (pinned):  clone tag fallback chain v1.2.1→…→v1.0
    - Install Asio+zlib:    apt-get libasio-dev zlib1g-dev
    - Build web server:     make web_server CROW_INCLUDE=-Icrow/include
    - Smoke test web:       boot server → curl /search?q= → grep results
                            → curl without q → expect 400 → kill
```

Green run: [50312933349](https://github.com/Arvind826688/SearchEngineC--/actions/runs/50312933349)
(the asio/zlib install was added after the first run failed on a missing
`asio.hpp` — [commits.md](commits.md) §3).

## 2. Gates and why each exists

| Gate | Catches | Local equivalent |
|---|---|---|
| CLI build | compile breaks in engine/CLI | `make search_engine` |
| Engine unit tests (6 groups) | scoring/index/tokenizer regressions | `make test` |
| CLI smoke (real process, real files) | wiring, exit codes, output contract | same |
| Crow fetch (pinned tag) | upstream Crow breaking moves; validates the documented clone recipe | the clone command |
| Web build | Crow-facing compile breaks | `make web_server CROW_INCLUDE=...` |
| HTTP smoke | routing, escaping, 400 path, server boot with real data | curl commands |

## 3. Design decisions

- **One job, sequential steps** — the web-server build depends on the same
  sources; a matrix would duplicate the Crow fetch for no speed win at this
  size.
- **Pinned-Crow fallback chain** — Crow tags have unusual names (`v1.0+5`);
  the chain absorbs tag renames/retracts without failing the pipeline.
- **Live HTTP smoke** — the web server is boot-tested with a generated
  `data/` corpus and killed; asserts both the happy path (results contain the
  expected file) and the 400 contract. This is the only test that covers the
  Crow front end (unit tests cover the engine; the CLI smoke covers the CLI).
- **No `-Werror` in CI** — warnings surface in build logs without freezing
  the build against future compiler versions
  ([decisions.md](decisions.md) ADR-SE-6).

## 4. Test portfolio

| Suite | Content |
|---|---|
| `test_engine.cpp` (6 groups) | tokenizer normalization; posting dedup; TF-IDF ranking + order + positive scores + empty/unknown/punctuation queries; phrase search (hit, miss, empty, case-insensitivity); default-names overload; deterministic tie-break |
| `run_tests.sh` CLI smoke | builds test binary; generates `data/`; asserts ranked CLI output; asserts phrase filtering excludes non-matches; asserts nonzero exit when `./data/` missing |
| CI HTTP smoke | results present, 400 without `q` |

`set -euo pipefail` in the script: any failed assertion aborts the step.

## 5. Hygiene rules

1. Main stays green; red is fixed or reverted first.
2. Docs-only pushes keep CI green (the suite is the no-regression guard).
3. Engine changes land with matching `test_engine.cpp` coverage in the same
   batch ([commits.md](commits.md)).
4. Runner deprecation warnings (Node 20→24 action runtime) tracked,
   non-blocking.

## 6. Extending CI (proposed, not promised)

| Candidate | Value | Cost |
|---|---|---|
| clang job | second-compiler correctness | second runner |
| ASan/UBSan build of tests | memory/UB safety for pointer-ish code | runtime only |
| Windows (WSL) job | cross-platform signal | heavy; low value while scope is Linux-documented |

Tracked on the [roadmap](roadmap.md) maintenance bucket.
