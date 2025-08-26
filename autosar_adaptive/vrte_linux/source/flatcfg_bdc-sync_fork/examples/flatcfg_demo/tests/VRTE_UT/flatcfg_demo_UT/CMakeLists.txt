# @copyright 2021 Robert Bosch GmbH. All rights reserved.

flatcfg_demo_ut(
    NAME 
        flatcfg_demo_UT
    SRC
        flatcfg_demo_UT.cpp
    INCLUDES
        ${CMAKE_BINARY_DIR}/flatcfg/flatcfg_demo_config/
        ${CMAKE_CURRENT_SOURCE_DIR}
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/src/flatcfg_demo.cpp
    )
