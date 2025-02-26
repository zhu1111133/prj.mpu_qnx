function(compile_object NAME SOURCES INCLUDE_DIRS)
  add_library(${NAME} OBJECT ${SOURCES})
  target_include_directories(
    ${NAME}
    PUBLIC
    ${INCLUDE_DIRS}
    ${SHARED_DIR}
  )
endfunction()

if(${DO_COVERAGE} MATCHES "True")
  message(STATUS "DO_COVERAGE: ${DO_COVERAGE}")
  find_package(CtcHotaLibrary)
endif()

#function to invoke ctc
function(codeCoverage BINARIES)
  message("Binaries for CTC:" ${BINARIES})
  include(vrteb_instrument_ctc)
  vrteb_instrument_ctc(
    TARGETS "${BINARIES}"
    SYM "_allInOne"
    VERBOSE True
  )
endfunction()

set(SHARED_DIR ${CMAKE_CURRENT_SOURCE_DIR}/shared)

add_subdirectory(api)
add_subdirectory(daemon)
add_subdirectory(importfmt)
add_subdirectory(ipc)
add_subdirectory(util)

if(ENABLE_GCOV_COVERAGE)
  setup_target_for_coverage_gcovr_html(
    NAME coverage
    EXECUTABLE ctest -R ".*_UT" -E ".*_UT_vg"
    EXCLUDE
    "${CMAKE_SOURCE_DIR}/tests/VRTE_UT/*"
    "${CMAKE_SOURCE_DIR}/_build/*"
    "${CMAKE_SOURCE_DIR}/source/crypto_api/inc/ara/*"
  )
endif()
