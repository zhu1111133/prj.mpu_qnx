
#==============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#==============================================================================

set(EXAMPLE_PROJECT "promise-future-example")

add_executable(${EXAMPLE_PROJECT}
    main.cpp
)

target_link_libraries(${EXAMPLE_PROJECT}
    PUBLIC
        ${PROJECT_NAME}
        Threads::Threads
)

target_include_directories(${EXAMPLE_PROJECT}
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include/
)
