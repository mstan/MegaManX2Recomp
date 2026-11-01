cmake_minimum_required(VERSION 3.20)
project(X2CoopChecks C CXX)
# Small ROM-backed component checks can run before rebuilding generated banks.
set(SNESRECOMP_ROOT "${CMAKE_CURRENT_LIST_DIR}/../snesrecomp" CACHE PATH "Pinned engine checkout")
enable_testing()
add_executable(x2_zero_import x2_zero_import.c ../src/x2_zero_assets.c
    ../src/x2_zero_assets.cpp ${SNESRECOMP_ROOT}/runner/src/sha256.c)
target_compile_features(x2_zero_import PRIVATE cxx_std_17)
target_include_directories(x2_zero_import PRIVATE ../src ${SNESRECOMP_ROOT}/runner/src)
if(NOT MSVC)
    target_compile_options(x2_zero_import PRIVATE -Wall -Wextra -Werror)
endif()
