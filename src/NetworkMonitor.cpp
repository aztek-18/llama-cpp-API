#include "NetworkMonitor.hpp"

bool test()
{
    CURL* curl = curl_easy_init();
    CURLcode result = CURLE_OK;
    const std::string my_url = "https://google.com";

    if(nullptr == curl)
    {
        LOG_PRINT(Error, "Couldn't initiate curl.");
        return false;
    }

    curl_easy_setopt(curl, CURLOPT_URL, my_url.c_str());

    result = curl_easy_perform(curl);
    if (CURLE_OK != result)
    {
        LOG_PRINT(Error, "Couldn't perform requested task in curl.");
        LOG_PRINT(Error, "Error: %s", curl_easy_strerror(result));
        return false;
    }

    curl_easy_cleanup(curl);
    return true;
}