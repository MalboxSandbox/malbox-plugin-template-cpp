cmake_minimum_required(VERSION 3.20)
project(my-malbox-plugin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -- Malbox Plugin SDK --------------------------------------------------------
set(MALBOX_SDK_VERSION "v0.1.0-alpha.2" CACHE STRING "Malbox Plugin SDK version (release tag)")
set(MALBOX_SDK_PLATFORM "linux-x64" CACHE STRING "SDK platform (linux-x64)")

include(FetchContent)
FetchContent_Declare(
    malbox_sdk
    URL "https://github.com/DualHorizon/malbox/releases/download/${MALBOX_SDK_VERSION}/malbox-plugin-sdk-cpp-${MALBOX_SDK_VERSION}-${MALBOX_SDK_PLATFORM}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(malbox_sdk)

list(APPEND CMAKE_PREFIX_PATH "${malbox_sdk_SOURCE_DIR}")
find_package(MalboxPluginSDK REQUIRED)

# -- Plugin target ------------------------------------------------------------
malbox_generate_runtime_config(
    MANIFEST ${CMAKE_CURRENT_SOURCE_DIR}/plugin.toml
    OUTPUT   ${CMAKE_CURRENT_BINARY_DIR}/generated/malbox_runtime_config.hpp
)

add_executable(my-malbox-plugin
    src/main.cpp
    ${MALBOX_GENERATED_HEADERS}
)
target_include_directories(my-malbox-plugin PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated)
target_link_libraries(my-malbox-plugin PRIVATE MalboxPluginSDK::MalboxPluginSDK)
