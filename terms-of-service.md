# Terms of Service

**Effective date:** 2026-12-19 · **Project:** SearchEngineC-- · **Maintainer:**
Arvind826688 (UnnatSystems)

These terms govern use of the SearchEngineC-- **source code, documentation,
and repository services** (issues, PRs, CI). By cloning, building, or
contributing, you agree to them. The code is MIT-licensed
([LICENSE](LICENSE)); these terms add repository-usage expectations and do
not narrow the license.

## 1. License grant

MIT: use, copy, modify, merge, publish, distribute, sublicense, and sell —
with the copyright/permission notice retained. Personal and commercial use
both permitted.

## 2. What this software is (and is not)

An **educational inverted-index TF-IDF search engine** over in-memory text
files, with an unauthenticated plaintext web front end. It is not: a
production search service, a secure endpoint, or a crawler. Results reflect
exactly the documented scoring model ([spec-engine.md](spec-engine.md) §3) —
relevance for real-world corpora is your evaluation to make.

## 3. Acceptable use

For repository services (issues, PRs, Actions):

- Be civil; no harassment, hate, or abuse ([GitHub Community Guidelines](https://docs.github.com/en/site-policy/github-terms/github-community-guidelines) as baseline).
- No spam, advertising, or off-topic flooding.
- No uploading malware or illegal content; no abusing CI (mining, fuzz-DoS).
- Do not open issues containing third-party private data as "test corpora".

The maintainer may remove content or restrict repository features for
violations.

## 4. Contributions

- Welcome within the documented scope ([plan.md](plan.md) §2) — check
  [roadmap.md](roadmap.md) and [decisions.md](decisions.md) first.
- Contributions are licensed back under MIT (standard PR licensing).
- You confirm you have the rights to submit what you submit.
- Conventions: [commits.md](commits.md); engine changes need matching
  `test_engine.cpp` coverage; architectural proposals (e.g. BM25) go through
  an ADR entry before implementation.

## 5. Warranty and liability

Per the MIT license: provided **"AS IS", WITHOUT WARRANTY OF ANY KIND**; the
authors are **not liable** for any claim or damages. For a search tool that
means, concretely: ranking quality, indexing correctness on unusual
encodings, and the web server's exposure are your operational
responsibilities — the documented limitations ([spec-i18n.md](spec-i18n.md) §1,
[security.md](security.md) §3) are part of the product.

## 6. Availability

Best-effort, zero-SLA personal project. Releases/tags per
[spec-delivery.md](spec-delivery.md) §5; support via issues when the
maintainer has bandwidth.

## 7. Third-party services

- **GitHub** hosts the project under [GitHub's Terms](https://docs.github.com/en/site-policy/github-terms/github-terms-of-service).
- The **web build** clones Crow from GitHub at build time (pinned tag) —
  governed by that project's license (Crow, BSD-3) and repository terms.
- The software itself makes no network calls ([privacy-policy.md](privacy-policy.md) §2).

## 8. Changes to these terms

Changes land as commits to this file with a new effective date and a
[changelog.md](changelog.md) note. Continued use of repository services after
a change constitutes acceptance; downloaded code remains under the license
(and these terms as of your download).

## 9. Contact

Open an issue at https://github.com/Arvind826688/SearchEngineC--/issues.
