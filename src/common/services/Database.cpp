/// @author    Chnossos
/// @date      Created on 2026-05-05

#include "Database.hpp"

// Project includes
#include <common/core/Exception.hpp>
#include <common/utils/File.hpp>

// Third-party includes
#include <spdlog/spdlog.h>

// C++ includes
#include <optional>

static std::optional<SQLite::Database> gDatabase;

void Database::init(std::vector<std::filesystem::path> const & files)
{
    auto & db = instance();

    L2CPP_F_ASSERT([&db] { db.exec("PRAGMA foreign_keys = ON"); }, "Failed to enable foreign keys check");

    for (auto const & path : files)
    {
        SPDLOG_TRACE("Executing script '{}'", path.string());
        db.exec(Utils::readWholeTextFile(path));
    }
}

auto Database::instance() -> SQLite::Database &
{
    if (!gDatabase)
        gDatabase.emplace("data/database", SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE);

    return *gDatabase;
}

void Database::destroy()
{
    gDatabase.reset();
}
