cmake_minimum_required(VERSION 3.21)

project(
    waveshare_can_bridge
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(wsbridge STATIC
    src/ws_protocol.cpp
    src/tcp_client.cpp
    src/logger.cpp
)

set_target_properties(wsbridge PROPERTIES OUTPUT_NAME wsbridge)

target_include_directories(wsbridge
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(wsbridge PUBLIC cxx_std_20)

add_executable(wsbridge_cli
    src/main.cpp
)

set_target_properties(wsbridge_cli PROPERTIES OUTPUT_NAME wsbridge)
target_link_libraries(wsbridge_cli PRIVATE wsbridge)

if(BUILD_TESTING)
    add_executable(wsbridge_protocol_test
        tests/ws_protocol_test.cpp
    )
    target_link_libraries(wsbridge_protocol_test PRIVATE wsbridge)
    add_test(NAME wsbridge_protocol_test COMMAND wsbridge_protocol_test)
endif()
