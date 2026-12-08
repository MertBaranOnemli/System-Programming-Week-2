#!/usr/bin/env bash
# =============================================================================
# status.sh - show the state of every SIS resource:
#   containers, network, volume, images, DB readiness and app -> DB link.
#
# Read-only: never changes anything. Exits 0 even when the system is only
# partly up, so it is safe to run at any time.
# Usage: ./scripts/status.sh
# =============================================================================
set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=SCRIPTDIR/common.sh
source "${SCRIPT_DIR}/common.sh"

container_line() {
    local role="$1" name="$2" state image
    if container_exists "$name"; then
        state="$(docker container inspect -f '{{.State.Status}}' "$name")"
        image="$(docker container inspect -f '{{.Config.Image}}' "$name")"
    else
        state="not created"
        image="-"
    fi
    printf '  %-12s %-12s %-14s %s\n' "$role" "$name" "$state" "$image"
}

show_containers() {
    log "Containers"
    printf '  %-12s %-12s %-14s %s\n' "ROLE" "NAME" "STATE" "IMAGE"
    container_line "database"    "$DB_CONTAINER"
    container_line "application" "$APP_CONTAINER"
}

show_network() {
    log "Network"
    if network_exists "$NETWORK_NAME"; then
        local driver members
        driver="$(docker network inspect -f '{{.Driver}}' "$NETWORK_NAME")"
        members="$(docker network inspect -f '{{range .Containers}}{{.Name}} {{end}}' "$NETWORK_NAME")"
        ok "'${NETWORK_NAME}' (driver: ${driver}) members: ${members:-none}"
    else
        warn "network '${NETWORK_NAME}' does not exist"
    fi
}

show_volume() {
    log "Volume"
    if volume_exists "$VOLUME_NAME"; then
        local created
        created="$(docker volume inspect -f '{{.CreatedAt}}' "$VOLUME_NAME")"
        ok "'${VOLUME_NAME}' exists (created ${created}) mounted at ${PG_DATA_MOUNT}"
    else
        warn "volume '${VOLUME_NAME}' does not exist (no data yet)"
    fi
}

show_images() {
    log "Application image"
    if image_exists "${APP_IMAGE}:${APP_IMAGE_TAG}"; then
        docker image ls "${APP_IMAGE}" \
            --format '  {{.Repository}}:{{.Tag}}  {{.ID}}  {{.Size}}  ({{.CreatedSince}})'
    else
        warn "image ${APP_IMAGE}:${APP_IMAGE_TAG} not built yet"
    fi
}

show_health() {
    log "Health checks"
    if container_running "$DB_CONTAINER" && db_is_ready; then
        ok "PostgreSQL: accepting connections (pg_isready)"
    else
        warn "PostgreSQL: not ready"
    fi

    if container_running "$APP_CONTAINER"; then
        if docker exec "$APP_CONTAINER" sis ping >/dev/null 2>&1; then
            ok "Application -> database: connected"
        else
            warn "Application -> database: connection FAILED (see: docker logs ${APP_CONTAINER})"
        fi
    else
        warn "Application container not running"
    fi
}

main() {
    require_docker
    load_env

    show_containers
    show_network
    show_volume
    show_images
    show_health
}

main "$@" || true
