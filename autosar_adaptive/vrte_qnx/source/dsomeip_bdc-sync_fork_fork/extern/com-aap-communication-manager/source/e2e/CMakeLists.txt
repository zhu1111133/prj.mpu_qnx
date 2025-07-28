#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(com_e2e OBJECT
    crc/Crc.cpp
    E2EFactory.cpp
    IE2EChecker.cpp
    IE2EProtector.cpp
    Profile04_Checker.cpp
    Profile04_Common.cpp
    Profile04_Protector.cpp
    Profile04m_Checker.cpp
    Profile04m_Common.cpp
    Profile04m_Protector.cpp
    Profile05_Checker.cpp
    Profile05_Common.cpp
    Profile05_Protector.cpp
    Profile06_Checker.cpp
    Profile06_Common.cpp
    Profile06_Protector.cpp
    Profile07_Checker.cpp
    Profile07_Common.cpp
    Profile07_Protector.cpp
    Profile11_Checker.cpp
    Profile11_Common.cpp
    Profile11_Protector.cpp
    ProfileDisabled_Checker.cpp
    ProfileDisabled_Protector.cpp
    StateMachine.cpp
)

target_include_directories(com_e2e
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/crc
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(com_e2e
    PUBLIC
        ara_com
        com_config
)

# Header file installation TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
