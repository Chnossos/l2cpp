/// @author    Chnossos
/// @date      Created on 2026-03-03

// Project includes
#include <gs/game/World.hpp>
#include <gs/game/actor/Character.hpp>
#include <gs/handlers/_Common.hpp>
#include <gs/network/packets/server/chat/ChatSayPacket.hpp>

#include <boost/predef/os.h>

using Network::Packets::Server::ChatSayPacket;

DEFINE_PACKET_HANDLER(ChatSay)
{
    PacketReader reader(player.connection().readBuffer().subspan(3));

    std::string msg, recipient;
    ChatType type;
    reader >> msg >> type;

    if (type == ChatType::Whisper)
        reader >> recipient;

    SPDLOG_DEBUG("Player said ('{}'){}: “{}”",
                 std::to_underlying(type), recipient.empty() ? "" : std::format(" (to '{}')", recipient), msg);

    auto const & c = *player.currentCharacter();
    if (recipient.empty())
        World::broadcast(ChatSayPacket(c.id(), c.name(), type, msg));
    else
        player.connection().send(ChatSayPacket(c.id(), "->" + recipient, type, msg));
}
