// Student Information System - command line entry point.
//
// Week 2 scope: CLI skeleton + database connectivity check (`sis ping`).
// The CRUD commands are registered but implemented in Week 3.

#include <iostream>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "sis/config.hpp"
#include "sis/database.hpp"
#include "sis/logger.hpp"

#ifndef SIS_VERSION
#define SIS_VERSION "dev"
#endif

namespace {

// Exit codes (documented in README/MANUAL)
constexpr int kExitOk = 0;
constexpr int kExitRuntimeError = 1;   // e.g. database unreachable
constexpr int kExitUsageError = 2;     // bad command / arguments
constexpr int kExitNotImplemented = 3;

void print_usage() {
    std::cout <<
        "Student Information System (sis) " SIS_VERSION "\n"
        "\n"
        "Usage: sis <command> [options]\n"
        "\n"
        "Commands:\n"
        "  ping                 Check the connection to PostgreSQL\n"
        "  add    --id N --name NAME --surname SURNAME --dept DEPT --email EMAIL\n"
        "  list                 List all students\n"
        "  update --id N [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
        "  delete --id N        Delete a student\n"
        "  help                 Show this help\n"
        "  version              Show version\n"
        "\n"
        "Configuration (environment): DB_HOST DB_PORT DB_NAME DB_USER DB_PASSWORD SIS_LOG_LEVEL\n";
}

int cmd_ping() {
    const sis::DbConfig cfg = sis::DbConfig::from_env();
    sis::Logger::info("ping: connecting to " + cfg.describe());
    try {
        sis::Database db(cfg);
        std::cout << "OK  connected to " << cfg.describe() << '\n'
                  << "    server: " << db.server_version() << '\n'
                  << "    schema: "
                  << (db.schema_ready() ? "students table present"
                                        : "students table MISSING (run ./scripts/reset.sh?)")
                  << '\n';
        return kExitOk;
    } catch (const pqxx::broken_connection& e) {
        sis::Logger::error(std::string("cannot connect to database: ") + e.what());
        std::cerr << "ERROR: database is unreachable at " << cfg.describe() << '\n';
        return kExitRuntimeError;
    } catch (const std::exception& e) {
        sis::Logger::error(std::string("ping failed: ") + e.what());
        std::cerr << "ERROR: " << e.what() << '\n';
        return kExitRuntimeError;
    }
}

int cmd_not_implemented(const std::string& name) {
    std::cerr << "'" << name << "' is not implemented yet (planned for Week 3).\n";
    return kExitNotImplemented;
}

}  // namespace

int main(int argc, char* argv[]) {
    sis::Logger::init_from_env();

    const std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty()) {
        print_usage();
        return kExitUsageError;
    }

    const std::string& command = args[0];

    if (command == "help" || command == "--help" || command == "-h") {
        print_usage();
        return kExitOk;
    }
    if (command == "version" || command == "--version" || command == "-v") {
        std::cout << "sis " << SIS_VERSION << '\n';
        return kExitOk;
    }
    if (command == "ping") {
        return cmd_ping();
    }
    if (command == "add" || command == "list" || command == "update" || command == "delete") {
        return cmd_not_implemented(command);
    }

    std::cerr << "Unknown command: " << command << "\n\n";
    print_usage();
    return kExitUsageError;
}
