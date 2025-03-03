#=============================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------
# (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION.
# Any unauthorized copy, use or distribution is an offensive act against international
# law and may be prosecuted under federal law. Its content is company confidential.
#=============================================================================================

set(NAME StringTypes_BT)

add_executable(${NAME}
               ${NAME}.cpp)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})

add_test(NAME ${NAME} COMMAND ${NAME})

set(EXPRESSION "")
set(Test_count 4)
set(FEATURETEST_ENV
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config
)

set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${FEATURETEST_ENV}")

foreach(VAL CHAR CORS COSV)
    set(Test_index 0)
    while(Test_index LESS Test_count)
        string(APPEND EXPRESSION "ECU1 STBT ${VAL} log info V 1 \\[All the strings\\].*")
        MATH(EXPR Test_index "${Test_index} + 1")
    endwhile(Test_index LESS Test_count)
endforeach(VAL CHAR CORS COSV)

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION "${EXPRESSION}")

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
)
