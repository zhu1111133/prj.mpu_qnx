
include(common/cmake/Helpers.cmake)
include(common/cmake/LibraryApi.cmake)

if(NOT PIPC_BUILD_NATIVE_LINUX)
    include(vrteb_modify_flags)
    vrteb_delete_c_flags(FLAGS -DNDEBUG)
    vrteb_delete_cxx_flags(FLAGS -DNDEBUG)
endif()

if(PIPC_ENABLE_COVERAGE_CTC)
    find_package(Coverage)
endif()

# Workaround: Don't warn about undefined preprocessor macros
# This is currently required as the tests are built by VRTEB with '-Wundef' and GTest bloats up the console
add_compile_options(-Wno-undef)
# Workaround: -faligned-new required for some tests. We can remove this if we replace all unique_ptr test units
# with utils::Optional classes later
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-faligned-new>)

add_subdirectory(common)

link_libraries(pipc_base pipc_tests_common)

add_subdirectory(VRTE_BT)
add_subdirectory(VRTE_CT)
add_subdirectory(VRTE_UT)
