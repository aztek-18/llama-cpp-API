#include "Logger.hpp"
#include <thread>
#include <vector>

void Worker(int id)
{
    for (int i = 0; i < 10; i++)
    {
        LOG_PRINT(Info, "Thread: ", id, " | Message: ", i);
    }
}

int main()
{
    if (!Logger::Init())
    {
        std::cerr << "Logger initialization failed!\n";
        std::cout << "Exiting app...";
        return 1;
    }

    LOG_PRINT(Info, "Application started");

    std::vector<std::thread> threads;

    for (int i = 0; i < 5; i++)
        threads.emplace_back(Worker, i);

    for (auto& thread : threads)
        thread.join();

    LOG_PRINT(Info, "Application finished");

    Logger::Shutdown();

    return 0;
}