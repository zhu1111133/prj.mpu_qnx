# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

add_library(rt_utils OBJECT
    client_sock_utils.cpp
)
add_library(rt::utils ALIAS rt_utils)

target_include_directories(rt_utils
    INTERFACE
       ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(rt_utils
       com_utils
       GTest::gtest_main
)

if(CMAKE_SYSTEM_NAME MATCHES QNX)
    target_link_libraries(rt_utils
        socket)
endif(CMAKE_SYSTEM_NAME MATCHES QNX)
