#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(com_iam INTERFACE)

target_include_directories(com_iam
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/_gen/IAMFlatBuffer>
)

target_link_libraries(com_iam
    INTERFACE
        sec_iam
        flatcfg-lib
)

add_custom_command(VERBATIM
    OUTPUT ${CMAKE_BINARY_DIR}/_gen/IAMFlatBuffer/iam_flatcfg_generated.h
    COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" flatc -cpp -scopedEnums --dslfile "${IAM_DSL_DIR}/IAM.ecucfgdsl" -o ${CMAKE_BINARY_DIR}/_gen/IAMFlatBuffer/
    DEPENDS ${VRTE_FS_PROCESSOR_CLI_EXE} ${IAM_DSL_DIR}/IAM.ecucfgdsl
    COMMENT "Generating iam flatcfg header files"
)

add_custom_target(iam_flatcfg_files DEPENDS ${CMAKE_BINARY_DIR}/_gen/IAMFlatBuffer/iam_flatcfg_generated.h)

add_dependencies(com_iam iam_flatcfg_files)
