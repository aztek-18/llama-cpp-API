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
#include <cstdint>
#include <charconv>
#include <algorithm>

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
    inline static constexpr uintmax_t MAX_LOG_FILE_SIZE = 10 * 1024 * 1024; // 10 MB
    inline static uint64_t current_file_index = 0;
    inline static uintmax_t current_file_size = 0;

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

    static std::filesystem::path GetLogFilePath(uint64_t index)
    {
        std::string filename = "application";

        if (index > 0)
            filename += std::to_string(index);

        filename += ".log";

        return log_directory / filename;
    }

    static bool FindNextFileIndex()
    {
        uint64_t max_index = 0;
        bool found_file = false;

        std::error_code ec;

        for (const auto& entry :
            std::filesystem::directory_iterator(log_directory, ec))
        {
            if (ec)
                return false;

            std::string filename =
                entry.path().filename().string();

            constexpr std::string_view prefix = "application";
            constexpr std::string_view extension = ".log";

            if (filename.size() < prefix.size() + extension.size())
                continue;

            if (filename.compare(0, prefix.size(), prefix) != 0)
                continue;

            if (filename.compare(
                filename.size() - extension.size(),
                extension.size(),
                extension) != 0)
                continue;

            std::string_view number(
                filename.data() + prefix.size(),
                filename.size() - prefix.size() - extension.size()
            );

            uint64_t index = 0;

            if (!number.empty())
            {
                auto result = std::from_chars(
                    number.data(),
                    number.data() + number.size(),
                    index
                );

                if (result.ec != std::errc{} ||
                    result.ptr != number.data() + number.size())
                    continue;
            }

            if (!found_file || index > max_index)
            {
                max_index = index;
                found_file = true;
            }
        }

        if (ec)
            return false;

        current_file_index = found_file ? max_index + 1 : 0;

        return true;
    }

    static bool OpenNextLogFile()
    {
        std::error_code ec;

        while (true)
        {
            auto file_path = GetLogFilePath(current_file_index);

            // Avoid overwriting existing files
            if (std::filesystem::exists(file_path, ec))
            {
                if (ec)
                    return false;

                ++current_file_index;
                continue;
            }

            if (ec)
                return false;

            // Open new file
            std::ofstream new_file(
                file_path,
                std::ios::out | std::ios::binary
            );

            if (!new_file.is_open())
                return false;

            // Close previous file
            if (log_file.is_open())
                log_file.close();

            log_file = std::move(new_file);

            // Reset file size
            current_file_size = 0;

            // Prepare next index
            ++current_file_index;

            return true;
        }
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

        if (!FindNextFileIndex())
            return false;

        return OpenNextLogFile();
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

            if(log_file.is_open())
            {
                uintmax_t message_size = output.size() + 1;

                if (current_file_size >= MAX_LOG_FILE_SIZE ||
                    message_size > MAX_LOG_FILE_SIZE - current_file_size)
                {
                    OpenNextLogFile();
                }

                if (log_file.is_open())
                {
                    log_file << output << '\n';
                    if (log_file)
                        current_file_size += message_size;
                }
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
