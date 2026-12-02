#pragma once

#include "Json/RapidjsonAbstract.h"

#include <string>
#include <vector>

class Rapidjson final : public RapidjsonAbstract {
public:
    explicit Rapidjson(const std::string& response);

    [[nodiscard]] std::vector<std::string> GetDates() const override;
    [[nodiscard]] std::vector<double> GetMaxTemperatures() const override;
    [[nodiscard]] std::vector<double> GetMinTemperatures() const override;
    [[nodiscard]] double GetCurrentTemperature() const override;

    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] const std::string& GetError() const;

private:
    void Parse(const std::string& response);

    std::vector<std::string> dates_;
    std::vector<double> maximumTemperatures_;
    std::vector<double> minimumTemperatures_;
    double currentTemperature_ = 0.0;
    bool valid_ = false;
    std::string error_;
};
