# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2019. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------
set(SOFTWARE_COMPONENT_NAME custDiag)

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/${SOFTWARE_COMPONENT_NAME}.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../../../platform/Common/src/DiagUtilities.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../../../platform/Common/src/DiagLog.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagCEthernetHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagCSystemInfoHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagAswInfoHandlers.cpp
)

########   FINDING NEEDED PACKAGES BELOW  #######

# ARA::LOG
find_package(log-framework-if)

# ARA::COM
find_package(com-communication-manager)

# ARA::DIAG
find_package(dia-diagnostic-manager CONFIG REQUIRED)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        dia-diagnostic-manager::rb-diag
        # ${PER_LIB_LIBRARIES}
        Dispatcher
        rbCommon
)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers
        ${CMAKE_CURRENT_LIST_DIR}/../../../../platform/MDiag/Components/Dispatcher/inc
        ${CMAKE_CURRENT_LIST_DIR}/../../../../platform/Common/inc
        ${CMAKE_CURRENT_LIST_DIR}/../../../../platform/Common/rbCommon/inc
        ${CMAKE_BINARY_DIR}/gen/rbCommon
)

set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6b_single_machine/executable/MDiag/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml
    # clear dtc
    ${RB_CFG_PATH}/j6b_single_machine/interfaces/DiagClearDtcMethod.arxml
)
include(vrteb_fs_cli)
set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME} svi_${SOFTWARE_COMPONENT_NAME}_skeleton_lib)
vrteb_generate_comapi(
    SERVICE

    diag.clear.dtc.svi_diagcleardtc

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
)

#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
include (../../../../platform/utils.cmake)

add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${SOFTWARE_COMPONENT_NAME})