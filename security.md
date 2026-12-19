# Security (security.md)

Threat model and hardening for SearchEngineC-- — a local search tool whose
web front end binds to all interfaces. Posture: **safe on localhost, caution
required on a LAN, do not expose to the internet**.

## 1. Security stance (plain statement)

The engine itself is pure computation over in-memory strings — no network, no
disk writes, no dynamic loading. The security-relevant surface is the **Crow
web server** (`0.0.0.0:8080`), which serves search results built from
user-supplied query text. The CLI is only as powerful as the files in
`./data/`.

## 2. Threat model (STRIDE-lite)

| Threat | Vector | Status |
|---|---|---|
| Spoofing | no auth on `/search` — anyone who can reach :8080 can query | **Accepted** (scope; [plan.md](plan.md) §2) |
| Tampering | attacker modifies `./data/` files → changes search results | **Accepted** — corpus is the trust root; no integrity checks |
| Repudiation | no request logging beyond Crow's defaults | **Accepted** |
| Information disclosure | search results reveal document names/contents to anyone with port access; **no TLS** — plaintext HTTP | **Accepted** for LAN; do not index secrets |
| Denial of service | pathological query (huge string, regex-free so no ReDoS; long phrase = O(corpus) scan) | **Partially mitigated** — Crow's request limits + multithreaded accept; a flood can still consume CPU |
| Elevation of privilege | none applicable (no auth, no writes) | n/a |

## 3. Network exposure guidance

| Deployment | Posture |
|---|---|
| localhost (127.0.0.1) | intended default for private corpora |
| LAN | fine for non-sensitive text; queries and results are plaintext |
| Internet | **do not** — no TLS, no auth, no rate limiting; a reverse proxy with TLS + auth would be required first (not shipped — [plan.md](plan.md) §2) |

Changing the bind to localhost-only is a one-line edit (`app.port(8080)` →
`.bindaddr("127.0.0.1")` per Crow API) — left to the operator, documented
here rather than hard-coded, because the demo value of `0.0.0.0` is reaching
the server from another device.

## 4. Injection defenses (the implemented controls)

| Vector | Defense | Where |
|---|---|---|
| **HTML injection / XSS via query** | `escapeHtml()` on the query before it enters the heading (`& < > " '` → entities) | `src/web_server.cpp` |
| **HTML injection via document names** | same escaping on every result `<li>` | `src/web_server.cpp` |
| Script/HTML in **document contents** | contents are indexed as data; only names + scores appear in output — contents are never echoed (snippets, if added per roadmap, must use the same escaper — noted on the [roadmap](roadmap.md) §3) | [spec-engine.md](spec-engine.md) |
| SQL/command injection | n/a — no SQL, no `system()`/`popen` anywhere | code audit surface: 5 source files |
| Path traversal | engine never opens paths from queries; it reads `./data/` once at startup via `directory_iterator` (regular files only) — query text never touches the filesystem | `src/utils.cpp` |
| Header/URL parsing | delegated to Crow (request line, URL decoding of `q`) | framework |

The escaping was added in v1.1.0 specifically because the original server
interpolated the raw query into HTML ([changelog.md](changelog.md) "Fixed").

## 5. Resource-exhaustion surface

| Vector | Bound | Note |
|---|---|---|
| Corpus size | operator's `./data/` | memory envelope documented ([spec-data.md](spec-data.md) §4) |
| Query length | Crow's request-size default; phrase scan is O(corpus) per query | a flood of long phrase queries is the cheap DoS — LAN trust assumed |
| Concurrent queries | Crow's thread pool | `search` is lock-free (immutable post-index) — contention is memory-bandwidth only ([decisions.md](decisions.md) ADR-SE-1) |

## 6. Supply chain

- CLI: zero dependencies.
- Web: Crow (header-only, pinned tag in CI) + system Asio/zlib.
- CI installs only distro packages; no secrets, `permissions: contents: read`.

## 7. Reporting

Personal educational project — no bounty/SLA. Open an issue at
https://github.com/Arvind826688/SearchEngineC--/issues; for anything you'd
rather not post publicly, say so in the issue and the maintainer will follow
up. "Anyone on the network can query and read results" is a documented
property (§2), not a disclosure-worthy bug.
