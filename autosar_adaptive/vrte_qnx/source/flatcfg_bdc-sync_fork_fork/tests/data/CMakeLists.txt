# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# Note:
# We need to copy data into test kind directories because VRTE_{kind} is copied
# to /opt/vrte so it must be the top level directory.

# helper note for people looking in build dir (binary dir)
file(
    WRITE "${CMAKE_CURRENT_BINARY_DIR}/data_files_are_in_test_specific_dirs.txt"
    "The files that would be here are in VRTE_{kind} directories because VRTE_{kind}"
    " is copied to /opt/vrte so it must be the top level directory."
)

set(kinds "bt;ct;ut")
foreach(kind IN LISTS kinds)

    # get directory from kind
    string(TOUPPER "${kind}" kind_dir)
    if(kind_dir STREQUAL "CT")
        set(kind_dir "SCT")
    endif()
    set(kind_dir "VRTE_${kind_dir}")

    # ensure that data is available for all tests at runtime in binary dir
    file(
        COPY "${CMAKE_CURRENT_LIST_DIR}/output"
        DESTINATION "${PROJECT_BINARY_DIR}/${kind_dir}/data"
    )

    # ensure that data is available for installed tests (all)
    install(
        DIRECTORY "${PROJECT_BINARY_DIR}/${kind_dir}/data"
        DESTINATION "${CMAKE_INSTALL_TESTDIR}/${kind_dir}"
        COMPONENT "${test_target_name}"
        ${test_exclude_from_all}
    )

    # ensure that data is available for installed tests (per kind)
    install(
        DIRECTORY "${PROJECT_BINARY_DIR}/${kind_dir}/data"
        DESTINATION "${CMAKE_INSTALL_TESTDIR}/${kind_dir}"
        COMPONENT "${test_target_name}-${kind}"
        EXCLUDE_FROM_ALL
    )

endforeach()
