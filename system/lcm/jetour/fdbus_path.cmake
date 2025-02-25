# FDBUS install directors
if ("${TARGET_PLATFORMS_OS}" STREQUAL "qnx_aarch64")
    set(FDBUS_TYPE "QNX Fdbus")
    # specify where fdbus is located
    set(FDBUS_DIR ${PROJECT_ROOT}/prebuild/fdbus/jetour_qnx)
    set(VRTE_FDBUS_INCLUDE_DIRS
        ${FDBUS_DIR}/include/
        ${FDBUS_DIR}/include/fdbus/)
    set(VRTE_FDBUS_LINK_DIRS
        ${FDBUS_DIR}/release/lib)
else()
    set(FDBUS_TYPE "LINUX Fdbus")
    # specify where fdbus is located
    set(FDBUS_DIR ${PROJECT_ROOT}/prebuild/fdbus/jetour)

    set(VRTE_FDBUS_INCLUDE_DIRS
        ${FDBUS_DIR}/include/
        ${FDBUS_DIR}/include/fdbus/)

    set(VRTE_FDBUS_LINK_DIRS
        ${FDBUS_DIR}/linux_${TARGET_ARCH}/release/lib)
endif()

message("----------BEGIN OF fdbus path OUTPUT----------")
message(STATUS "FDBUS_TYPE                      : ${FDBUS_TYPE}")
message(STATUS "FDBUS_DIR_ROOT                  : ${FDBUS_DIR}")
message(STATUS "VRTE_FDBUS_INCLUDE_DIRS         : ${VRTE_FDBUS_INCLUDE_DIRS}")
message(STATUS "VRTE_FDBUS_LINK_DIRS            : ${VRTE_FDBUS_LINK_DIRS}")
message("----------END OF fdbus path OUTPUT----------")
