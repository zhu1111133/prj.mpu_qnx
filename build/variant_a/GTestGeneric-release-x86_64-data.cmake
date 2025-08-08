########### AGGREGATED COMPONENTS AND DEPENDENCIES FOR THE MULTI CONFIG #####################
#############################################################################################

set(sofa_quality_COMPONENT_NAMES "")
list(APPEND sofa_quality_FIND_DEPENDENCY_NAMES googletest_baremetal)
list(REMOVE_DUPLICATES sofa_quality_FIND_DEPENDENCY_NAMES)
set(googletest_baremetal_FIND_MODE "NO_MODULE")

########### VARIABLES #######################################################################
#############################################################################################
set(sofa_quality_PACKAGE_FOLDER_RELEASE "/home/tao6hc/.conan/data/sofa_quality/0.0.2/sofa/testing/package/ce471e962abee8269323c481ec2dba277b87fc3b")
set(sofa_quality_BUILD_MODULES_PATHS_RELEASE )


set(sofa_quality_INCLUDE_DIRS_RELEASE "${sofa_quality_PACKAGE_FOLDER_RELEASE}/include")
set(sofa_quality_RES_DIRS_RELEASE "${sofa_quality_PACKAGE_FOLDER_RELEASE}/res")
set(sofa_quality_DEFINITIONS_RELEASE )
set(sofa_quality_SHARED_LINK_FLAGS_RELEASE )
set(sofa_quality_EXE_LINK_FLAGS_RELEASE )
set(sofa_quality_OBJECTS_RELEASE )
set(sofa_quality_COMPILE_DEFINITIONS_RELEASE )
set(sofa_quality_COMPILE_OPTIONS_C_RELEASE )
set(sofa_quality_COMPILE_OPTIONS_CXX_RELEASE )
set(sofa_quality_LIB_DIRS_RELEASE "${sofa_quality_PACKAGE_FOLDER_RELEASE}/lib")
set(sofa_quality_LIBS_RELEASE )
set(sofa_quality_SYSTEM_LIBS_RELEASE )
set(sofa_quality_FRAMEWORK_DIRS_RELEASE "${sofa_quality_PACKAGE_FOLDER_RELEASE}/Frameworks")
set(sofa_quality_FRAMEWORKS_RELEASE )
set(sofa_quality_BUILD_DIRS_RELEASE "${sofa_quality_PACKAGE_FOLDER_RELEASE}/")

# COMPOUND VARIABLES
set(sofa_quality_COMPILE_OPTIONS_RELEASE
    "$<$<COMPILE_LANGUAGE:CXX>:${sofa_quality_COMPILE_OPTIONS_CXX_RELEASE}>"
    "$<$<COMPILE_LANGUAGE:C>:${sofa_quality_COMPILE_OPTIONS_C_RELEASE}>")
set(sofa_quality_LINKER_FLAGS_RELEASE
    "$<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,SHARED_LIBRARY>:${sofa_quality_SHARED_LINK_FLAGS_RELEASE}>"
    "$<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,MODULE_LIBRARY>:${sofa_quality_SHARED_LINK_FLAGS_RELEASE}>"
    "$<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,EXECUTABLE>:${sofa_quality_EXE_LINK_FLAGS_RELEASE}>")


set(sofa_quality_COMPONENTS_RELEASE )