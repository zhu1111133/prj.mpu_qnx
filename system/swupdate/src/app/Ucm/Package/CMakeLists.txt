# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

set(TARGET_NAME "Ucm_clone_package")
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Vendor Start ${TARGET_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_C_FLAGS " -g -O2 -Wall -I .")

#install the binary
if(DEFINED WAVE3_VARIANT)
    if(${WAVE3_VARIANT} STREQUAL "WAVE3.3_P")
        install(
                DIRECTORY
                "${CMAKE_CURRENT_SOURCE_DIR}/WAVE3.3_P/clone"
                DESTINATION "/${WAVE3.3_PRIMARY_PATH}/backup/firmware"
        )
    elseif(${WAVE3_VARIANT} STREQUAL "WAVE3.3_S")
         install(
                DIRECTORY
                "${CMAKE_CURRENT_SOURCE_DIR}/WAVE3.3_S/clone"
                DESTINATION "/${WAVE3.3_SECONDARY_PATH}/backup/firmware"
        )
    elseif(${WAVE3_VARIANT} STREQUAL "WAVE3.2")
        install(
                DIRECTORY
                "${CMAKE_CURRENT_SOURCE_DIR}/WAVE3.3_P/clone"
                DESTINATION "/${WAVE3.2_PATH}/backup/firmware"
        )
    endif()

endif()

