# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

include(${PROJ_ROOT}/cmake/qnx_aarch64_vrte.cmake)

########   FINDING NEEDED PACKAGES BELOW  #######
find_package(com-communication-manager CONFIG REQUIRED)
find_package(log-framework-core CONFIG REQUIRED)
find_package(log-framework-if CONFIG REQUIRED)
find_package(ucm-vpkgmanager CONFIG REQUIRED)
find_package(ucm-pkgmanager-ara CONFIG REQUIRED)


include_directories(
        ${com-communication-manager_INCLUDE_DIRS}
        ${ucm-pkgmanager-ara_INCLUDE_DIRS}
        ${exm-executionclient_INCLUDE_DIRS}
        )


################################################################################
## Process mock directories
################################################################################


################################################################################
## Process LIB_UT directories
################################################################################

set(GTEST_MAIN_BIN otaclient_ut_test)
aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/ TEST_LIB_SRC_LIST)

include_directories(${GTEST_INCLUDE_DIRS})
message(STATUS GTEST_INCLUDE_DIRS=${GTEST_INCLUDE_DIRS})

include_directories(
        ${PROJ_ROOT}/src/app/otaclient/Components/UCMMHandler/inc/
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mocks/vrte_if/
)
add_executable(${GTEST_MAIN_BIN} ${TEST_LIB_SRC_LIST})
target_link_libraries(${GTEST_MAIN_BIN} gtest_main gtest Utility)
message(STATUS GTEST_BOTH_LIBRARIES=${GTEST_BOTH_LIBRARIES})

message(STATUS "##################################################")
message(STATUS "# Run Gtest On Linux")
message(STATUS "##################################################")

include(${PROJ_ROOT}/cmake/rungtest.cmake)

run_gtest(
        TARGET ${GTEST_MAIN_BIN}
        OUTDIR tests/LIB_UT
)