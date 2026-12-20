project(common)

add_library(${PROJECT_NAME} OBJECT)

find_package(Boost     CONFIG REQUIRED)
find_package(spdlog    CONFIG REQUIRED COMPONENTS spdlog_header_only)
find_package(SQLiteCpp CONFIG REQUIRED)
find_package(utf8cpp   CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PUBLIC Boost::headers spdlog::spdlog_header_only SQLiteCpp utf8cpp)

file(GLOB_RECURSE SOURCES "*.cpp")
file(GLOB_RECURSE HEADERS "*.hpp")
target_sources(${PROJECT_NAME} PUBLIC FILE_SET HEADERS FILES ${HEADERS} PRIVATE ${SOURCES})
