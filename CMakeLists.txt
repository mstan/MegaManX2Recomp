cmake_minimum_required(VERSION 3.20)
project(MegaManX2SNESRecomp LANGUAGES C CXX)
set(SNESRECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/snesrecomp" CACHE PATH "snesrecomp checkout")
set(RECOMP_UI_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/recomp-ui" CACHE PATH "recomp-ui checkout")
include("${SNESRECOMP_ROOT}/cmake/SnesGame.cmake")
snesrecomp_add_game(MegaManX2SNESRecomp TIER2
    SOURCES src/main.c src/gen_stubs.c src/x2_display.c src/x2_cpu_infra.c src/x2_rtl.c src/x2_spc_player.c src/replay_adapter.c src/mods/x2_widescreen_plugin.c
    IDENTITY_SOURCES src/replay_adapter.c)
include(CTest)
if(BUILD_TESTING)
    include(tests/build.cmake)
endif()
