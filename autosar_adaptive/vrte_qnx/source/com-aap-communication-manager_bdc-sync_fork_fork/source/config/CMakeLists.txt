
add_library(com_config OBJECT
    ClientFlatConfig.cpp
)

target_include_directories(com_config
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_BINARY_DIR}/_gen/
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(com_config
    PUBLIC
        ara_com
        flatcfg-lib
)

add_custom_command(VERBATIM
    OUTPUT ${CMAKE_BINARY_DIR}/_gen/COMClientFlatBuffer/comclient_flatcfg_generated.h
    COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" flatc -cpp -scopedEnums --dslfile "${CMAKE_CURRENT_SOURCE_DIR}/dsl/COMCLIENT.ecucfgdsl" -o ${CMAKE_BINARY_DIR}/_gen/COMClientFlatBuffer
    DEPENDS ${VRTE_FS_PROCESSOR_CLI_EXE} ${CMAKE_CURRENT_SOURCE_DIR}/dsl/COMCLIENT.ecucfgdsl
    COMMENT "Generating com client flatcfg header files"
    )

add_custom_target(com_client_flatcfg_files DEPENDS ${CMAKE_BINARY_DIR}/_gen/COMClientFlatBuffer/comclient_flatcfg_generated.h)

add_dependencies(com_config com_client_flatcfg_files)

# Header file installation TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)

# Install Client DSL files
install(
    FILES "${CMAKE_CURRENT_SOURCE_DIR}/dsl/COMCLIENT.ecucfgdsl"
    DESTINATION "studioartifacts/dsls"
    COMPONENT lib.dev
)

install(DIRECTORY ${CMAKE_BINARY_DIR}/_gen/COMClientFlatBuffer DESTINATION include/com COMPONENT lib.dev)
