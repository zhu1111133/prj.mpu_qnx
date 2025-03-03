# @copyright 2021 Robert Bosch GmbH. All rights reserved.

cmake_minimum_required(VERSION 3.15)
project(vrte_crc_lib VERSION 0.1.0)
set(PREFIX "${PROJECT_NAME}")

option(ENABLE_COVERAGE "Enable coverage instrumentation [default: ON]" ON)
option(ARA_ENABLE_TESTS "Enable the Test Framework [default: ON]" ON)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

if (EXISTS ${CMAKE_SOURCE_DIR}/variant-options.cmake)
  include(${CMAKE_SOURCE_DIR}/variant-options.cmake)
endif()

set (CRC_SRC_FILES
    source/Crc.cpp
	source/Crc_Cfg.cpp
    )

# build CRC lib
add_library(vrte_crc_lib SHARED
    ${CRC_SRC_FILES}
)

add_library(VRTE::CRC::LIB ALIAS vrte_crc_lib)

target_include_directories(vrte_crc_lib
PUBLIC
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
$<INSTALL_INTERFACE:include/${PREFIX}>
PRIVATE
source
)

set_target_properties(vrte_crc_lib
PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# Test setup
if (ARA_ENABLE_TESTS)
    # BTs
    add_custom_target(build_BT)

    add_custom_target(install_BT
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=BT
        COMMENT "Install BT"
        DEPENDS build_BT
        )

    # SCTs
    add_custom_target(build_SCT)

    add_custom_target(install_SCT
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=SCT
        COMMENT "Install SCT"
        DEPENDS build_SCT
        )

    # UTs
    add_custom_target(build_UT)

    add_custom_target(install_UT
        COMMAND "${CMAKE_COMMAND}"
                --install .
                --component=UT
        COMMENT "Install UT"
        DEPENDS build_UT
        )

    # Testing
    add_subdirectory(tests)
endif ()

install(TARGETS vrte_crc_lib
EXPORT CRCDepends
RUNTIME DESTINATION bin COMPONENT bin
LIBRARY DESTINATION lib COMPONENT bin
ARCHIVE DESTINATION lib COMPONENT bin
)

install(DIRECTORY include/ DESTINATION include/${PREFIX} COMPONENT dev)
#install(DIRECTORY config/ DESTINATION src/comd/ COMPONENT dev)

file(GLOB_RECURSE EXAMPLE_SRC "${CMAKE_CURRENT_SOURCE_DIR}/example/*.cpp")

add_executable(crc_example   	${EXAMPLE_SRC})
include_directories(vrte_crc_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_link_libraries(crc_example
vrte_crc_lib
)

# process the cmake find_package template files
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}ConfigVersion.cmake.in ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}ConfigVersion.cmake @ONLY)
# install the cmake find_package template files
install(FILES ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}Config.cmake DESTINATION lib/cmake/${PROJECT_NAME} COMPONENT library)
install(FILES ${PROJECT_BINARY_DIR}/find_package/${PROJECT_NAME}ConfigVersion.cmake DESTINATION lib/cmake/${PROJECT_NAME} COMPONENT library)
