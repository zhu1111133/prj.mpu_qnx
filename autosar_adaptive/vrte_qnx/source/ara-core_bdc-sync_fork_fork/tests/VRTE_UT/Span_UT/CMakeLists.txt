#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2019-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})

coretypes_ut(NAME ${UT_NAME}
    SRC
    Span_access_UT.cpp
    Span_assign_ctor_dtor_UT.cpp
    Span_extraction_UT.cpp
    Span_iterators_UT.cpp
    Span_non-member-APIs_UT.cpp
    Span_observers_UT.cpp
    Span_types_constants_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    )
