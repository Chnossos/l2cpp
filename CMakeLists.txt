cmake_minimum_required(VERSION 4.2)

project(l2cpp VERSION 0.34.2.1 LANGUAGES CXX)

# Set as cache so that values are overridable from outside (command line, toolchain…)
set(CACHE{CMAKE_CXX_EXTENSIONS} TYPE BOOL   HELP "Use non-standard compiler extensions" VALUE OFF)
set(CACHE{CMAKE_CXX_STANDARD}   TYPE STRING HELP "Language version used for the build"  VALUE 23)

if(CMAKE_CXX_STANDARD LESS 23)
    message(FATAL_ERROR "${PROJECT_NAME} needs C++23 minimum")
endif()

# Avoid decaying to a lower standard
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_compile_definitions(SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_TRACE)
if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    add_compile_definitions(WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS _WIN32_WINNT=0x0601)
    add_compile_options(
        /utf-8  # Set source and execution character sets to UTF-8
        /EHsc   # Enable standard C++ stack unwinding (s),
                # and assume that functions declared as extern "C" never throw a C++ exception (c)
        /W4     # Displays up to level 3 warnings plus all level 4 (informational) warnings that aren't off by default.
        /wd4373 # Overriding method signature differ by a const/volatile from the base virtual method
                # https://learn.microsoft.com/cpp/error-messages/compiler-warnings/compiler-warning-level-3-c4373

        # Specify standards conformance mode to the compiler.
        /permissive$<$<NOT:$<BOOL:${CMAKE_CXX_EXTENSIONS}>>:->
    )
elif(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
elseif(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
    add_compile_options(
        -Wall -Wextra  # Maximum warning output
        -pedantic      # Enable strict standard conformance
    )
endif()

include_directories(src)
add_subdirectory(src/common)
add_subdirectory(src/ls)
add_subdirectory(src/gs)
