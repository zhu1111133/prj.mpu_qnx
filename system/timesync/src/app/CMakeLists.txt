# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************


# set(CMAKE_COMPILE_WARNING_AS_ERROR ON) # only work when CMake > 3.24
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")

if (ENABLE_BUILD_APP)
    add_subdirectory(Timesync)
endif(ENABLE_BUILD_APP)