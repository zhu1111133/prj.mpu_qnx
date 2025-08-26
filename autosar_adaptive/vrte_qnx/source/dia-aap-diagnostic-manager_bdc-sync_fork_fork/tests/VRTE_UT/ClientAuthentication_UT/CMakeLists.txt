# @copyright 2023 ETAS GmbH. All rights reserved.

add_vrte_ut(ClientAuthentication_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mock_externals/bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/authentication_proxy.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/client_authentication.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/internal/ClientAuthenticationImpl.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ClientAuthentication_UT/ClientAuthentication_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ClientAuthentication_UT/mocks/ara/diag/client_authentication_handle.cpp"
    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ClientAuthentication_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/ClientAuthentication_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
)
