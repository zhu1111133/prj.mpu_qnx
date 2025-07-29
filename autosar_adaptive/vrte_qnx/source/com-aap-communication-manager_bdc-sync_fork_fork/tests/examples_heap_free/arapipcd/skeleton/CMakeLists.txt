# © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation

set(TARGET_NAME "com_example_arapipcd_skeleton")

add_executable(${TARGET_NAME}
    main.cpp
)

target_link_libraries(${TARGET_NAME}
    com_example_arapipcd_comapi
    ${HEAP_TRACER_LIB}
)

add_dependencies(com_example_arapipcd
    ${TARGET_NAME}
)

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT com_examples_heap_free
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL
)
