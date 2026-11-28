cmake_minimum_required(VERSION 3.20)

project(
        NchabiPoultryCloudAI
        VERSION 1.0.0
        DESCRIPTION "C++ Poultry Management and AI Learning Project"
        LANGUAGES CXX
)

# --------------------------------------------------
# C++ Standard
# --------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# --------------------------------------------------
# Build Configuration
# --------------------------------------------------

# Place the executable inside the build directory.
# This keeps generated files separate from source code.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Generate compile_commands.json.
# Useful for CLion and C++ tooling.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find the JSON library installed on Ubuntu.
find_package(nlohmann_json 3.11 REQUIRED)

# --------------------------------------------------
# Application Executable
# --------------------------------------------------
add_executable(
        poultrycloud_ai
        src/main.cpp
        src/domain/Product.cpp
        include/domain/Product.h
        src/domain/Product.cpp
        include/interfaces/IProductRepository.h
        include/repositories/TextFileProductRepository.h
        src/repositories/TextFileProductRepository.cpp
        include/services/ProductService.h
        src/services/ProductService.cpp
        include/repositories/JsonFileProductRepository.h
        src/repositories/JsonFileProductRepository.cpp
)

# --------------------------------------------------
# Header Files
# --------------------------------------------------
target_include_directories(
        poultrycloud_ai
        PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

# Link the JSON library.
target_link_libraries(
        poultrycloud_ai
        PRIVATE
        nlohmann_json::nlohmann_json
)

# --------------------------------------------------
# Compiler Warnings
# --------------------------------------------------
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")

    target_compile_options(
            poultrycloud_ai
            PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
    )

elseif(MSVC)

    target_compile_options(
            poultrycloud_ai
            PRIVATE
            /W4
            /permissive-
    )

endif()


# --------------------------------------------------
# Build Information
# --------------------------------------------------
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")