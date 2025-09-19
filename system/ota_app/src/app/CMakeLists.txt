# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

if (ENABLE_RECOVERY)
    message(STATUS "=====>> Build C-Chain Application <<========" )
    #add_subdirectory(Recovery)
endif(ENABLE_RECOVERY)

if (ENABLE_BUILD_APP)
    message(STATUS "=====>> Build Application <<========" )

    if (ENABLE_AUTOSAR)
        if (ENABLE_HR_LIB)
            add_subdirectory(otaclient)
            add_subdirectory(Ucm)
        endif (ENABLE_HR_LIB)
        #add_subdirectory(FlashAdapter)
        add_subdirectory(Ucmm)
    endif(ENABLE_AUTOSAR)

    #add_subdirectory(lionDemo)
    #add_subdirectory(lite_app)
endif(ENABLE_BUILD_APP)