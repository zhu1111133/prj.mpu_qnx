#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (ExMConfig_em_full SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

set_target_properties(ExMConfig_em_full PROPERTIES OUTPUT_NAME "ExMConfig") 

target_include_directories(ExMConfig_em_full PRIVATE ./src/)
target_include_directories(ExMConfig_em_full PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_em_full PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_em_full PRIVATE ${EM_APPL}/deliverables/src/utils/inc)              
                
target_link_libraries(ExMConfig_em_full
    EXM::TEST_COMMON EXM::LOG)

if (${BUILD_CT} MATCHES "TRUE")
#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS ExMConfig_em_full DESTINATION tests/CT/em_full COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif()
