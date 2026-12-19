# Privacy Policy

**Effective date:** 2026-12-19 · **Project:** SearchEngineC-- · **Maintainer:**
Arvind826688 (UnnatSystems)

## 1. Scope

This policy covers the SearchEngineC-- **software** (source, documentation,
CI) and its **repository** on GitHub. The software is self-hosted: when you
run it, you operate it.

## 2. The short version

The search engine indexes **only the files in the `./data/` folder you point
it at**, in memory, on your machine. There is **no telemetry, no analytics,
no crash reporting, no auto-update, and no outbound network calls** from the
software itself. The only network listener is the optional web server you
start, and it serves search results to whoever connects.

## 3. Data the software processes (all local, all yours)

| Data | Where | Notes |
|---|---|---|
| Documents in `./data/` | process memory (index + text) | never written back, never copied anywhere; gone when the process exits |
| Search queries | processed in memory; **not logged or stored** | visible to anyone who can observe the network (plaintext HTTP) or the server console output of results |
| Web requests | served over plaintext HTTP on :8080 | no cookies, no sessions, no accounts, no tracking of any kind |

**Implication:** index only data you're comfortable with the reachability of
the server seeing — see [security.md](security.md) §3 for the exposure
guidance. The CLI (`search_engine`) has no network surface at all.

## 4. Data the project's infrastructure processes (GitHub)

Interactions with the **repository** (clone, issues, PRs, releases) are
governed by [GitHub's Privacy Statement](https://docs.github.com/en/site-policy/privacy-policies/github-privacy-statement).
The CI pipeline checks out public source, installs public packages, and
generates its own tiny test corpus — it never touches user data (there is
none available to it) and uses no secrets (`permissions: contents: read`).

## 5. Your rights

- **App data:** you are the controller and processor. Inspect (your own
  `./data/`), erase (delete the folder / stop the process — memory is freed),
  export (the files were already yours). Nothing persists after exit.
- **Repository data:** for personal data in commits/issues you authored, open
  an issue and the maintainer will assist via GitHub's supported processes.
- The project performs no processing of personal data on behalf of its users
  ([research-log.md](research-log.md) records the OSS-GDPR analysis).

## 6. Children

General-audience developer tool; no personal data is collected from anyone by
the project itself.

## 7. Changes

Material changes land as commits to this file with a new effective date and a
[changelog.md](changelog.md) note. Telemetry or any outbound call is out of
scope today ([plan.md](plan.md) §2) and would require a plan revision and ADR
first.

## 8. Contact

Open an issue at https://github.com/Arvind826688/SearchEngineC--/issues.
