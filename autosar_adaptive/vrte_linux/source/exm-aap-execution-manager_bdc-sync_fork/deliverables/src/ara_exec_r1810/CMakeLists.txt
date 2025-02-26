#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
set( SRC_ARA_EXEC
           src/ExecutionClient.cpp
           src/VersionInfo_LibrbAraExec_R1810.cpp
           CACHE STRING "Sources for ara_exec_r1810"
           )


###########################################################################################
###################################### Static library #####################################
add_library (ara_exec_r1810 ${SRC_ARA_EXEC})

add_library (EXM::ARA_EXEC ALIAS ara_exec_r1810)

set_target_properties(ara_exec_r1810 PROPERTIES OUTPUT_NAME "rb-ara-exec")
set_property(TARGET ara_exec_r1810 PROPERTY POSITION_INDEPENDENT_CODE True)

target_link_libraries(ara_exec_r1810 EXM::UTILS EXM::EXCLT)


target_include_directories(ara_exec_r1810 PUBLIC ${EM_APPL}/deliverables/inc/R1810/)
target_include_directories(ara_exec_r1810 PUBLIC ${EM_APPL}/deliverables/src/ara_exec_r1810/inc)
target_include_directories(ara_exec_r1810 PUBLIC ${EM_APPL}/deliverables/src/exclt/inc/)

###########################################################################################
###################################### Shared library #####################################
add_library (ara_exec_r1810_shared SHARED src/Empty.cpp)

add_library (EXM::ARA_EXEC_SHARED ALIAS ara_exec_r1810_shared)

set_target_properties(ara_exec_r1810_shared PROPERTIES OUTPUT_NAME "rb-ara-exec")

target_link_libraries(ara_exec_r1810_shared EXM::UTILS)
target_link_libraries(ara_exec_r1810_shared -Wl,--whole-archive EXM::EXCLT -Wl,--no-whole-archive)
target_link_libraries(ara_exec_r1810_shared -Wl,--whole-archive EXM::ARA_EXEC -Wl,--no-whole-archive)

target_include_directories(ara_exec_r1810_shared PUBLIC ${EM_APPL}/deliverables/inc/R1810/)
target_include_directories(ara_exec_r1810_shared PRIVATE ${EM_APPL}/deliverables/src/ara_exec_r1810/inc)
target_include_directories(ara_exec_r1810_shared PRIVATE ${EM_APPL}/deliverables/src/exclt/inc)
target_include_directories(ara_exec_r1810_shared PRIVATE ${EM_APPL}/deliverables/src/utils/inc)

###########################################################################################
###################################### Installation #######################################
install (TARGETS ara_exec_r1810_shared DESTINATION lib COMPONENT ara_exec_r1810_shared PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
