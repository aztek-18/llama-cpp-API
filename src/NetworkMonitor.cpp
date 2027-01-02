#include "NetworkMonitor.hpp"

bool NetworkConnector::test()
{
    CURL* curl = curl_easy_init();
    CURLcode result = CURLE_OK;
    const std::string my_url = "http://127.0.0.1:8080/v1/chat/completions";
    LOG_PRINT(Info, "Configuring JSON request...");
    nlohmann::json request;
    request["model"] = "qwen3";
    request["messages"] = {
        {
            {"role", "system"},
            {"content", "Eres un asistente para atender un negocio. Procura ser lo más formal y resputuoso posible. Respondes al nombre de Sofía. No respondas con emojis y sé lo más concisa posible."}
        },
        {
            {"role", "user"},
            {"content", "Sofía ¿qué me puedes contar del negocio?"}
        }
    };
    request["temperature"] = 0.7;
    request["max_tokens"] = 2000;
    request["stream"] = false;
    std::string request_data = request.dump();
    std::string response_data;

    if(nullptr == curl)
    {
        LOG_PRINT(Error, "Couldn't initiate curl.");
        return false;
    }

    LOG_PRINT(Info, "Configuring HTTP headers...");
    // Configurar encabezados HTTP.
    struct curl_slist* headers = nullptr;

    headers = curl_slist_append(
        headers,
        "Content-Type: application/json"
    );

    LOG_PRINT(Info, "Setting options for curl...");
    curl_easy_setopt(curl, CURLOPT_URL, my_url.c_str());                        // indicating the url we are visiting
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);                        // telling how we want the info to be sent.
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request_data.c_str());           // telling how we want the info to be sent
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NetworkConnector::WriteCallbackFunction);  // telling how to save the data sent
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);                  // telling where to save it
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);                         // timeout of connection to 5s
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 120L);                              // timeout of server response to 120s


    result = curl_easy_perform(curl);
    if (CURLE_OK != result)
    {
        LOG_PRINT(Error, "Couldn't perform requested task in curl.");
        LOG_PRINT(Error, "Error: %s", curl_easy_strerror(result));
        return false;
    }

    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    if(200 == http_code)
    {
        try
        {
            nlohmann::json response = nlohmann::json::parse(response_data);

            std::string answer = response["choices"][0]["message"]["content"];
            LOG_PRINT(Info, "Response: %s ", answer.c_str());
        }
        catch(const std::exception& e)
        {
            LOG_PRINT(Error, "Error processing JSON: %s", e.what());
        }
    }
    else
    {
        LOG_PRINT(Error, "Error HTTP: %l", http_code);
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return true;
}

size_t NetworkConnector::WriteCallbackFunction(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t total = size * nmemb;

    std::string* response = static_cast<std::string*>(userp);

    response->append(static_cast<char*>(contents), total);

    return total;
}

NetworkConnector::~NetworkConnector()
{

}