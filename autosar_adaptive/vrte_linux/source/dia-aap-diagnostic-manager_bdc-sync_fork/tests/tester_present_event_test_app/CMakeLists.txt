# Copyright (c) 2023 ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

add_executable(TesterPresentEventTestApp
    "TesterPresentEventTestApp.h"
    "TesterPresentEventTestApp.cpp"
    "main.cpp"
)

add_vrte_comapi_library("TesterPresentEventTestApp_comapi"
    PROXIES
        "ara/diag/internal/testerpresenteventinterface"
    ARXMLS
        ${DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_GENERIC_COMPONENTS_ARXMLS}
)

target_link_libraries(TesterPresentEventTestApp
    PRIVATE
    TesterPresentEventTestApp_comapi
    ${com-communication-manager_LIBRARIES}
    ${CORE_TYPES_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    "$<$<PLATFORM_ID:QNX>:socket>"
    Threads::Threads)

install(
    TARGETS TesterPresentEventTestApp
    RUNTIME
        DESTINATION share/test
        COMPONENT bintest
)
