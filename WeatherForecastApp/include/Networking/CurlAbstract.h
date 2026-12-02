#pragma once

#include <curl/curl.h>

#include <string>

enum class CurlStatus {
    Ok,
    InitError,
    SetupError,
    PerformError,
    HttpError,
};

class CurlAbstract {
public:
    virtual ~CurlAbstract() = default;

    virtual CurlStatus Curl_Init() = 0;
    virtual CurlStatus Curl_Setup() = 0;
    virtual CurlStatus Curl_Perform() = 0;

    [[nodiscard]] virtual const std::string& GetLastError() const = 0;

protected:
    CURL* curl_ = nullptr;
    CURLcode result_ = CURLE_OK;
    std::string weatherApi_;
    std::string lastError_;
};
