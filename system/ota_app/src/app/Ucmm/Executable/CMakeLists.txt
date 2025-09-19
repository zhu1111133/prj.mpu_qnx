cmake_minimum_required(VERSION 3.13)
set(EXE_APP_NAME "Exe_VpkgManager")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

find_package(exm-executionclient-lib REQUIRED)

################################################################################
## Create the ucmm executable
################################################################################
file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h)

add_executable(${PROJECT_NAME} 
    ${COMPONENT_SRC_LIST}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    $<$<PLATFORM_ID:Linux>:rt> 
     $<$<PLATFORM_ID:Linux>:pthread>
)


install(TARGETS ${PROJECT_NAME} 
    DESTINATION /${INSTALL_PATH}/opt/app/ota_app/vpkg_manager/bin
    COMPONENT ${PROJECT_NAME}  
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)