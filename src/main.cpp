#include <thread>
#include <vector>

#include "AppConfig.hpp"

void Worker(int id)
{
    for (int i = 0; i < 10; i++)
    {
        LOG_PRINT(Info, "Thread: ", id, " | Message: ", i);
    }
}

int main()
{
    if (!AppConfig::get_instance().AppStarter())
        return -1;

    std::vector<std::thread> threads;

    for (int i = 0; i < 5; i++)
        threads.emplace_back(Worker, i);

    for (auto& thread : threads)
        thread.join();

    if(!AppConfig::get_instance().AppCloser())
        return -1;
    return 0;
}