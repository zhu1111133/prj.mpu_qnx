add_executable(keyinject_app
    main.cpp
)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)
set(HB_IPCFHAL_JSON_CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/Sec_ipcfhal_config.json)


target_link_directories(keyinject_app PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/build/boschadpter/packages/secmanager/_bin_qnx8_aarch64/lib)
add_dependencies(keyinject_app  keyinjection)
target_link_libraries(keyinject_app PUBLIC keyinjection)


set_target_properties(${keyinject_app} PROPERTIES LINK_FLAGS "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${keyinject_app}.map")

install(
   TARGETS keyinject_app
    RUNTIME DESTINATION bin
)

install(TARGETS keyinject_app DESTINATION /${INSTALL_PATH}/opt/app/secmanager/bin)
install(FILES ${HB_IPCFHAL_JSON_CONFIG} DESTINATION /${INSTALL_PATH}/opt/app/secmanager/etc)