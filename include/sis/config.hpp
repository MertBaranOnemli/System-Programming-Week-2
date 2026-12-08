#pragma once

#include <string>

namespace sis {

// Database connection settings, read from environment variables that the
// orchestration scripts pass into the application container:
//   DB_HOST, DB_PORT, DB_NAME, DB_USER, DB_PASSWORD
struct DbConfig {
    std::string host = "localhost";
    std::string port = "5432";
    std::string name = "sis_db";
    std::string user = "sis_user";
    std::string password;

    // Builds a libpq keyword/value connection string, e.g.
    //   host='sis-db' port='5432' dbname='sis_db' user='sis_user' password='...'
    // Values are quoted/escaped so passwords with spaces or quotes work.
    std::string connection_string() const;

    // Same string with the password masked - safe to print in logs.
    std::string describe() const;

    static DbConfig from_env();
};

}  // namespace sis
