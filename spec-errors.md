# Spec — Errors (spec-errors)

Error-handling model: where errors can arise, how each layer responds, and
the exit-code/output contract scripts can rely on.

## 1. Error taxonomy

| Layer | Error kind | Mechanism |
|---|---|---|
| Filesystem (startup) | missing/empty `./data/`, unreadable file | explicit check + stderr message + exit 1 |
| Filesystem (runtime) | file vanished between listing and read | `Utils::readFile` returns empty string → empty doc content (indexable, matches nothing) |
| Engine (query) | unknown terms, punctuation-only, empty queries | **not errors** — valid queries with zero results |
| Engine (query) | malformed phrase (unbalanced quote) | treated as a word query (quote is not a token character) |
| HTTP (web) | missing `q` parameter | HTTP 400 with hint text |
| HTTP (web) | engine not loaded (data dir empty at boot) | server refuses to start (exit 1) — never serves empty results |
| Process (CLI) | unexpected exceptions | main's outer catch → stderr + nonzero exit |

## 2. Startup contract (the important one)

```
$ ./search_engine            # no ./data/
No documents found in ./data/ - create the folder, add text files, and rerun.
$ echo $?
1
```

- Checked **before** any interactive prompt — no half-started session.
- Same contract in the web server (refuses to boot with no documents).
- Asserted by `run_tests.sh` (moves `data` away, expects nonzero exit) and by
  CI's CLI smoke.

## 3. Zero-result queries are not errors

The engine's contract: a query that matches nothing returns an **empty
vector** — not an exception, not a sentinel. Both front ends render it as a
normal outcome ("No results found." / empty list). This is deliberate: empty
results are information, and treating them as failures would push error
handling into ranking logic ([decisions.md](decisions.md) ADR-SE-1).

Degenerate inputs all collapse to this path:
- unknown terms (not in index)
- punctuation-only queries (tokenize to nothing)
- empty string / whitespace
- empty quoted phrase (`""`)
- queries for terms present only in docs whose bytes were unreadable (empty
  content indexes no tokens)

## 4. Web-server error surface

| Case | Response |
|---|---|
| `?q=` missing | `400` + `"Query parameter 'q' is required"` |
| `?q=` present | 200 + HTML (possibly zero `<li>` entries) |
| Malformed UTF-8 in `q` | passed through as bytes; tokenizer strips non-alphanumerics — no crash path (documented ASCII tokenizer behavior, [spec-i18n.md](spec-i18n.md)) |
| Boot with no documents | process exits 1 with stderr message (CI never sees a dead server pretending to serve) |

Crow's own 404 for unknown routes and 405 for wrong methods come from the
framework untouched.

## 5. Failure-handling invariants

| Invariant | Enforced by |
|---|---|
| One bad document never stops indexing | `readFile` failure → empty string, indexing continues |
| One failed web request never stops the server | Crow isolates handler errors; handler itself only reads immutable structures |
| Engine queries never throw | search reads only prebuilt maps/vectors; bounds-checked via loop ranges; no allocation-dependent failure paths beyond `bad_alloc` (process-fatal by design) |
| Missing Crow headers fail at **build** time, not runtime | `#include "crow.h"` resolved by `CROW_INCLUDE` at compile |

## 6. Known error-handling limitations (documented)

| Limitation | Rationale / path |
|---|---|
| ASCII tokenizer mishandles multibyte UTF-8 (splits words at high bytes) | researched fix on the [roadmap](roadmap.md) §1; byte-safe today (no UB) but linguistically wrong for non-ASCII corpora |
| No disk-full handling on… (nothing writes to disk at runtime) | n/a by design — the only disk writes are the user's own `data/` files |
| Web handler has no try/catch around `search` | `search` cannot throw in normal operation (§3); a `bad_alloc` under pathological corpus+query size is out of the educational envelope |
| CLI prints raw exception text if one escapes | outer catch exists; by the documented contracts above it should be unreachable |

## 7. Message change policy

User-visible strings ("No documents found in ./data/ …", the 400 text) are
asserted by tests/scripts — changing wording requires updating the asserting
test in the same commit ([commits.md](commits.md) §4), the same contract the
other projects in this org follow.
