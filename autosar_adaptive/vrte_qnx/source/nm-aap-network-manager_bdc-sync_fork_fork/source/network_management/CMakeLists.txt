add_subdirectory(states)

add_library(network_management STATIC
            src/NmMain.cpp
            src/NmNetworkHandleStateProvider.cpp
            src/ModeFsm.cpp
            src/NmChannel.cpp
            src/NmPnStateMachine.cpp
            src/NmConfig.cpp
            src/NmMachineCfg.cpp
            src/NmSkeletonImp.cpp
            src/NmFlatConfigReader.cpp
            src/NmConfigValidator.cpp
            src/config_manager.cpp
            src/config_reader.cpp
)

add_library (NM::NETWORKMANAGEMENT ALIAS network_management)

target_include_directories(network_management PRIVATE include)
target_include_directories(network_management PRIVATE states/include)
target_include_directories(network_management PRIVATE ${CMAKE_SOURCE_DIR}/source/nm_message/include)
target_include_directories(network_management PRIVATE ${CMAKE_SOURCE_DIR}/source/udp/include)
target_include_directories(network_management PRIVATE ${CMAKE_SOURCE_DIR}/source/logging/include)
target_include_directories(network_management PRIVATE ${CMAKE_SOURCE_DIR}/source/main/include)
target_include_directories(network_management PRIVATE ${GENERATED_SOURCE_DIR})
target_include_directories(network_management PRIVATE ${flatcfg-lib_INCLUDE_DIRS})
target_include_directories(network_management PRIVATE ${CORE_TYPES_INCLUDE_DIRS})
target_include_directories(network_management PRIVATE ${com-communication-manager_INCLUDE_DIRS})

target_link_libraries (network_management
                      PRIVATE NM::UDP
                      PRIVATE NM::STATES
                      PRIVATE NM::NMMESSAGE
                      PRIVATE ${SAFE_JSON_PARSER_LIB_LIBRARIES}
                      PRIVATE ${CORE_TYPES_LIBRARIES}
                      PRIVATE ${com-communication-manager_LIBRARIES})
