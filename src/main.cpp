#include <thread>
#include <vector>

#include "AppConfig.hpp"
#include "NetworkMonitor.hpp"

int main()
{
    NetworkConnector NetworkClient;

    if (!AppConfig::get_instance().AppStarter())
        return -1;

    if(!NetworkClient.test())
        return -1;

    if(!AppConfig::get_instance().AppCloser())
        return -1;
    return 0;
}