#include "sis/database.hpp"

#include "sis/logger.hpp"

namespace sis {

Database::Database(const DbConfig& config)
    : conn_(config.connection_string()) {
    Logger::debug("connected to " + config.describe());
}

std::string Database::server_version() {
    // Read-only query: a nontransaction is enough (no BEGIN/COMMIT needed).
    pqxx::nontransaction tx(conn_);
    const pqxx::result rows = tx.exec("SELECT version()");
    return rows[0][0].as<std::string>();
}

bool Database::schema_ready() {
    pqxx::nontransaction tx(conn_);
    const pqxx::result rows =
        tx.exec("SELECT to_regclass('public.students') IS NOT NULL");
    return rows[0][0].as<bool>();
}

}  // namespace sis
