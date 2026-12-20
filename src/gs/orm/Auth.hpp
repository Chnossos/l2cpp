/// @author    Chnossos
/// @date      Created on 2026-05-06

#pragma once

// Project includes
#include <gs/Typedefs.hpp>

namespace Orm
{
    auto fetchAccountId(std::string_view accountName) -> std::optional<AccountId>;
}
