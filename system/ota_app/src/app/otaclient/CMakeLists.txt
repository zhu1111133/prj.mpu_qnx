# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

project(otaclient)
set(PROJECT_VERSION 0.0.1)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Common/)


set(COMPONENT_LIST DiagProvider FunctionManager BootChainProvider
#DaProvider StmRequester UcmmRequester VariantRequester VehicleDataRequester VdaRequester VsmRequester DiagRequester DiagProvider SecurityRequester
)

foreach (COMPONENT ${COMPONENT_LIST})
    include_directories(Components/${COMPONENT}/inc/)
endforeach ()

foreach (COMPONENT ${COMPONENT_LIST})
    message(STATUS Components/${COMPONENT})
    add_subdirectory(Components/${COMPONENT})
endforeach ()

include(vrteb_fs_cli)
set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6b_single_machine/executable/ota_app/ota_client/SWComponet.arxml
    ${RB_CFG_PATH}/j6b_single_machine/executable/ota_app/ota_client/Description.arxml
    # someip interfaces
    #${ROOT_PROJECT_PATH}/com/vrte/interfaces/DiagApp_interface.arxml
)

file(COPY ${ARXML_FILES} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/arxml)

execute_process(COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_CURRENT_BINARY_DIR}/arxml -fp **.arxml diagen -ftl ${VRTE_SDK_ROOT}/studioartifacts/ftls -o ${CMAKE_BINARY_DIR}/gen)


add_custom_target(generate_sources ALL
	COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_CURRENT_BINARY_DIR}/arxml -fp **.arxml diagen -ftl ${VRTE_SDK_ROOT}/studioartifacts/ftls -o ${CMAKE_BINARY_DIR}/gen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Generating source files from ARXML"
)
add_subdirectory(Executable)


