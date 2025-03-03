# aux_source_directory(. TEST_SRC_LIST)

# foreach (TEST_SRC ${TEST_SRC_LIST})
#     STRING(REGEX REPLACE "^\\./|\\.c[a-zA-Z0-9_]*$" "" TEST_EXE_NAME ${TEST_SRC})
#     message(STATUS "add test tool:${TEST_EXE_NAME}")
#     message(STATUS "code:${TEST_SRC}")

#     add_executable(${TEST_EXE_NAME} ${TEST_SRC} ${LIB_SRC_LIST})

#     target_link_libraries(${TEST_EXE_NAME} PUBLIC ${POCO_LIB_LIST} pthread )
    
#     install(TARGETS ${TEST_EXE_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

# endforeach (TEST_SRC ${TEST_SRC_LIST})


option(TEST_OSL "Enable TEST_OSL" ON)
option(TEST_NvApi "Enable TEST_NvApi" OFF)
option(TEST_SHM "Enable TEST_SHM" ON)

if(TEST_OSL)
    message(STATUS "------------TEST_OSL---------------")
    ADD_EXECUTABLE(testOLS testOLS.cpp)
    install(TARGETS testOLS RUNTIME DESTINATION /out/opt/app/timesync/bin PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif()

if(TEST_NvApi)
    message(STATUS "------------TEST_NvApi---------------")
    set(NV_SDK_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../driveos/safety/drive-qnx-safety)

    include_directories(
        ${NV_SDK_DIR}/include/
    )

    ADD_EXECUTABLE(testNvApi testNvApi.cpp)

    TARGET_LINK_LIBRARIES(testNvApi
        ${NV_SDK_DIR}/nvidia-bsp/aarch64le/usr/lib/libnvtime2.a
        ${NV_SDK_DIR}/lib-target/libnvos_s3_safety.so
    )
    install(TARGETS testNvApi RUNTIME DESTINATION /out/opt/app/timesync/bin PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif()

if(TEST_SHM)
    message(STATUS "------------TEST_SHM---------------")
    include_directories(${PROJ_ROOT}/src/app/Timesync/Components/CommInfoShm)
    ADD_EXECUTABLE(testShm testShm.cpp)
    TARGET_LINK_LIBRARIES(testShm
        CommInfoShm
        rt 
        pthread
    )
endif()