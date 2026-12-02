#include "Cities/Cities.h"

#include <stdexcept>

Cities::Cities()
{
    AddCity("Cairo, Egypt", "30.0444", "31.2357");
    AddCity("Khartoum, Sudan", "15.5007", "32.5599");
    AddCity("London, United Kingdom", "51.5072", "-0.1276");
    AddCity("New York, United States", "40.7128", "-74.0060");
    AddCity("Paris, France", "48.8566", "2.3522");
    AddCity("Tokyo, Japan", "35.6762", "139.6503");
}

void Cities::AddCity(const std::string& name,
                     const std::string& latitude,
                     const std::string& longitude)
{
    cities_[name] = std::make_pair(latitude, longitude);
}

std::pair<std::string, std::string> Cities::GetAxis(const std::string& name) const
{
    const auto city = cities_.find(name);
    if (city == cities_.end()) {
        throw std::out_of_range("The selected city is not in the city catalog");
    }
    return city->second;
}

std::vector<std::string> Cities::GetCities() const
{
    std::vector<std::string> list;
    list.reserve(cities_.size());
    for (const auto& city : cities_) {
        list.push_back(city.first);
    }
    return list;
}
