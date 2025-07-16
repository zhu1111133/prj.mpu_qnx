# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

setup_binary_test_base()

add_subdirectory(app1)
add_subdirectory(cfg)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/secoc
    DESTINATION ${INSTALL_FOLDER}
    COMPONENT ${THIS_TEST_NAME}
    EXCLUDE_FROM_ALL
    FILES_MATCHING PATTERN "*"
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/secoc
    DESTINATION ${INSTALL_FOLDER}
    COMPONENT COM_TEST_BT
    EXCLUDE_FROM_ALL
    FILES_MATCHING PATTERN "*"
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
