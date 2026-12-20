/// @author    Chnossos
/// @date      Created on 2026-02-17

#include "Packet.hpp"

// Project includes
#include <common/details/Pimpl.hpp> // IWYU pragma: keep

// Third-party
#include <utf8cpp/utf8/cpp20.h>

// C++ includes
#include <vector>

using Network::Packet;

struct Packet::Impl
{
    std::vector<byte> buffer;
    PacketOpCode      opCode;
    std::string_view  name;

    Impl(PacketOpCode, std::string_view name);
    Impl(Impl const &);

    void append(std::span<byte const>);
    void erase(size_t);

private:
    void writeSize();
};

template class Pimpl<Packet::Impl>;

Packet::Impl::Impl(PacketOpCode const opCode, std::string_view const name)
    : buffer(sizeof(PacketHeader))
    , opCode(opCode)
    , name(name)
{}

Packet::Impl::Impl(Impl const & other)
    : buffer(other.buffer)
    , opCode(other.opCode)
    , name(other.name)
{}

void Packet::Impl::append(std::span<byte const> const data)
{
    buffer.append_range(data);
    writeSize();
}

void Packet::Impl::erase(size_t const size)
{
    buffer.erase(buffer.cend() - size);
    writeSize();
}

void Packet::Impl::writeSize()
{
    // Write total size on the first two bytes of the buffer
    *reinterpret_cast<PacketHeader *>(buffer.data()) = static_cast<PacketHeader>(buffer.size());
}

// ---------------------------------------------------------------------------------------------------------------------

Packet::Packet(PacketOpCode const opCode, std::string_view name)
    : _impl(opCode, name)
{
    if (opCode > 0xff)
        *this << opCode;
    else
        *this << static_cast<byte>(opCode);
}

Packet::Packet(Packet const & other)
    : _impl(*other._impl)
{}

Packet::~Packet() = default;

auto Packet::buffer()      const -> std::span<byte const> { return _impl->buffer;        }
auto Packet::size()        const -> size_t                { return _impl->buffer.size(); }
auto Packet::opCode()      const -> PacketOpCode          { return _impl->opCode;        }

auto Packet::body()       -> std::span<byte>       { return {_impl->buffer.data() + sizeof(PacketHeader), bodySize()}; }
auto Packet::body() const -> std::span<byte const> { return {_impl->buffer.data() + sizeof(PacketHeader), bodySize()}; }
auto Packet::bodySize() const -> size_t            { return  _impl->buffer.size() - sizeof(PacketHeader);              }

auto Packet::name() const -> std::string_view { return _impl->name; }

auto Packet::operator<<(std::span<byte const> const data) -> Packet &
{
    _impl->append(data);
    return *this;
}

auto Packet::operator<<(std::string_view const str) -> Packet &
{
    constexpr auto SizeOfValueType = sizeof(std::u16string::value_type);
    auto const u16Str = utf8::utf8to16(str);
    return append(u16Str.data(), u16Str.size() * SizeOfValueType + SizeOfValueType);
}

void Packet::erase(size_t const size)
{
    _impl->erase(std::max(size, this->size() - sizeof(PacketHeader) - (_impl->opCode > 0xff ? 2 : 1)));
}

auto Packet::counterAtOffset(size_t const offset)       -> void       * { return _impl->buffer.data() + offset; }
auto Packet::counterAtOffset(size_t const offset) const -> void const * { return _impl->buffer.data() + offset; }
