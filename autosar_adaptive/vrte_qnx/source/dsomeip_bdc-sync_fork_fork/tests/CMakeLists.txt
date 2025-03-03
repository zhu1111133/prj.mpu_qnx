
include(cmake/Helpers.cmake)

# GTEST
find_package(GTest 1.8 REQUIRED CONFIG)
# vrte_fs required for dsomeip json and flatcfg
find_package(VrteFsProcessorCli REQUIRED)

# collect paths of external linked libs dependencies

find_library(flatcfg libflatcfg.so REQUIRED)

set(bt_link_libs "")
list(APPEND bt_link_libs ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES})
list(APPEND bt_link_libs ${LOG_FRAMEWORK_IF_LIBRARIES})
list(APPEND bt_link_libs ${COM-SOMEIP_LIBRARIES})
list(APPEND bt_link_libs ${secoc-lib_LIBRARIES})
list(APPEND bt_link_libs ${flatcfg})
list(APPEND bt_link_libs ${ECUCFG_LIB_LIBRARIES})
list(REMOVE_DUPLICATES bt_link_libs)
list(FILTER bt_link_libs INCLUDE REGEX "^/" )
list(TRANSFORM bt_link_libs PREPEND "        {\"srcPath\": \"")
list(TRANSFORM bt_link_libs APPEND "\", \"tgtPath\": \"/opt/vrte/lib\"}")
set(ut_link_libs ${bt_link_libs})
set(rt_link_libs ${bt_link_libs})
if (coverage)
    list(APPEND ut_link_libs "        {\"srcPath\": \"${CMAKE_BINARY_DIR}/tests/UTs/libctchota.so\", \"tgtPath\": \"/opt/vrte/lib\"}\n")
endif()
list(JOIN bt_link_libs ",\n" bt_link_libs)
list(JOIN ut_link_libs ",\n" ut_link_libs)
list(JOIN rt_link_libs ",\n" rt_link_libs)


# Workaround: Don't warn about undefined preprocessor values, pops up in gtest.
add_compile_options(-Wno-undef)

# Put this here for now, could be a separate module later
set(TESTING_RUNNER_CMD python3 "${CMAKE_SOURCE_DIR}/tools/pete/pete_com/main.py" -m ${MACHINE_CFG})

# ARA_HEADER used in some test subfolders
set(ARA_HEADER "ar_21_11")

if(build_qualification_tests OR build_TC8_tests)
# Add subdirectory common, which enables usage of the com_test_common library with new mocks etc.
add_subdirectory(common)
endif(build_qualification_tests OR build_TC8_tests)

if(build_qualification_tests)
add_subdirectory(BTs/utils)
add_subdirectory(BTs_DSOMEIP)
add_subdirectory(RTs)
add_subdirectory(RTs/utils)
endif(build_qualification_tests)

if(build_TC8_tests)
add_subdirectory(TC8)
endif(build_TC8_tests)

if(build_unit_tests)
add_subdirectory(VRTE_UT)
endif(build_unit_tests)
