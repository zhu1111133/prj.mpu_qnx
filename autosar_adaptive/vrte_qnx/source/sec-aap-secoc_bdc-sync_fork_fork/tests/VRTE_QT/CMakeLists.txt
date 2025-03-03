cmake_minimum_required(VERSION 3.15)

set(APP_NAME "qt_localReporter")

message(STATUS "Configure ${APP_NAME} in ${CMAKE_BUILD_TYPE}")

file(GLOB_RECURSE QT_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp )
add_executable(${APP_NAME}
    ${QT_SOURCES}
)

target_compile_options(${APP_NAME} PRIVATE "-Werror")
target_include_directories(${APP_NAME} 
    PRIVATE 
    ${PROJECT_SOURCE_DIR}/tests/VRTE_QT/Utils/
    ${CMAKE_SOURCE_DIR}/include/
    ${CMAKE_SOURCE_DIR}/source/bosch/vrte
)

target_link_libraries(${APP_NAME} 
    PRIVATE    
    c
    ${CORE_TYPES_LIBRARIES}
    ${FVM_LIBRARIES} 
    secoc-lib 
    GTest::gtest_main 
    GTest::gmock_main
    ${LOG_FRAMEWORK_IF_LIBRARIES}
)

install(TARGETS ${APP_NAME} DESTINATION share/test/bin/)

add_subdirectory(testObjects)

# generate configuration
set(ECUCFG_ENV_VAR "sec-aap-secoc/etc/ecu-cfg")
    
target_compile_definitions(${APP_NAME}
                            PRIVATE
                            ECUCFG_ENV_VAR_ROOTFOLDER=${ECUCFG_ENV_VAR}
)

include(vrteb_fs_cli)

set(BT_CONFIG_OUTDIR "${CMAKE_SOURCE_DIR}/_build/${ECUCFG_ENV_VAR}")
set(BT_CONFIG_ARXML ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/loggerCfg)
file(GLOB ARXML_FILES ${BT_CONFIG_ARXML}/*.arxml)

find_package(log-cfg-adaptor CONFIG REQUIRED)
IF(LOG_CFG_ADAPTOR_FOUND) 
    message(STATUS "crypto was found")
ELSE(LOG_CFG_ADAPTOR_FOUND) 
    MESSAGE(FATAL_ERROR "log-cfg-adaptor not found!")
ENDIF(LOG_CFG_ADAPTOR_FOUND)

vrteb_generate_ecucfg(
    GENERATE_CPP TRUE
    VERBOSE    
    OUTDIR ${BT_CONFIG_OUTDIR}
    ARXML  ${ARXML_FILES}
    ECUCFG_LIB bt_config_lib_log
    ECUCFG_COMMAND flatbuffers
    DSL ${LOG_CFG_ADAPTOR_SWCL_DSL}
    HEADER_SCHEMA "${BT_CONFIG_OUTDIR}/log_flatcfg.fbs"        
    BINARY_SCHEMA "${BT_CONFIG_OUTDIR}/log_flatcfg.fbs"
    BINARY_JSON_DATA "${BT_CONFIG_OUTDIR}/qtappsoftwarecluster/log_qtappprocess__QtAppSoftwareCluster_flatcfg.json"
)

add_dependencies(${APP_NAME} bt_config_lib_log)    

install(
    DIRECTORY ${BT_CONFIG_OUTDIR}/flatc/
    DESTINATION ${ECUCFG_ENV_VAR}
    FILES_MATCHING PATTERN "*.bin"
)

set(GEN_ECUCFG "${BT_CONFIG_OUTDIR}/flatc/log_qtappprocess__QtAppSoftwareCluster_flatcfg.bin")
set(LOCAL_RUN_ECUCFG "/tmp/${ECUCFG_ENV_VAR}/log_qtappprocess__QtAppSoftwareCluster_flatcfg.bin")

add_custom_target(copy_local_configuration ALL DEPENDS ${LOCAL_RUN_ECUCFG})
add_custom_command(OUTPUT ${LOCAL_RUN_ECUCFG}
                   COMMAND ${CMAKE_COMMAND} -E copy ${GEN_ECUCFG}
                   ${LOCAL_RUN_ECUCFG}
                   DEPENDS ${GEN_ECUCFG})

add_dependencies(copy_local_configuration bt_config_lib_log)    
