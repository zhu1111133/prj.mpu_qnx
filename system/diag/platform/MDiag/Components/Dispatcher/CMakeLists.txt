# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2019. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

set(SOFTWARE_COMPONENT_NAME Dispatcher)

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/${SOFTWARE_COMPONENT_NAME}.cpp
        ${CMAKE_CURRENT_LIST_DIR}/MsgHandler/DiagIncHandler.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/src/DiagUtilities.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/src/DiagLog.cpp
)

########   FINDING NEEDED PACKAGES BELOW  #######

# ARA::LOG
find_package(log-framework-if)

# ARA::EXEC
find_package(exm-executionclient-lib )

# ARA::PER
# find_package(per-lib )

# ARA::COM
find_package(com-communication-manager)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        # ${PER_LIB_LIBRARIES}
        ${DIAG_NV_FSI_SDK_LIBS}
        rbCommon
        rbDiag
        custDiag
)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
        # ${PER_LIB_INCLUDE_DIRS}
        ${exm-executionclient-lib_INCLUDE_DIRS}
)

########   FINDING NEEDED PACKAGES ABOVE  #######

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/inc
        ${CMAKE_CURRENT_LIST_DIR}/MsgHandler
        ${CMAKE_CURRENT_LIST_DIR}/../rbDiag/diagHandlers
)

set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6e_single_machine/executable/MDiag/Components/Dispacther_Component.arxml
    ${RB_CFG_PATH}/j6e_single_machine/executable/MDiag/Interfaces/Svi_Diag_DID.arxml

    ${RB_CFG_PATH}/j6e_single_machine/interfaces/einc_interface.arxml
)

include(vrteb_fs_cli)
set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME} svi_${SOFTWARE_COMPONENT_NAME}_proxy_lib)
vrteb_generate_comapi(
    SERVICE
        com.bosch.wave3.einc.eincinterface

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)

# #################################

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
)

#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
include (../../../utils.cmake)

add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${SOFTWARE_COMPONENT_NAME})

