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
#include <fstream>
#include <filesystem>
#include <mutex>
#include <atomic>
#include <system_error>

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

    inline static std::atomic<LogPriority> minimum_priority_level = SETTLED_PRIORITY_LEVEL;
    inline static std::mutex output_mutex;
    inline static std::ofstream log_file;
    inline static std::filesystem::path log_directory;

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
        localtime_r(&current_time, &local_time);

        out << "["
            << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S")
            << "."
            << std::setfill('0')
            << std::setw(3)
            << milliseconds_part.count()
            << "] ";
    }

public:

    static bool Init()
    {
        std::lock_guard<std::mutex> lock(output_mutex);

        if (log_file.is_open())
            return true;

        std::error_code ec;
        auto executable_path = std::filesystem::read_symlink("/proc/self/exe", ec);

        if (ec)
            return false;

        log_directory = executable_path.parent_path() / "logs";
        std::filesystem::create_directories(log_directory, ec);

        if (ec)
            return false;

        log_file.open(
            log_directory / "application.log",
            std::ios::out | std::ios::app
        );

        return log_file.is_open();
    }

    template<typename... Args>
    static void LogPrint(
        LogPriority priority_level,
        const std::source_location& location,
        Args&&... args)
    {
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
        std::string output = message.str();
        {
            std::lock_guard<std::mutex> lock(output_mutex);
            std::cout << output << '\n';

            if (log_file.is_open())
            {
                log_file << output << '\n';
                log_file.flush();
            }
        }
    }

    static void SetMinimumPriority(LogPriority priority)
    {
        minimum_priority_level.store(priority, std::memory_order_relaxed);
    }

    static void Shutdown()
    {
        std::lock_guard<std::mutex> lock(output_mutex);

        if (log_file.is_open())
        {
            log_file.flush();
            log_file.close();
        }
    }
};

// Capture invocation location
#define LOG_PRINT(priority, ...) \
    Logger::LogPrint(priority, std::source_location::current(), __VA_ARGS__)
