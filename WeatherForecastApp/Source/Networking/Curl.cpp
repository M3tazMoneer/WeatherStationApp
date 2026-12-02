#include "Networking/Curl.h"

#include "Data/Data.h"

#include <locale>
#include <sstream>

namespace {

class CurlGlobalState {
public:
    CurlGlobalState()
        : initialized_(curl_global_init(CURL_GLOBAL_DEFAULT) == CURLE_OK)
    {
    }

    ~CurlGlobalState()
    {
        if (initialized_) {
            curl_global_cleanup();
        }
    }

    [[nodiscard]] bool IsInitialized() const
    {
        return initialized_;
    }

private:
    bool initialized_ = false;
};

CurlGlobalState& GlobalCurl()
{
    static CurlGlobalState state;
    return state;
}

} // namespace

Curl::Curl(const std::string& latitude,
           const std::string& longitude,
           DataAbstract* dataObject)
    : data_(dataObject)
{
    std::ostringstream request;
    request.imbue(std::locale::classic());
    request << "https://api.open-meteo.com/v1/forecast?"
            << "latitude=" << latitude
            << "&longitude=" << longitude
            << "&daily=temperature_2m_max,temperature_2m_min"
            << "&current=temperature_2m"
            << "&timezone=auto"
            << "&forecast_days=7";
    weatherApi_ = request.str();
}

Curl::~Curl()
{
    if (curl_ != nullptr) {
        curl_easy_cleanup(curl_);
    }
}

CurlStatus Curl::Curl_Init()
{
    if (!GlobalCurl().IsInitialized()) {
        lastError_ = "Could not initialize libcurl";
        return CurlStatus::InitError;
    }

    curl_ = curl_easy_init();
    if (curl_ == nullptr) {
        lastError_ = "Could not create the HTTP request";
        return CurlStatus::InitError;
    }
    return CurlStatus::Ok;
}

CurlStatus Curl::Curl_Setup()
{
    if (curl_ == nullptr || data_ == nullptr) {
        lastError_ = "The HTTP request was not initialized correctly";
        return CurlStatus::SetupError;
    }

    if (curl_easy_setopt(curl_, CURLOPT_URL, weatherApi_.c_str()) != CURLE_OK
        || curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, Data::write_chunk) != CURLE_OK
        || curl_easy_setopt(curl_, CURLOPT_WRITEDATA, data_) != CURLE_OK
        || curl_easy_setopt(curl_, CURLOPT_FOLLOWLOCATION, 1L) != CURLE_OK
        || curl_easy_setopt(curl_, CURLOPT_CONNECTTIMEOUT, 7L) != CURLE_OK
        || curl_easy_setopt(curl_, CURLOPT_TIMEOUT, 20L) != CURLE_OK
        || curl_easy_setopt(curl_, CURLOPT_NOSIGNAL, 1L) != CURLE_OK
        || curl_easy_setopt(curl_, CURLOPT_ACCEPT_ENCODING, "") != CURLE_OK
        || curl_easy_setopt(curl_, CURLOPT_USERAGENT, "WeatherForecastApp/2.0") != CURLE_OK) {
        lastError_ = "Could not configure the HTTP request";
        return CurlStatus::SetupError;
    }

    return CurlStatus::Ok;
}

CurlStatus Curl::Curl_Perform()
{
    if (curl_ == nullptr) {
        lastError_ = "The HTTP request has not been initialized";
        return CurlStatus::PerformError;
    }

    result_ = curl_easy_perform(curl_);
    if (result_ != CURLE_OK) {
        lastError_ = std::string("Weather request failed: ") + curl_easy_strerror(result_);
        return CurlStatus::PerformError;
    }

    long httpStatus = 0;
    curl_easy_getinfo(curl_, CURLINFO_RESPONSE_CODE, &httpStatus);
    if (httpStatus < 200 || httpStatus >= 300) {
        lastError_ = "The weather service returned HTTP " + std::to_string(httpStatus);
        return CurlStatus::HttpError;
    }

    return CurlStatus::Ok;
}

const std::string& Curl::GetLastError() const
{
    return lastError_;
}
