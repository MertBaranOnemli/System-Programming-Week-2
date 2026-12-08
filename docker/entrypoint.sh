#!/usr/bin/env bash
# Container entrypoint for the SIS application image.
#
#   docker run <image>                 -> idle mode: keep running, wait for
#                                         `docker exec <container> sis ...`
#   docker run --rm <image> ping       -> run one sis command and exit
#
# start.sh runs the container with --init, so a tiny init process is PID 1
# and forwards SIGTERM: `docker stop` finishes immediately.
set -euo pipefail

if [[ $# -eq 0 || "$1" == "idle" ]]; then
    echo "[entrypoint] sis-app ready (DB_HOST=${DB_HOST:-?}). Use: docker exec -it <container> sis --help"
    exec sleep infinity
fi

exec /usr/local/bin/sis "$@"
