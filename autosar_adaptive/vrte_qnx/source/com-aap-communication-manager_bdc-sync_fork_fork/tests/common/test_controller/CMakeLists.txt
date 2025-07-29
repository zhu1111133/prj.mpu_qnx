# @copyright : 2022 Robert Bosch GmbH. All rights reserved.


add_library(bt_test_controller INTERFACE)

target_include_directories(bt_test_controller
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# These variables are used in the Helper.cmake macros to expand the generator variables.
set(TEST_CONTROLLER_INTERFACE 
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceInterfaceDesign/TestController_ServiceInterface.arxml
    CACHE STRING "")

set(TEST_CONTROLLER_FS2_SOMEIP_INTERFACE_DEPLOYMENT 
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_FS2_SomeIpProvidedServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_FS2_SomeIpRequiredServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_ServiceInterfaceDeployment.arxml
    CACHE STRING "")

set(TEST_CONTROLLER_FS1_SOMEIP_INTERFACE_DEPLOYMENT 
        ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_FS1_SomeIpProvidedServiceInstance.arxml
        ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_FS1_SomeIpRequiredServiceInstance.arxml
        ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_ServiceInterfaceDeployment.arxml
        CACHE STRING "")

set(TEST_CONTROLLER2_SOMEIP_INTERFACE_DEPLOYMENT 
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController2_FS1_SomeIpProvidedServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController2_FS1_SomeIpRequiredServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_ServiceInterfaceDeployment.arxml
    CACHE STRING "")

set(TEST_CONTROLLER_IPC_INTERFACE_DEPLOYMENT 
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_IPC_ProvidedServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_IPC_RequiredServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_IPC_ServiceInterfaceDeployment.arxml
    CACHE STRING "")

set(TEST_CONTROLLER2_IPC_INTERFACE_DEPLOYMENT 
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController2_IPC_ProvidedServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController2_IPC_RequiredServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_IPC_ServiceInterfaceDeployment.arxml
    CACHE STRING "")
