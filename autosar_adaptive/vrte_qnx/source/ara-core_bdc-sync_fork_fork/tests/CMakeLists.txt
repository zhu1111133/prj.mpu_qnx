#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2018-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# ---- CTC Coverage ----

# Normally enabling code coverage would be done with compiler and linker flags.
# Unfortunately CTC requires using a special CMake function and target to link
# the CTC library to the binary, so we need a special option for it.
# There is no project-specific version of this option because it is expected
# that a build would be covered as a whole, not piecemeal.
option(
    ARA_TEST_CTC_COVERAGE
    "Enable CTC code coverage for tests in ARA projects"
    OFF
)
mark_as_advanced(ARA_TEST_CTC_COVERAGE)


################################ UT WORKAROUND PT1 ################################
# Quick workaround to deploy UT dependent libraries to Cloudia image.
# Specifically do NOT use Conan exported CMake variables here, as it
# breaks the Native Linux Builds.

set(UT_LIBPATH "${CMAKE_SOURCE_DIR}/ut_libs")
file(MAKE_DIRECTORY ${UT_LIBPATH})

####### See tests/VRTE_UT/<ar-version>/InitDeinit_UT/CMakeLists.txt for Pt2 #######
############################## UT WORKAROUND ENDS #################################

# Add special targets to only build/install certain parts.
# These can be called with:
# _build> cmake --build . --target <target>
add_custom_target(build_library)
add_custom_target(install_library
    COMMAND "${CMAKE_COMMAND}"
    --install .
    --component=library
    COMMENT "Install Library"
    DEPENDS build_library
)

if(ARA_CORE_BUILD_TESTING)
    # BTs
    add_custom_target(build_BT)
    add_custom_target(install_BT
        COMMAND "${CMAKE_COMMAND}"
        --install .
        --component=BT
        COMMENT "Install BTs"
        DEPENDS build_BT
    )
    # CTs
    add_custom_target(build_CT)
    add_custom_target(install_CT
        COMMAND "${CMAKE_COMMAND}"
        --install .
        --component=CT
        COMMENT "Install CTs"
        DEPENDS build_CT
    )
    # UTs
    add_custom_target(build_UT)
    add_custom_target(install_UT
        COMMAND "${CMAKE_COMMAND}"
        --install .
        --component=UT
        COMMENT "Install UTs"
        DEPENDS build_UT
    )
endif()

# Set the output directory for NATIVE LINUX BUILD test reports
set(UT_RESULT_DIR "${CMAKE_SOURCE_DIR}/_build_Linux_native/ctest_reports/_ut")
set(CT_RESULT_DIR "${CMAKE_SOURCE_DIR}/_build_Linux_native/ctest_reports/_ct")
set(BT_RESULT_DIR "${CMAKE_SOURCE_DIR}/_build_Linux_native/ctest_reports/_bt")

#name of the ban_heap library
set(BAN_HEAP_TARGET "ban_heap")

# load testing cmake interface library
include(${PROJECT_SOURCE_DIR}/tests/VRTE_UT/coretypes-testing.cmake)

add_subdirectory(heap)
add_subdirectory(VRTE_BT)
add_subdirectory(VRTE_CT)
#add_subdirectory(VRTE_UT)

if (_ARA_CORE_GCOV_INSTRUMENT)
    declare_coverage_target()
endif()
