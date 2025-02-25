cmake_minimum_required(VERSION 3.0.0)
project(e2einc VERSION 1.0.0)

# ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

# ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

# ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

add_library(e2einc OBJECT SHARED ${CMAKE_CURRENT_SOURCE_DIR}/E2E_P07.cpp
                                 ${CMAKE_CURRENT_SOURCE_DIR}/E2E_P04.cpp)
                              
message(status "========${CORE_TYPES_INCLUDE_DIR}")
target_include_directories(${PROJECT_NAME} 
                            PUBLIC
                                ${CORE_TYPES_INCLUDE_DIR}/vrte_crc
                                ${CORE_TYPES_INCLUDE_DIR}/vrte_crc_lib
                            PRIVATE 
                                ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} ${CMAKE_CURRENT_SOURCE_DIR})

#install the so
if(DEFINED WAVE3_VARIANT)

if(${WAVE3_VARIANT} STREQUAL "WAVE3.3_P") 
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_PRIMARY_PATH}/opt/app/inc/bin)
elseif(${WAVE3_VARIANT} STREQUAL "WAVE3.3_S") 
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/inc/bin)
elseif(${WAVE3_VARIANT} STREQUAL "WAVE3.2") 
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.2_PATH}/opt/app/inc/bin)
endif()

else()

install(TARGETS e2einc LIBRARY DESTINATION /opt/app/inc/bin)

endif()
