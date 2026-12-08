#include "sis/logger.hpp"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace sis {

LogLevel Logger::level_ = LogLevel::Info;

namespace {

const char* level_name(LogLevel level) {
    switch (level) {
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info:  return "INFO";
        case LogLevel::Warn:  return "WARN";
        case LogLevel::Error: return "ERROR";
    }
    return "?";
}

std::string timestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
    localtime_r(&t, &tm);
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

}  // namespace

void Logger::init_from_env() {
    const char* raw = std::getenv("SIS_LOG_LEVEL");
    const std::string value = raw ? raw : "INFO";
    if (value == "DEBUG") {
        level_ = LogLevel::Debug;
    } else if (value == "WARN") {
        level_ = LogLevel::Warn;
    } else if (value == "ERROR") {
        level_ = LogLevel::Error;
    } else {
        level_ = LogLevel::Info;
    }
}

void Logger::set_level(LogLevel level) { level_ = level; }

void Logger::debug(const std::string& msg) { write(LogLevel::Debug, msg); }
void Logger::info(const std::string& msg)  { write(LogLevel::Info, msg); }
void Logger::warn(const std::string& msg)  { write(LogLevel::Warn, msg); }
void Logger::error(const std::string& msg) { write(LogLevel::Error, msg); }

void Logger::write(LogLevel level, const std::string& msg) {
    if (static_cast<int>(level) < static_cast<int>(level_)) {
        return;
    }
    std::cerr << timestamp() << " [" << level_name(level) << "] " << msg << '\n';
}

}  // namespace sis
