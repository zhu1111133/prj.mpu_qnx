# \copyright  (c) 2019-2023 Robert Bosch GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)

include (ProcessorCount)

macro (declare_coverage_target)
   set (COVERAGE_TARGET_NAME ${PROJECT_NAME}_coverage)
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
      set (COVERAGE_WDIR ".")
      set (COVERAGE_TARGET_NAME_BUILD "all")
      set (COVERAGE_TARGET_NAME_TEST "test")
   else ()
      message (
         FATAL_ERROR "Code coverage target is only supported for Ninja or Makefiles generator"
      )
   endif ()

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

macro (set_coverage_build_deps)
   set (BUILD_TESTING ON FORCE)
   set (CMAKE_BUILD_TYPE Debug)
endmacro()

macro (set_coverage_flags)
   set (CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}  -ftest-coverage -fprofile-arcs -coverage")
   set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -ftest-coverage -fprofile-arcs -lgcov")
   set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS}          -ftest-coverage -fprofile-arcs")
   set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}        -ftest-coverage -fprofile-arcs")
endmacro ()
