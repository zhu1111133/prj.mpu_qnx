set(VENDOR_INTERFACE horizon_3rdparty)
add_library(${VENDOR_INTERFACE} INTERFACE)

if ("${TARGET}" STREQUAL "QNX")
    set(QNX_LIB_DIR ${PROJECT_ROOT}/chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/target/qnx/aarch64le/lib CACHE STRING "qnx lib path")
    set(HR_LIB_DIR ${PROJECT_ROOT}/chipcode/j6e_sdk_qnx/install/aarch64le/ CACHE STRING "HR lib path")
    set(HR_INC_DIR ${PROJECT_ROOT}/chipcode/j6e_sdk_qnx/install/usr/include CACHE STRING "HR include path")

    target_link_directories(${VENDOR_INTERFACE} INTERFACE
                            ${HR_LIB_DIR}/lib
                            ${QNX_LIB_DIR}
                            )
    target_link_libraries(${VENDOR_INTERFACE} INTERFACE
                            shutdown
                            hb_shutdown
                            of)

    target_include_directories(${VENDOR_INTERFACE} INTERFACE
            ${HR_INC_DIR})
endif()

add_library(STM::OS_INFRASTRUCTURE ALIAS ${VENDOR_INTERFACE})
