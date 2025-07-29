set (CT_STATES_MOCKS "${CMAKE_CURRENT_SOURCE_DIR}/Mocks")

########################################################
# For building the target component and CT and install
########################################################
function(add_CT_states component_name exe_name)
set(usage [[
Usage:
    add_CT_states(<target_name> <exe_name>
        [INCLUDE_FILES <include file for each CT's mock>...]
        BUILD_FILES <cpp file for each CT>...
    )
]])
    set(options "")
    set(oneValueArgs "")
    set(multiValueArgs INCLUDE_FILES BUILD_FILES)
    cmake_parse_arguments(ARGS "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    # Add the same code as network_component to the target component
    add_library(${component_name} STATIC
        ${CMAKE_SOURCE_DIR}/source/network_management/states/src/NetworkModeState.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/states/src/nm_timer.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/states/src/NormalSubState.cpp 
        ${CMAKE_SOURCE_DIR}/source/network_management/states/src/PrepareSleepModeState.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/states/src/ReadyToSleepSubState.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/states/src/SleepModeState.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/states/src/RepeatMessageSubState.cpp
        ${CMAKE_SOURCE_DIR}/source/network_management/states/src/ImmediateNmMessageSender.cpp
    )

    # Includes for the target component
    target_include_directories(${component_name} BEFORE PRIVATE
        ${CT_STATES_MOCKS}
        ${UTILITIES_CT}
        ${com-communication-manager_INCLUDE_DIRS}
        ${com-communication-manager_INCLUDE_DIRS}/com
        ${CMAKE_SOURCE_DIR}/source/network_management/states/include
        ${CORE_TYPES_INCLUDE_DIRS}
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
        ${CT_STATES_MOCKS}
        ${CMAKE_SOURCE_DIR}/source/network_management/states/include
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
        PRIVATE
        ${component_name}
        ${CORE_TYPES_LIBRARIES}
    )

    # Install the executables and config files
    INSTALL_EXE(VRTE_CT ${CMAKE_EXECUTABLE_SUFFIX} ${exe_name} 1)

endfunction(add_CT_states)

ADD_ALL_SUBDIRS()
