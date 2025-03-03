set(COMMON_DIR ${PRD_DIR}/common)
include(${PRD_DIR}/base.cmake)

# set CXX flags after base.cmake to get the more tolerant context
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} \
    -std=c++14 \
    -Wall \
    -Wno-undef \
    -Wno-useless-cast \
    -Wno-conversion \
    -Wno-shift-count-overflow \
    -fprofile-arcs \
    -ftest-coverage \
    -D_GLIBCXX_USE_C99=1 \
    -Wno-noexcept-type \
    -Wno-strict-aliasing \
    -fno-strict-aliasing")

# unused-variable is not an error in gtest as Log is disabled which causes variables unused
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-unused-variable -g")

set(CONTEXT_DIR ${PRD_DIR}/context)
set(EXM_DIR ${PRD_DIR}/slm)
set(EXM_UTILS_DIR ${EXM_DIR}/src/utils)
set(PRD_GTEST_DIR ${PRD_DIR}/prd_gtest)
set(EM_DELIVERABLES_ROOT ${EXM_DIR})

include(${CONTEXT_DIR}/default_options.cmake)

include(${CONTEXT_DIR}/fdbus.cmake)

add_compile_options(-g -O0)
add_definitions("-D__LINUX__")
add_definitions("-DUNIT_TEST")

#################################################################################
if(DEFINED FDBUS_VERSION)
    message("tools-- FDBUS_VERSION: FDBUS_VERSION_${FDBUS_VERSION}")
    if(FDBUS_VERSION STREQUAL "5_4")
        set(FDBUS_HEADERS ${CMAKE_INSTALL_PREFIX}/usr/include/fdbus)
    else()
        set(FDBUS_HEADERS ${CMAKE_INSTALL_PREFIX}/usr/include/common_base)
    endif()
else()
    set(FDBUS_HEADERS ${CMAKE_INSTALL_PREFIX}/usr/include/common_base)
endif()


if (NOT LCM_URL)
    set(LCM_URL "com.bosch.cm.lcm")
endif()
add_definitions(-DLCM_URL="${LCM_URL}")
message(STATUS "Gtest Setting fdbus lcm url: ${LCM_URL}")

add_subdirectory(${PRD_GTEST_DIR}/fake_log fake_log)


if (USE_PARSER_FORMAT STREQUAL "XML")
    if(DEFINED IDL_GEN_ROOT)
    else()
        set(IDL_GEN_ROOT ${CMAKE_CURRENT_BINARY_DIR})
    endif()

    set(PROTOBUF_GEN_ROOT ${IDL_GEN_ROOT}/idl-gen)

    include(${CONTEXT_DIR}/xml2.cmake)
    file(GLOB EM_GTEST_CONFIG_LOADER_PARSER_CODE
        "${EM_DELIVERABLES_ROOT}/src/node_parser/src/prd_node_parser/xml_parser/*.cpp"
        "${PRD_GTEST_DIR}/src/XmlParserTest/*.cpp"
        "${PRD_GTEST_DIR}/src/LcmClientTest/pb/*.cpp"
        "${PRD_GTEST_DIR}/common/src/xml2/*.cpp"
        "${PRD_GTEST_DIR}/../xml_parser/src/*.cpp"
        "${PRD_GTEST_DIR}/../xml_parser/src/xml2_proxy/*.cpp")

    set(PROTO_FILES
        ${IDL_GEN_ROOT}/idl-gen/com.bosch.cm.housekeeping.susdif.pb.cc)        
elseif (USE_PARSER_FORMAT STREQUAL "FLATBUFFERS")
    include(${CONTEXT_DIR}/flatbuffers.cmake)
    file(GLOB EM_GTEST_CONFIG_LOADER_PARSER_CODE
        "${PRD_GTEST_DIR}/src/LcmClientTest/signal/*.cpp"
        "${PRD_GTEST_DIR}/src/FlatbuffersParserTest/*.cpp"
        "${PRD_GTEST_DIR}/../flatbuffers_parser/src/*.cpp"
        "${EM_DELIVERABLES_ROOT}/src/node_parser/src/prd_node_parser/flatbuffers_parser/*.cpp"
        "${PRD_GTEST_DIR}/common/src/flatbuffers/*.cpp")    
else ()
    message(FATAL_ERROR "Invalid format used, USE_PARSER_FORMAT: ${USE_PARSER_FORMAT}")
endif()


file(GLOB EM_GTEST_LCM_CLIENT "${EM_DELIVERABLES_ROOT}/src/lcm_client/src/*.cpp")
if (USE_COM_MODE STREQUAL "FDBUS")
    file(GLOB EM_GTEST_LCM_CLIENT_FDBUS "${EM_DELIVERABLES_ROOT}/src/lcm_client/src/protobuf_client/fdbus/FdbusSusdClient.cpp")
    file(GLOB EM_GTEST_LCM_CLIENT_PB "${EM_DELIVERABLES_ROOT}/src/lcm_client/src/protobuf_client/*.cpp")

    list(APPEND EM_GTEST_LCM_CLIENT
        ${EM_GTEST_LCM_CLIENT_FDBUS}
        ${EM_GTEST_LCM_CLIENT_PB})
elseif (USE_COM_MODE STREQUAL "SIGNAL")
    file(GLOB EM_GTEST_LCM_CLIENT_SIGNAL 
        "${EM_DELIVERABLES_ROOT}/src/lcm_client/src/signal_client/*.cpp")
    list(APPEND EM_GTEST_LCM_CLIENT
        ${EM_GTEST_LCM_CLIENT_SIGNAL})
else ()
    message(FATAL_ERROR "Invalid com mode USE_COM_MODE: ${USE_COM_MODE}")
endif()


file(GLOB EM_GTEST_SOURCE1
    ${PRD_GTEST_DIR}/src/*.cpp
    ${PRD_GTEST_DIR}/src/LcmClientTest/*.cpp)

file(GLOB_RECURSE EM_GTEST_SOURCE2
    ${PRD_GTEST_DIR}/src/PrdLinuxTest/*.cpp 
    ${PRD_GTEST_DIR}/src/PrdBaseTest/*.cpp 
    ${PRD_GTEST_DIR}/src/UtilsTest/*.cpp 
    ${PRD_GTEST_DIR}/src/SysmonTest/*.cpp
    ${PRD_GTEST_DIR}/src/NodeParserTest/*.cpp
    ${PRD_GTEST_DIR}/src/AppLauncherTest/*.cpp
    ${PRD_GTEST_DIR}/src/LauncherTest/*.cpp
    ${PRD_GTEST_DIR}/src/StartupLauncherTest/StartupLauncherTest.cpp
    ${PRD_GTEST_DIR}/src/CommonTest/*.cpp
    ${PRD_GTEST_DIR}/src/PidGetHelperTest/*.cpp 
    ${PRD_GTEST_DIR}/src/ShutdownHandlerTest/*.cpp 
)

function(REMOVE_ITEMS_BY_REGEX LIST_VAR REGEX)
    set(TEMP_LIST ${${LIST_VAR}})
    foreach(ITEM IN LISTS TEMP_LIST)
        if(ITEM MATCHES ${REGEX})
            list(REMOVE_ITEM ${LIST_VAR} ${ITEM})
        endif()
    endforeach()
endfunction()

file(GLOB EM_GTEST_FAKE_FACTORIES_SOURCE "${PRD_GTEST_DIR}/common/fake_factories/ApplicationInstanceFactory.cpp")
file(GLOB EM_GTEST_FUNCTION_REPLACEMENT_SOURCE "${PRD_GTEST_DIR}/common/function_replacement/*.cpp")
file(GLOB EM_GTEST_APP_LAUNCH_SOURCE "${EM_DELIVERABLES_ROOT}/src/app_launcher/src/*.cpp")
file(GLOB EM_GTEST_APP_WORK_SOURCE "${EM_DELIVERABLES_ROOT}/src/app_worker/src/*.cpp")
# EM is combination of subclass, exclude
file(GLOB EM_GTEST_EXECUTION_SOURCE "${EM_DELIVERABLES_ROOT}/src/execution_manager/src/StartupLauncher.cpp")

file(GLOB EM_GTEST_FDS_SOURCE "${EM_DELIVERABLES_ROOT}/src/fds/src/*.cpp")
file(GLOB EM_GTEST_LAUNCHER_SOURCE "${EM_DELIVERABLES_ROOT}/src/launcher/src/*.cpp")

file(GLOB EM_GTEST_MAIN_SOURCE "${EM_DELIVERABLES_ROOT}/src/main/src/*.cpp")
file(GLOB EM_GTEST_CONFIG_LOADER_SOURCE "${EM_DELIVERABLES_ROOT}/src/node_parser/src/*.cpp")
file(GLOB EM_GTEST_PM_BASE_SOURCE "${EM_DELIVERABLES_ROOT}/src/pm_base/src/*.cpp")
# file(GLOB EM_GTEST_PM_LINUX_SOURCE "${EM_DELIVERABLES_ROOT}/src/pm_linux/src/*.cpp" "${EM_DELIVERABLES_ROOT}/src/pm_linux/src/dummy/*.cpp" )
file(GLOB EM_GTEST_SHUTDOWN_SOURCE "${EM_DELIVERABLES_ROOT}/src/shutdown_handler/src/*.cpp")
file(GLOB EM_GTEST_SYSMON_SOURCE "${EM_DELIVERABLES_ROOT}/src/sysmon/src/*.cpp" "${PRD_DIR}/get_pid/*.cpp")
file(GLOB EM_GTEST_UNTILS_SOURCE "${EM_DELIVERABLES_ROOT}/src/utils/src/*.cpp")

REMOVE_ITEMS_BY_REGEX(EM_GTEST_UNTILS_SOURCE "TimeoutServer.cpp")

file(GLOB EM_GTEST_PID_GET_HELPER_SOURCE "${PRD_GTEST_DIR}/../pid_get_helper/get_pid/*.cpp")

file(GLOB EM_GTEST_NODE_ADJUSTER_SOURCE "${PRD_GTEST_DIR}/../node_adjuster/src/*.cpp")

file(GLOB OUT_PRD_CONFIGURATION_FILES
    "${PRD_GTEST_DIR}/output/*.xml"
    "${PRD_GTEST_DIR}/output/*.bin")


if(NOT DEFINED TEST_CONFIGURATION_FILES_DIR)
    message(FATAL_ERROR "TEST_CONFIGURATION_FILES_DIR not set which is used to configured the app information!")
endif()
add_custom_target(TARGET_PRD_CONFIG_FILES
    COMMAND mkdir -p ${TEST_CONFIGURATION_FILES_DIR}/prd_ThisIsADirectory_flatcfg.bin
    COMMAND cp ${OUT_PRD_CONFIGURATION_FILES} ${TEST_CONFIGURATION_FILES_DIR}/)

    
include_directories(
    ${COMMON_DIR}
    ${PRD_DIR}    
    ${PROTOBUF_GEN_ROOT}
    ${IDL_GEN_ROOT}
    ${FDBUS_HEADERS} 
    ${PRD_GTEST_DIR}
    ${PRD_GTEST_DIR}/inc
    ${PRD_GTEST_DIR}/common
    ${PRD_GTEST_DIR}/common/function_replacement
    ${EM_DELIVERABLES_ROOT}/src/app_launcher/inc
    ${EM_DELIVERABLES_ROOT}/src/app_launcher/src
    ${EM_DELIVERABLES_ROOT}/src/app_worker/inc
    ${EM_DELIVERABLES_ROOT}/src/execution_manager/inc
    ${EM_DELIVERABLES_ROOT}/src/fds/inc
    ${EM_DELIVERABLES_ROOT}/src/launcher/inc
    ${EM_DELIVERABLES_ROOT}/src/lcm_client/inc
    ${EM_DELIVERABLES_ROOT}/src/lcm_client/inc/fdbus
    ${EM_DELIVERABLES_ROOT}/src/main/inc
    ${EM_DELIVERABLES_ROOT}/src/node_parser/inc
    ${EM_DELIVERABLES_ROOT}/src/node_parser/src/prd_node_parser
    ${EM_DELIVERABLES_ROOT}/src/node_parser/src/prd_node_parser/include
    ${EM_DELIVERABLES_ROOT}/src/pm_base/inc
    # ${EM_DELIVERABLES_ROOT}/src/pm_linux/inc
    ${EM_DELIVERABLES_ROOT}/src/shutdown_handler/inc
    ${EM_DELIVERABLES_ROOT}/src/sysmon/inc
    ${EM_DELIVERABLES_ROOT}/src/sysmon/inc/sm
    ${EM_DELIVERABLES_ROOT}/src/utils/inc/utils/c
    ${EM_DELIVERABLES_ROOT}/src/utils/inc    
    ${PRD_GTEST_DIR}/../xml_parser/include
    ${PRD_GTEST_DIR}/../flatbuffers_parser/include
    ${PRD_GTEST_DIR}/../pid_get_helper  
    ${PRD_GTEST_DIR}/../node_adjuster/include)

set(ALL_COMMON_CODE
    ${PROTO_FILES}
    ${EM_GTEST_SOURCE1} 
    ${EM_GTEST_SOURCE2}
    ${MOCK_IMPLEMENTED_SOURCE_CODE}
    ${EM_GTEST_FAKE_FACTORIES_SOURCE} 
    ${EM_GTEST_FUNCTION_REPLACEMENT_SOURCE} 
    ${EM_GTEST_APP_LAUNCH_SOURCE}
    ${EM_GTEST_APP_WORK_SOURCE}
    ${EM_GTEST_CONFIG_LOADER_SOURCE}
    ${EM_GTEST_CONFIG_LOADER_PARSER_CODE}
    ${EM_GTEST_EXECUTION_SOURCE}
    ${EM_GTEST_EXM_ECUCFG_SOURCE}
    ${EM_GTEST_FDS_SOURCE}
    ${EM_GTEST_LAUNCHER_SOURCE}
    ${EM_GTEST_FUNCTION_ACCESSOR_SOURCE}
    ${EM_GTEST_LCM_CLIENT}
    ${EM_GTEST_LDR_SOURCE}
    ${EM_GTEST_LOG_SOURCE}
    ${EM_GTEST_LOG_PRINTF_SOURCE}
    ${EM_GTEST_PM_BASE_SOURCE}
    ${EM_GTEST_PM_LINUX_SOURCE}
    ${EM_GTEST_SYSMON_SOURCE}
    ${EM_GTEST_UNTILS_SOURCE}
    ${EM_GTEST_SHUTDOWN_SOURCE}
    ${EM_GTEST_PID_GET_HELPER_SOURCE}
    ${EM_GTEST_NODE_ADJUSTER_SOURCE})
