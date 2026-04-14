# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
set(SOFTWARE_COMPONENT_NAME "secure_verification_test")
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
set(TARGET_NAME ${SOFTWARE_COMPONENT_NAME})

include_directories(${PROJECT_BINARY_DIR}/inc/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc/)

add_executable(${TARGET_NAME} secure_verification_test.cpp)
target_compile_options(${TARGET_NAME} PUBLIC -Wall -Wextra)

message(STATUS ${COMPONENT_LIST})
add_dependencies(${TARGET_NAME} ${COMPONENT_LIST} )

target_link_libraries(${TARGET_NAME} PRIVATE ${COMPONENT_LIST})

target_compile_definitions(${TARGET_NAME} PRIVATE ${COMPILE_DEFINITIONS})
message(STATUS "COMPILE_OPTIONS_DEFAULT=${COMPILE_OPTIONS_DEFAULT}")
target_compile_options(${TARGET_NAME} PRIVATE ${COMPILE_OPTIONS_DEFAULT})

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${TARGET_NAME})
link_and_include_poco(${TARGET_NAME})
link_and_include_utility(${TARGET_NAME})


target_include_directories(${TARGET_NAME} PRIVATE "${CMAKE_BINARY_DIR}/gen/")


########   FINDING NEEDED PACKAGES ABOVE  #######

if (ENABLE_QNX)
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            c socket
    )
else(ENABLE_QNX)
    target_link_libraries(${TARGET_NAME}
            PRIVATE
            pthread
    )
endif(ENABLE_QNX)

install(TARGETS ${TARGET_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

#install the binary
if (NOT ENABLE_BUILD_IN_PROJ)
    vrteb_strip_debug(TARGET_NAME ${TARGET_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/ota_app/ota_client/bin/)
endif (NOT ENABLE_BUILD_IN_PROJ)

