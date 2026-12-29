# .github

- `ISSUE_TEMPLATE/` — bug report form and issue template config.
- `workflows/validate.yml` — reusable build workflow: Linux x86_64/arm64 × `linux-{debug,release,relwithdebinfo}` presets, plus macOS/Windows jobs. It checks out submodules, checks out a private assets repository (providing `MarathonRecompLib/private/*`), sets up ccache and vcpkg.
- `workflows/validate-internal.yml` — runs `validate.yml` for pushes to `main` and same-repo PRs.
- `workflows/validate-external.yml` — runs `validate.yml` for fork PRs behind an environment-gated `authorize` job.

CI requires repository secrets `ASSET_REPO` and `ASSET_REPO_TOKEN`; local builds need the equivalent private files placed manually. Do not add workflows that expose those secrets to untrusted PRs.
