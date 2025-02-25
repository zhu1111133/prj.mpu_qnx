# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

set(TARGET_NAME "Exe_LiteApp")
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Vendor Start ${TARGET_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_C_FLAGS " -g -O2 -Wall -I .")


if (NOT ENABLE_BUILD_IN_PROJ)
    # install binary
    install(PROGRAMS "${CMAKE_CURRENT_SOURCE_DIR}/bin/Exe_LiteApp"
            DESTINATION "/${INSTALL_PATH}/opt/app/liteapp/fota/sysi/bin"
            )

    # install etc directory
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/etc/"
            DESTINATION "/${INSTALL_PATH}/opt/app/liteapp/fota/sysi/etc"
           )

    # install lib directory
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/lib/"
            DESTINATION "/${INSTALL_PATH}/opt/app/liteapp/fota/sysi/lib"
        )
endif (NOT ENABLE_BUILD_IN_PROJ)
