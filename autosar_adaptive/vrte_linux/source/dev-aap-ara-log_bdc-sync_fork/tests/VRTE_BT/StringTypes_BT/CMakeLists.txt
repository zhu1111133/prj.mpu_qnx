# *
# **************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019-2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **************************************************************************************************
# */

set(NAME StringTypes_BT)

add_executable(${NAME}
               ${NAME}.cpp)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})

if(REMOTE_TESTS)
    add_test(NAME ${NAME} COMMAND ${REMOTE_RUN}
        --env --libs $<TARGET_FILE_DIR:rb-aralog-core> ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
else()
    add_test(NAME ${NAME} COMMAND ${NAME})
endif()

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

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
)
