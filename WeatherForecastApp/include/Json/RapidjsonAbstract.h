#pragma once

#include <string>
#include <vector>

class RapidjsonAbstract {
public:
    virtual ~RapidjsonAbstract() = default;

    [[nodiscard]] virtual std::vector<std::string> GetDates() const = 0;
    [[nodiscard]] virtual std::vector<double> GetMaxTemperatures() const = 0;
    [[nodiscard]] virtual std::vector<double> GetMinTemperatures() const = 0;
    [[nodiscard]] virtual double GetCurrentTemperature() const = 0;
};
