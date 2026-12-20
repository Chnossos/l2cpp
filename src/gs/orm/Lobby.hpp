/// @author    Chnossos
/// @date      Created on 2026-05-06

#pragma once

// Project includes
#include <gs/Typedefs.hpp>

class Character;

namespace Orm
{
    auto loadCharacterPreviews(AccountId) -> std::vector<std::unique_ptr<Character>>;
    void createCharacter(AccountId, Character &);
    void selectCharacter(AccountId, std::string_view selectedCharName);
    void deleteCharacter(std::string_view charName);
}
