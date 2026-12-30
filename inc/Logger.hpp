#pragma once

#include <iostream>
#include <utility>
#include <source_location>
#include <string_view>
#include <string>
#include <sstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <mutex>
#include <atomic>

#define SETTLED_PRIORITY_LEVEL Trace

enum LogPriority
{
    Trace,
    Debug,
    Info,
    Warning,
    Error,
    Critical
};

class Logger
{
private:

    // Thread-safe configuration
    inline static std::atomic<LogPriority> minimum_priority_level = SETTLED_PRIORITY_LEVEL;
    inline static std::mutex output_mutex;

    static const char* PriorityToString(LogPriority priority)
    {
        switch (priority)
        {
            case Trace:         return "TRACE";
            case Debug:         return "DEBUG";
            case Info:          return "INFO";
            case Warning:       return "WARN";
            case Error:         return "ERROR";
            case Critical:      return "CRITICAL";
            default:            return "UNKNOWN";
        }
    }

    static std::string_view GetFileName(const char* path)
    {
        std::string_view file_path(path);
        size_t position = file_path.find_last_of("/\\");

        if (position != std::string_view::npos)
            return file_path.substr(position + 1);

        return file_path;
    }

    static void PrintTimestamp(std::ostream& out)
    {
        using namespace std::chrono;
        auto now = system_clock::now();
        auto milliseconds_part =
            duration_cast<milliseconds>(
                now.time_since_epoch()
            ) % 1000;

        std::time_t current_time =
            system_clock::to_time_t(now);
        std::tm local_time{};

        #ifdef _WIN32
            localtime_s(&local_time, &current_time);
        #else
            localtime_r(&current_time, &local_time);
        #endif

        out << "["
            << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S")
            << "."
            << std::setfill('0')
            << std::setw(3)
            << milliseconds_part.count()
            << "] ";
    }

public:

    template<typename... Args>
    static void LogPrint(
        LogPriority priority_level,
        const std::source_location& location,
        Args&&... args)
    {
        // Read priority atomically
        if (priority_level < minimum_priority_level.load(
            std::memory_order_relaxed))
            return;

        std::ostringstream message;
        PrintTimestamp(message);

        message
            << "[" << PriorityToString(priority_level) << "] "
            << "[" << GetFileName(location.file_name())
            << ":" << location.line() << "]:: \t";

        (message << ... << std::forward<Args>(args));
        {
            std::lock_guard<std::mutex> lock(output_mutex);
            std::cout << message.str() << '\n';
        }
    }

    static void SetMinimumPriority(LogPriority priority)
    {
        minimum_priority_level.store(priority, std::memory_order_relaxed);
    }
};

// Capture invocation location
#define LOG_PRINT(priority, ...) \
    Logger::LogPrint(priority, std::source_location::current(), __VA_ARGS__)
