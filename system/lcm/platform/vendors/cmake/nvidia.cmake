
set(VENDOR_INTERFACE nvidia_3rdparty)

set(DRIVEOS_DIR ${PROJECT_ROOT}/chipcode/driveos CACHE STRING "driveos path")

add_library(${VENDOR_INTERFACE} INTERFACE)

if(${BUILD_TYPE} STREQUAL "dev")
    set(DRIVEOS_BUILD_TYPE standard)
    set(DRIVEOS_QNX_DIR ${DRIVEOS_DIR}/standard/drive-qnx)
else()
    set(DRIVEOS_BUILD_TYPE safety)
    set(DRIVEOS_QNX_DIR ${DRIVEOS_DIR}/safety/drive-qnx-safety)    
endif()

message("----------BEGIN OF driveos OUTPUT------------------------------")
message(STATUS "DRIVEOS_ROOT                 : ${DRIVEOS_DIR}")
message(STATUS "DRIVEOS_BUILD_TYPE              : ${DRIVEOS_BUILD_TYPE}")
message(STATUS "DRIVEOS_QNX_DIR                 : ${DRIVEOS_QNX_DIR}")
message("----------END OF driveos OUTPUT--------------------------------")

target_include_directories(${VENDOR_INTERFACE}
    INTERFACE
        ${DRIVEOS_QNX_DIR}
        ${DRIVEOS_QNX_DIR}/include
        ${DRIVEOS_QNX_DIR}/auto-safety/ccplex_sf/SafetyServices
        ${DRIVEOS_QNX_DIR}/auto-safety/ccplex_sf/Fsi-ccplex-com/inc
        ${DRIVEOS_QNX_DIR}/auto-safety/ccplex_sf/Fsi-ccplex-com/inc)

target_link_directories(${VENDOR_INTERFACE}
    INTERFACE
        ${DRIVEOS_QNX_DIR}/nvidia-bsp/aarch64le/usr/lib)

target_link_libraries(${VENDOR_INTERFACE}
    INTERFACE
        NvFsiComLib
        nvivc
        nvdtcommon
        nvrm_mem
        nvsocsys
        nvos
        nvsciipc
        NvEpl
        nvos_s3_safety
        nvdtcommon
        nvgpio
        nvdvms_client
        nvrm_mem)

add_library(STM::OS_INFRASTRUCTURE ALIAS ${VENDOR_INTERFACE})
