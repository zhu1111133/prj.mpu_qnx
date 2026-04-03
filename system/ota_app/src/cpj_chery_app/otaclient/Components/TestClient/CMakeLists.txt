string(REGEX REPLACE ".*/\(.*\)" "\\1" CURDIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SOFTWARE_COMPONENT_NAME "SecRequesterTestClient")

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")

add_executable(${SOFTWARE_COMPONENT_NAME})

file(GLOB COMPONENT_SRC_LIST
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
    ${COMPONENT_SRC_LIST}
)

########   FINDING NEEDED PACKAGES BELOW  #######
link_and_include_autosar(${SOFTWARE_COMPONENT_NAME})
link_and_include_poco(${SOFTWARE_COMPONENT_NAME})
link_and_include_utility(${SOFTWARE_COMPONENT_NAME})
########   FINDING NEEDED PACKAGES ABOVE  #######

target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../Components/SecRequester/inc/
    ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
    ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include
    ${J6B_SDK_PATH}/install/usr/include
    ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include
    # add keyinjection
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../../../../security/keyinjection/lib/inc/
    ${J6B_SDK_PATH}/hbre/libipc/libipcfhal/include
    ${J6B_SDK_PATH}/hbre/secure_storage/include/
)

target_link_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC
    ${J6B_SDK_PATH}/out/debug-qnx-64/build/boschadpter/packages/secmanager/_bin_qnx8_aarch64/lib
)

target_link_libraries(${SOFTWARE_COMPONENT_NAME} PUBLIC
    SecRequester
    keyinjection                                              
    ${J6B_SDK_PATH}/install/aarch64le/lib/libhsm_crypto.so
    ${J6B_SDK_PATH}/install/aarch64le/lib/libhb_crypto.so
    ${J6B_SDK_PATH}/install/aarch64le/lib/libteec.so
    ${J6B_SDK_PATH}/install/aarch64le/lib/libsecure_storage.so
    ${J6B_SDK_PATH}/install/aarch64le/lib/libalog.so
    ${J6B_SDK_PATH}/install/aarch64le/lib/libhbipcfhal.so
    ${J6B_SDK_PATH}/install/aarch64le/lib/libjsoncpp.so
    crypto
    socket
    FunctionManager
)

install(TARGETS ${SOFTWARE_COMPONENT_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

if (NOT ENABLE_BUILD_IN_PROJ)
    vrteb_strip_debug(TARGET_NAME ${SOFTWARE_COMPONENT_NAME} 
        INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/ota_app/ota_client/bin/)
endif (NOT ENABLE_BUILD_IN_PROJ)

install(FILES
    # ${CMAKE_CURRENT_SOURCE_DIR}/test_data/cert
    # ${CMAKE_CURRENT_SOURCE_DIR}/test_data/update.zip
    DESTINATION ${INSTALL_PATH}/opt/app/ota_app/ota_client/bin/
)
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")