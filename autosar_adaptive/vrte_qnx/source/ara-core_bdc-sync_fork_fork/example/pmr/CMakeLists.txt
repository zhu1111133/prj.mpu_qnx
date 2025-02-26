#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

macro(add_example EXAMPLE_NAME)   
    add_executable(${EXAMPLE_NAME}
        ${EXAMPLE_NAME}.cpp
    )

    target_link_libraries(${EXAMPLE_NAME}
        PUBLIC
            ara::core
    )

    Add_Sanitizer_Options(${EXAMPLE_NAME})

add_test(${EXAMPLE_NAME} ${EXAMPLE_NAME})
endmacro()

add_example(nested_vectors)
add_example(pool-allocator-type)
add_example(smr-global-pool)
add_example(smr-map-example)
add_example(smr-then-container)
add_example(smr-then-pod)
add_example(smr-use-stack)
add_example(smr-vector-example)
add_example(tlsf-example)
add_example(tsmr-vector-example)
