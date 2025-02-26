#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_SCT ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${NAME} ${NAME}.cpp
    ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_config_flatcfg.cpp
)

log_sct(${NAME})

target_include_directories(${NAME} PRIVATE
                            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log
                            )

target_link_libraries(${NAME} PRIVATE
                      rb-aralog-if
                      ${GMOCK}
                      ${GTEST_BOTH_LIBRARIES}
)

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
)

target_compile_definitions(${NAME}
    PRIVATE
        ECUCFG_GOOD=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/
)

add_test(${NAME} ${NAME})
