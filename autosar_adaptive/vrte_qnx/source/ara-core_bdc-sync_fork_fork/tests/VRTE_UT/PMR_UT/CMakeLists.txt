#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(UT_NAME MEMRES_UT)

coretypes_ut(NAME ${UT_NAME}
    SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/Memory_Resource_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/memory_resource.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/tlsf.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
)

set(PA_UT_NAME PMA_UT)

coretypes_ut(NAME ${PA_UT_NAME}
    SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/PolymorphicAllocator_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/memory_resource.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/tlsf.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
)

set(NDR_UT_NAME NEW_DEL_UT)

coretypes_ut(NAME ${NDR_UT_NAME}
    SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/New_Delete_Resource_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/memory_resource.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/tlsf.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
)
target_compile_options(${NDR_UT_NAME} PUBLIC -g -fcheck-new)

set(TLSF_NAME TLSF_UT)

coretypes_ut(NAME ${TLSF_NAME}
    SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/TLSF_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/tlsf.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/MemoryOperations.cpp
)


set(SAFE_NAME SAFE_RESOURCE_UT)

coretypes_ut(NAME ${SAFE_NAME}
    SRC
    ${PROJECT_SOURCE_DIR}/tests/common/mocks/src/MemoryMock.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Safe_Memory_Resource_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/memory_resource.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/tlsf.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
)

set(PA_UT_NAME PROMISE_ALLOCATOR_UT)

coretypes_ut(NAME ${PA_UT_NAME}
    SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/PromiseAllocator_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/memory_resource.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/tlsf.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
)

# The nr. of allocations made by std::promise is implementation dependent
if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    target_compile_definitions(${PA_UT_NAME} PRIVATE EXP_ALLO=2)
else()
    target_compile_definitions(${PA_UT_NAME} PRIVATE EXP_ALLO=3)
endif()

set(MULTI_NAME MULTI_UNIT_UT)

coretypes_ut(NAME ${MULTI_NAME}
    SRC
    MultiUnit1_UT.cpp
    MultiUnit2_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/memory_resource.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/tlsf.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
)

set(FC_NAME FC_UT)

coretypes_ut(NAME ${FC_NAME}
    SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/Fc_specific_pool_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/pmr/tlsf.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/tests/common/mocks/src/MemoryMock.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
)
