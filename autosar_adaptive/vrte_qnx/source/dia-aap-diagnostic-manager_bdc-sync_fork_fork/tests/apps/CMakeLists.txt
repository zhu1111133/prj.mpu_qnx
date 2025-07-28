# @copyright 2023 ETAS GmbH. All rights reserved.

if(NOT TARGET bt)
   add_custom_target(bt)
endif()

add_subdirectory(rbdiag_eventmanagement_test_app)
if(CMAKE_SYSTEM_NAME STREQUAL "QNX")
   add_subdirectory(rbdiag_safe_execution_test_app)
endif()
add_subdirectory(Utils)
add_subdirectory(rbdiag_service_validation_test_app)
add_subdirectory(rbdiag_udsservices_test_app)
add_subdirectory(tester_present_event_test_app)
