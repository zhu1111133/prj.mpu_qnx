
set(OEM "ppj_fvg4"                        CACHE STRING "OEM Name")
set(VRTE_VERSION "VRTE_R2408"               CACHE STRING "Version of VRTE")
set(TARGET_PLATFORMS_OS "qnx_aarch64"       CACHE STRING "target platform")
set(TARGET_ARCH "aarch64"                   CACHE STRING "target arch")

set(VARIANT "j6b_single_machine"                CACHE STRING "detail variant")
set(ECU "J6E"                                   CACHE STRING "Platform definition")

#Internal env usage
#set(BUILD_TYPE "release")

if(VRTE_VERSION STREQUAL "VRTE_R2408")
    add_definitions(-DVRTE_R2408)
else()
    message(STATUS "VRTE_VERSION is set to a different value: ${VRTE_VERSION}.")
endif()

message("----------BEGIN OF env set OUTPUT----------")
message(STATUS "TARGET                  : ${TARGET}")
message(STATUS "OEM                     : ${OEM}")
message(STATUS "VARIANT                 : ${VARIANT}")
message(STATUS "ECU                     : ${ECU}")
message(STATUS "TARGET_PLATFORMS_OS     : ${TARGET_PLATFORMS_OS}")
message(STATUS "TARGET_ARCH             : ${TARGET_ARCH}")
message(STATUS "VRTE_VERSION            : ${VRTE_VERSION}")
message("----------END OF env set OUTPUT----------")
