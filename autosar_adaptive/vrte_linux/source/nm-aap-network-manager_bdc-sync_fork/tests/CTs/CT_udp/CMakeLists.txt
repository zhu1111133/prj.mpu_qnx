set (CT_UDP_MOCKS "${CMAKE_CURRENT_SOURCE_DIR}/Mocks")

########################################################
# For building the target component and CT and install
########################################################
function(add_CT_udp component_name exe_name)
set(usage [[
Usage:
    add_CT_udp(<target_name> <exe_name>
        [INCLUDE_FILES <include file for each CT's mock>...]
        BUILD_FILES <cpp file for each CT>...
        CONFIG_FILES <config file for each CT>...
    )
]])
    set(options "")
    set(oneValueArgs "")
    set(multiValueArgs INCLUDE_FILES BUILD_FILES CONFIG_FILES)
    cmake_parse_arguments(ARGS "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    # Add the same code as network_component to the target component
    add_library(${component_name} STATIC
        ${CMAKE_SOURCE_DIR}/source/udp/src/UdpClient.cpp
        ${CMAKE_SOURCE_DIR}/source/udp/src/UdpInterface.cpp
        ${CMAKE_SOURCE_DIR}/source/udp/src/UdpServer.cpp
    )

    # Includes for the target component
    target_include_directories(${component_name} BEFORE PRIVATE
        ${CT_UDP_MOCKS}
        ${CMAKE_SOURCE_DIR}/source/main/include
        ${CMAKE_SOURCE_DIR}/source/udp/include
    )
    
    # Add mock include files for each CT to the target component
    foreach(include_file IN LISTS ARGS_INCLUDE_FILES)
        target_include_directories(${component_name} BEFORE PRIVATE
            ${include_file}
        )
    endforeach()

    # Add the executables
    add_executable(${exe_name}
        ${ARGS_BUILD_FILES}
    )

    # Settings for component test
    COMPONENT_TEST_SETTINGS(${exe_name})

    # Test-specific includes
    target_include_directories (${exe_name} BEFORE PRIVATE
        ${CT_UDP_MOCKS}
        ${UTILITIES_CT}
        ${CMAKE_SOURCE_DIR}/source/udp/include
    )

    # Add mock include files for each CT to the test exe
    foreach(include_file IN LISTS ARGS_INCLUDE_FILES)
        target_include_directories(${exe_name} BEFORE PRIVATE
        ${include_file}
    )
    endforeach()

    target_link_libraries (${exe_name} 
        ${component_name}
    )

    # Install the executables and config files
    INSTALL_EXE(CTs ${CMAKE_EXECUTABLE_SUFFIX} ${exe_name} 1)
    # Add cofig files for each CT to the test
    foreach(config_file IN LISTS ARGS_CONFIG_FILES)
        INSTALL_CFG_FILE(CTs ${CMAKE_EXECUTABLE_SUFFIX} "${config_file}" 1)
    endforeach()

endfunction(add_CT_udp)

ADD_ALL_SUBDIRS()
