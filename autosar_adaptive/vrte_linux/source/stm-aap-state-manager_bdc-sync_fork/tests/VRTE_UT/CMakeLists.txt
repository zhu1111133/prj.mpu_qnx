#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if(DO_COVERAGE)
    if ("${CMAKE_SYSTEM_NAME}" STREQUAL "QNX")
        set(CTC_INI_FILE "$ENV{CTCHOME}/RB_compiler_configs/ctc_qcc.ini")
    else()
        set(CTC_INI_FILE "$ENV{CTCHOME}/RB_compiler_configs/ctc_gcc.ini")
    endif()
else()
    set(CTC_INI_FILE "undefined")
endif()

add_subdirectory(cm_component)
add_subdirectory(cm_componentmanager)
add_subdirectory(cm_componentpluginbase)
add_subdirectory(common_configmanager)
add_subdirectory(common_nmconfig)
add_subdirectory(common_event)
add_subdirectory(common_eventloop)
add_subdirectory(common_logging)
add_subdirectory(common_pluginmanager)
add_subdirectory(common_stringutils)
add_subdirectory(common_thread_std)
add_subdirectory(common_timeoutthread)
add_subdirectory(common_version)
add_subdirectory(eh_eventhandler)
add_subdirectory(eh_eventnames)
add_subdirectory(fgm_functiongroup)
add_subdirectory(fgm_functiongroupmanager)
add_subdirectory(osm)
add_subdirectory(sm_startupmanager)
add_subdirectory(nm_networkmanager)
add_subdirectory(sh_alivesupervision)
add_subdirectory(sh_supervisionhandler)
