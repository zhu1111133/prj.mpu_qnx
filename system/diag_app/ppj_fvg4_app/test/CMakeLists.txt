cmake_minimum_required(VERSION 3.21)
if("$ENV{DV_TEST}" STREQUAL "y")
    add_executable(dv_test_main dv_test_main.cpp)

    target_include_directories(dv_test_main
        PUBLIC
            $ENV{HR_TOP_DIR}/hbre/libipc/libipcfhal/include/
            $ENV{HR_TOP_DIR}/external/liblog/include/
            ${J6B_SDK_PATH}/hbre/libipc/libipcfhal/include/
            ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/
            ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/
            ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
    )

    if(QNX)
        target_include_directories(dv_test_main PUBLIC
            ${HR_SDK_BUILT_INCLUDES_DIR}
            $ENV{QNX_TARGET}/aarch64le/usr/include
            ${J6B_SDK_PATH}/install/usr/include
        )
    endif()

    target_link_libraries(dv_test_main
        PRIVATE
            ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
            ${SOCKET_LIB}
    )

    if(QNX)
        target_link_libraries(dv_test_main PRIVATE
            "${HR_SDK_BUILT_LIBS_DIR}/libjsoncpp.so"
            "${HR_SDK_BUILT_LIBS_DIR}/libalog.so"
            "${HR_SDK_BUILT_LIBS_DIR}/libhbipcfhal.so"
        )
    else()
        target_link_libraries(dv_test_main PRIVATE
            alog
            jsoncpp
            hbipcfhal
        )
    endif()
endif()

if(COMMAND add_gtest_rabbit AND TARGET int::unittest_settings AND TARGET mpc4_mcu_app_all_unit_tests)
    add_library(diag_app_test STATIC ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp)

    # Make sure stub directory is included for both compilation and includes
    target_include_directories(diag_app_test PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/..
        ${CMAKE_CURRENT_SOURCE_DIR}/stub
    )
    target_compile_definitions(diag_app_test PRIVATE SIOCGDRVSPEC=0x89F0)

    add_gtest_rabbit(
        NAME "DiagAppTest"
        TEST_SOURCES
            ${CMAKE_CURRENT_LIST_DIR}/diag_app_read_test.cpp
            ${CMAKE_CURRENT_LIST_DIR}/diag_app_test_mocks.cpp
        SOURCES_UNDER_TEST
            ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.h
            ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.cpp
        LIBRARIES
            diag_app_test
            int::unittest_settings
        GMOCK
    )

    add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppTest)
endif()
