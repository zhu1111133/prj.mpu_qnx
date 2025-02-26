#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

macro(Add_Sanitizer_Options TARGET)
    if(_ARA_CORE_ADDRESS_SANITIZER)
        target_compile_options(${TARGET} PRIVATE -fsanitize=address)
        target_link_options(${TARGET} PRIVATE -fsanitize=address)
    endif()

    if(_ARA_CORE_LEAK_SANITIZER)
        target_compile_options(${TARGET} PRIVATE -fsanitize=leak)
        target_link_options(${TARGET} PRIVATE -fsanitize=leak)
    endif()

    if(_ARA_CORE_THREAD_SANITIZER)
        target_compile_options(${TARGET} PRIVATE -fsanitize=thread)
        target_link_options(${TARGET} PRIVATE -fsanitize=thread)
    endif()

    if(_ARA_CORE_UNDEFINED_SANITIZER)
        target_compile_options(${TARGET} PRIVATE -fsanitize=undefined)
        target_link_options(${TARGET} PRIVATE -fsanitize=undefined)
    endif()
endmacro()
