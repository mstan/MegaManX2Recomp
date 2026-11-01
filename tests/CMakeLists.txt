cmake_minimum_required(VERSION 3.20)
project(X2CoopChecks C CXX)
# Small ROM-backed component checks can run before rebuilding generated banks.
set(SNESRECOMP_ROOT "${CMAKE_CURRENT_LIST_DIR}/../snesrecomp" CACHE PATH "Pinned engine checkout")
enable_testing()
add_executable(x2_coop_context_test x2_coop_context_test.c ../src/x2_coop_context.c)
target_include_directories(x2_coop_context_test PRIVATE ../src)
if(NOT MSVC)
    target_compile_options(x2_coop_context_test PRIVATE -Wall -Wextra -Werror)
endif()
add_test(NAME x2_coop_context COMMAND x2_coop_context_test)
add_executable(x2_coop_controller_test x2_coop_controller_test.c
    ../src/x2_coop_controller.c ../src/x2_coop_context.c)
target_include_directories(x2_coop_controller_test PRIVATE ../src ${SNESRECOMP_ROOT}/runner/src)
if(NOT MSVC)
    target_compile_options(x2_coop_controller_test PRIVATE -Wall -Wextra -Werror)
endif()
add_test(NAME x2_coop_controller COMMAND x2_coop_controller_test)
add_executable(x2_native_input_test x2_native_input_test.c ../src/x2_coop_context.c
    ${SNESRECOMP_ROOT}/runner/src/snes/interp816.c ${SNESRECOMP_ROOT}/runner/src/sha256.c)
target_include_directories(x2_native_input_test PRIVATE ../src
    ${SNESRECOMP_ROOT}/runner/src ${SNESRECOMP_ROOT}/runner/src/snes)
if(NOT MSVC)
    target_compile_options(x2_native_input_test PRIVATE -Wall -Wextra -Werror -Wno-unused-parameter)
endif()
add_executable(x2_zero_import x2_zero_import.c ../src/x2_zero_assets.c
    ../src/x2_zero_assets.cpp ../src/x2_zero_animation.c ../src/x2_zero_geometry.c ../src/x2_zero_combat.c
    ${SNESRECOMP_ROOT}/runner/src/sha256.c)
target_compile_features(x2_zero_import PRIVATE cxx_std_17)
target_include_directories(x2_zero_import PRIVATE ../src ${SNESRECOMP_ROOT}/runner/src)
if(NOT MSVC)
    target_compile_options(x2_zero_import PRIVATE -Wall -Wextra -Werror)
endif()
