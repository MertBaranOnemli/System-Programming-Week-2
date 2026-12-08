#pragma once

#include <string>

namespace sis {

enum class LogLevel { Debug = 0, Info = 1, Warn = 2, Error = 3 };

// Minimal logger: writes "<timestamp> [LEVEL] message" to stderr so that
// normal program output on stdout stays clean. Inside Docker the messages
// are collected by `docker logs`.
// The minimum level comes from the SIS_LOG_LEVEL environment variable
// (DEBUG, INFO, WARN, ERROR; default INFO).
class Logger {
public:
    static void init_from_env();
    static void set_level(LogLevel level);

    static void debug(const std::string& msg);
    static void info(const std::string& msg);
    static void warn(const std::string& msg);
    static void error(const std::string& msg);

private:
    static void write(LogLevel level, const std::string& msg);
    static LogLevel level_;
};

}  // namespace sis
