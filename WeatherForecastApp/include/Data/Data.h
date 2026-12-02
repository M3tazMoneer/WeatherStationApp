#pragma once

#include "Data/DataAbstract.h"

class Data final : public DataAbstract {
public:
    Data() = default;

    void Append(const char* bytes, std::size_t count) override;
    [[nodiscard]] const std::string& GetResponse() const override;

    static std::size_t write_chunk(char* bytes,
                                   std::size_t size,
                                   std::size_t count,
                                   void* userData);

private:
    std::string response_;
};
