#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Set the variable where to find the DSLs for subdirectory builds
# Where to install DSL files
set(DSL_INSTALL_DIR studioartifacts/dsls)

# Set in the parent scope as well to be passed to config file later.
set(DSL_INSTALL_DIR ${DSL_INSTALL_DIR} PARENT_SCOPE)

set(STM_PROJECT_DSLS ${CMAKE_CURRENT_SOURCE_DIR}/${ARA_VERSION}/STM.ecucfgdsl)

install(
   FILES ${STM_PROJECT_DSLS}
   DESTINATION ${DSL_INSTALL_DIR})

set(flatcfg_vrtefs_outdir ${CMAKE_CURRENT_BINARY_DIR}/flatcfg_vrtefs)
set(flatcfg_vrtefs_outputfiles ${flatcfg_vrtefs_outdir}/stm_flatcfg.fbs)

add_custom_command(VERBATIM
   OUTPUT ${flatcfg_vrtefs_outputfiles}
   COMMAND "${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}"
           flatbuffers
           -o   ${flatcfg_vrtefs_outdir}
           -dsl ${STM_PROJECT_DSLS}
   COMMAND ${CMAKE_COMMAND} -E touch_nocreate ${flatcfg_vrtefs_outputfiles}
   DEPENDS ${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}
   COMMENT "Generating flatcfg structure ${flatcfg_vrtefs_outputfiles}")

add_library(stm_flatbuffers INTERFACE)

set(GEN_FBR_SRC_FILE ${CMAKE_CURRENT_SOURCE_DIR}/flatcfg_vrtefs/stm_flatcfg.fbs)
cmake_path(REMOVE_FILENAME GEN_FBR_SRC_FILE OUTPUT_VARIABLE GEN_FBR_SRC_DIR)
execute_process(COMMAND ${CONAN_VRTE_FS_PROCESSOR_CLI_ROOT}/vrte_fs flatbuffers --dslfile ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl -o ${GEN_FBR_SRC_DIR}
OUTPUT_VARIABLE flatbuffers_output
ERROR_VARIABLE flatbuffers_error
RESULT_VARIABLE flatbuffers_result)

message(STATUS "FlatBuffers Command Output: ${flatbuffers_output}")
message(STATUS "FlatBuffers Command Error: ${flatbuffers_error}")
message(STATUS "FlatBuffers Command Result: ${flatbuffers_result}")

if(EXISTS ${GEN_FBR_SRC_FILE})
   set(GEN_HDR_SRC_FILE ${CMAKE_CURRENT_SOURCE_DIR}/flatcfg_flatc/stm_flatcfg_generated.h)
   cmake_path(REMOVE_FILENAME GEN_HDR_SRC_FILE OUTPUT_VARIABLE GEN_HDR_SRC_DIR)

   execute_process(COMMAND ${CONAN_VRTE_FS_PROCESSOR_CLI_ROOT}/vrte_fs flatc -cpp --scoped-enums --dslfile ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl -o ${GEN_HDR_SRC_DIR})
endif()

if(EXISTS ${GEN_HDR_SRC_FILE})
   MESSAGE(STATUS "Copy over the FLATCFG header file...")
   # The destination is in the BINARY directory because it is needed for the pipeline Astree/Coverity tests
   set(GEN_HDR_DEST_FILE_BIN ${CMAKE_BINARY_DIR}/include/stm_flatcfg_generated.h)
   cmake_path(REMOVE_FILENAME GEN_HDR_DEST_FILE_BIN OUTPUT_VARIABLE GEN_HDR_DEST_DIR_BIN)
   file(MAKE_DIRECTORY ${GEN_HDR_DEST_DIR_BIN})
   file(COPY_FILE ${GEN_HDR_SRC_FILE} ${GEN_HDR_DEST_FILE_BIN})
endif()

target_include_directories(
   stm_flatbuffers INTERFACE
      ${FLATBUFFERS_INCLUDE_DIR}
      ${GEN_HDR_DEST_DIR}
      ${CMAKE_BINARY_DIR}/include)

target_link_libraries(
   stm_flatbuffers INTERFACE ${flatcfg-lib_LIBRARIES}
)
