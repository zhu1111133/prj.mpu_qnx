# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
#add_subdirectory(arxml)

#set(CMAKE_COMPILE_WARNING_AS_ERROR ON) # only work when CMake > 3.24
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")

if (ENABLE_RECOVERY)
    message(STATUS "=====>> Build C-Chain Application <<========" )
    #add_subdirectory(Recovery)
endif(ENABLE_RECOVERY)

if (ENABLE_BUILD_APP)
    message(STATUS "=====>> Build UCMM and UCM <<========" )

    if (ENABLE_AUTOSAR)
        if (ENABLE_HR_LIB)

            add_subdirectory(Ucm)

        endif (ENABLE_HR_LIB)

        add_subdirectory(Ucmm)

    endif(ENABLE_AUTOSAR)

endif(ENABLE_BUILD_APP)