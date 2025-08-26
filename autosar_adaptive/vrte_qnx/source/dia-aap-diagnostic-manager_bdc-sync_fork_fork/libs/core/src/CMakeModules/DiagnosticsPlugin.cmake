# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

###################################################################################################

# Create a target where we will add all UTs for plugins
if (NOT TARGET dia_ucore_uts)
    add_custom_target (dia_ucore_uts)
endif ()

###################################################################################################

# we need some tools to create subscripts for UTs on class level
if (BUILD_UT_CREATE_SCRIPT_PER_CLASS)
   if (CMAKE_NM)
      set (NM_EXE ${CMAKE_NM})
   elseif (CMAKE_SYSTEM_NAME STREQUAL "QNX")
      if (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "x86_64")
         find_program (NM_EXE ntox86_64-nm)
      elseif (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "arm64")
         find_program (NM_EXE ntoaarch64-nm)
      elseif (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "aarch64")
         find_program (NM_EXE ntoaarch64-nm)
      else ()
         message (FATAL_ERROR "Unsupported platform: ${CMAKE_HOST_SYSTEM_PROCESSOR}")
      endif ()
   else ()
      # linux nm tool
      find_program (NM_EXE nm)
   endif ()

   # check if we found the nm tool
   if (NOT NM_EXE)
      message (FATAL_ERROR "nm command not found!")
   endif ()
endif ()

###################################################################################################

# Macro to create target with generation of dynamic loading wrapper
#
# \param[in] ENTRY_CLASS_FILE_NAME     -- file name of the entry class for adapter/plugin
# \param[in] ENTRY_OBJECT_CLASS_NAME   -- class name of the entry class for adapter/plugin
# \param[in] NAMESPACE                 -- Namespace used within the generated file for dynamic loading
# \param[in] TYPE                      -- Adapter/Plugin (if not provided we will detect it from project name)
# \param[in] DEPENDENCIES              -- Plugins/Adapter which MUST be loaded before this P/A can be loaded inside the uCore
macro (dia_declare_plugin_target)
   cmake_parse_arguments (
      ARG                                                            # prefix
      "WARNING_AS_ERROR"                                             # options (only defined ones will be true)
      "ENTRY_CLASS_FILE_NAME;ENTRY_OBJECT_CLASS_NAME;NAMESPACE;TYPE" # one_value_keywords
      "DEPENDENCIES"                                                 # multi_value_keywords
      ${ARGN}
   )
   message (VERBOSE "Configure: ${PROJECT_NAME}")
   set_project_install_vars ()

   if (DEFINED ARG_ENTRY_OBJECT_CLASS_NAME)
      generate_dynamic_loading_code (
         ENTRY_CLASS_FILE_NAME "${ARG_ENTRY_CLASS_FILE_NAME}"
         ENTRY_OBJECT_CLASS_NAME "${ARG_ENTRY_OBJECT_CLASS_NAME}"
         NAMESPACE "${ARG_NAMESPACE}"
         TYPE "${ARG_TYPE}"
         DEPENDENCIES "${ARG_DEPENDENCIES}"
      )
   endif ()

   set (GEN_FSM_PUBLIC_HEADERS "")
   fsm_generator (
      INPUT  ${SOURCE_FSM}
   )

   add_library (${PROJECT_NAME} ${SOURCE_CPP})
   if (TARGET ${PROJECT_NAME}_FSMFiles)
      add_dependencies (${PROJECT_NAME} ${PROJECT_NAME}_FSMFiles)
      get_target_property (tmpFsmPath ${PROJECT_NAME}_FSMFiles INCLUDE_DIRECTORIES)
      target_include_directories (${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${tmpFsmPath}>")

   endif ()

   # Treat warnings as errors
   target_compile_options(${PROJECT_NAME} PRIVATE
      "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
   )

   target_include_directories (${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}>")
   target_include_directories (
      ${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
                             "$<INSTALL_INTERFACE:${PROJECT_INSTALL_INCLUDEDIR}>"
   )

   target_link_options (${PROJECT_NAME} INTERFACE "-Wl,--no-as-needed")

   target_link_libraries (${PROJECT_NAME} PRIVATE dia_ukernel)
   set_target_properties (${PROJECT_NAME} PROPERTIES PRIVATE_HEADER "${SOURCE_H_PRIVATE}")

   # For CTC we assume a inline file via Configuration
   # For GCOV we add compile flags
   coverage_ctc_instrument_target(${PROJECT_NAME})

   if (SDK_INSTALL)
      set_target_properties (${PROJECT_NAME} PROPERTIES PUBLIC_HEADER "${SOURCE_H}" OUTPUT_NAME ${PROJECT_NAME})
   endif ()

   if (SDK_INSTALL)
      install (
         TARGETS ${PROJECT_NAME}
         EXPORT ${PROJECT_NAME}Targets
         LIBRARY DESTINATION ${PROJECT_INSTALL_LIBDIR}
         PUBLIC_HEADER DESTINATION ${PROJECT_INSTALL_INCLUDEDIR}
      )
      install (
         EXPORT ${PROJECT_NAME}Targets
         FILE ${PROJECT_NAME}Targets.cmake
         DESTINATION ${PROJECT_INSTALL_CMAKEDIR}/cmake/
      )
   else ()
      install (
         TARGETS ${PROJECT_NAME}
         LIBRARY DESTINATION ${PROJECT_INSTALL_LIBDIR}
      )
   endif ()
endmacro ()

###################################################################################################

# Macro to create test target with generation of dynamic loading wrapper
#
# \param[in] ENTRY_CLASS_FILE_NAME     -- file name of the entry class for adapter/plugin
# \param[in] ENTRY_OBJECT_CLASS_NAME   -- class name of the entry class for adapter/plugin
# \param[in] NAMESPACE                 -- Namespace used within the generated file for dynamic loading
macro (dia_declare_plugin_test_target)
   cmake_parse_arguments (
      ARG                                                         # prefix
      "WARNING_AS_ERROR"                                          # options
      "ENTRY_CLASS_FILE_NAME;ENTRY_OBJECT_CLASS_NAME;NAMESPACE"   # one_value_keywords
      ""                                                          # multi_value_keywords
      ${ARGN}
   )

   if (DEFINED ARG_ENTRY_OBJECT_CLASS_NAME)
      generate_dynamic_loading_code_tests (
         "${ARG_ENTRY_CLASS_FILE_NAME}" "${ARG_ENTRY_OBJECT_CLASS_NAME}" "${ARG_NAMESPACE}"
      )
   endif ()

   add_executable (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
   add_test (NAME ${PROJECT_NAME} COMMAND ${PROJECT_NAME})
   add_dependencies (dia_ucore_uts ${PROJECT_NAME})

   # Treat warnings as errors
#   target_compile_options(${PROJECT_NAME} PRIVATE
 #     "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
#   )

   if (CUSTOM_UNITTEST_EXEC_POSTFIX)
      message (VERBOSE "Project ${PROJECT_NAME} We will create binary " ${PROJECT_NAME}${CUSTOM_UNITTEST_EXEC_POSTFIX})
      set_target_properties (${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_NAME ${PROJECT_NAME}${CUSTOM_UNITTEST_EXEC_POSTFIX} )
   endif ()

   if (CUSTOM_ENABLE_COVERAGE_PER_TARGET)
      if (BUILD_COVERAGE STREQUAL "gcov")
         declare_coverage_per_target ()
      endif ()
   endif ()

   target_link_libraries (${PROJECT_NAME} PRIVATE GTest::gtest_main dia_ukernel)

   coverage_ctc_instrument_target(${PROJECT_NAME})

   if (BUILD_UT_CREATE_SCRIPT_PER_CLASS)
      find_package (Python3 REQUIRED)

      # create script to run UTs separately from script
      add_custom_command (TARGET ${PROJECT_NAME} POST_BUILD
         # COMMAND ${Python3_EXECUTABLE} ${UCORE_SDK_ROOT_DIR}/generateUTSubscripts.py -n ${NM_EXE} -i ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${PROJECT_NAME}
         COMMAND ${Python3_EXECUTABLE} ${UCORE_SDK_ROOT_DIR}/generateUTSubscripts.py -n ${NM_EXE} -i /$<TARGET_FILE:${PROJECT_NAME}>
         WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
         COMMENT "Generating UT Scripts ..."
      )
   endif ()
endmacro ()

###################################################################################################
