########### AGGREGATED COMPONENTS AND DEPENDENCIES FOR THE MULTI CONFIG #####################
#############################################################################################

set(googletest_baremetal_COMPONENT_NAMES "")
set(googletest_baremetal_FIND_DEPENDENCY_NAMES "")

########### VARIABLES #######################################################################
#############################################################################################
set(googletest_baremetal_PACKAGE_FOLDER_RELEASE "/home/tao6hc/.conan/data/googletest_baremetal/1.14.0-gtb1.0.3/swq/release/package/a2e91e8f4107d2e8b8d3a3f00b7741ca248ad40f")
set(googletest_baremetal_BUILD_MODULES_PATHS_RELEASE )


set(googletest_baremetal_INCLUDE_DIRS_RELEASE "${googletest_baremetal_PACKAGE_FOLDER_RELEASE}/include")
set(googletest_baremetal_RES_DIRS_RELEASE )
set(googletest_baremetal_DEFINITIONS_RELEASE )
set(googletest_baremetal_SHARED_LINK_FLAGS_RELEASE )
set(googletest_baremetal_EXE_LINK_FLAGS_RELEASE )
set(googletest_baremetal_OBJECTS_RELEASE )
set(googletest_baremetal_COMPILE_DEFINITIONS_RELEASE )
set(googletest_baremetal_COMPILE_OPTIONS_C_RELEASE )
set(googletest_baremetal_COMPILE_OPTIONS_CXX_RELEASE )
set(googletest_baremetal_LIB_DIRS_RELEASE "${googletest_baremetal_PACKAGE_FOLDER_RELEASE}/lib")
set(googletest_baremetal_LIBS_RELEASE gtest gtest_main gmock gmock_main)
set(googletest_baremetal_SYSTEM_LIBS_RELEASE )
set(googletest_baremetal_FRAMEWORK_DIRS_RELEASE )
set(googletest_baremetal_FRAMEWORKS_RELEASE )
set(googletest_baremetal_BUILD_DIRS_RELEASE "${googletest_baremetal_PACKAGE_FOLDER_RELEASE}/lib/cmake/GTest")

# COMPOUND VARIABLES
set(googletest_baremetal_COMPILE_OPTIONS_RELEASE
    "$<$<COMPILE_LANGUAGE:CXX>:${googletest_baremetal_COMPILE_OPTIONS_CXX_RELEASE}>"
    "$<$<COMPILE_LANGUAGE:C>:${googletest_baremetal_COMPILE_OPTIONS_C_RELEASE}>")
set(googletest_baremetal_LINKER_FLAGS_RELEASE
    "$<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,SHARED_LIBRARY>:${googletest_baremetal_SHARED_LINK_FLAGS_RELEASE}>"
    "$<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,MODULE_LIBRARY>:${googletest_baremetal_SHARED_LINK_FLAGS_RELEASE}>"
    "$<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,EXECUTABLE>:${googletest_baremetal_EXE_LINK_FLAGS_RELEASE}>")


set(googletest_baremetal_COMPONENTS_RELEASE )