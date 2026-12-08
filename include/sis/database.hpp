#pragma once

#include <string>

#include <pqxx/pqxx>

#include "sis/config.hpp"

namespace sis {

// Thin wrapper around a libpqxx connection.
// Week 2: connection + health check (used by `sis ping`).
// Week 3: CRUD operations with transactions will be added here.
class Database {
public:
    // Opens the connection; throws pqxx::broken_connection on failure.
    explicit Database(const DbConfig& config);

    // Full PostgreSQL version string, e.g. "PostgreSQL 18.1 on x86_64...".
    std::string server_version();

    // True if the `students` table (created by sql/init.sql) exists.
    bool schema_ready();

private:
    pqxx::connection conn_;
};

}  // namespace sis
