# =============================================================================
# SIS application image - multi-stage build
#
#   Stage 1 (builder): compiler + CMake + libpqxx headers, compiles `sis`
#   Stage 2 (runtime): only the libpqxx runtime library + the binary
#
# The final image therefore contains no compiler and stays small.
# Build:  docker build -t <user>/sis-project-app:v0.2.0 .
# =============================================================================

# ---------- Stage 1: build ---------------------------------------------------
FROM ubuntu:24.04 AS builder

ARG DEBIAN_FRONTEND=noninteractive
RUN apt-get update \
 && apt-get install -y --no-install-recommends \
        build-essential cmake pkg-config libpqxx-dev \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
# Copy only what the build needs (better layer caching, see .dockerignore)
COPY CMakeLists.txt ./
COPY include/ include/
COPY src/ src/

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
 && cmake --build build -j"$(nproc)" \
 && strip build/sis

# ---------- Stage 2: runtime -------------------------------------------------
FROM ubuntu:24.04

LABEL org.opencontainers.image.title="sis-project-app" \
      org.opencontainers.image.description="Student Information System - C++ CLI for PostgreSQL" \
      org.opencontainers.image.version="0.2.0"

ARG DEBIAN_FRONTEND=noninteractive
# libpqxx-7.8t64 is the runtime package of libpqxx on Ubuntu 24.04
# (it pulls in libpq5, the PostgreSQL C client library).
RUN apt-get update \
 && apt-get install -y --no-install-recommends libpqxx-7.8t64 \
 && rm -rf /var/lib/apt/lists/*

# Run as an unprivileged user, not root
RUN useradd --system --no-create-home --shell /usr/sbin/nologin sis

COPY --from=builder /src/build/sis /usr/local/bin/sis
COPY docker/entrypoint.sh /usr/local/bin/entrypoint.sh
RUN chmod 0755 /usr/local/bin/entrypoint.sh /usr/local/bin/sis

USER sis

# Defaults; start.sh overrides them with the values from .env
ENV DB_HOST=sis-db \
    DB_PORT=5432 \
    DB_NAME=sis_db \
    DB_USER=sis_user \
    SIS_LOG_LEVEL=INFO

ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]
# "idle" keeps the container running so commands can be sent with
# `docker exec sis-app sis <command>`. Any other argument runs `sis <args>`.
CMD ["idle"]
