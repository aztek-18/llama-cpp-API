
#pragma once

#include <iostream>
#include <utility>
#include <source_location>
#include <string_view>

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
    inline static LogPriority minimum_priority_level = Info;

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

public:

    template<typename... Args>
    static void LogPrint(
        LogPriority priority_level,
        const std::source_location& location,
        Args&&... args
    )
    {
        if (priority_level < minimum_priority_level)
            return;

        std::cout
            << "[" << PriorityToString(priority_level) << "] "
            << "[" << GetFileName(location.file_name())
            << ":" << location.line() << "]:: \t";

        (std::cout << ... << std::forward<Args>(args));

        std::cout << '\n';
    }

    static void SetMinimumPriority(LogPriority priority)
    {
        minimum_priority_level = priority;
    }
};

// Capture invocation location
#define LOG_PRINT(priority, ...) \
    Logger::LogPrint(priority, std::source_location::current(), __VA_ARGS__)
