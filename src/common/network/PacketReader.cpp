/// @author    Chnossos
/// @date      Created on 2026-12-19

#include "PacketReader.hpp"

// Project includes
#include <common/utils/Traits.hpp>

// Third-party includes
#include <utf8cpp/utf8/cpp20.h>

using namespace Network;

namespace
{
    template<typename CharT>
    requires Utils::Traits::isAnyOf<CharT, char, char8_t, char16_t, char32_t>
    void parse(std::span<byte const> & cursor, std::basic_string<CharT> & str)
    {
        str    = reinterpret_cast<CharT const *>(std::as_const(cursor).data());
        cursor = cursor.subspan(str.size() * sizeof(CharT) + sizeof(CharT));
    }
}

PacketReader & PacketReader::operator>>(std::string & str)
{
    std::u16string wstr;
    parse(cursor, wstr);
    str = utf8::utf16to8(wstr);
    return *this;
}
