# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2019. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------
set(SOFTWARE_COMPONENT_NAME rbDiag)

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/${SOFTWARE_COMPONENT_NAME}.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagSysInfoHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagMcuHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagEthernetHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagLCMHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagLogHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagSecurityHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagCameraHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagThermalHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagPDCameraHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagDVHandlers.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/src/DiagUtilities.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/src/DiagLog.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers/DiagBspHandlers.cpp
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
        rbCommon
        Dispatcher
        ${HR_SDK_LIBS}
)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${CMAKE_CURRENT_LIST_DIR}/diagHandlers
        ${CMAKE_CURRENT_LIST_DIR}/../Dispatcher/inc
        ${CMAKE_CURRENT_LIST_DIR}/../Dispatcher/MsgHandler
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/inc
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/rbCommon/inc
        ${CMAKE_BINARY_DIR}/gen/rbCommon
        ${HR_PLATFORM_DIR}
)

#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
include (../../../utils.cmake)

add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${SOFTWARE_COMPONENT_NAME})