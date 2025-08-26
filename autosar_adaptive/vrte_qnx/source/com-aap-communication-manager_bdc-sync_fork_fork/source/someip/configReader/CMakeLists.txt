
# First add a custom command
if(COM_USE_CUSTOM_DSL)
    add_custom_command(VERBATIM
        OUTPUT ${CMAKE_BINARY_DIR}/_gen/COMFlatBuffer/com_flatcfg_generated.h
        COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" ${arxml_inputs} flatc -cpp -scopedEnums --dslfile ${COM_DSL_DIR}/COM.ecucfgdsl -o ${CMAKE_BINARY_DIR}/_gen/COMFlatBuffer
        DEPENDS ${VRTE_FS_PROCESSOR_CLI_EXE} ${COM_DSL_DIR}/COM.ecucfgdsl
        COMMENT "Generating flatcfg header files"
    )
else()
    add_custom_command(VERBATIM
        OUTPUT ${CMAKE_BINARY_DIR}/_gen/COMFlatBuffer/com_flatcfg_generated.h
        COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" ${arxml_inputs} flatc -cpp -scopedEnums -o ${CMAKE_BINARY_DIR}/_gen/COMFlatBuffer
        DEPENDS ${VRTE_FS_PROCESSOR_CLI_EXE}
        COMMENT "Generating flatcfg header files"
        )
endif()

# Then add a custom target
add_custom_target(flatcfg_struct_files DEPENDS ${CMAKE_BINARY_DIR}/_gen/COMFlatBuffer/com_flatcfg_generated.h)

add_library(gateway_config OBJECT
    FlatCfgReader.cpp
)

target_link_libraries(gateway_config
    flatcfg-lib
    log-framework-if
    com-someip
)

add_dependencies(gateway_config flatcfg_struct_files)

target_include_directories(gateway_config
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_BINARY_DIR}/_gen/
    ${COM-SOMEIP_INCLUDE_DIRS}
)

# Install DSL files
install(
    FILES "${CMAKE_CURRENT_SOURCE_DIR}/dsl/ar_21_11/COM.ecucfgdsl"
    DESTINATION "studioartifacts/dsls"
    COMPONENT lib.dev
)
