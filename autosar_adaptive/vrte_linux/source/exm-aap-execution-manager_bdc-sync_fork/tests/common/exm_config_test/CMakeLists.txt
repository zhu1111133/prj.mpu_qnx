#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


add_library (ExMConfig_test_common SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

set_target_properties(ExMConfig_test_common PROPERTIES OUTPUT_NAME "ExMConfig")

target_include_directories(ExMConfig_test_common PRIVATE ./src/)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/log/inc)

