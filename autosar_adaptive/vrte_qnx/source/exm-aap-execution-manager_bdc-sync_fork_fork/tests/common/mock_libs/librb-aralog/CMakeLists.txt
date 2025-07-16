
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

find_package(log-framework-if CONFIG REQUIRED)
add_library (mock_librb-aralog
            mock_librb-aralog.cpp 
            )
if(log-framework-if_FOUND)
    message(STATUS "log-framework-if was found")
    target_include_directories(mock_librb-aralog PRIVATE ${log-framework-if_INCLUDE_DIRS})
else()
    message(FATAL_ERROR "log-framework-if was not found!")
endif()

set_target_properties(mock_librb-aralog PROPERTIES OUTPUT_NAME "rb-aralog")

target_include_directories(mock_librb-aralog PUBLIC ${log-framework-if_MOCK_INCLUDE_DIRS})
