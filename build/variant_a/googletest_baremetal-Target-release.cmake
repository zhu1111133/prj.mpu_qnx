# Avoid multiple calls to find_package to append duplicated properties to the targets
include_guard()########### VARIABLES #######################################################################
#############################################################################################
set(googletest_baremetal_FRAMEWORKS_FOUND_RELEASE "") # Will be filled later
conan_find_apple_frameworks(googletest_baremetal_FRAMEWORKS_FOUND_RELEASE "${googletest_baremetal_FRAMEWORKS_RELEASE}" "${googletest_baremetal_FRAMEWORK_DIRS_RELEASE}")

set(googletest_baremetal_LIBRARIES_TARGETS "") # Will be filled later


######## Create an interface target to contain all the dependencies (frameworks, system and conan deps)
if(NOT TARGET googletest_baremetal_DEPS_TARGET)
    add_library(googletest_baremetal_DEPS_TARGET INTERFACE IMPORTED)
endif()

set_property(TARGET googletest_baremetal_DEPS_TARGET
             PROPERTY INTERFACE_LINK_LIBRARIES
             $<$<CONFIG:Release>:${googletest_baremetal_FRAMEWORKS_FOUND_RELEASE}>
             $<$<CONFIG:Release>:${googletest_baremetal_SYSTEM_LIBS_RELEASE}>
             $<$<CONFIG:Release>:>
             APPEND)

####### Find the libraries declared in cpp_info.libs, create an IMPORTED target for each one and link the
####### googletest_baremetal_DEPS_TARGET to all of them
conan_package_library_targets("${googletest_baremetal_LIBS_RELEASE}"    # libraries
                              "${googletest_baremetal_LIB_DIRS_RELEASE}" # package_libdir
                              googletest_baremetal_DEPS_TARGET
                              googletest_baremetal_LIBRARIES_TARGETS  # out_libraries_targets
                              "_RELEASE"
                              "googletest_baremetal")    # package_name

# FIXME: What is the result of this for multi-config? All configs adding themselves to path?
set(CMAKE_MODULE_PATH ${googletest_baremetal_BUILD_DIRS_RELEASE} ${CMAKE_MODULE_PATH})

########## GLOBAL TARGET PROPERTIES Release ########################################
    set_property(TARGET googletest_baremetal::googletest_baremetal
                 PROPERTY INTERFACE_LINK_LIBRARIES
                 $<$<CONFIG:Release>:${googletest_baremetal_OBJECTS_RELEASE}>
                 $<$<CONFIG:Release>:${googletest_baremetal_LIBRARIES_TARGETS}>
                 APPEND)

    if("${googletest_baremetal_LIBS_RELEASE}" STREQUAL "")
        # If the package is not declaring any "cpp_info.libs" the package deps, system libs,
        # frameworks etc are not linked to the imported targets and we need to do it to the
        # global target
        set_property(TARGET googletest_baremetal::googletest_baremetal
                     PROPERTY INTERFACE_LINK_LIBRARIES
                     googletest_baremetal_DEPS_TARGET
                     APPEND)
    endif()

    set_property(TARGET googletest_baremetal::googletest_baremetal
                 PROPERTY INTERFACE_LINK_OPTIONS
                 $<$<CONFIG:Release>:${googletest_baremetal_LINKER_FLAGS_RELEASE}> APPEND)
    set_property(TARGET googletest_baremetal::googletest_baremetal
                 PROPERTY INTERFACE_INCLUDE_DIRECTORIES
                 $<$<CONFIG:Release>:${googletest_baremetal_INCLUDE_DIRS_RELEASE}> APPEND)
    set_property(TARGET googletest_baremetal::googletest_baremetal
                 PROPERTY INTERFACE_COMPILE_DEFINITIONS
                 $<$<CONFIG:Release>:${googletest_baremetal_COMPILE_DEFINITIONS_RELEASE}> APPEND)
    set_property(TARGET googletest_baremetal::googletest_baremetal
                 PROPERTY INTERFACE_COMPILE_OPTIONS
                 $<$<CONFIG:Release>:${googletest_baremetal_COMPILE_OPTIONS_RELEASE}> APPEND)

########## For the modules (FindXXX)
set(googletest_baremetal_LIBRARIES_RELEASE googletest_baremetal::googletest_baremetal)
