aux_source_directory(. TEST_SRC_LIST)

include(${PROJ_ROOT}/cmake/AutoSar-Config.cmake)

# generate code

# Provide the software components as a static library. These also build the proxy skeletons.
list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/logServer_interface.arxml)
list(APPEND ARXML_FILES ${ARXML_EXECUTABLE_ROOT_PATH}/LogServer/Components/logserver_mgr.arxml)
list(APPEND ARXML_FILES ${ARXML_INTERFACE_ROOT_PATH}/shadow_mode_log.arxml)
list(APPEND ARXML_FILES ${ARXML_EXECUTABLE_ROOT_PATH}/LogServer/Components/logserver_shadow.arxml)

message(STATUS "-------------------vrteb_generate_comapi--------${ARACOM_IFGEN} ------------")

# for dlt log
include_directories(${VRTE_SDK_ROOT}/include/)
link_directories(${VRTE_SDK_ROOT}/lib/)

foreach (TEST_SRC ${TEST_SRC_LIST})
    STRING(REGEX REPLACE "^\\./|\\.c[a-zA-Z0-9_]*$" "" TEST_EXE_NAME ${TEST_SRC})
    message(STATUS "add test tool:${TEST_EXE_NAME}")
    message(STATUS "code:${TEST_SRC}")
    string(FIND ${TEST_EXE_NAME} "Skeleton" var)
    add_executable(${TEST_EXE_NAME} ${TEST_SRC})

    link_and_include_autosar(${TEST_EXE_NAME})
    link_and_include_utility(${TEST_EXE_NAME})

    target_link_libraries(${TEST_EXE_NAME} PUBLIC pthread )
    if (var LESS  0)
        message(STATUS "--->Client")
        generate_cpp_from_arxml_proxy(
                VERBOSE
                SOFTWARE_COMPONENT_NAME ${TEST_EXE_NAME}
                SERVICE shadow.mode.log.shadowmodelogtransfer
                SERVICE com.bosch.wave3.logserver.logserverinterface
                ARXML ${ARXML_FILES}
        )


    else()
        message(STATUS "--->Server")

        generate_cpp_from_arxml_skeleton(
                VERBOSE
                SOFTWARE_COMPONENT_NAME ${SOFTWARE_COMPONENT_NAME}
                SERVICE shadow.mode.log.shadowmodelogtransfer
                SERVICE com.bosch.wave3.logserver.logserverinterface
                ARXML ${ARXML_FILES}
        )

    endif()

    target_link_libraries(${TEST_EXE_NAME} PRIVATE rb-dlt)
    install(TARGETS ${TEST_EXE_NAME} ARCHIVE DESTINATION ${CMAKE_BINARY_DIR}/opt/app/)

endforeach (TEST_SRC ${TEST_SRC_LIST})
