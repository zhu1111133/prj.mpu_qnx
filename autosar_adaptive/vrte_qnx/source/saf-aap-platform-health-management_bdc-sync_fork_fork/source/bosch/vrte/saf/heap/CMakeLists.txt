# ==================================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------------
# Copyright (c) 2024 by ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ==================================================================================

if(BUILD_PACKAGE_TEST_BT AND TEST_BT_HEAP_VERIFICATION)

    add_library(heap OBJECT
        tracer.cpp
    )

    target_include_directories(heap 
        PUBLIC
            ${PROJECT_SOURCE_DIR}/source
            ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
    )

endif()