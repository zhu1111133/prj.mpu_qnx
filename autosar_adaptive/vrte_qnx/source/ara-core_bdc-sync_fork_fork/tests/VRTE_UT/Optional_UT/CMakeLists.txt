#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(CommonCompileOptions -Wno-float-conversion)

function(create_unit_test UT_NAME)
    coretypes_ut(NAME ${UT_NAME}
        SRC ${UT_NAME}.cpp ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
        ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    )
    target_compile_options(${UT_NAME} PRIVATE ${CommonCompileOptions})
endfunction()

create_unit_test(Optional_assignments_UT)
create_unit_test(Optional_ctor_UT)
create_unit_test(Optional_hash_UT)
create_unit_test(Optional_make_optional_UT)
create_unit_test(Optional_notimplemented_UT)
create_unit_test(Optional_observers_UT)
create_unit_test(Optional_relops_UT)
create_unit_test(Optional_swap_UT)
create_unit_test(Optional_UT)
