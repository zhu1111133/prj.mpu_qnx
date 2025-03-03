# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

# Package dependencies
set(PTP_DEMO_SRCS
    demo_main.cpp
)

set(PTP_DEMO_LIBS
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    ${core-types_LIBRARIES}
    Threads::Threads
    ${LIB_NAME}
)

add_executable(${PTP_DEMO_NAME} ${PTP_DEMO_SRCS})
target_include_directories(${PTP_DEMO_NAME}
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        PUBLIC
        ${core-types_INCLUDE_DIRS}
    )

target_compile_features(${PTP_DEMO_NAME} PRIVATE cxx_std_17)

target_link_libraries(${PTP_DEMO_NAME} ${PTP_DEMO_LIBS})

install(TARGETS ${PTP_DEMO_NAME}
        RUNTIME DESTINATION ${PROJECT_NAME}/share/tests/demo
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        COMPONENT test
    )
