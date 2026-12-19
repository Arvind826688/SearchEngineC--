# Spec — Delivery (spec-delivery)

Build, packaging, release process, and distribution.

## 1. Packaging shape

| Aspect | Value |
|---|---|
| Distribution | source repository (clone & make) — the declared form |
| Build system | Makefile (no generator; [decisions.md](decisions.md) ADR-SE-4) |
| Artifacts | `search_engine` (CLI, zero deps), `web_server` (needs Crow + Asio + zlib), `test_engine` (test binary) |
| Compiler floor | C++17 (GCC 8+/Clang 7+ era) |
| External deps | Crow **only** for the web target; vendored-by-clone, not bundled |

Not a released binary/package today — build-from-source is the documented
path ([decisions.md](decisions.md) ADR-SE-5 for the proposed tag/release
step).

## 2. Build recipes

```bash
make search_engine                       # CLI only — no external deps
make web_server CROW_INCLUDE=-Icrow/include   # web target
make all                                 # both
make test                                # builds test_engine via run_tests.sh
make clean                               # objects, .d deps, binaries, data/
```

Flags: `-std=c++17 -Wall -Wextra -O2` — warnings are not errors (`-Werror`
considered; would make future compiler updates brittle — noted in
[decisions.md](decisions.md)). Dependency tracking (`-MMD -MP`) makes header
edits rebuild correctly.

## 3. Crow acquisition (the one external dependency)

CI and docs standardize on a **pinned shallow clone**:

```bash
git clone --depth 1 --branch "v1.0+5" https://github.com/CrowCpp/Crow crow
make web_server CROW_INCLUDE=-Icrow/include
```

- CI tries `v1.2.1 → v1.2.0 → v1.1.0 → v1.0+5 → v1.0` (fallback chain) and
  installs `libasio-dev zlib1g-dev` — Crow's requirements on Ubuntu runners
  (this exact sequence was added after the first CI run failed on a missing
  `asio.hpp`; [commits.md](commits.md) §3).
- Header-only usage: `crow.h` include; no Crow build step.

## 4. Environments

| Environment | Verified | Notes |
|---|---|---|
| Linux + g++ (CI) | ✅ every push | the compatibility contract |
| Linux + clang | expected (no CI job) | plain C++17, nothing exotic |
| Windows/MSVC | untested | `run_tests.sh` is bash; Windows contributors use WSL or adapt the script — documented honestly |
| macOS + Homebrew g++/llvm | expected | `CXX=clang++` or brew gcc |

## 5. Release process (checklist)

1. CI green on main ([spec-ci.md](spec-ci.md)).
2. [changelog.md](changelog.md) updated with date + compare link.
3. README status/badges refreshed if needed.
4. Tag & GitHub release (`vX.Y.Z`) with notes from the changelog —
   **proposed to actually start doing** (no releases exist yet);
   [decisions.md](decisions.md) ADR-SE-5.
5. Docs cross-links intact.

## 6. Versioning

SemVer on the *behavioral* surface:
- MAJOR: scoring-model change that reorders results for the same corpus, or
  breaking library/CLI changes.
- MINOR: new options/ops (stop-words, limit, snippet) with defaults preserving
  current behavior.
- PATCH: fixes (deduped postings, IDF smoothing shipped as v1.1.0 MINOR+fix
  hybrid — recorded honestly as MINOR because rankings changed for affected
  corpora).

## 7. Artifacts inventory

| Artifact | Location |
|---|---|
| Engine sources | `include/`, `src/` (5 files) |
| Tests | `test_engine.cpp` + `run_tests.sh` |
| CI | `.github/workflows/ci.yml` |
| Docs | this 22-file system |
| LICENSE | MIT |

## 8. Rollback

No published binaries ⇒ rollback = checkout an earlier commit/tag and rebuild.
The Makefile's inputs are all in-repo (Crow is cloned at a pinned tag per
build).
