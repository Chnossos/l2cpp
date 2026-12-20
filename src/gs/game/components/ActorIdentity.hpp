/// @author    Chnossos
/// @date      Created on 2026-03-15

#pragma once

// Project includes
#include <gs/game/ecs/Component.hpp>

// C++ includes
#include <string>

struct ActorIdentity : public Component
{
    std::string name, title;

    explicit ActorIdentity(std::string name = {}, std::string title = {}) noexcept
        : name(std::move(name)), title(std::move(title))
    {}
};
