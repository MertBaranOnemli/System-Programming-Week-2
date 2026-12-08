## Summary
<!-- What does this PR do and why? One or two sentences. -->

Closes #<!-- issue number -->

## Changes
- 
- 

## How I tested it
<!-- Commands you ran and what you saw -->
```bash
./scripts/start.sh
./scripts/start.sh      # second run - must also succeed (idempotency)
./scripts/status.sh
```

## Self-review checklist
- [ ] Branch is `feature/*` and targets `develop` (never `main` directly)
- [ ] Commit messages follow `type: short description` (feat/fix/docs/chore/refactor/test/ci)
- [ ] `shellcheck scripts/*.sh` reports no issues (if scripts changed)
- [ ] `./scripts/start.sh` works and is idempotent (run twice)
- [ ] `./scripts/stop.sh` leaves no containers/network behind
- [ ] No secrets committed (`.env` is git-ignored, only `.env.example` is tracked)
- [ ] No `docker-compose.yml` in the repository
- [ ] C++ code builds without warnings (`-Wall -Wextra -Wpedantic`)
- [ ] README / docs updated if behaviour changed
- [ ] GitHub Projects card moved and linked issue referenced
