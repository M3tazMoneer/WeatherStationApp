#pragma once

#include <cstddef>
#include <string>

class DataAbstract {
public:
    virtual ~DataAbstract() = default;

    virtual void Append(const char* bytes, std::size_t count) = 0;
    [[nodiscard]] virtual const std::string& GetResponse() const = 0;
};
