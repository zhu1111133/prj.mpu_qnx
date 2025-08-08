# Copyright (C) 2023 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

#Begin----------Squishcoco------------------
set(COVERAGE_FLAGS "${COVERAGE_FLAGS} --cs-on --cs-mcdc --cs-line --cs-function --cs-hit --cs-full-instrumentation --cs-count")

# set(COVERAGE_FLAGS "${COVERAGE_FLAGS} --cs-exclude-file-abs-wildcard=*")
# set(COVERAGE_FLAGS "${COVERAGE_FLAGS} --cs-include-file-abs-wildcard=*/src/*")
# # set(COVERAGE_FLAGS "${COVERAGE_FLAGS} --cs-exclude-file-abs-wildcard=*/base/src/*")
# # set(COVERAGE_FLAGS "${COVERAGE_FLAGS} --cs-exclude-file-abs-wildcard=*/*.h")

# # Exclude test file
# # list(APPEND COVERAGE_FLAGS "--cs-exclude-file-abs-wildcard=*/test/*.cpp")
list(JOIN COVERAGE_FLAGS " " COVERAGE_FLAGS)

set(CMAKE_CXX_FLAGS_COVERAGE
    "${CMAKE_CXX_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
    "Flags used by the C++ compiler during coverage builds."
    FORCE )
set(CMAKE_C_FLAGS_COVERAGE
    "${CMAKE_C_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
    "Flags used by the C compiler during coverage builds."
    FORCE )
set(CMAKE_EXE_LINKER_FLAGS_COVERAGE
    "${CMAKE_EXE_LINKER_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
    "Flags used for linking binaries during coverage builds."
    FORCE )
set(CMAKE_SHARED_LINKER_FLAGS_COVERAGE
    "${CMAKE_SHARED_LINKER_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
    "Flags used by the shared libraries linker during coverage builds."
    FORCE )
set( CMAKE_STATIC_LINKER_FLAGS_COVERAGE
    "${CMAKE_STATIC_LINKER_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
    "Flags used by the static libraries linker during coverage builds."
    FORCE )
MARK_AS_ADVANCED(
    CMAKE_CXX_FLAGS_COVERAGE
    CMAKE_C_FLAGS_COVERAGE
    CMAKE_EXE_LINKER_FLAGS_COVERAGE
    CMAKE_SHARED_LINKER_FLAGS_COVERAGE
    CMAKE_STATIC_LINKER_FLAGS_COVERAGE
    COMPILE_DEFINITIONS_COVERAGE
)

set(COCO_OUTPUT_DIR ${CMAKE_BINARY_DIR}/../squish_coco/results)

macro(coco_report type)
    add_custom_target(${type}_report
      COMMAND
        ${CMAKE_COMMAND}
        -DINPUT_DIR=${CMAKE_BINARY_DIR}/../
        -DOUTPUT_DIR=${COCO_OUTPUT_DIR}
        -DCOVERAGE_TYPES="coverage-decision;coverage-mcdc;line-coverage"
        -DREPORT_NAME="code_coverage"
        -DREPORT_TYPE=${type}
        -P ${CMAKE_CURRENT_LIST_DIR}/coco_report.cmake
      WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
      COMMENT "Generate overall coverage report for project in ${COCO_OUTPUT_DIR}"
    )
endmacro()
coco_report(html)
coco_report(csv)
add_custom_target(report DEPENDS html_report csv_report)
#End----------Squishcoco------------------
