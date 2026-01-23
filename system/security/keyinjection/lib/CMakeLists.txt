cmake_minimum_required(VERSION 3.13)
set(EXE_LIB_NAME "keyinjection")
project(${EXE_LIB_NAME} LANGUAGES CXX)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)


add_library(${EXE_LIB_NAME} STATIC)
set_target_properties(${EXE_LIB_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp)
 
target_sources(${EXE_LIB_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

if(POLICY CMP0079)
  cmake_policy(SET CMP0079 NEW)
endif()
#target_link_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)

target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include)
#target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include)

target_include_directories(${EXE_LIB_NAME} 
        PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(${EXE_LIB_NAME} PUBLIC 
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libhsm_crypto.so.1
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libhb_crypto.so.1
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libteec.so
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libsecure_storage.so
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libalog.so
       ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libhsm_provider.so
       crypto
     )
  
install(
  TARGETS ${EXE_LIB_NAME}
   ARCHIVE DESTINATION ${INSTALL_PATH_LIB}
)











