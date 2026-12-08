#!/usr/bin/env bash
# =============================================================================
# stop.sh - stop and remove the SIS containers and the private network.
#
# The named volume is KEPT, so student data survives a stop/start cycle.
# To delete the data as well, use ./scripts/reset.sh
#
# Idempotent: safe to run when nothing is running.
# Usage: ./scripts/stop.sh
# =============================================================================
set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=SCRIPTDIR/common.sh
source "${SCRIPT_DIR}/common.sh"

trap 'warn "command failed on line ${LINENO}: ${BASH_COMMAND}"' ERR

remove_network() {
    if network_exists "$NETWORK_NAME"; then
        docker network rm "$NETWORK_NAME" >/dev/null
        ok "removed network '${NETWORK_NAME}'"
    else
        ok "network '${NETWORK_NAME}' not present - nothing to do"
    fi
}

main() {
    require_docker
    load_env

    # Application first (it depends on the DB), then the database.
    log "1/3 Application container"; remove_container "$APP_CONTAINER"
    log "2/3 PostgreSQL container";  remove_container "$DB_CONTAINER"
    log "3/3 Docker network";        remove_network

    printf '\n'
    ok "SIS stopped. Volume '${VOLUME_NAME}' kept (data preserved)."
}

main "$@"
