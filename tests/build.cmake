include(${SNESRECOMP_ROOT}/runner/cmake/mmx_state_tests.cmake)
snesrecomp_target_mmx_state_tests(MegaManX2SNESRecomp ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c)
if(TARGET mmx_state_tests)
    get_target_property(_state_sources mmx_state_tests SOURCES)
    list(REMOVE_ITEM _state_sources "${SNESRECOMP_RUNNER_ROOT}/tests/mmx_state_runtime.c")
    list(APPEND _state_sources tests/mmx_state_runtime.c)
    set_property(TARGET mmx_state_tests PROPERTY SOURCES "${_state_sources}")
endif()



if(BUILD_TESTING)
    add_subdirectory(${SNESRECOMP_ROOT}/runner/tests/diagnostics diagnostic-writer-tests)
endif()
