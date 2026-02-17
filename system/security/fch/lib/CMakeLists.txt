cmake_minimum_required(VERSION 3.13)
set(EXE_LIB_NAME "fchsec_app")
project(${EXE_LIB_NAME} LANGUAGES CXX)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)


add_library(${EXE_LIB_NAME} SHARED)
set_target_properties(${EXE_LIB_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ../src/*.cpp ../inc/*.h ../inc/*.hpp)

# Ensure new ECDH keygen files are included
list(APPEND COMPONENT_SRC_LIST
  ${CMAKE_CURRENT_SOURCE_DIR}/../src/fch_ecdh_keygen.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../inc/fch_ecdh_keygen.hpp
)
 
target_sources(${EXE_LIB_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

if(POLICY CMP0079)
  cmake_policy(SET CMP0079 NEW)
endif()

# Add library search directories for HSM dependencies
target_link_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib)

target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)

target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include)
target_include_directories(${EXE_LIB_NAME} PUBLIC ${J6B_SDK_PATH}/external/optee_client/public)

target_include_directories(${EXE_LIB_NAME} 
        PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/../inc
)

# Link libraries by name (CMake will find them in the link directories)
# Required for ECDSA P-256 verification with OmniVision certificates
target_link_libraries(${EXE_LIB_NAME} PUBLIC 
       hsm_crypto
       teec
       secure_storage
       alog
       crypto
     )
  
install(
  TARGETS ${EXE_LIB_NAME}
   LIBRARY DESTINATION lib
   ARCHIVE DESTINATION lib
)