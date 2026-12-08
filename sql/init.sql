-- =============================================================================
-- Database schema for the Student Information System.
--
-- This file is mounted into /docker-entrypoint-initdb.d of the PostgreSQL
-- container. The official image runs it automatically ONLY when the data
-- volume is empty (first start). To re-run it: ./scripts/reset.sh
-- It runs as POSTGRES_USER inside POSTGRES_DB (see .env).
-- =============================================================================

CREATE TABLE IF NOT EXISTS students (
    id          INTEGER      PRIMARY KEY CHECK (id > 0),
    name        VARCHAR(50)  NOT NULL CHECK (length(trim(name)) > 0),
    surname     VARCHAR(50)  NOT NULL CHECK (length(trim(surname)) > 0),
    department  VARCHAR(50)  NOT NULL CHECK (length(trim(department)) > 0),
    email       VARCHAR(100) NOT NULL UNIQUE,
    created_at  TIMESTAMPTZ  NOT NULL DEFAULT now(),
    updated_at  TIMESTAMPTZ  NOT NULL DEFAULT now()
);

COMMENT ON TABLE students IS 'Student records managed by the sis CLI';
