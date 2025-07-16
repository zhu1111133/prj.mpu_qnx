#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (ExMConfig_Legacy SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

add_library (EXM::LEGACY_CONFIG ALIAS ExMConfig_Legacy)

set_target_properties(ExMConfig_Legacy PROPERTIES OUTPUT_NAME "ExMConfig")

target_include_directories(ExMConfig_Legacy PRIVATE ./src/)
target_include_directories(ExMConfig_Legacy PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_Legacy PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_Legacy PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_Legacy PRIVATE ${EM_APPL}/deliverables/src/log/inc)
set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/_ut_libs")
file(MAKE_DIRECTORY ${UT_LIBPATH})
install(TARGETS ExMConfig_Legacy LIBRARY DESTINATION  ${UT_LIBPATH})

if(TARGET exm_state_client)
install(TARGETS ExMConfig_Legacy DESTINATION _ut_libs COMPONENT exm_state_client)
endif()