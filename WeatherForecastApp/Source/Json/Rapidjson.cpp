#include "Json/Rapidjson.h"

#include <rapidjson/document.h>
#include <rapidjson/error/en.h>

#include <stdexcept>

namespace {

using rapidjson::Value;

const Value& RequiredMember(const Value& object, const char* name)
{
    if (!object.IsObject() || !object.HasMember(name)) {
        throw std::runtime_error(std::string("API response is missing '") + name + "'");
    }
    return object[name];
}

const Value& RequiredObject(const Value& object, const char* name)
{
    const Value& value = RequiredMember(object, name);
    if (!value.IsObject()) {
        throw std::runtime_error(std::string("API field '") + name + "' must be an object");
    }
    return value;
}

const Value& RequiredArray(const Value& object, const char* name)
{
    const Value& value = RequiredMember(object, name);
    if (!value.IsArray()) {
        throw std::runtime_error(std::string("API field '") + name + "' must be an array");
    }
    return value;
}

} // namespace

Rapidjson::Rapidjson(const std::string& response)
{
    Parse(response);
}

void Rapidjson::Parse(const std::string& response)
{
    try {
        rapidjson::Document document;
        document.Parse(response.c_str());
        if (document.HasParseError()) {
            throw std::runtime_error(
                std::string("Invalid JSON response: ")
                + rapidjson::GetParseError_En(document.GetParseError()));
        }

        if (!document.IsObject()) {
            throw std::runtime_error("The weather API returned an unexpected JSON value");
        }

        if (document.HasMember("error") && document["error"].IsBool()
            && document["error"].GetBool()) {
            const std::string reason =
                document.HasMember("reason") && document["reason"].IsString()
                ? document["reason"].GetString()
                : "The weather API rejected the request";
            throw std::runtime_error(reason);
        }

        const Value& current = RequiredObject(document, "current");
        const Value& currentTemperature = RequiredMember(current, "temperature_2m");
        if (!currentTemperature.IsNumber()) {
            throw std::runtime_error("Current temperature must be numeric");
        }
        currentTemperature_ = currentTemperature.GetDouble();

        const Value& daily = RequiredObject(document, "daily");
        const Value& dates = RequiredArray(daily, "time");
        const Value& maximums = RequiredArray(daily, "temperature_2m_max");
        const Value& minimums = RequiredArray(daily, "temperature_2m_min");

        if (dates.Size() == 0 || dates.Size() != maximums.Size()
            || dates.Size() != minimums.Size()) {
            throw std::runtime_error("Daily weather arrays have inconsistent lengths");
        }

        dates_.reserve(dates.Size());
        maximumTemperatures_.reserve(maximums.Size());
        minimumTemperatures_.reserve(minimums.Size());

        for (rapidjson::SizeType index = 0; index < dates.Size(); ++index) {
            if (!dates[index].IsString() || !maximums[index].IsNumber()
                || !minimums[index].IsNumber()) {
                throw std::runtime_error("The daily forecast contains an invalid value");
            }
            dates_.emplace_back(dates[index].GetString());
            maximumTemperatures_.push_back(maximums[index].GetDouble());
            minimumTemperatures_.push_back(minimums[index].GetDouble());
        }

        valid_ = true;
    } catch (const std::exception& exception) {
        valid_ = false;
        error_ = exception.what();
    }
}

std::vector<std::string> Rapidjson::GetDates() const
{
    return dates_;
}

std::vector<double> Rapidjson::GetMaxTemperatures() const
{
    return maximumTemperatures_;
}

std::vector<double> Rapidjson::GetMinTemperatures() const
{
    return minimumTemperatures_;
}

double Rapidjson::GetCurrentTemperature() const
{
    return currentTemperature_;
}

bool Rapidjson::IsValid() const
{
    return valid_;
}

const std::string& Rapidjson::GetError() const
{
    return error_;
}
