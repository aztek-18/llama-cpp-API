#include <thread>
#include <vector>

#include "AppConfig.hpp"
#include "NetworkMonitor.hpp"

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

    if(!test())
        return -1;

    if(!AppConfig::get_instance().AppCloser())
        return -1;
    return 0;
}