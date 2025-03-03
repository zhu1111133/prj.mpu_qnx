# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
if (DEFINED TARGET_PLATFORMS_OS)
    if (${TARGET_PLATFORMS_OS} STREQUAL "linux_aarch64")
        if (ENABLE_AUTOSAR)
            add_subdirectory(adapter-autosar)
        else(ENABLE_AUTOSAR)
            add_subdirectory(linux)
        endif(ENABLE_AUTOSAR)
    elseif (${TARGET_PLATFORMS_OS} STREQUAL "qnx_aarch64")
        if (ENABLE_AUTOSAR)
            add_subdirectory(adapter-autosar)
        else(ENABLE_AUTOSAR)
            add_subdirectory(linux)
        endif(ENABLE_AUTOSAR)
    elseif (${TARGET_PLATFORMS_OS} STREQUAL "linux_x86_64")
        if (ENABLE_AUTOSAR)
            add_subdirectory(adapter-autosar)
        else(ENABLE_AUTOSAR)
            add_subdirectory(linux)
        endif(ENABLE_AUTOSAR)
    endif (${TARGET_PLATFORMS_OS} STREQUAL "linux_x86_64")
endif (DEFINED TARGET_PLATFORMS_OS)

