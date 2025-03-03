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

add_executable(${NAME}
               ${NAME}.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/ipc/fifo_transport.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/ipc/remote_sink.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
)

target_include_directories(${NAME} PRIVATE
                           ${PROJECT_SOURCE_DIR}/tests/VRTE_SCT
                           ${PROJECT_SOURCE_DIR}/include
                           ${CMAKE_BINARY_DIR}/model
)

target_link_libraries(${NAME} PRIVATE log::Testing)

log_sct(${NAME})

if(STRIP_TEST)
    add_custom_command(TARGET ${NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.debug
        COMMAND ${CMAKE_OBJCOPY} --strip-debug $<TARGET_FILE:${NAME}>)
endif()

if(REMOTE_TESTS)
    add_test(NAME ${NAME} COMMAND ${REMOTE_RUN} ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
else()
    add_test(NAME ${NAME} COMMAND ${NAME})
endif()
