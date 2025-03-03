# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

setup_int_test_base()

set(TEST_INCLUDE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(app1)
add_subdirectory(app2)
add_subdirectory(app3)
add_subdirectory(cfg)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json @ONLY)