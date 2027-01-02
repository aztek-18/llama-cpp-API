#pragma once

#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <stdexcept>

#include "Logger.hpp"

class NetworkConnector
{
    private:
        static size_t WriteCallbackFunction(void* contents, size_t size, size_t nmemb, void* userp);
    public:
        NetworkConnector()      = default;
        bool test();
        ~NetworkConnector();      
};