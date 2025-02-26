# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

set(TARGET_NAME "com_example_ipc_skeleton")

add_executable(${TARGET_NAME}
    main.cpp
)

target_link_libraries(${TARGET_NAME}
    com_example_ipc_comapi
)

add_dependencies(com_example_ipc
    ${TARGET_NAME}
)

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT com_example_ipc
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL
)
