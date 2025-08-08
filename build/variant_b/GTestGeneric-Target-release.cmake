# Avoid multiple calls to find_package to append duplicated properties to the targets
include_guard()########### VARIABLES #######################################################################
#############################################################################################
set(sofa_quality_FRAMEWORKS_FOUND_RELEASE "") # Will be filled later
conan_find_apple_frameworks(sofa_quality_FRAMEWORKS_FOUND_RELEASE "${sofa_quality_FRAMEWORKS_RELEASE}" "${sofa_quality_FRAMEWORK_DIRS_RELEASE}")

set(sofa_quality_LIBRARIES_TARGETS "") # Will be filled later


######## Create an interface target to contain all the dependencies (frameworks, system and conan deps)
if(NOT TARGET sofa_quality_DEPS_TARGET)
    add_library(sofa_quality_DEPS_TARGET INTERFACE IMPORTED)
endif()

set_property(TARGET sofa_quality_DEPS_TARGET
             PROPERTY INTERFACE_LINK_LIBRARIES
             $<$<CONFIG:Release>:${sofa_quality_FRAMEWORKS_FOUND_RELEASE}>
             $<$<CONFIG:Release>:${sofa_quality_SYSTEM_LIBS_RELEASE}>
             $<$<CONFIG:Release>:googletest_baremetal::googletest_baremetal>
             APPEND)

####### Find the libraries declared in cpp_info.libs, create an IMPORTED target for each one and link the
####### sofa_quality_DEPS_TARGET to all of them
conan_package_library_targets("${sofa_quality_LIBS_RELEASE}"    # libraries
                              "${sofa_quality_LIB_DIRS_RELEASE}" # package_libdir
                              sofa_quality_DEPS_TARGET
                              sofa_quality_LIBRARIES_TARGETS  # out_libraries_targets
                              "_RELEASE"
                              "sofa_quality")    # package_name

# FIXME: What is the result of this for multi-config? All configs adding themselves to path?
set(CMAKE_MODULE_PATH ${sofa_quality_BUILD_DIRS_RELEASE} ${CMAKE_MODULE_PATH})

########## GLOBAL TARGET PROPERTIES Release ########################################
    set_property(TARGET sofa_quality::sofa_quality
                 PROPERTY INTERFACE_LINK_LIBRARIES
                 $<$<CONFIG:Release>:${sofa_quality_OBJECTS_RELEASE}>
                 $<$<CONFIG:Release>:${sofa_quality_LIBRARIES_TARGETS}>
                 APPEND)

    if("${sofa_quality_LIBS_RELEASE}" STREQUAL "")
        # If the package is not declaring any "cpp_info.libs" the package deps, system libs,
        # frameworks etc are not linked to the imported targets and we need to do it to the
        # global target
        set_property(TARGET sofa_quality::sofa_quality
                     PROPERTY INTERFACE_LINK_LIBRARIES
                     sofa_quality_DEPS_TARGET
                     APPEND)
    endif()

    set_property(TARGET sofa_quality::sofa_quality
                 PROPERTY INTERFACE_LINK_OPTIONS
                 $<$<CONFIG:Release>:${sofa_quality_LINKER_FLAGS_RELEASE}> APPEND)
    set_property(TARGET sofa_quality::sofa_quality
                 PROPERTY INTERFACE_INCLUDE_DIRECTORIES
                 $<$<CONFIG:Release>:${sofa_quality_INCLUDE_DIRS_RELEASE}> APPEND)
    set_property(TARGET sofa_quality::sofa_quality
                 PROPERTY INTERFACE_COMPILE_DEFINITIONS
                 $<$<CONFIG:Release>:${sofa_quality_COMPILE_DEFINITIONS_RELEASE}> APPEND)
    set_property(TARGET sofa_quality::sofa_quality
                 PROPERTY INTERFACE_COMPILE_OPTIONS
                 $<$<CONFIG:Release>:${sofa_quality_COMPILE_OPTIONS_RELEASE}> APPEND)

########## For the modules (FindXXX)
set(sofa_quality_LIBRARIES_RELEASE sofa_quality::sofa_quality)
