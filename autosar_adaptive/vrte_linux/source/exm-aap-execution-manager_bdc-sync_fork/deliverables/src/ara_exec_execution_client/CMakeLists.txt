#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# ara_exec_r1911 depends on aracore and there is a warning there (being treated as errors)
# hence using cmake flags without -Werror flag

set (CMAKE_CXX_FLAGS "${EM_CMAKE_CXX_FLAGS_NO_WERROR}")

if(${AR_VERSION} STREQUAL "R1911")
set( SRC_ARA_EXEC_EXECUTION_CLIENT
    src/ExecutionClientR1911.cpp
    src/VersionInfo_LibrbAraExec.cpp
    CACHE STRING "Sources for ara_exec_r1911"
    )
elseif(${AR_VERSION} STREQUAL "R2011")
set( SRC_ARA_EXEC_EXECUTION_CLIENT
    src/ExecutionClientR2011.cpp
    src/VersionInfo_LibrbAraExec.cpp
    CACHE STRING "Sources for ara_exec_r2011"
    )
elseif(${AR_VERSION} STREQUAL "R2111")
set( SRC_ARA_EXEC_EXECUTION_CLIENT
    src/ExecutionClientR2111.cpp
    src/VersionInfo_LibrbAraExec.cpp
    CACHE STRING "Sources for ara_exec_r2111"
    )
endif()

###########################################################################################
###################################### Static library #####################################
add_library (ara_exec_execution_client ${SRC_ARA_EXEC_EXECUTION_CLIENT})

add_library (EXM::ARA_EXEC ALIAS ara_exec_execution_client)

set_target_properties(ara_exec_execution_client PROPERTIES OUTPUT_NAME "rb-ara-exec")
set_property(TARGET ara_exec_execution_client PROPERTY POSITION_INDEPENDENT_CODE True)

target_link_libraries(ara_exec_execution_client EXM::UTILS EXM::EXCLT)

target_include_directories(ara_exec_execution_client PRIVATE ${EM_APPL}/deliverables/inc/${AR_VERSION}/
                                                  ${EM_APPL}/deliverables/src/utils/inc
                                                  ${EM_APPL}/deliverables/src/exclt/inc)
target_include_directories(ara_exec_execution_client PUBLIC  ${EM_APPL}/deliverables/src/ara_exec_execution_client/inc
                                                  ${CMAKE_CURRENT_SOURCE_DIR}/inc
                                                  $<BUILD_INTERFACE:${core-types_INCLUDE_DIR}>)


###########################################################################################
###################################### Shared library #####################################
add_library (ara_exec_execution_client_shared SHARED src/Empty.cpp)

add_library (EXM::ARA_EXEC_SHARED ALIAS ara_exec_execution_client_shared)

set_target_properties(ara_exec_execution_client_shared PROPERTIES OUTPUT_NAME "rb-ara-exec")

target_link_libraries(ara_exec_execution_client_shared EXM::UTILS)
target_link_libraries(ara_exec_execution_client_shared -Wl,--whole-archive EXM::EXCLT -Wl,--no-whole-archive)
target_link_libraries(ara_exec_execution_client_shared -Wl,--whole-archive EXM::ARA_EXEC -Wl,--no-whole-archive)
target_link_libraries(ara_exec_execution_client_shared -Wl,--whole-archive EXM::THCLT -Wl,--no-whole-archive)

target_include_directories(ara_exec_execution_client_shared PRIVATE ${EM_APPL}/deliverables/src/utils/inc
                                                  ${EM_APPL}/deliverables/src/exclt/inc)
target_include_directories(ara_exec_execution_client_shared PUBLIC  ${EM_APPL}/deliverables/inc/${AR_VERSION}/
                                                  ${EM_APPL}/deliverables/src/ara_exec_execution_client/inc
                                                  ${CMAKE_CURRENT_SOURCE_DIR}/inc
                                                  $<BUILD_INTERFACE:${core-types_INCLUDE_DIR}>)


###########################################################################################
###################################### Installation #######################################
install (TARGETS ara_exec_execution_client_shared DESTINATION lib COMPONENT execution_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

if(TARGET exm_execution_client)
    install (TARGETS ara_exec_execution_client DESTINATION lib COMPONENT exm_execution_client )
    install (TARGETS ara_exec_execution_client_shared DESTINATION lib COMPONENT exm_execution_client )
endif()