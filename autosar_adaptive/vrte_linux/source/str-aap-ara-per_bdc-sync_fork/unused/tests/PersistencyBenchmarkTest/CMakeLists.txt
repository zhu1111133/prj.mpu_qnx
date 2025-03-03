# @copyright 2021 Robert Bosch GmbH. All rights reserved.

set(APP_NAME persistency_benchmark)
set(APP_EXECUTABLE ${APP_NAME})

find_package(core-types REQUIRED)

# Application
set(ADAPTIVEAUTOSARAPPLICATION_SRC
    src/PersistencyBenchmarkTest.cpp
    src/GlobalConfigs.cpp
    src/GtestPropertyRecorder.cpp
    )

# Build adaptive application (incl. Core glue code)
add_executable(${APP_EXECUTABLE} ${ADAPTIVEAUTOSARAPPLICATION_SRC})

target_include_directories(${APP_EXECUTABLE}
    PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>
    $<BUILD_INTERFACE:${core-types_INCLUDE_DIR}>
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
    # link directories only if it was found.
    $<$<BOOL:${log-framework-if_FOUND}>:${log-framework-if_INCLUDE_DIRS}>
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    )

set_target_properties(
    ${APP_EXECUTABLE}
    PROPERTIES
    OUTPUT_NAME ${APP_EXECUTABLE}
    EXPORT_NAME ${APP_EXECUTABLE}
    )

#generate the ecucfg
set(BNCHMRK_TEST_ARXML_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_benchmark.arxml
    ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
    ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml
    )

set(ecucfg_lib_name benchmark_test_ecucfg)

vrteb_generate_ecucfg(
    OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/gen
    ECUCFG_LIB ${ecucfg_lib_name}
    ARXML ${BNCHMRK_TEST_ARXML_FILES}
    OTHER_TOOL_OPTIONS "-fc" "str"
    OTHER_TOOL_OPTIONS "-sc" "SWCL_1"
)

target_link_libraries(${APP_EXECUTABLE}
    # link the library only if it was found.
    "$<$<BOOL:${log-framework-if_FOUND}>:${log-framework-if_LIBRARIES}>"
    ${core-types_LIBRARIES}
    $<$<BOOL:${OS_QNX}>:-lsocket>
    rb-per
    data-vrte::Testing
    ${ecucfg_lib_name}
    )

set (test_inst_path ${CMAKE_INSTALL_DATAROOTDIR}/test/${APP_NAME})
#install the built test
install(
    TARGETS ${APP_NAME}
    RUNTIME DESTINATION ${test_inst_path}
    )
#install the gen ecucfg and setup script
install(
    FILES
    ${CMAKE_CURRENT_BINARY_DIR}/gen/swcl_1/STR_proc_StrBenchmark__SWCL_1_nodeData.ecucfg
    ${CMAKE_CURRENT_SOURCE_DIR}/setup.sh
    DESTINATION ${test_inst_path}
    )
