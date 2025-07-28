#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_CT ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${NAME}
               ${NAME}.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/config.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_channel.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/ipc/fifo_transport.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/ipc/remote_sink.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/system_calls.cpp
)

target_include_directories(${NAME} PRIVATE
                           ${PROJECT_SOURCE_DIR}/tests/VRTE_CT
                           ${PROJECT_SOURCE_DIR}/include
                           ${CMAKE_BINARY_DIR}/model
)

target_link_libraries(${NAME} PRIVATE log::Testing)

log_ct(${NAME})

if(STRIP_TEST)
    add_custom_command(TARGET ${NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.debug
        COMMAND ${CMAKE_OBJCOPY} --strip-debug $<TARGET_FILE:${NAME}>)
endif()
