#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

class Cities {
public:
    Cities();

    void AddCity(const std::string& name,
                 const std::string& latitude,
                 const std::string& longitude);

    [[nodiscard]] std::pair<std::string, std::string>
    GetAxis(const std::string& name) const;

    [[nodiscard]] std::vector<std::string> GetCities() const;

private:
    std::map<std::string, std::pair<std::string, std::string>> cities_;
};
