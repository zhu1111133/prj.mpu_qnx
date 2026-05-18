cmake_minimum_required(VERSION 3.12)
project(SECMANAGER)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})

message("CCache fix - clear CMAKE_DEPFILE_FLAGS_C (original value: ${CMAKE_DEPFILE_FLAGS_C})")
set(CMAKE_DEPFILE_FLAGS_C "")
message("CCache fix - clear CMAKE_DEPFILE_FLAGS_C (original value: ${CMAKE_DEPFILE_FLAGS_CXX})")
set(CMAKE_DEPFILE_FLAGS_CXX "")

message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>>              PROJECT: ${PROJECT_NAME}")
message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>> CMAKE_C_COMPILER:   ${CMAKE_C_COMPILER}")
message(STATUS ">>>> CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")
message(STATUS ">>>> CMAKE_AR:           ${CMAKE_AR}")
message(STATUS ">>>> CMAKE_RANLIB:       ${CMAKE_RANLIB}")
message(STATUS ">>>> CMAKE_LINKER:       ${CMAKE_LINKER}")
message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>> CMAKE_MINIMUM_REQUIRED_VERSION:    ${CMAKE_MINIMUM_REQUIRED_VERSION}")
message(STATUS ">>>> CMAKE_VERSION:                     ${CMAKE_VERSION}")
message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>>                                           ")


set(DEBUG_SYMBOLS_POSTFIX "")
set(STRIPPED_TARGET_POSTFIX "")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wl,-z,defs)
add_compile_options(-D_FORTIFY_SOURCE=2 -O2)

set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(RB_CFG_PATH "$ENV{RB_CFG_PATH}")
set(RB_INSTALL_PATH "$ENV{RB_INSTALL_PATH}")
set(CUSTOMER_VARIANT "$ENV{RB_CUSTOMER_NAME}")

set(INSTALL_PATH ".")

message(STATUS ">>>> INSTALL_PATH:                     ${INSTALL_PATH}")
message(STATUS ">>>> CUSTOMER_VARIANT:                 ${CUSTOMER_VARIANT}")

# Get BUILD_FCH_TEST from environment.
if(DEFINED ENV{BUILD_FCH_TEST})
    set(BUILD_FCH_TEST $ENV{BUILD_FCH_TEST} CACHE BOOL "Build FCH test executable")
    message(STATUS ">>>> BUILD_FCH_TEST:                   ${BUILD_FCH_TEST} (from environment)")
else()
    set(BUILD_FCH_TEST OFF CACHE BOOL "Build FCH test executable")
    message(STATUS ">>>> BUILD_FCH_TEST:                   ${BUILD_FCH_TEST} (default: library only)")
endif()

# Add firewall subdirectory - customer variation handled in security firewall CMakeLists.txt
add_subdirectory(${ROOT_PROJECT_PATH}/system/security/firewall SecurityFirewall_Cfg)

# Add FCH (Front Camera Head) security
add_subdirectory(${ROOT_PROJECT_PATH}/system/security/fch fchsec_app)

add_subdirectory(${ROOT_PROJECT_PATH}/system/security/keyinjection keyinjectionapp)
add_subdirectory(${ROOT_PROJECT_PATH}/system/security/qtd security_qtdPubKey)
