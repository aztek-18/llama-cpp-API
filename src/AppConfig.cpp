#include "AppConfig.hpp"

AppConfig& AppConfig::get_instance()
{
    static AppConfig instance;
    return instance;
}

bool AppConfig::AppStarter()
{
    if (!Logger::Init())
    {
        std::cerr << "Logger initialization failed!\n";
        std::cout << "Exiting app...";
        return false;
    }

    LOG_PRINT(Info, "App started!");
    return true;
}

bool AppConfig::AppCloser()
{
    LOG_PRINT(Info, "App finished!");
    Logger::Shutdown();
    return true;
}