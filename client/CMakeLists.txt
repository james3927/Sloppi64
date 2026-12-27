# Builds the parts of the Sloppi64 client that don't need the game: RMG-K's netcode core and the test programs.
cmake_minimum_required(VERSION 3.24)
project(sloppi64_client LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    message(FATAL_ERROR "Use Clang: the game is only built with it (-DCMAKE_CXX_COMPILER=clang++)")
endif()

include(FetchContent)
FetchContent_Declare(nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
    URL_HASH SHA256=42f6e95cad6ec532fd372391373363b62a14af6d771056dbfc86160e6dfff7aa)
FetchContent_MakeAvailable(nlohmann_json)
find_package(Threads REQUIRED)

set(NETPLAY ${CMAKE_CURRENT_SOURCE_DIR}/port/netplay)
set(RMGK ${CMAKE_CURRENT_SOURCE_DIR}/rmgk)
set(GEKKO ${RMGK}/GekkoNet-main/GekkoLib)

# The fork's names are changed at compile time (srd_rmgk_rename.h), so it can sit beside upstream GekkoNet in the game.
# Its own UDP adapter is left out (GEKKONET_NO_ASIO), as in the game: rmgk_core_shim.cpp supplies one.
set(RENAME "SHELL:-include ${NETPLAY}/rmgk_shim/srd_rmgk_rename.h")
file(GLOB GEKKO_SRC ${GEKKO}/src/*.cpp)
add_library(rmgk_gekkonet STATIC ${GEKKO_SRC})
target_include_directories(rmgk_gekkonet PUBLIC ${GEKKO}/include PRIVATE ${GEKKO}/thirdparty)
target_compile_definitions(rmgk_gekkonet PUBLIC GEKKONET_STATIC PRIVATE GEKKONET_NO_ASIO)
target_compile_options(rmgk_gekkonet PUBLIC "${RENAME}" PRIVATE -w)

add_library(rmgk_core STATIC ${RMGK}/Source/RMG-Core/rmgk_gekko.cpp ${NETPLAY}/rmgk_core_shim.cpp)
target_include_directories(rmgk_core PRIVATE ${NETPLAY}/rmgk_shim ${RMGK}/Source/RMG-Core)
target_compile_definitions(rmgk_core PRIVATE RMGK_HAVE_GEKKONET SRD_RMGK_CORE_LIB=1)
target_compile_options(rmgk_core PRIVATE -w)
target_link_libraries(rmgk_core PRIVATE rmgk_gekkonet Threads::Threads)

enable_testing()
add_executable(test_netplay_lobby ${NETPLAY}/test_netplay_lobby.cpp ${NETPLAY}/netplay_lobby.cpp)
target_include_directories(test_netplay_lobby PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME netplay_lobby COMMAND test_netplay_lobby)

# No internet address of a player in the game's log.
add_executable(test_log_peer ${NETPLAY}/test_log_peer.cpp)
add_test(NAME log_peer COMMAND test_log_peer)

# The question before a match with a slow connection, the watch link, and when the game asks about it.
add_executable(test_sloppi_ping ${NETPLAY}/test_sloppi_ping.cpp)
add_executable(test_sloppi_link ${NETPLAY}/test_sloppi_link.cpp ${NETPLAY}/sloppi_link.cpp)
add_executable(test_sloppi_watch ${NETPLAY}/test_sloppi_watch.cpp ${NETPLAY}/sloppi_watch.cpp ${NETPLAY}/sloppi_link.cpp)
if(WIN32)
    target_link_libraries(test_sloppi_link PRIVATE advapi32 user32)
    target_link_libraries(test_sloppi_watch PRIVATE advapi32 user32)
endif()
add_test(NAME sloppi_ping COMMAND test_sloppi_ping)
add_test(NAME sloppi_link COMMAND test_sloppi_link)
add_test(NAME sloppi_watch COMMAND test_sloppi_watch)

add_executable(test_netplay_sanitize ${NETPLAY}/test_netplay_sanitize.cpp ${NETPLAY}/netplay_sanitize.cpp ${NETPLAY}/match_start.cpp)
if(WIN32)
    target_link_libraries(test_netplay_sanitize PRIVATE user32)
endif()
add_test(NAME netplay_sanitize COMMAND test_netplay_sanitize)

# The online client itself, with the test in the place of the server (test/test_sloppi_client.cpp).
add_executable(test_sloppi_client test/test_sloppi_client.cpp ${NETPLAY}/netplay_sanitize.cpp ${NETPLAY}/match_start.cpp)
target_include_directories(test_sloppi_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${NETPLAY} test/stubs)
target_link_libraries(test_sloppi_client PRIVATE nlohmann_json::nlohmann_json Threads::Threads)
if(WIN32)
    target_sources(test_sloppi_client PRIVATE sloppi_secret.cpp)
    target_compile_definitions(test_sloppi_client PRIVATE NOMINMAX)
    target_link_libraries(test_sloppi_client PRIVATE user32 crypt32)
endif()
foreach(part rules saving copies stale late orders wide combinations random)
    add_test(NAME sloppi_client_${part} COMMAND test_sloppi_client ${part})
endforeach()

# The real recording and the real log, which the test above replaces.
add_executable(test_recording test/test_recording.cpp ${NETPLAY}/netplay_telemetry.cpp ${NETPLAY}/replay_keep.cpp ${NETPLAY}/netplay_sanitize.cpp ${NETPLAY}/match_start.cpp)
target_include_directories(test_recording PRIVATE ${NETPLAY} test/stubs)
target_link_libraries(test_recording PRIVATE nlohmann_json::nlohmann_json)
if(WIN32)
    target_compile_definitions(test_recording PRIVATE NOMINMAX)
    target_link_libraries(test_recording PRIVATE user32)
endif()
add_test(NAME recording COMMAND test_recording)

add_executable(test_replay_keep ${NETPLAY}/test_replay_keep.cpp ${NETPLAY}/replay_keep.cpp)
add_test(NAME replay_keep COMMAND test_replay_keep)

add_executable(test_match_start ${NETPLAY}/test_match_start.cpp ${NETPLAY}/match_start.cpp)
add_test(NAME match_start COMMAND test_match_start)

# The Remix ROM made from the original one, with made-up data.
add_executable(test_remix_patch ${NETPLAY}/test_remix_patch.cpp)
add_test(NAME remix_patch COMMAND test_remix_patch)

add_executable(test_rom_layout test/test_rom_layout.cpp)
target_include_directories(test_rom_layout PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../game/port)
add_test(NAME rom_layout COMMAND test_rom_layout)

add_executable(test_rmgk_lobby_proto ${NETPLAY}/test_rmgk_lobby_proto.cpp ${NETPLAY}/rmgk_lobby_proto.cpp)
target_link_libraries(test_rmgk_lobby_proto PRIVATE nlohmann_json::nlohmann_json)
add_test(NAME rmgk_lobby_proto COMMAND test_rmgk_lobby_proto ${NETPLAY}/fixtures/lobby-messages.jsonl)

add_executable(test_raphnet_raw port/input/test_raphnet_raw.cpp port/input/raphnet_raw.cpp)
target_compile_options(test_raphnet_raw PRIVATE -UNDEBUG)  # this test uses assert
target_link_libraries(test_raphnet_raw PRIVATE Threads::Threads)
add_test(NAME raphnet_raw COMMAND test_raphnet_raw)

if(WIN32)
    target_compile_definitions(rmgk_core PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX _WIN32_WINNT=0x0A00)
    target_link_libraries(rmgk_core PRIVATE ws2_32)
    target_link_libraries(test_netplay_lobby PRIVATE ws2_32)
endif()
