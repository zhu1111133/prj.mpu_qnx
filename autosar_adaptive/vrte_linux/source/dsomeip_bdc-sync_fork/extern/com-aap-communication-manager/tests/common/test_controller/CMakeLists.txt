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

set(TEST_CONTROLLER_SOMEIP_INTERFACE_DEPLOYMENT 
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_SomeIpProvidedServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_SomeIpRequiredServiceInstance.arxml
    ${CMAKE_SOURCE_DIR}/tests/common/test_controller/arxml/ServiceDeployment/TestController_ServiceInterfaceDeployment.arxml
    CACHE STRING "")
