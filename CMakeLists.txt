cmake_minimum_required(VERSION 3.20)
project(MegaManX2SNESRecomp C CXX)
set(CMAKE_C_STANDARD 11)

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" _version)
string(STRIP "${_version}" GAME_RELEASE_VERSION)
set(SNESRECOMP_BUILD_VERSION "" CACHE STRING "Build stamp (empty: Release uses VERSION, otherwise dev)")
if(SNESRECOMP_BUILD_VERSION STREQUAL "")
    set(SNESRECOMP_BUILD_VERSION "$<IF:$<CONFIG:Release>,${GAME_RELEASE_VERSION},dev>")
endif()
set(SNESRECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/snesrecomp" CACHE PATH "snesrecomp checkout")
set(RECOMP_UI_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/recomp-ui" CACHE PATH "recomp-ui checkout")
set(SNESRECOMP_ENABLE_MODS ON CACHE BOOL "Shared mod package runtime" FORCE)
option(SNESRECOMP_REVERSE_DEBUG "Instruction-level debugger instrumentation" OFF)
include(${SNESRECOMP_ROOT}/runner/runner.cmake)

add_executable(MegaManX2SNESRecomp
    ${SNESRECOMP_RUNNER_SOURCES}
    src/main.c src/gen_stubs.c src/x2_display.c src/x2_display_view.c src/x2_cpu_infra.c
    src/x2_rtl.c src/x2_spc_player.c src/mmx_replay.c src/mmx_startup.c src/mods/x2_widescreen_plugin.c src/mods/x2_coop_plugin.c src/x2_coop_session.c src/x2_netplay.c
    src/x2_zero_assets.c src/x2_zero_assets.cpp src/x2_zero_animation.c src/x2_zero_geometry.c src/x2_zero_combat.c src/x2_zero_audio.c
    src/x2_coop_context.c src/x2_coop_controller.c src/x2_coop_terrain.c src/x2_coop_runtime.c src/x2_coop_shot_art.c src/x2_coop_hud.c src/x2_coop_view.c)
target_compile_features(MegaManX2SNESRecomp PRIVATE cxx_std_17)
target_include_directories(MegaManX2SNESRecomp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/recomp ${SNESRECOMP_RUNNER_INCLUDE_DIRS})
target_compile_definitions(MegaManX2SNESRecomp PRIVATE
    SNESRECOMP_SUPPLEMENTAL_TIMING=1
    SMW_DISABLE_LM=1 SYSTEM_VOLUME_MIXER_AVAILABLE=0
    SNESRECOMP_TRACE=$<BOOL:${SNESRECOMP_ENABLE_TRACE}>
    SNESRECOMP_REVERSE_DEBUG=$<BOOL:${SNESRECOMP_REVERSE_DEBUG}>)
set_property(SOURCE src/main.c src/mmx_replay.c APPEND PROPERTY COMPILE_DEFINITIONS
    SNESRECOMP_BUILD_VERSION="${SNESRECOMP_BUILD_VERSION}")
if(NOT MSVC)
    target_compile_options(MegaManX2SNESRecomp PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-Wno-implicit-function-declaration>)
endif()
target_link_libraries(MegaManX2SNESRecomp PRIVATE ${SNESRECOMP_RUNNER_LIBRARIES})
snesrecomp_target_sdl(MegaManX2SNESRecomp)
snesrecomp_target_fiber_compat(MegaManX2SNESRecomp)
snesrecomp_target_desktop_host(MegaManX2SNESRecomp TIER2)
snesrecomp_target_generated_code(MegaManX2SNESRecomp ${CMAKE_CURRENT_SOURCE_DIR}/src/gen)
snesrecomp_target_mod_catalog(MegaManX2SNESRecomp ${CMAKE_CURRENT_SOURCE_DIR}/mods/preloaded)
option(MMX2_COOP_DEVELOPMENT "Stage the unfinished co-op package for isolated development QA" OFF)
if(MMX2_COOP_DEVELOPMENT)
    snesrecomp_target_mod_catalog(MegaManX2SNESRecomp ${CMAKE_CURRENT_SOURCE_DIR}/mods/development)
endif()

include(${RECOMP_UI_ROOT}/recomp_ui.cmake)
recomp_target_launcher_ui(MegaManX2SNESRecomp CONSOLE snes
    BOXART ${CMAKE_CURRENT_SOURCE_DIR}/recomp/launcher/boxart.tga)
if(MMX2_COOP_DEVELOPMENT)
    snesrecomp_enable_recomp_net(MegaManX2SNESRecomp)
    # The user-facing build stamp is a cache option, not a simulation identity.
    # Track content as well as additions so a normal incremental build cannot
    # retain an old identity after a runtime/schema/extractor or engine change.
    set(_x2_identity "X2 simulation sources v1\n")
    foreach(_part title engine net rollback)
        if(_part STREQUAL "title")
            set(_root "${CMAKE_CURRENT_SOURCE_DIR}")
        elseif(_part STREQUAL "engine")
            set(_root "${SNESRECOMP_ROOT}/runner")
        elseif(_part STREQUAL "net")
            set(_root "${SNESRECOMP_RECOMP_NET_ROOT}")
        else()
            set(_root "${SNESRECOMP_RBENGINE_ROOT}")
        endif()
        if(NOT IS_DIRECTORY "${_root}/src")
            message(FATAL_ERROR "Missing ${_part} sources for the co-op simulation identity")
        endif()
        file(GLOB_RECURSE _inputs CONFIGURE_DEPENDS
            "${_root}/src/*.c" "${_root}/src/*.cpp" "${_root}/src/*.h" "${_root}/src/*.inc")
        list(APPEND _inputs "${_root}/CMakeLists.txt")
        if(_part STREQUAL "title")
            list(APPEND _inputs "${_root}/framework_pins.txt" "${_root}/tools/apply_coop_hooks.py"
                "${_root}/recomp/generate.toml")
        elseif(_part STREQUAL "engine")
            list(APPEND _inputs "${_root}/runner.cmake")
            file(GLOB _cmake_inputs CONFIGURE_DEPENDS "${_root}/*.cmake" "${_root}/cmake/*.cmake")
            list(APPEND _inputs ${_cmake_inputs})
        else()
            file(GLOB_RECURSE _headers CONFIGURE_DEPENDS "${_root}/include/*.h")
            list(APPEND _inputs ${_headers})
        endif()
        list(SORT _inputs)
        foreach(_input IN LISTS _inputs)
            if(EXISTS "${_input}")
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_input}")
                file(RELATIVE_PATH _relative "${_root}" "${_input}")
                file(READ "${_input}" _text)
                string(REPLACE "\r\n" "\n" _text "${_text}")
                string(REPLACE "\r" "\n" _text "${_text}")
                string(SHA256 _digest "${_text}")
                string(APPEND _x2_identity "${_part}/${_relative}=${_digest}\n")
            endif()
        endforeach()
    endforeach()
    string(SHA256 X2_NETPLAY_SOURCE_SHA256 "${_x2_identity}")
    set_property(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/x2_netplay.c" APPEND PROPERTY COMPILE_DEFINITIONS
        X2_NETPLAY_SOURCE_SHA256="${X2_NETPLAY_SOURCE_SHA256}")
endif()

include(${SNESRECOMP_ROOT}/runner/cmake/mmx_state_tests.cmake)
snesrecomp_target_mmx_state_tests(MegaManX2SNESRecomp ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c)
if(TARGET mmx_state_tests)
    get_target_property(_state_sources mmx_state_tests SOURCES)
    list(REMOVE_ITEM _state_sources "${SNESRECOMP_RUNNER_ROOT}/tests/mmx_state_runtime.c")
    list(APPEND _state_sources tests/mmx_state_runtime.c)
    set_property(TARGET mmx_state_tests PROPERTY SOURCES "${_state_sources}")
    target_compile_definitions(mmx_state_tests PRIVATE
        SNESRECOMP_SUPPLEMENTAL_TIMING=1
        MMX_SHARED_STATE_RUNTIME="${SNESRECOMP_ROOT}/runner/tests/mmx_state_runtime.c")
endif()

# Keep capture identities tied to the exact game and engine source revisions.
find_package(Git REQUIRED)
execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE MMX_REPLAY_REVISION OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse HEAD
    WORKING_DIRECTORY ${SNESRECOMP_ROOT}
    OUTPUT_VARIABLE MMX_REPLAY_ENGINE OUTPUT_STRIP_TRAILING_WHITESPACE)
set_property(SOURCE src/mmx_replay.c APPEND PROPERTY COMPILE_DEFINITIONS
    MMX_REPLAY_REVISION="${MMX_REPLAY_REVISION}" MMX_REPLAY_ENGINE="${MMX_REPLAY_ENGINE}")
if(WIN32)
    set_target_properties(MegaManX2SNESRecomp PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/logging.ini")
    configure_file(logging.ini logging.ini COPYONLY)
endif()
include(CTest)
if(BUILD_TESTING)
    add_executable(x2_coop_view_tests tests/x2_coop_view_test.c src/x2_coop_view.c)
    target_include_directories(x2_coop_view_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    add_test(NAME x2_coop_view_components COMMAND x2_coop_view_tests)
    add_subdirectory(${SNESRECOMP_ROOT}/runner/tests/diagnostics diagnostic-writer-tests)
endif()
