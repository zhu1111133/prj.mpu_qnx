## ============================================================================
## Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## ============================================================================

################################################################################
## The UCMS CMake framework for testing: Start
################################################################################
message(STATUS)
message(STATUS "Loading 'ucms-testing.cmake' file...")
message(STATUS)

################################################################################
## Legacy CMake code for UT generation
################################################################################
macro(ucm_ut_gen_names _name _ut_name _ut_library)
  get_filename_component(_curdir_ "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)
  string(REPLACE "${PROJECT_SOURCE_DIR}/tests/VRTE_UT/" "" _tmpdir_ "${_curdir_}")
  string(REPLACE "/" "_" _tmpname_ "${_tmpdir_}")
  set(_ut_name "${_tmpname_}-${_name}_UT")
  set(_ut_library "${_tmpname_}-${_name}_ut_helper")
endmacro()


macro(ucms_ut_copy_sources)
  # Copy a source file to the UT binary dir, keeping the relative to
  # ${PROJECT_SOURCE_DIR}/src paths
  foreach(_file_ ${ARGN})
    get_filename_component(_file_directory_ ${_file_} DIRECTORY)
    string(REPLACE "${PROJECT_SOURCE_DIR}/src/" "" _tmp_ ${_file_directory_})
    set(_directory_ "${CMAKE_CURRENT_BINARY_DIR}/${_tmp_}")
    file(MAKE_DIRECTORY ${_directory_})
    file(COPY ${_file_} DESTINATION ${_directory_})
  endforeach()
endmacro()

macro(ucm_ut_deftest _testname _arg_sources)

  set_property(GLOBAL APPEND PROPERTY CTC_TARGETS ${_testname})

  get_property(_ucm_ctc_sources_exclude GLOBAL PROPERTY CTC_SOURCES_EXCLUDE)
  list(APPEND _ucm_ctc_sources_exclude ${_arg_sources})
  list(REMOVE_DUPLICATES _ucm_ctc_sources_exclude)
  set_property(GLOBAL APPEND PROPERTY CTC_SOURCES_EXCLUDE ${_ucm_ctc_sources_exclude})

  add_executable(${_testname} ${_arg_sources})

  target_include_directories(${_testname}
    PRIVATE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    PRIVATE $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
  )

  foreach(_library_ ${ARGN})
    target_link_libraries(${_testname}
      PRIVATE ${_library_}
    )
  endforeach()

  set(_src_include_lib ${_testname}-src-inc-lib)
  add_library(${_src_include_lib} INTERFACE)
  target_include_directories(${_src_include_lib}
    INTERFACE ${PROJECT_SOURCE_DIR}/src
    INTERFACE ${PROJECT_BINARY_DIR}/src
  )

  target_link_libraries(${_testname}
    PRIVATE UCMS::mkflags-utests
    PRIVATE ${_src_include_lib}
  )

  string(REPLACE "${PROJECT_SOURCE_DIR}/tests/VRTE_UT" "" _install_directory_ ${CMAKE_CURRENT_SOURCE_DIR})
  install(TARGETS ${_testname}
    RUNTIME DESTINATION "tests/VRTE_UT/${_install_directory_}"
    COMPONENT VRTE_UT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE
  )
    # Add the test as dependency to the build target
    add_dependencies(build_VRTE_UT ${_testname})
endmacro()




################################################################################
################################################################################
##          Below if the new generalized test framework (CT & UT)             ##
################################################################################
################################################################################

################################################################################
## Define the default permissions for test helpers
################################################################################
set(__ucms_test_helpers_perm OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ)

set(__ucms_test_helpdir_perm OWNER_READ OWNER_WRITE OWNER_EXECUTE
                             GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)

set(__ucms_test_scripts_perm OWNER_READ OWNER_WRITE OWNER_EXECUTE
                             GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)

################################################################################
## Generate names for a test
################################################################################
macro(ucms_test_gen_name
    __tstname __runtime __library __sources __helpdir __helpers __scripts)

  if(NOT DEFINED UCMS_TEST_TYPE)
    message(FATAL_ERROR "'UCMS_TEST_TYPE' CMake variable not defined")
  endif(NOT DEFINED UCMS_TEST_TYPE)

  set(__currdir "${CMAKE_CURRENT_SOURCE_DIR}")
  set(__rootdir "${PROJECT_SOURCE_DIR}/tests/VRTE_${UCMS_TEST_TYPE}")

  string(REPLACE "${__rootdir}" "" __relpath ${__currdir})
  string(REPLACE "/" "-" __relname ${__relpath})
  string(REGEX REPLACE "^-" "" __relname ${__relname})
  set(${__runtime} "${__relname}--${__tstname}_${UCMS_TEST_TYPE}")
  set(${__library} "lib--${__relname}--${__tstname}_${UCMS_TEST_TYPE}")
  set(${__sources})
  set(${__helpdir})
  set(${__helpers})
  set(${__scripts})
endmacro(ucms_test_gen_name)

################################################################################
## Append file file to list, making it absolute
################################################################################
macro(ucms_test_add_file __tstlist __tstfile)
  if(NOT DEFINED UCMS_TEST_TYPE)
    message(FATAL_ERROR "'UCMS_TEST_TYPE' CMake variable not defined")
  endif(NOT DEFINED UCMS_TEST_TYPE)

  if(IS_ABSOLUTE ${__tstfile})
    set(__addfile "${__tstfile}")
  else(IS_ABSOLUTE ${__tstfile})
    set(__addfile "${CMAKE_CURRENT_SOURCE_DIR}/${__tstfile}")
  endif(IS_ABSOLUTE ${__tstfile})

  if(NOT EXISTS "${__addfile}")
    message(FATAL_ERROR "Source '${__addfile}' does not exist!")
  endif(NOT EXISTS "${__addfile}")

  if(IS_SYMLINK "${__addfile}")
    message(FATAL_ERROR "Symlinks not supported! ('${__addfile}'")
  endif(IS_SYMLINK "${__addfile}")

  list(APPEND ${__tstlist} "${__addfile}")
endmacro(ucms_test_add_file)

################################################################################
## Generate a executable target and its install statements
################################################################################
macro(ucms_test_add_exec)
  # Check if we have a test type defined
  if(NOT DEFINED UCMS_TEST_TYPE)
    message(FATAL_ERROR "'UCMS_TEST_TYPE' CMake variable not defined")
  endif(NOT DEFINED UCMS_TEST_TYPE)

  # at least the 'runtime', 'sources' and 'library' must be present
  if(${ARGC} LESS 3)
    message(FATAL_ERROR "VRTE_${UCMS_TEST_TYPE} macro called with invalid number of arguments")
  endif(${ARGC} LESS 3)

  set(__runtime ${ARGV0})
  set(__sources ${ARGV1})
  set(__library ${ARGV2})
  set(__helpdir ${ARGV3})
  set(__helpers ${ARGV4})
  set(__scripts ${ARGV5})

  list(REMOVE_DUPLICATES __sources)
  list(REMOVE_DUPLICATES __helpdir)
  list(REMOVE_DUPLICATES __helpers)
  list(REMOVE_DUPLICATES __scripts)

  # if we do not have an interface library - create it
  if(NOT TARGET ${__library})
    add_library(${__library} INTERFACE)
    message(STATUS "Test INTERFACE library '${__library}' created!")
    message(STATUS)
  endif(NOT TARGET ${__library})

  # If we have a default for the repository ${UCMS_TEST_TYPE} library - error
  if(TARGET ${UCMS_TEST_CMAKE_IF})
    set(__repolib ${UCMS_TEST_CMAKE_IF})
  else(TARGET ${UCMS_TEST_CMAKE_IF})
    message(FATAL_ERROR "Repository specific test library not defined!")
  endif(TARGET ${UCMS_TEST_CMAKE_IF})

  # Check helper directories
  foreach(__item ${__helpdir})
    if(NOT EXISTS "${__item}")
      message(FATAL_ERROR "Helper directory '${__item}' does not exist!")
    endif(NOT EXISTS "${__item}")
    if(NOT IS_DIRECTORY ${__item})
      message(FATAL_ERROR "Helper name '${__item}' is not a directory!")
    endif(NOT IS_DIRECTORY ${__item})
  endforeach(__item ${__helpdir})

  # Check helper files
  foreach(__item ${__helpers})
    if(NOT EXISTS ${__item})
      message(FATAL_ERROR "Helper file ${__item} does not exist!")
    endif(NOT EXISTS ${__item})
    if(IS_DIRECTORY ${__item})
      message(FATAL_ERROR "Helper name '${__item}' is not a file!")
    endif(IS_DIRECTORY ${__item})
  endforeach(__item ${__helpers})

  # Check helper files
  foreach(__item ${__scripts})
    if(NOT EXISTS ${__item})
      message(FATAL_ERROR "Helper file ${__item} does not exist!")
    endif(NOT EXISTS ${__item})
    if(IS_DIRECTORY ${__item})
      message(FATAL_ERROR "Helper name '${__item}' is not a file!")
    endif(IS_DIRECTORY ${__item})
  endforeach(__item ${__scripts})


  # Compute the install path
  set(__currdir "${CMAKE_CURRENT_SOURCE_DIR}")
  set(__rootdir "${PROJECT_SOURCE_DIR}/tests/VRTE_${UCMS_TEST_TYPE}")
  string(REPLACE "${__rootdir}" "" __relpath ${__currdir})
  string(REGEX REPLACE "^\/" "" __relpath ${__relpath})
  if(NOT DEFINED UCMS_TEST_INSTROOT)
    set(__instpath "tests/VRTE_${UCMS_TEST_TYPE}/${__relpath}")
  else(NOT DEFINED UCMS_TEST_INSTROOT)
    set(__instpath "${UCMS_TEST_INSTROOT}/${__relpath}")
  endif(NOT DEFINED UCMS_TEST_INSTROOT)

  # Print test details
  message(STATUS "Registering ${UCMS_TEST_TYPE} : ${__runtime}")
  message(STATUS "     INTERFACE : ${__library}")
  message(STATUS "     INTERFACE : ${__repolib}")
  foreach(__item ${__sources})
    message(STATUS "       SOURCES : ${__item}")
  endforeach(__item ${__sources})
  foreach(__item ${__helpdir})
    message(STATUS "       HELPDIR : ${__item}")
  endforeach(__item ${__helpdir})
  foreach(__item ${__helpers})
    message(STATUS "       HELPERS : ${__item}")
  endforeach(__item ${__helpers})
  message(STATUS "       RELPATH : ${__relpath}")
  message(STATUS "       INSTALL : ${__instpath}")

  # Create the executable target
  add_executable(${__runtime} "${__sources}")

  target_link_libraries(${__runtime}
    PRIVATE $<BUILD_INTERFACE:${__repolib}>
    PRIVATE $<BUILD_INTERFACE:${__library}>
  )

  # Create the install statements for this test
  install(TARGETS ${__runtime}
    RUNTIME DESTINATION ${__instpath}
    COMPONENT VRTE_${UCMS_TEST_TYPE}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE
  )

  foreach(__item ${__helpdir})
    install(DIRECTORY ${__item}
      DESTINATION ${__instpath}
      COMPONENT VRTE_${UCMS_TEST_TYPE}
      FILE_PERMISSIONS ${__ucms_test_helpers_perm}
      DIRECTORY_PERMISSIONS ${__ucms_test_helpdir_perm}
    )
  endforeach(__item ${__helpdir})

  if(${ARGC} GREATER 4)
    install(FILES ${__helpers}
      DESTINATION ${__instpath}
      COMPONENT VRTE_${UCMS_TEST_TYPE}
      PERMISSIONS ${__ucms_test_helpers_perm}
    )
  endif(${ARGC} GREATER 4)

  if(${ARGC} GREATER 5)
    install(FILES ${__scripts}
      DESTINATION ${__instpath}
      COMPONENT VRTE_${UCMS_TEST_TYPE}
      PERMISSIONS ${__ucms_test_scripts_perm}
    )
  endif(${ARGC} GREATER 5)

  # Add the test as dependency to the build target
  add_dependencies(build_VRTE_${UCMS_TEST_TYPE} ${__runtime})
endmacro(ucms_test_add_exec)

################################################################################
# ucm_check_headers(${CMAKE_SOURCE_DIR}/src ${CMAKE_CURRENT_BINARY_DIR}/check_headers)
################################################################################
function(ucm_check_headers _src_directory _bin_directory)
  set(CPP_TEMPLATE ${_bin_directory}/check_header.cpp.in)
  file(WRITE ${CPP_TEMPLATE} "\n")
  file(APPEND ${CPP_TEMPLATE} "#include \"\@header_file\@\"\n")
  file(APPEND ${CPP_TEMPLATE} "int main(int argc, char **argv)\n")
  file(APPEND ${CPP_TEMPLATE} "{\n")
  file(APPEND ${CPP_TEMPLATE} "const char *tag = \" \" __FILE__ \" : \" __DATE__ \" \" __TIME__ \" \";\n")
  file(APPEND ${CPP_TEMPLATE} "(void)argc, (void)argv, (void)tag;\n")
  file(APPEND ${CPP_TEMPLATE} "return 0;\n")
  file(APPEND ${CPP_TEMPLATE} "}\n")

  FILE(GLOB_RECURSE _headers ${_src_directory}/*.h)
  foreach(_file ${_headers})
    if(EXISTS ${_file})
      string(REPLACE "${_src_directory}/" "" _rel ${_file})
      string(REPLACE "/" "_" _ident ${_rel})
      string(REPLACE "." "_" _ident ${_ident})
      message(STATUS "Generating headers check for: ${_rel}, test name: ${_ident}")

      set(header_file ${_rel})
      set(_testname check_header__${_ident})
      configure_file(${CPP_TEMPLATE}
        ${_bin_directory}/${_testname}.cpp)
      add_executable(${_testname}
        ${_bin_directory}/${_testname}.cpp)
      foreach(_lib ${ARGN})
        target_link_libraries(${_testname}
          PRIVATE $<BUILD_INTERFACE:${_lib}>)
      endforeach()
      add_dependencies(build_VRTE_SW ${_testname})
      add_dependencies(build_VRTE_UT ${_testname})
      add_dependencies(build_VRTE_CT ${_testname})
      add_dependencies(build_VRTE_BT ${_testname})
    endif(EXISTS ${_file})
  endforeach()
endfunction(ucm_check_headers)

################################################################################
## The UCMS CMake framework for testing: End
################################################################################
message(STATUS)
message(STATUS "Loading 'ucms-testing.cmake'...: Done")
message(STATUS)
