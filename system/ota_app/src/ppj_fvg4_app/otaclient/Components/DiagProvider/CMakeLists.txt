# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
string(REGEX REPLACE ".*/\(.*\)" "\\1" CURDIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SOFTWARE_COMPONENT_NAME ${CURDIR})

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
set(ARACOM_IFGEN "${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}")

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)
set_target_properties(${SOFTWARE_COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h ./../../../../../../security/ota_security/src/*.cpp ./../../../../../../security/ota_security/inc/*.hpp)

target_sources(${SOFTWARE_COMPONENT_NAME}
        PUBLIC
        ${COMPONENT_SRC_LIST}
        #${CMAKE_BINARY_DIR}/gen
        )
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ./../../../../../../security/ota_security/inc/)
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)

target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include)
#target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/install/usr/include)

target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include)
 
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include)
 


target_link_libraries(${SOFTWARE_COMPONENT_NAME} PUBLIC 
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libhsm_crypto.so.1
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libhb_crypto.so.1
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libteec.so
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libsecure_storage.so
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libalog.so
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libhsm_provider.so
       crypto
     )

#target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ../../../../../../security/ota_security/inc)

#target_link_libraries(${SOFTWARE_COMPONENT_NAME} PUBLIC 
#       ${J6B_SDK_PATH}/out/debug-qnx-64/build/boschadpter/packages/secmanager/secmanager_build/ota_security/libota_security.a
#     )     

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${SOFTWARE_COMPONENT_NAME})
link_and_include_poco(${SOFTWARE_COMPONENT_NAME})
link_and_include_utility(${SOFTWARE_COMPONENT_NAME})

########   generate C++ src files from ARXML files  ########

# Provide the software components as a static library. These also build the proxy skeletons.

#list(APPEND ARXML_FILES ${ARXML_EXECUTABLE_ROOT_PATH}/otaclient/Components/Diag_Component.arxml)
### generate C++ src files from ARXML files

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")