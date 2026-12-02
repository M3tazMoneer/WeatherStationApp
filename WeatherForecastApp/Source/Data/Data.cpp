#include "Data/Data.h"

void Data::Append(const char* bytes, std::size_t count)
{
    response_.append(bytes, count);
}

const std::string& Data::GetResponse() const
{
    return response_;
}

std::size_t Data::write_chunk(char* bytes,
                              std::size_t size,
                              std::size_t count,
                              void* userData)
{
    const std::size_t byteCount = size * count;
    auto* data = static_cast<DataAbstract*>(userData);
    if (data == nullptr || bytes == nullptr) {
        return 0;
    }

    data->Append(bytes, byteCount);
    return byteCount;
}
