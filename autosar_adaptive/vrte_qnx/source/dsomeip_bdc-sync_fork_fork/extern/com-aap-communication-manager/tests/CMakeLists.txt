
include(cmake/Helpers.cmake)

include(vrteb_modify_flags)

# GTEST
find_package(GTest 1.8 REQUIRED CONFIG)

# Find log-ecucfg-adaptor to get LOG ecucfgdsl location path
find_package(log-cfg-adaptor REQUIRED)
if(LOG_CFG_ADAPTOR_FOUND)
   message(STATUS "log-cfg-adaptor found")
else()
   message(FATAL_ERROR "log-cfg-adaptor not found")
endif()

# collect paths of external linked libs dependencies

find_library(flatcfg libflatcfg.so REQUIRED)

set(bt_link_libs "")
# TODO:
# Would need recursive function to get all dependent libs.
# The cleanest solution would be getting all dependent libs during generate time,
# only then we can access the LOCATION target property required for full paths to self-built libs.
# At that time we could also directly check the generated link.txt file, though,
# it has all transitive dependencies already resolved.
get_target_property(tmp pipc BINARY_DIR)
list(APPEND bt_link_libs "${tmp}/libpipc.so")
get_target_property(tmp com-communication-manager BINARY_DIR)
list(APPEND bt_link_libs "${tmp}/libcom-communication-manager.so")
list(APPEND bt_link_libs ${LOG_FRAMEWORK_IF_LIBRARIES})
# Workaround: .so.24 file is missing in the cmake infrastructure
list(APPEND bt_link_libs "${CONAN_LIB_DIRS_WOLFSSL}/libwolfssl.so.24")
file(GLOB gtest_files "${CONAN_LIB_DIRS_GOOGLETEST-VRTE}/*.so*")
list(APPEND bt_link_libs ${gtest_files})
get_target_property(tmp_libs someip_domain_gateway INTERFACE_LINK_LIBRARIES)
foreach(lib ${tmp_libs})
    if(TARGET ${lib})
        get_target_property(dependent_libs ${lib} INTERFACE_LINK_LIBRARIES)
        foreach(dependent_lib ${dependent_libs})
            if (${dependent_lib} MATCHES "\.so.*$")
                list(APPEND bt_link_libs ${dependent_lib})
            endif()
        endforeach()
    endif()
endforeach()
list(REMOVE_DUPLICATES bt_link_libs)
list(FILTER bt_link_libs INCLUDE REGEX "^/" )
list(TRANSFORM bt_link_libs PREPEND "        {\"srcPath\": \"")
list(TRANSFORM bt_link_libs APPEND "\", \"tgtPath\": \"/opt/vrte/lib\"}")

# Remove lib dependency to pipc & com for UTs
list(SUBLIST bt_link_libs 2 -1 ut_link_libs)
list(JOIN bt_link_libs ",\n" bt_link_libs)
list(JOIN ut_link_libs ",\n" ut_link_libs)

# add to parent scope for the examples. Can be deleted with upper TODO.
set(bt_link_libs "${bt_link_libs}" PARENT_SCOPE)

# Add subdirectory common, which enables usage of the com_test_common library with new mocks etc.
add_subdirectory(common)

add_subdirectory(VRTE_BT/utils)

if(COM_BUILD_BINARY_TESTS)
    add_subdirectory(VRTE_BT)
endif()

if(COM_BUILD_COMPONENT_TESTS)
    add_subdirectory(VRTE_CT)
endif()

if(COM_BUILD_UNIT_TESTS)
    add_subdirectory(VRTE_UT)
endif()

if(COM_BUILD_BENCHMARKS)
    add_subdirectory(BMs)
endif()

if (COM_BUILD_HEAP_FREE_EXAMPLES)
    add_subdirectory(examples_heap_free)
endif()

if(COM_BUILD_FTL_SCA)
    add_subdirectory(ftl_sca_coverage)
endif()

# Check for forbidden keywords in the source code
# Breaks the build if any violations are found
set(keyword_violation_input ${PROJECT_SOURCE_DIR}/extern/p-ipc/tools/keyword_check/forbidden_keywords.txt)
add_custom_target(com_keyword_checker ALL
    COMMAND python3 ${PROJECT_SOURCE_DIR}/extern/p-ipc/tools/keyword_check/check_keywords.py
        --keywords ${keyword_violation_input}
        --directory ${PROJECT_SOURCE_DIR}/source/daemon ${PROJECT_SOURCE_DIR}/com-aap-generator-templates/
        --fail-on-violation
    DEPENDS ${keyword_violation_input}
    COMMENT "Checking for keyword violations"
    VERBATIM
)
