add_executable(${PROJECT_NAME}
src/NetworkManager.cpp
${GENERATED_SOURCE_DIR}/ara/nm/networkstate_skeleton.cpp
${GENERATED_SOURCE_DIR}/ara/nm/networkstate_factory.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/source/nm_message/include)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/source/network_management/states/include)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/source/network_management/include)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/source/udp/include)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/source/logging/include)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/source/main/include)
target_include_directories(${PROJECT_NAME} PRIVATE ${com-communication-manager_INCLUDE_DIRS})
target_include_directories(${PROJECT_NAME} PRIVATE ${CORE_TYPES_INCLUDE_DIRS})

target_link_libraries (${PROJECT_NAME}
                        ${LOG_FRAMEWORK_IF_LIBRARIES}
                        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
                        ${OTHER_LIBS}
                        ${com-communication-manager_LIBRARIES}
                        ${CORE_TYPES_LIBRARIES}
                        NM::NETWORKMANAGEMENT
                        NM::LOGGING
                        )

#install
install (TARGETS ${PROJECT_NAME} DESTINATION nm-network-manager/bin COMPONENT ${PROJECT_NAME} PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (FILES ${RB_NM_CONFIG_FILE}/nm_config.json DESTINATION nm-network-manager/bin PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
