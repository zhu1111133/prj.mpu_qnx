# @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

set(TARGET_NAME "e2e_example_skeleton")

add_executable(${TARGET_NAME}
    main.cpp
)

target_link_libraries(${TARGET_NAME}
    com_example_e2e_comapi
    ${HEAP_TRACER_LIB}
)

add_dependencies(com_example_e2e
    ${TARGET_NAME}
)

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    COMPONENT com_examples_heap_free
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL
)
