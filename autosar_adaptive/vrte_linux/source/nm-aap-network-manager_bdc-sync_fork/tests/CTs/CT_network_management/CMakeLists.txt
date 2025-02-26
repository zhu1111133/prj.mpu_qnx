set (CT_NETWORKMANAGEMENT_MOCKS "${CMAKE_CURRENT_SOURCE_DIR}/Mocks")

########################################################
# For building the target component and CT and install
########################################################
function(add_CT_network_management component_name exe_name)
set(usage [[
Usage:
    add_CT_network_management(<target_name> <exe_name>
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
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmMain.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmNetworkHandleStateProvider.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/ModeFsm.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmChannel.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmPnStateMachine.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmConfig.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmMachineCfg.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmSkeletonImp.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmJsonStorerImp.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmConfigValidator.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/NmConfigDefaultValueProvider.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/config_manager.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/src/config_reader.cpp
    )

    # Includes for the target component
    target_include_directories(${component_name} BEFORE PRIVATE
        ${CT_NETWORKMANAGEMENT_MOCKS}
        ${UTILITIES_CT}
        ${com-communication-manager_INCLUDE_DIRS}
        ${com-communication-manager_INCLUDE_DIRS}/com
        ${CMAKE_SOURCE_DIR}/source/network_management/include
        ${CMAKE_SOURCE_DIR}/source/main/include
        ${CORE_TYPES_INCLUDE_DIRS}
        ${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS}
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
        ${CT_NETWORKMANAGEMENT_MOCKS}
        ${CMAKE_SOURCE_DIR}/source/network_management/include
        ${com-communication-manager_INCLUDE_DIRS}
        ${UTILITIES_CT}
    )

    # Add mock include files for each CT to the test exe
    foreach(include_file IN LISTS ARGS_INCLUDE_FILES)
        target_include_directories(${exe_name} BEFORE PRIVATE
        ${include_file}
    )
    endforeach()

    target_link_libraries (${exe_name} 
        ${component_name}
        ${CORE_TYPES_LIBRARIES}
        ${SAFE_JSON_PARSER_LIB_LIBRARY}
    )

    # Install the executables and config files
    INSTALL_EXE(CTs ${CMAKE_EXECUTABLE_SUFFIX} ${exe_name} 1)
    # Add mock include files for each CT to the test exe
    foreach(config_file IN LISTS ARGS_CONFIG_FILES)
        INSTALL_CFG_FILE(CTs ${CMAKE_EXECUTABLE_SUFFIX} "${config_file}" 1)
    endforeach()

endfunction(add_CT_network_management)

ADD_ALL_SUBDIRS()
