#pragma once

#include "Data/DataAbstract.h"
#include "Networking/CurlAbstract.h"

#include <string>

class Curl final : public CurlAbstract {
public:
    Curl(const std::string& latitude,
         const std::string& longitude,
         DataAbstract* dataObject);
    ~Curl() override;

    CurlStatus Curl_Init() override;
    CurlStatus Curl_Setup() override;
    CurlStatus Curl_Perform() override;

    [[nodiscard]] const std::string& GetLastError() const override;

private:
    DataAbstract* data_ = nullptr;
};
