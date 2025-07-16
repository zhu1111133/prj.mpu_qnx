# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

add_library(mockposix SHARED
    ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/common/MockPosix.cpp
)
target_include_directories(mockposix
    BEFORE
    PRIVATE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/common/
)

target_link_libraries(mockposix PRIVATE GTest::gmock_main)

install(TARGETS mockposix LIBRARY
        DESTINATION ${INSTALL_FOLDER_CT_LIBS}
        COMPONENT VRTE_CT
        OPTIONAL
)

add_subdirectory(exm_config)