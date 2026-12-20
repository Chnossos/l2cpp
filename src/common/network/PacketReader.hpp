/// @author    Chnossos
/// @date      Created on 2026-02-23

#pragma once

// Project includes
#include <common/Typedefs.hpp>

// C++ includes
#include <cstring>
#include <span>
#include <string>

namespace Network { class PacketReader; }

class Network::PacketReader
{
public:
    explicit PacketReader(std::span<byte const> packet) noexcept: cursor(std::move(packet)) {}

public:
    template<typename T> requires std::integral<T> || std::floating_point<T> || std::is_enum_v<T>
    PacketReader & operator>>(T & t)
    {
        if constexpr (std::is_enum_v<T>) // TODO: better handling of overflow values
            t = static_cast<T>(*reinterpret_cast<std::underlying_type_t<T> const *>(cursor.data()));
        else
            t = *reinterpret_cast<T const *>(cursor.data());

        cursor = cursor.subspan(sizeof(T));
        return *this;
    }

    template<typename T, size_t N>
    PacketReader & operator>>(std::array<T, N> & arr)
    {
        auto const data = cursor.subspan(0, N * sizeof(T));
        std::memcpy(arr.data(), data.data(), data.size());
        cursor = cursor.subspan(data.size());
        return *this;
    }

    PacketReader & operator>>(std::string &);

private:
    std::span<byte const> cursor;
};
