# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)

# CMake provided utility, equivalent of getting nproc via shell
include (ProcessorCount)

macro (declare_coverage_target)
   set (COVERAGE_TARGET_NAME ${package_name}_coverage)
   set (COVERAGE_TRACEFILE_NAME ${COVERAGE_TARGET_NAME}.info)

   string (REPLACE "." ";" CXX_VERSION_LIST ${CMAKE_CXX_COMPILER_VERSION})
   list (GET CXX_VERSION_LIST 0 CMAKE_CXX_COMPILER_VERSION_MAJOR)
   list (GET CXX_VERSION_LIST 1 CMAKE_CXX_COMPILER_VERSION_MINOR)
   list (GET CXX_VERSION_LIST 2 CMAKE_CXX_COMPILER_VERSION_PATCH)
   if (CMAKE_CXX_COMPILER_VERSION_MAJOR VERSION_EQUAL 10)
      find_program (GCOV_EXECUTABLE gcov-10)
      message ( VERBOSE "Using GCOV-10" )
   elseif (CMAKE_CXX_COMPILER_VERSION_MAJOR VERSION_EQUAL 9)
      find_program (GCOV_EXECUTABLE gcov-9)
      message ( VERBOSE "Using GCOV-9" )
   elseif (CMAKE_CXX_COMPILER_VERSION_MAJOR VERSION_EQUAL 8)
      find_program (GCOV_EXECUTABLE gcov-8)
      message ( VERBOSE "Using GCOV-8" )
   elseif (CMAKE_CXX_COMPILER_VERSION_MAJOR VERSION_EQUAL 7)
      find_program (GCOV_EXECUTABLE gcov-7)
      message ( VERBOSE "Using GCOV-7" )
   elseif (CMAKE_CXX_COMPILER_VERSION_MAJOR VERSION_EQUAL 6)
      find_program (GCOV_EXECUTABLE gcov-6)
      message ( VERBOSE "Using GCOV-6" )
   elseif (CMAKE_CXX_COMPILER_VERSION_MAJOR VERSION_EQUAL 5)
      find_program (GCOV_EXECUTABLE gcov-5)
      message ( VERBOSE "Using GCOV-5" )
   elseif (CMAKE_CXX_COMPILER_VERSION_MAJOR VERSION_EQUAL 4)
      find_program (GCOV_EXECUTABLE gcov-4)
      message ( VERBOSE "Using GCOV-4" )
   else ()
      message (FATAL_ERROR "Unknown CXX compiler version")
   endif ()

   find_program (GENHTML_EXECUTABLE genhtml)
   find_program (CMAKE_EXECUTABLE cmake)
   find_program (LCOV_EXECUTABLE lcov)

   if (NOT GENHTML_EXECUTABLE)
      message (FATAL_ERROR "genhtml not found! Aborting...")
   endif ()
   if (NOT CMAKE_EXECUTABLE)
      message (FATAL_ERROR "cmake not found! Aborting...")
   endif ()
   if (NOT LCOV_EXECUTABLE)
      message (FATAL_ERROR "lcov not found! Aborting...")
   endif ()

   if (${CMAKE_GENERATOR} STREQUAL "Ninja")
      set (COVERAGE_WDIR "${CMAKE_BINARY_DIR}")
      set (COVERAGE_TARGET_NAME_BUILD "${CMAKE_CURRENT_BINARY_DIR}/all")
      set (COVERAGE_TARGET_NAME_TEST "${CMAKE_CURRENT_BINARY_DIR}/test")
      string (REPLACE "${CMAKE_BINARY_DIR}/" "" COVERAGE_TARGET_NAME_BUILD
                      ${COVERAGE_TARGET_NAME_BUILD}
      )
      string (REPLACE "${CMAKE_BINARY_DIR}/" "" COVERAGE_TARGET_NAME_TEST
                      ${COVERAGE_TARGET_NAME_TEST}
      )
   elseif (${CMAKE_GENERATOR} STREQUAL "Unix Makefiles")
      set (COVERAGE_TARGET_NAME_BUILD "all")

      # Modify this based on whether UTs/BTs etc. need to be instrumented
      set (COVERAGE_TARGET_NAME_TEST ${lean_BT}) 
      set (COVERAGE_WDIR "./VRTE_BT/lean_BT")
   else ()
      message (
         FATAL_ERROR "This gcov instrumentation target is only supported for Ninja or Makefiles generator"
      )
   endif ()

   # Get number of cores for a parallel build run
   ProcessorCount (CPU_COUNT)

   add_custom_target (
      ${COVERAGE_TARGET_NAME}
      COMMAND ${CMAKE_EXECUTABLE} --build ${COVERAGE_WDIR} --clean-first --parallel ${CPU_COUNT}
              --target ${COVERAGE_TARGET_NAME_BUILD}
      COMMAND ${CMAKE_EXECUTABLE} -E echo "Creating baseline file with just *.gcno files..."
      COMMAND ${LCOV_EXECUTABLE} --directory . --zerocounters
      COMMAND ${LCOV_EXECUTABLE} --quiet --gcov-tool ${GCOV_EXECUTABLE} --directory . --capture --initial --output-file ${COVERAGE_TRACEFILE_NAME}.base
      COMMAND
      ${LCOV_EXECUTABLE} --quiet  --gcov-tool ${GCOV_EXECUTABLE} --remove ${COVERAGE_TRACEFILE_NAME}.base '*/utests/*' '*/googletest-src/*' '/usr/*' '*/ut/*'
         --output-file ${COVERAGE_TRACEFILE_NAME}.base.cleaned
      COMMAND ${CMAKE_EXECUTABLE} --build ${COVERAGE_WDIR} --target ${COVERAGE_TARGET_NAME_TEST}
      # We need CMake v3.20 or greater for --test-dir to work with ctest - else it simply executes all tests found under /tests
      # This is needed when we wish to instrument only our lean BTs (or) UTs etc., preventing the CTs and BTs from being instrumented 
      COMMAND ctest --test-dir ${COVERAGE_WDIR} --force-new-ctest-process --output-on-failure
      COMMAND ${CMAKE_EXECUTABLE} -E echo "Creating detailed coverage..."
      COMMAND ${LCOV_EXECUTABLE} --quiet --gcov-tool ${GCOV_EXECUTABLE} --directory . --capture --rc
              lcov_branch_coverage=1 --output-file ${COVERAGE_TRACEFILE_NAME}
      COMMAND
         ${LCOV_EXECUTABLE} --quiet --gcov-tool ${GCOV_EXECUTABLE} --rc lcov_branch_coverage=1
         --remove ${COVERAGE_TRACEFILE_NAME} '*/utests/*' '*/googletest-src/*' '/usr/*' '*/ut/*'
         --output-file ${COVERAGE_TRACEFILE_NAME}.cleaned
      COMMAND
         ${LCOV_EXECUTABLE} --quiet --add-tracefile ${COVERAGE_TRACEFILE_NAME}.cleaned
         --add-tracefile ${COVERAGE_TRACEFILE_NAME}.base.cleaned
         --output-file ${COVERAGE_TRACEFILE_NAME}.final
      COMMAND ${CMAKE_EXECUTABLE} -E echo "Generating HTML..."
      COMMAND ${GENHTML_EXECUTABLE} --quiet -o ./${COVERAGE_TARGET_NAME}
              ${COVERAGE_TRACEFILE_NAME}.final
      USES_TERMINAL
   )
endmacro ()

macro (set_coverage_flags)
   set (CMAKE_CXX_FLAGS_DEBUG  "${CMAKE_CXX_FLAGS_DEBUG}  -ftest-coverage -fprofile-arcs -coverage")
   set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -ftest-coverage -fprofile-arcs -lgcov")
   set (CMAKE_C_FLAGS          "${CMAKE_C_FLAGS}          -ftest-coverage -fprofile-arcs")
   set (CMAKE_CXX_FLAGS        "${CMAKE_CXX_FLAGS}        -ftest-coverage -fprofile-arcs")
endmacro ()
