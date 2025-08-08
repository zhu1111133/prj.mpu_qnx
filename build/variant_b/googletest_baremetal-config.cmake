########## MACROS ###########################################################################
#############################################################################################

# Requires CMake > 3.15
if(${CMAKE_VERSION} VERSION_LESS "3.15")
    message(FATAL_ERROR "The 'CMakeDeps' generator only works with CMake >= 3.15")
endif()

if(googletest_baremetal_FIND_QUIETLY)
    set(googletest_baremetal_MESSAGE_MODE VERBOSE)
else()
    set(googletest_baremetal_MESSAGE_MODE STATUS)
endif()

include(${CMAKE_CURRENT_LIST_DIR}/cmakedeps_macros.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/googletest_baremetalTargets.cmake)
include(CMakeFindDependencyMacro)

check_build_type_defined()

foreach(_DEPENDENCY ${googletest_baremetal_FIND_DEPENDENCY_NAMES} )
    # Check that we have not already called a find_package with the transitive dependency
    if(NOT ${_DEPENDENCY}_FOUND)
        find_dependency(${_DEPENDENCY} REQUIRED ${${_DEPENDENCY}_FIND_MODE})
    endif()
endforeach()

set(googletest_baremetal_VERSION_STRING "1.14.0-gtb1.0.3")
set(googletest_baremetal_INCLUDE_DIRS ${googletest_baremetal_INCLUDE_DIRS_RELEASE} )
set(googletest_baremetal_INCLUDE_DIR ${googletest_baremetal_INCLUDE_DIRS_RELEASE} )
set(googletest_baremetal_LIBRARIES ${googletest_baremetal_LIBRARIES_RELEASE} )
set(googletest_baremetal_DEFINITIONS ${googletest_baremetal_DEFINITIONS_RELEASE} )

# Only the first installed configuration is included to avoid the collision
foreach(_BUILD_MODULE ${googletest_baremetal_BUILD_MODULES_PATHS_RELEASE} )
    message(${googletest_baremetal_MESSAGE_MODE} "Conan: Including build module from '${_BUILD_MODULE}'")
    include(${_BUILD_MODULE})
endforeach()


