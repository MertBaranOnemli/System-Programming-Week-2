# Architecture and Decisions

| # | Decision | Why | Alternatives considered |
|---|---|---|---|
| 1 | Bash scripts instead of Docker Compose | Course requirement; full control of each step | docker-compose (not allowed) |
| 2 | User-defined bridge network `sis-net` | Built-in DNS (container names), isolation | default bridge (no DNS), host network |
| 3 | Named volume for PostgreSQL data | Data survives container removal | bind mount (permission issues), no volume (data lost) |
| 4 | DB port not published | Only the app needs the DB → smaller attack surface | `-p 5432:5432` |
| 5 | Multi-stage Dockerfile | Small runtime image, no compiler in production | single stage |
| 6 | Non-root user in app image | Least privilege | root |
| 7 | `pg_isready` loop with timeout | DB takes seconds to initialise; avoids race conditions | fixed `sleep` |
| 8 | Idle container + `docker exec` | CLI commands run instantly in a prepared container | `docker run --rm` per command |
