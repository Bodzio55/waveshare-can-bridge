cmake_minimum_required(VERSION 3.21)

project(
    waveshare_can_bridge
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(WSBRIDGE_ENABLE_WARNINGS "Enable compiler warnings" ON)

include(CTest)
find_package(yaml-cpp REQUIRED)

function(wsbridge_set_warnings target_name)
    if(NOT WSBRIDGE_ENABLE_WARNINGS)
        return()
    endif()

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target_name} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wshadow
            -Wnon-virtual-dtor
            -Wold-style-cast
            -Woverloaded-virtual
        )
    elseif(MSVC)
        target_compile_options(${target_name} PRIVATE /W4)
    endif()
endfunction()

add_library(wsbridge STATIC
    src/bridge_config.cpp
    src/config_parser.cpp
    src/ws_protocol.cpp
    src/tcp_client.cpp
    src/logger.cpp
    src/channel_session.cpp
    src/bridge_manager.cpp
)

set_target_properties(wsbridge PROPERTIES OUTPUT_NAME wsbridge)

target_include_directories(wsbridge
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(wsbridge PUBLIC cxx_std_20)
target_link_libraries(wsbridge PUBLIC yaml-cpp)
wsbridge_set_warnings(wsbridge)

add_executable(wsbridge_cli
    src/main.cpp
)

set_target_properties(wsbridge_cli PROPERTIES OUTPUT_NAME wsbridge)
target_link_libraries(wsbridge_cli PRIVATE wsbridge)
wsbridge_set_warnings(wsbridge_cli)

if(BUILD_TESTING)
    add_executable(wsbridge_protocol_test
        tests/ws_protocol_test.cpp
    )
    target_link_libraries(wsbridge_protocol_test PRIVATE wsbridge)
    wsbridge_set_warnings(wsbridge_protocol_test)
    add_test(NAME wsbridge_protocol_test COMMAND wsbridge_protocol_test)

    add_executable(wsbridge_bridge_config_test
        tests/bridge_config_test.cpp
    )
    target_link_libraries(wsbridge_bridge_config_test PRIVATE wsbridge)
    wsbridge_set_warnings(wsbridge_bridge_config_test)
    add_test(NAME wsbridge_bridge_config_test COMMAND wsbridge_bridge_config_test)

    add_executable(wsbridge_config_parser_test
        tests/config_parser_test.cpp
    )
    target_link_libraries(wsbridge_config_parser_test PRIVATE wsbridge)
    wsbridge_set_warnings(wsbridge_config_parser_test)
    add_test(NAME wsbridge_config_parser_test COMMAND wsbridge_config_parser_test)
endif()
