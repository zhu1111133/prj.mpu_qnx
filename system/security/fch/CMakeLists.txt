# cmake_minimum_required(VERSION 3.13)

# set(COMPONENT_NAME "fchsec_app")
# set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
# set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# project(${COMPONENT_NAME} LANGUAGES CXX)

# message(STATUS "########################################################################")
# message(STATUS "#          Building FCH Certificate Verification Library              #")
# message(STATUS "########################################################################")

# # Detect cross-compilation
# if(CMAKE_CROSSCOMPILING)
#     message(STATUS "Cross-compiling detected: ${CMAKE_SYSTEM_NAME} ${CMAKE_SYSTEM_PROCESSOR}")
# else()
#     message(WARNING "Native build detected - HSM libraries will not link on x86_64")
# endif()

# # Get SDK path from environment or use relative path
# set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
# if(NOT ROOT_PROJECT_PATH)
#     # Fallback: relative path from prj.mpu_qnx/system/security/fch to chipcode
#     set(ROOT_PROJECT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../..")
# endif()
# set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

# message(STATUS "ROOT_PROJECT_PATH: ${ROOT_PROJECT_PATH}")
# message(STATUS "J6B_SDK_PATH: ${J6B_SDK_PATH}")
# message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
# message(STATUS "CMAKE_C_COMPILER: ${CMAKE_C_COMPILER}")
# message(STATUS "CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")

# # Build as a shared library (like rbdysecurity reference)
# add_library(${COMPONENT_NAME} SHARED)
# set_target_properties(${COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

# # Collect source files
# file(GLOB COMPONENT_SRC_LIST 
#     ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp 
#     ${CMAKE_CURRENT_SOURCE_DIR}/inc/*.h
#     ${CMAKE_CURRENT_SOURCE_DIR}/inc/*.hpp
# )

# target_sources(${COMPONENT_NAME}
#     PRIVATE
#         ${COMPONENT_SRC_LIST}
# )

# # Include directories (public for headers, private for dependencies)
# target_include_directories(${COMPONENT_NAME} 
#     PUBLIC 
#         ${CMAKE_CURRENT_SOURCE_DIR}/inc
# )

# # HSM include paths (following keyinjection reference)
# target_include_directories(${COMPONENT_NAME} PUBLIC 
#     ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/
#     ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/
#     ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
#     ${J6B_SDK_PATH}/hbre/secure_storage/include/
#     ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include
#     ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include
# )

# # OpenSSL include paths from QNX target (not host system)
# if(EXISTS "${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/openssl")
#     target_include_directories(${COMPONENT_NAME} PRIVATE
#         ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include
#     )
# endif()

# # Enable HSM verification by default (production requirement)
# target_compile_definitions(${COMPONENT_NAME} PRIVATE USE_HSM_VERIFICATION)

# # Define HSM library paths (these only exist on QNX target platform)
# set(HSM_LIB_PATH_1 "${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib")
# set(HSM_LIB_PATH_2 "${J6B_SDK_PATH}/install/aarch64le/lib")

# # Find HSM libraries (will be skipped if not found - for development builds)
# set(HSM_LIBRARIES "")

# # Try primary path first
# foreach(LIB_NAME hsm_crypto.so.1 teec.so secure_storage.so alog.so)
#     if(EXISTS "${HSM_LIB_PATH_1}/lib${LIB_NAME}")
#         list(APPEND HSM_LIBRARIES "${HSM_LIB_PATH_1}/lib${LIB_NAME}")
#     endif()
# endforeach()

# # Try alternative path if primary not found
# if(NOT HSM_LIBRARIES)
#     foreach(LIB_NAME hsm_crypto.so hb_crypto.so teec.so secure_storage.so alog.so)
#         if(EXISTS "${HSM_LIB_PATH_2}/lib${LIB_NAME}")
#             list(APPEND HSM_LIBRARIES "${HSM_LIB_PATH_2}/lib${LIB_NAME}")
#         endif()
#     endforeach()
# endif()

# # Link HSM libraries if found (for target platform builds)
# if(HSM_LIBRARIES)
#     message(STATUS "Found HSM libraries: ${HSM_LIBRARIES}")
#     target_link_libraries(${COMPONENT_NAME} PUBLIC ${HSM_LIBRARIES})
# else()
#     message(WARNING "HSM libraries not found - building source only (linking will fail on x86_64)")
#     message(WARNING "This is expected for development builds. Full build requires QNX aarch64 target.")
# endif()

# # Link OpenSSL from target platform (not host system find_package)
# # Use libraries from J6B SDK deploy directory
# if(EXISTS "${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs/lib/libcrypto.so")
#     target_link_libraries(${COMPONENT_NAME} PUBLIC 
#         ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs/lib/libcrypto.so
#         ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs/lib/libssl.so
#     )
#     message(STATUS "Using QNX target OpenSSL from deploy directory")
# elseif(EXISTS "${J6B_SDK_PATH}/install/aarch64le/lib/libcrypto.so")
#     target_link_libraries(${COMPONENT_NAME} PUBLIC 
#         ${J6B_SDK_PATH}/install/aarch64le/lib/libcrypto.so
#         ${J6B_SDK_PATH}/install/aarch64le/lib/libssl.so
#     )
#     message(STATUS "Using QNX target OpenSSL from install directory")
# else()
#     # Fallback: let linker find it (for development builds)
#     target_link_libraries(${COMPONENT_NAME} PUBLIC crypto ssl)
#     message(WARNING "OpenSSL path not found, using linker search")
# endif()

# # Set C++ standard and library properties
# set_target_properties(${COMPONENT_NAME}
#     PROPERTIES
#         CXX_STANDARD 14
#         CXX_STANDARD_REQUIRED ON
#         VERSION 1.0.0
#         SOVERSION 1
# )

# # Security hardening flags (from secmanager reference)
# target_compile_options(${COMPONENT_NAME} PRIVATE
#     -D_FORTIFY_SOURCE=2
#     -O2
#     -Wl,-z,defs
# )

# # Install library and headers
# set(INSTALL_PATH_LIB "lib")
# set(INSTALL_PATH_INCLUDE "include/fch")

# install(TARGETS ${COMPONENT_NAME}
#     LIBRARY DESTINATION ${INSTALL_PATH_LIB}
#     ARCHIVE DESTINATION ${INSTALL_PATH_LIB}
# )

# install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/inc/
#     DESTINATION ${INSTALL_PATH_INCLUDE}
#     FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
# )

# # Optional: Build test executable
# option(BUILD_FCH_TEST "Build FCH certificate verification test" OFF)
# if(BUILD_FCH_TEST)
#     add_executable(fch_cert_verify_test
#         ${CMAKE_CURRENT_SOURCE_DIR}/src/fch_cert_verify.cpp
#     )
    
#     target_compile_definitions(fch_cert_verify_test PRIVATE 
#         TEST_FCH_CERT_VERIFY
#         USE_HSM_VERIFICATION
#     )
    
#     target_include_directories(fch_cert_verify_test PRIVATE
#         ${CMAKE_CURRENT_SOURCE_DIR}/inc
#         ${J6B_SDK_PATH}/hbre/secure_storage/include/
#         ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include
#         ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include
#     )
    
#     target_link_libraries(fch_cert_verify_test PRIVATE
#         ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libhsm_crypto.so.1
#         ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libteec.so
#         ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libsecure_storage.so
#         ${J6B_SDK_PATH}/tools/sdk_package_generate/package_sdk_debug/target/deploy/rootfs/lib/libalog.so
#         crypto
#         ssl
#     )
    
#     install(TARGETS fch_cert_verify_test
#         DESTINATION bin
#     )
    
#     message(STATUS "FCH test executable will be built")
# endif()

# message(STATUS "FCH Certificate Verification Library configured successfully")
message(STATUS "########################################################################")
message(STATUS "#          This project for FCH Security Application                  # ")
message(STATUS "########################################################################")

cmake_minimum_required(VERSION 3.13)
project(fchsec LANGUAGES CXX)
set(COMPONENT_NAME fchsec_app)

# Build the shared library
add_subdirectory(lib)

# Optional: Build test executable if BUILD_FCH_TEST is enabled
if(BUILD_FCH_TEST)
    message(STATUS "Building FCH test executable (BUILD_FCH_TEST=ON)")
    add_subdirectory(test)
else()
    message(STATUS "Skipping FCH test executable (BUILD_FCH_TEST=OFF)")
endif()


