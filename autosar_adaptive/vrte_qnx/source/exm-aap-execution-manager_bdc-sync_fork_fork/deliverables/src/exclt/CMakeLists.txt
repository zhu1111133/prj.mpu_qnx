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
set(SRC_EXCLT
    ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientImpl.cpp
    ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientExt.cpp
    ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientExtImpl.cpp
    CACHE STRING "Sources for exclt"
)

# Static library
add_library(exclt ${SRC_EXCLT})

add_library(EXM::EXCLT ALIAS exclt)

set_target_properties(exclt PROPERTIES POSITION_INDEPENDENT_CODE True)

target_link_libraries(exclt EXM::UTILS)

target_include_directories(exclt BEFORE PRIVATE
    ./inc/
    ../../inc
    ../utils/inc
)
