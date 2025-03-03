function(compile_object NAME SOURCES INCLUDE_DIRS)
  add_library(${NAME} OBJECT ${SOURCES})
  target_include_directories(
    ${NAME}
    PUBLIC
    ${INCLUDE_DIRS}
    ${SHARED_DIR}
  )
  target_compile_definitions(${NAME} PUBLIC __UT__)
endfunction()

#function to invoke ctc
function(codeCoverage BINARIES)
  message("Binaries for CTC:" ${BINARIES})
  coverage_instrument_targets(
    TARGETS "${BINARIES}"
  )
endfunction()

set(SHARED_DIR ${CMAKE_CURRENT_SOURCE_DIR}/shared)

add_subdirectory(importfmt)
add_subdirectory(ipc)
add_subdirectory(util)

if(ENABLE_API_UT)
  add_subdirectory(api)
endif()

if(ENABLE_DAEMON_UT)
  add_subdirectory(daemon)
endif()

find_package(core-types CONFIG REQUIRED)
find_package(wolfssl CONFIG REQUIRED)
find_package(flatcfg-lib CONFIG REQUIRED)
find_package(log-framework-if CONFIG REQUIRED)

if(ENABLE_GCOV_COVERAGE)
  setup_target_for_coverage_gcovr_html(
    NAME coverage
    EXECUTABLE ctest -R ".*_UT" -E ".*_UT_vg"
    EXCLUDE
    "${CMAKE_SOURCE_DIR}/tests/VRTE_UT/*"
    "${CMAKE_SOURCE_DIR}/_build/*"
  )
endif()
