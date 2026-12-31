#pragma once
#include "Logger.hpp"

class AppConfig
{
    private:
        AppConfig() = default;
    public:
        /* @brief   Gets the instance of this Singleton class. Whenever you want to
         *          use a method of this class, you should get the instance.
         * @return  Returns the address of the instance of this class.
        */
        static AppConfig& get_instance();
        // Singleton pattern
        AppConfig(const AppConfig&)             = delete;
        AppConfig(AppConfig&&)                  = delete;
        AppConfig& operator=(const AppConfig&)  = delete;
        AppConfig& operator=(AppConfig&&)       = delete;

        /* @brief   Function that starts all required instances or functions to make the app run
         * @return  Return true if all initialized correct. False if something went wrong.
        */
        bool AppStarter();

        /* @brief   Function that closes all required instances or functions to make the app run
         * @return  Return true if all initialized correct. False if something went wrong.
        */
        bool AppCloser();
};