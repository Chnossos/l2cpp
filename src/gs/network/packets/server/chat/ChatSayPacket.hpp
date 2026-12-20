/// @author    Chnossos
/// @date      Created on 2026-03-04


#pragma once

// Project includes
#include <common/network/Packet.hpp>
#include <gs/game/constants/ChatType.hpp>

namespace Network::Packets::Server { struct ChatSayPacket; }

struct Network::Packets::Server::ChatSayPacket final : public Network::Packet
{
    ChatSayPacket(u32 senderId, std::string_view sender, ChatType, std::string_view message);
};
