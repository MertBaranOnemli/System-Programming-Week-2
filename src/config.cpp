#include "sis/config.hpp"

#include <cstdlib>

namespace sis {
namespace {

std::string env_or(const char* key, const std::string& fallback) {
    const char* value = std::getenv(key);
    return (value != nullptr && *value != '\0') ? std::string(value) : fallback;
}

// libpq keyword/value syntax: wrap in single quotes, escape ' and \ .
std::string quote(const std::string& value) {
    std::string out = "'";
    for (char c : value) {
        if (c == '\'' || c == '\\') {
            out += '\\';
        }
        out += c;
    }
    out += '\'';
    return out;
}

}  // namespace

DbConfig DbConfig::from_env() {
    DbConfig cfg;
    cfg.host = env_or("DB_HOST", cfg.host);
    cfg.port = env_or("DB_PORT", cfg.port);
    cfg.name = env_or("DB_NAME", cfg.name);
    cfg.user = env_or("DB_USER", cfg.user);
    cfg.password = env_or("DB_PASSWORD", cfg.password);
    return cfg;
}

std::string DbConfig::connection_string() const {
    return "host=" + quote(host) +
           " port=" + quote(port) +
           " dbname=" + quote(name) +
           " user=" + quote(user) +
           " password=" + quote(password) +
           " connect_timeout=5";
}

std::string DbConfig::describe() const {
    return user + "@" + host + ":" + port + "/" + name;
}

}  // namespace sis
