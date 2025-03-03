set(TARGET_NAME "${THIS_TEST_NAME}${MAIN_TEST_EXE}")

add_executable(${TARGET_NAME}
    ${BM_IPC_DIR}/app1/app1.cpp)

target_link_libraries(${TARGET_NAME}
    ${THIS_TEST_NAME}_comapi
    benchmark::benchmark
    bt_utils
    bm_utils)
    
target_include_directories(${TARGET_NAME} PRIVATE 
    ${TEST_INCLUDE_DIRECTORY})
    
add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME})

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1 
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1 
    COMPONENT COM_TEST_IT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)