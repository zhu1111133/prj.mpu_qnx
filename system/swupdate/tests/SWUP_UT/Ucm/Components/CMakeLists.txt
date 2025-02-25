# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
aux_source_directory(. TEST_SRC_LIST)
set(SOFTWARE_COMPONENT_NAME "Ucm_UT")

include_directories(${POCO_INC_PATH})
include_directories(${PROJ_ROOT}/src/app/Ucm/Common/)

set(COMPONENT_LIST PkgFunctionManager)

foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(${PROJ_ROOT}/src/app/Ucm/Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS ${PROJ_ROOT}/src/app/Ucm/Components/${COMPONENT})
    add_subdirectory(${PROJ_ROOT}/src/app/Ucm/Components/${COMPONENT} ${COMPONENT})
endforeach ()

########   FINDING NEEDED PACKAGES BELOW  #######

########   FINDING NEEDED PACKAGES ABOVE  #######

########   generate C++ src files from ARXML files  ########

foreach (TEST_SRC ${TEST_SRC_LIST})
    STRING(REGEX REPLACE "^\\./|\\.c[a-zA-Z0-9_]*$" "" TEST_EXE_NAME ${TEST_SRC})
    message(STATUS "add test tool:${TEST_EXE_NAME}")
    message(STATUS "code:${TEST_SRC}")
    message(STATUS "lib:${LIB_SRC_LIST}")
    message(STATUS "inc:${POCO_INC_PATH}")
    add_executable(${TEST_EXE_NAME} ${TEST_SRC} ${LIB_SRC_LIST})

    if (LINUX_X86_64)
        target_link_libraries(${TEST_EXE_NAME} PUBLIC ${COMPONENT_LIST} ${POCO_LIB_LIST} gtest gtest_main pthread)
    else (LINUX_X86_64)
        target_link_libraries(${TEST_EXE_NAME} PUBLIC
                ${COMPONENT_LIST}
                ${POCO_LIB_LIST}
                GTest::gtest_main
                GTest::gmock_main
                regex
                ${TAR_LIB_LIST}
                )
        target_include_directories(${TEST_EXE_NAME}
                PUBLIC
                ${CMAKE_CURRENT_LIST_DIR}/inc
                ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
                ${com-communication-manager_INCLUDE_DIRS}
                ${ucm-pkgmanager-ara_INCLUDE_DIRS}
                ${exm-executionclient_INCLUDE_DIRS}
                ${ARACOM_IFGEN}
                ${POCO_INC_PATH}
                )
        target_link_libraries(${TEST_EXE_NAME}
                PRIVATE
                # ${SOFTWARE_COMPONENT_NAME}_proxy_lib
                ${AP_LIB_LIST}
                )
    endif (LINUX_X86_64)
    install(TARGETS ${TEST_EXE_NAME} RUNTIME DESTINATION ${UT_DIR}/swupdate)

    install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
	    DESTINATION ${UT_DIR}/swupdate/
        FILES_MATCHING
        PATTERN "*.csmes"
       )

endforeach (TEST_SRC ${TEST_SRC_LIST})
