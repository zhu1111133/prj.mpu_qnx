# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)

set (_CORE_CGEN_DIR "${CMAKE_CURRENT_LIST_DIR}")
## Configuration for SMC

if (NOT DEFINED SMC_TOOL_BIN)
   message (STATUS "SMC is NOT set, thus we will use the one from our repo.")
   set (SMC_GEN_TOOL_DIR "${_CORE_CGEN_DIR}/../../tools/SMC/bin")

   if (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "x86_64")
      set (SMC_TOOL_BIN "${SMC_GEN_TOOL_DIR}/linux64/amd64/smc-4.7.4-x86-linux64.exe")
   elseif (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "arm64")
      set (SMC_TOOL_BIN "${SMC_GEN_TOOL_DIR}/linux64/arm64/smc-4.7.4-aarch-linux64")
   elseif (${CMAKE_HOST_SYSTEM_PROCESSOR} STREQUAL "aarch64")
      set (SMC_TOOL_BIN "${SMC_GEN_TOOL_DIR}/linux64/arm64/smc-4.7.4-aarch-linux64")
   else ()
      message (FATAL_ERROR "Unsupported platform: ${CMAKE_HOST_SYSTEM_PROCESSOR}")
   endif ()
   get_filename_component (SMC_TOOL_BIN "${SMC_TOOL_BIN}" ABSOLUTE)
else ()
   message (STATUS "SMC was configured to: ${SMC_TOOL_BIN}")
endif ()

if (NOT EXISTS "${SMC_TOOL_BIN}")
   message (FATAL_ERROR "SMC not found at: ${SMC_TOOL_BIN}")
endif ()

message (VERBOSE "FSM-SMC: ${SMC_TOOL_BIN}")

###################################################################################################

# Macro for including git header file (check if local changes exist)
macro (make_git_metadata_available_in_cxx)
   set (PRE_CONFIGURE_FILE ${PROJECT_SOURCE_DIR}/../dia_version_helper/git.h.in)
   set (POST_CONFIGURE_FILE ${CMAKE_CURRENT_BINARY_DIR}/dia_version_git.h)
   include (${PROJECT_SOURCE_DIR}/../dia_version_helper/git_watcher.cmake)
   add_dependencies (${PROJECT_NAME} check_git_${PROJECT_NAME})
   # include path for generated header file dia_version_git.h
   target_include_directories (${PROJECT_NAME} PRIVATE ${PROJECT_BINARY_DIR})
endmacro ()

###################################################################################################
# Generate CPP and Header for FSM files using SMC Tool Generator.
#
# \param[in] INPUT  -- List of Name of the FSM file (which will be used by SMC Tool Generator) and
#                      compile parameter
function (fsm_generator)
   cmake_parse_arguments (
           FSM              # prefix
           ""               # options
           ""               # one_value_keywords
           "INPUT"          # multi_value_keywords
           ${ARGN})

   list (APPEND FSM_PARAMETER "")
   list (LENGTH FSM_INPUT sourceFsmLength)
   math (EXPR sourceFsmCount "${sourceFsmLength} - 1")

   if (VERBOSE_OUTPUT)
      set (OUTPUT_MODE "")
   else ()
      set (OUTPUT_MODE "--silent")
   endif ()

   if (sourceFsmLength GREATER 0)
      message (VERBOSE "Create FSM Target ${PROJECT_NAME}_FSMFiles")
      ## Create FSM Target for the plugin
      if ( NOT TARGET ${PROJECT_NAME}_FSMFiles)
         add_custom_target (
            ${PROJECT_NAME}_FSMFiles ALL
         )
      endif ()

      foreach (index RANGE 0 ${sourceFsmCount} 2)
         # FSM Code handling
         # check if after *.fsm file some options are listed
         list (GET FSM_INPUT ${index} entry)
         get_filename_component(processing_dir ${entry} DIRECTORY )      # DIRECTORY = Directory without file name
         get_filename_component(processing_file ${entry} NAME )          # NAME      = File name without directory
         get_filename_component(processing_ext ${entry} EXT )            # EXT       = File name longest extension (.b.c from d/a.b.c)
         get_filename_component(processing_fileNoExt ${entry} NAME_WE )  # NAME_WE   = File name without directory or longest extension
         message (VERBOSE "fsm_generator: processing_dir == ${processing_dir}")
         message (VERBOSE "fsm_generator: processing_file == ${processing_file}")
         message (VERBOSE "fsm_generator: processing_ext == ${processing_ext}")
         message (VERBOSE "fsm_generator: processing_fileNoExt == ${processing_fileNoExt}")

         if (NOT processing_ext MATCHES ".fsm")
            message (FATAL_ERROR "fsm_generator: FSM_SOURCE entry is wrong. We expect an *.fsm file. ENTRY == ${entry}")
         endif ()

         unset (fsmParameterList)
         list (APPEND fsmParameterList "")

         math (EXPR index "${index} + 1")
         list (GET SOURCE_FSM ${index} entry)

         ## if string starts not with "--" --> filename otherwise parameter
         if (entry MATCHES "--*")
            message (VERBOSE "FSM_Generator: PARAMETER == ${entry}")
            string (REPLACE " " ";" entry_list ${entry})
            list (APPEND fsmParameterList ${entry_list})
         endif ()

         ## FSM GEN CALL
         set (SMC_COMMAND "${SMC_TOOL_BIN}" -c ${PROJECT_SOURCE_DIR}/${processing_dir}/${processing_file} ${fsmParameterList} ${OUTPUT_MODE})
         message (VERBOSE "fsm_generator Processing command: ${SMC_COMMAND}")

         if (NOT "${processing_dir}")
            file (MAKE_DIRECTORY ${PROJECT_BINARY_DIR}/${processing_dir}/)
         endif ()

         # Register FSM generation to be created during build time
         add_custom_command (
            COMMAND ${SMC_COMMAND}
            COMMENT "fsm_generator: Fsm Generation for ${processing_dir}/${processing_fileNoExt} - ${SMC_COMMAND}"
            OUTPUT ${PROJECT_BINARY_DIR}/${processing_dir}/${processing_fileNoExt}.cpp ${PROJECT_BINARY_DIR}/${processing_dir}/${processing_fileNoExt}.h
            DEPENDS ${PROJECT_SOURCE_DIR}/${processing_dir}/${processing_file}
            WORKING_DIRECTORY ${PROJECT_BINARY_DIR}/${processing_dir}/
            VERBATIM
         )

         add_custom_target (
            "${PROJECT_NAME}_${processing_fileNoExt}"
            DEPENDS ${PROJECT_BINARY_DIR}/${processing_dir}/${processing_fileNoExt}.cpp ${PROJECT_BINARY_DIR}/${processing_dir}/${processing_fileNoExt}.h
         )

         # add custom target to general plugin target
         message (VERBOSE "fsm_generator: add ${PROJECT_NAME}_FSMFiles dependency ${PROJECT_NAME}_${genfile_name}")

         # add_dependencies ("${PROJECT_NAME}_${genfile_name}" ${PROJECT_NAME}_FSMFilesDir)
         add_dependencies (${PROJECT_NAME}_FSMFiles "${PROJECT_NAME}_${processing_fileNoExt}")

         # store output in include property
         set_target_properties(${PROJECT_NAME}_FSMFiles PROPERTIES INCLUDE_DIRECTORIES "${PROJECT_BINARY_DIR}/")
         set_target_properties(${PROJECT_NAME}_FSMFiles PROPERTIES INCLUDE_DIRECTORIES "${PROJECT_BINARY_DIR}/${processing_dir}/")

         message (VERBOSE "fsm_generator: Add GenFile ${genfile_name} to array")
         list (APPEND SOURCE_H ${PROJECT_BINARY_DIR}/${processing_dir}/${processing_fileNoExt}.h)
         list (APPEND GEN_FSM_PUBLIC_HEADERS ${PROJECT_BINARY_DIR}/${processing_dir}/${processing_fileNoExt}.h)
         list (APPEND SOURCE_CPP ${PROJECT_BINARY_DIR}/${processing_dir}/${processing_fileNoExt}.cpp)
         set (SOURCE_H   ${SOURCE_H} PARENT_SCOPE)
         set (GEN_FSM_PUBLIC_HEADERS   ${GEN_FSM_PUBLIC_HEADERS} PARENT_SCOPE)
         set (SOURCE_CPP ${SOURCE_CPP} PARENT_SCOPE)
      endforeach ()
   endif ()
endfunction ()

###################################################################################################
# Generate FSM code from fsm source file.
#
# \param[in] FSM_FILES      -- List of Name of the FSM file (which will be used by SMC Tool Generator)
# \param[in] TOOL_ARGUMENTS -- Compile parameter
function (generate_fsm_code)
   cmake_parse_arguments (
      "ARG"
      ""
      ""
      "FSM_FILES;TOOL_ARGUMENTS"
      ${ARGN}
   )

   foreach (fsm_file_name ${ARG_FSM_FILES})
      string (REGEX REPLACE ".fsm" "" fsm_gen_filename ${fsm_file_name})
      set (GEN_H_FILE ${PROJECT_BINARY_DIR}/${fsm_gen_filename}.h)
      set (GEN_CPP_FILE ${PROJECT_BINARY_DIR}/${fsm_gen_filename}.cpp)
      set (FSM_FILE_NAME_ABS ${PROJECT_SOURCE_DIR}/${fsm_file_name})

      if (VERBOSE_OUTPUT)
         set (OUTPUT_MODE "")
      else ()
         set (OUTPUT_MODE "OUTPUT_QUIET")
      endif ()

      if(EXISTS ${FSM_FILE_NAME_ABS})
         if (${FSM_FILE_NAME_ABS} IS_NEWER_THAN ${GEN_H_FILE})
            execute_process (
               COMMAND "${SMC_TOOL_BIN}" -c ${FSM_FILE_NAME_ABS} ${ARG_TOOL_ARGUMENTS}
               WORKING_DIRECTORY ${PROJECT_BINARY_DIR}
               ${OUTPUT_MODE}
            )
         endif ()
         # Trigger reconfigure when dependencies change
         set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${FSM_FILE_NAME_ABS} "${GEN_H_FILE}")
         set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${FSM_FILE_NAME_ABS} "${GEN_CPP_FILE}")
      else ()
         message (FATAL_ERROR "File ${FSM_FILE_NAME_ABS} does not exist.")
      endif ()

      list (APPEND GEN_SOURCE_H ${GEN_H_FILE})
      list (APPEND GEN_SOURCE_CPP ${GEN_CPP_FILE})
   endforeach ()
   set (SOURCE_H "${SOURCE_H};${GEN_SOURCE_H}" PARENT_SCOPE)
   set (SOURCE_CPP "${SOURCE_CPP};${GEN_SOURCE_CPP}" PARENT_SCOPE)
endfunction ()

###################################################################################################

function (generate_dynamic_loading_code_tests
      ARG_ENTRY_CLASS_FILE_NAME
      ARG_ENTRY_OBJECT_CLASS_NAME
      ARG_NAMESPACE
   )
   set (_IN_FILES_DIR "${_CORE_CGEN_DIR}/DynamicLoading")
   set (DYN_WRAPPER_CPP_FILE_IN ${_IN_FILES_DIR}/dyn_plugin_UT_File.cpp.in)

   string (REPLACE "_UT" "" PROJECT_NAME ${PROJECT_NAME})
   string (REPLACE "dia_" "" PROJECT_NAME_CLEAN ${PROJECT_NAME})
   set (DYN_WRAPPER_FILENAME dia_dyn_${PROJECT_NAME_CLEAN})
   string (TOUPPER "${PROJECT_NAME}_${DYN_WRAPPER_FILENAME}_H_INCLUDED" DYN_WRAPPER_INCL_GUARD)
   set (DYN_WRAPPER_MAIN_NAMESPACE "dia")
   set (DYN_WRAPPER_NAMESPACE "${ARG_NAMESPACE}")
   set (DYN_WRAPPER_PLUGIN_ENTRY_HEADER "${ARG_ENTRY_CLASS_FILE_NAME}.h")
   set (DYN_WRAPPER_PLUGIN_ENTRY_OBJECT_CLASS_NAME "${ARG_ENTRY_OBJECT_CLASS_NAME}")
   string (TIMESTAMP DYN_WRAPPER_TIME_YEAR "%Y")
   set (GEN_CPP_FILE ${CMAKE_CURRENT_BINARY_DIR}/${DYN_WRAPPER_FILENAME}.cpp)
   if (NOT EXISTS ${GEN_CPP_FILE})
       # Configure and update this file only if it has not already been configured previously
       # This saves a lot of wasted recompilation for unrelated cmake changes
       # Has the downside that you have to clean your build folder in case something actually changed
       configure_file (${DYN_WRAPPER_CPP_FILE_IN} ${GEN_CPP_FILE})
   endif ()
   set (
      SOURCE_CPP
      "${SOURCE_CPP};${CMAKE_CURRENT_BINARY_DIR}/${DYN_WRAPPER_FILENAME}.cpp"
      PARENT_SCOPE
   )
endfunction ()

###################################################################################################

function (generate_dynamic_loading_code)
   cmake_parse_arguments (
      ARG                                                            # prefix
      ""                                                             # options (only defined ones will be true)
      "ENTRY_CLASS_FILE_NAME;ENTRY_OBJECT_CLASS_NAME;NAMESPACE;TYPE" # one_value_keywords
      "DEPENDENCIES"                                                 # multi_value_keywords
      ${ARGN}
   )

   string (TOUPPER ${PROJECT_NAME} PROJECT_NAME_TO_UPPER)
   set (_IN_FILES_DIR "${_CORE_CGEN_DIR}/DynamicLoading")
   set (_TYPE_DETECTED false)

   if (${PROJECT_NAME_TO_UPPER} MATCHES "PLUGIN")
      message (VERBOSE "Type for ${PROJECT_NAME} is PLUGIN (detected).")
      set (DYN_WRAPPER_CPP_FILE_IN ${_IN_FILES_DIR}/dyn_plugin_file.cpp.in)
      set (DYN_WRAPPER_HPP_FILE_IN ${_IN_FILES_DIR}/dyn_plugin_file.h.in)
      set (_TYPE_DETECTED true)
   elseif (${PROJECT_NAME_TO_UPPER} MATCHES "ADAPTER")
      message (VERBOSE "Type for ${PROJECT_NAME} is ADAPTER (detected).")
      set (DYN_WRAPPER_CPP_FILE_IN ${_IN_FILES_DIR}/dyn_adapter_file.cpp.in)
      set (DYN_WRAPPER_HPP_FILE_IN ${_IN_FILES_DIR}/dyn_adapter_file.h.in)
      set (_TYPE_DETECTED true)
   endif ()

   if (${ARG_TYPE} MATCHES "PLUGIN")
      set (DYN_WRAPPER_CPP_FILE_IN ${_IN_FILES_DIR}/dyn_plugin_file.cpp.in)
      set (DYN_WRAPPER_HPP_FILE_IN ${_IN_FILES_DIR}/dyn_plugin_file.h.in)
      set (_TYPE_DETECTED true)
   elseif (${ARG_TYPE} MATCHES "ADAPTER")
      set (DYN_WRAPPER_CPP_FILE_IN ${_IN_FILES_DIR}/dyn_adapter_file.cpp.in)
      set (DYN_WRAPPER_HPP_FILE_IN ${_IN_FILES_DIR}/dyn_adapter_file.h.in)
      set (_TYPE_DETECTED true)
   endif ()

   if (NOT "${_TYPE_DETECTED}")
   message (
      FATAL_ERROR
         "Unable to detect if plugin or adapter! Add type to project name ${PROJECT_NAME} or provide TYPE."
   )
   endif ()

   string (REPLACE "dia_" "" PROJECT_NAME_CLEAN ${PROJECT_NAME})
   set (DYN_WRAPPER_FILENAME dia_dyn_${PROJECT_NAME_CLEAN})
   string (TOUPPER "${PROJECT_NAME}_${DYN_WRAPPER_FILENAME}_H_INCLUDED" DYN_WRAPPER_INCL_GUARD)
   set (DYN_WRAPPER_MAIN_NAMESPACE "dia")
   set (DYN_WRAPPER_NAMESPACE "${ARG_NAMESPACE}")
   set (DYN_WRAPPER_PLUGIN_ENTRY_HEADER "${ARG_ENTRY_CLASS_FILE_NAME}.h")
   set (DYN_WRAPPER_PLUGIN_ENTRY_OBJECT_CLASS_NAME "${ARG_ENTRY_OBJECT_CLASS_NAME}")
   string (TIMESTAMP DYN_WRAPPER_TIME_YEAR "%Y")
   set (GEN_CPP_FILE ${CMAKE_CURRENT_BINARY_DIR}/${DYN_WRAPPER_FILENAME}.cpp)
   set (GEN_H_FILE ${CMAKE_CURRENT_BINARY_DIR}/${DYN_WRAPPER_FILENAME}.h)

   message (VERBOSE "   DEPENDENCIES = ${ARG_DEPENDENCIES}")

   # set empty string if no dependencies are available
   set (DYN_WRAPPER_DEPENDENCIES "")
   # iterate over dependencies and create string list -- we will remove "dia_ukernel"
   if (ARG_DEPENDENCIES)
      foreach (TMP_DEP ${ARG_DEPENDENCIES})
         # remove load dependencies to dia_ukernel since we cannot load the loader ;)
         if (NOT "${TMP_DEP}" STREQUAL "dia_ukernel")
            list (APPEND DYN_WRAPPER_DEPENDENCIES "\"${TMP_DEP}\"")
         endif ()
      endforeach ()
      # replace delimiter ';' by ',' for C++ vector initialization list
      string(REPLACE ";" "," DYN_WRAPPER_DEPENDENCIES "${DYN_WRAPPER_DEPENDENCIES}")
   endif ()
   message (VERBOSE "Plugin deps: ${DYN_WRAPPER_DEPENDENCIES}")


   # Configure and update this file only if it has not already been configured previously This saves
   # a lot of wasted recompilation for unrelated cmake changes Has the downside that you have to
   # clean your build folder in case something actually changed
   if (NOT EXISTS ${GEN_CPP_FILE})
      configure_file (${DYN_WRAPPER_CPP_FILE_IN} ${GEN_CPP_FILE})
   endif ()
   if (NOT EXISTS ${GEN_H_FILE})
      configure_file (${DYN_WRAPPER_HPP_FILE_IN} ${GEN_H_FILE})
   endif ()

   set (
      SOURCE_H
      "${SOURCE_H};${CMAKE_CURRENT_BINARY_DIR}/${DYN_WRAPPER_FILENAME}.h"
      PARENT_SCOPE
   )
   set (
      SOURCE_CPP
      "${SOURCE_CPP};${CMAKE_CURRENT_BINARY_DIR}/${DYN_WRAPPER_FILENAME}.cpp"
      PARENT_SCOPE
   )
endfunction ()

###################################################################################################
