#include "wsbridge/logger.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>

namespace wsbridge {

namespace {

const char* to_string(const LogLevel level)
{
    switch (level) {
    case LogLevel::Debug:
        return "DEBUG";
    case LogLevel::Info:
        return "INFO";
    case LogLevel::Warn:
        return "WARN";
    case LogLevel::Error:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

} // namespace

void Logger::log(const LogLevel level, const std::string_view message) const
{
    const auto now = std::chrono::system_clock::now();
    const std::time_t current_time = std::chrono::system_clock::to_time_t(now);

    std::tm utc_time {};
#if defined(_WIN32)
    gmtime_s(&utc_time, &current_time);
#else
    gmtime_r(&current_time, &utc_time);
#endif

    std::cerr << std::put_time(&utc_time, "%Y-%m-%dT%H:%M:%SZ")
              << " [" << to_string(level) << "] "
              << message << '\n';
}

void Logger::debug(const std::string_view message) const
{
    log(LogLevel::Debug, message);
}

void Logger::info(const std::string_view message) const
{
    log(LogLevel::Info, message);
}

void Logger::warn(const std::string_view message) const
{
    log(LogLevel::Warn, message);
}

void Logger::error(const std::string_view message) const
{
    log(LogLevel::Error, message);
}

} // namespace wsbridge
