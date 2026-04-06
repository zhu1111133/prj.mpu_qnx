cmake_minimum_required(VERSION 3.13)
set(EXE_LIB_NAME "fchsec")
project(${EXE_LIB_NAME} LANGUAGES CXX)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)


add_library(${EXE_LIB_NAME} SHARED)
set_target_properties(${EXE_LIB_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ../src/*.cpp ../inc/*.h ../inc/*.hpp)

# Ensure all FCH security source files are included
list(APPEND COMPONENT_SRC_LIST
  ${CMAKE_CURRENT_SOURCE_DIR}/../src/fch_ecdh_keygen.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../inc/fch_ecdh_keygen.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../src/fch_uid.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../inc/fch_uid.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../src/fch_sensor_ecdh_pubkey.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../inc/fch_sensor_ecdh_pubkey.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../src/fch_ssk.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../inc/fch_ssk.hpp
)
 
target_sources(${EXE_LIB_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

if(POLICY CMP0079)
  cmake_policy(SET CMP0079 NEW)
endif()

# .so files in install/aarch64le/lib are symlinks to real .so.1 ELF binaries.
set(_FCH_LIB_DIR "${J6B_SDK_PATH}/install/aarch64le/lib")

target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)

target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/external/optee_client/public)
# hb_crypto.h: provides hb_get_hwrng() hardware TRNG used by fch_nonce_iv.cpp
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/libhb_crypto/include)

target_include_directories(${EXE_LIB_NAME} 
        PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/../inc
)

# Link against versioned .so.1 files — unversioned .so stubs in the SDK are empty.
target_link_directories(${EXE_LIB_NAME} PUBLIC ${_FCH_LIB_DIR})
target_link_libraries(${EXE_LIB_NAME} PUBLIC
       hsm_crypto
       teec
       secure_storage
       alog
       hb_crypto
       ${J6B_SDK_PATH}/hbre/secure_storage/lib/libcrypto.so
     )

# Propagate BUILD_FCH_TEST into source as a preprocessor define.
# When ON: key print helpers are compiled and both pub/priv keys are logged.
# When OFF (default/production): all diagnostic prints are excluded.
if(BUILD_FCH_TEST)
  target_compile_definitions(${EXE_LIB_NAME} PRIVATE BUILD_FCH_TEST)
  message(STATUS ">>>> FCH: BUILD_FCH_TEST=ON — key diagnostics enabled in library")
else()
  message(STATUS ">>>> FCH: BUILD_FCH_TEST=OFF — no key print in production build")
endif()
  
install(
  TARGETS ${EXE_LIB_NAME}
   LIBRARY DESTINATION lib
   ARCHIVE DESTINATION lib
)