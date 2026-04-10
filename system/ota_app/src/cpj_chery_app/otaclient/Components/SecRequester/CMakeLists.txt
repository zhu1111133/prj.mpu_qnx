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

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h)

target_sources(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${SOFTWARE_COMPONENT_NAME})
link_and_include_poco(${SOFTWARE_COMPONENT_NAME})
link_and_include_utility(${SOFTWARE_COMPONENT_NAME})

########   FINDING NEEDED PACKAGES ABOVE  #######

########   generate C++ src files from ARXML files  ########

# Provide the software components as a static library. These also build the proxy skeletons.
# list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/stm-aap-state-manager-triggerinout_sysmoderequest.arxml)
# list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/stm-aap-state-manager-provided-port-triggerout_ecustatenotifier.arxml)
# list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/stm-aap-state-manager-triggerout_ecustatenotifier.arxml)
# list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/stm-aap-state-manager-triggerout_ecustatenotifier_datatypes.arxml)
# list(APPEND ARXML_FILES ${ARXML_EXECUTABLE_ROOT_PATH}/otaclient/Components/Stm_Component.arxml)
# list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/stm-aap-state-manager-triggerin_custom_reset_request.arxml)
# list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/stm-aap-state-manager-triggerin_custom_reset_request_datatypes.arxml)

### generate C++ src files from ARXML files

# generate_cpp_from_arxml_proxy(
#         VERBOSE
#         SOFTWARE_COMPONENT_NAME ${SOFTWARE_COMPONENT_NAME}
#         SERVICE
#         ara.sm.sysmode_request.triggerinout_sysmoderequest
#         ara.sm.triggerin_custom_reset_request
#         ara.sm.triggerout_ecustatenotifier

#         ARXML ${ARXML_FILES}
# )

target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)

target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include)

target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include)

target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include)



target_link_libraries(${SOFTWARE_COMPONENT_NAME} PUBLIC 
       ${J6B_SDK_PATH}/install/aarch64le/lib/libhsm_crypto.so
       ${J6B_SDK_PATH}/install/aarch64le/lib/libhb_crypto.so
       ${J6B_SDK_PATH}/install/aarch64le/lib/libteec.so
       ${J6B_SDK_PATH}/install/aarch64le/lib/libsecure_storage.so
       ${J6B_SDK_PATH}/install/aarch64le/lib/libalog.so
       crypto
     )

set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc")
set(PUB_KEY_FILE "${CMAKE_CURRENT_SOURCE_DIR}/key/rsa_pubkey_test.pem")

add_custom_target(
    copy_pub_key_file ALL
    COMMAND ${CMAKE_COMMAND} -E copy ${PUB_KEY_FILE} ${QNX_INSTALL_PATH}/rsa_pubkey.pem
    COMMENT "Copying rsa_pubkey.pem to ${QNX_INSTALL_PATH}/rsa_pubkey.pem"
)

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")