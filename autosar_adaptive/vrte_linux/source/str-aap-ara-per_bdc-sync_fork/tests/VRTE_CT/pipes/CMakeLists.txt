# @copyright 2021 Robert Bosch GmbH. All rights reserved.

set(REDUNDANCY_DIR ${PROJECT_SOURCE_DIR}/source/pipeline)
set(CRC_DIR ${PROJECT_SOURCE_DIR}/source/crc)
set(DRIVER_DIR ${PROJECT_SOURCE_DIR}/source/dbdriver)
set(FILE_DIR ${PROJECT_SOURCE_DIR}/source/fileaccess)
set(HELPER_DIR ${PROJECT_SOURCE_DIR}/source/common)

set(CT_NAME pipes_CT)

find_library(CRC libvrte_crc_lib.a REQUIRED)

add_executable(${CT_NAME}
    pipes_test.cpp
    ${REDUNDANCY_DIR}/cpipestub.cpp
    ${REDUNDANCY_DIR}/cmoutofn.cpp
    ${REDUNDANCY_DIR}/ccrc.cpp
    ${CRC_DIR}/ccrc_factory.cpp
    ${CRC_DIR}/ccrc.cpp
    ${DRIVER_DIR}/cblockdriver.cpp

    ${HELPER_DIR}/file_system_helper.cpp
    ${HELPER_DIR}/persistency_elmnt_helper.cpp
    )

target_include_directories(
    ${CT_NAME}
    PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
    PRIVATE
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>
    )

target_link_libraries(
    ${CT_NAME}
    ${CRC}
    # link the library only if it was found.
    "$<$<BOOL:${log-framework-if_FOUND}>:${log-framework-if_LIBRARIES}>"
    data-vrte::Testing
    )
