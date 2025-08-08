########## MACROS ###########################################################################
#############################################################################################

# Requires CMake > 3.15
if(${CMAKE_VERSION} VERSION_LESS "3.15")
    message(FATAL_ERROR "The 'CMakeDeps' generator only works with CMake >= 3.15")
endif()

if(GTestGeneric_FIND_QUIETLY)
    set(GTestGeneric_MESSAGE_MODE VERBOSE)
else()
    set(GTestGeneric_MESSAGE_MODE STATUS)
endif()

include(${CMAKE_CURRENT_LIST_DIR}/cmakedeps_macros.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/GTestGenericTargets.cmake)
include(CMakeFindDependencyMacro)

check_build_type_defined()

foreach(_DEPENDENCY ${sofa_quality_FIND_DEPENDENCY_NAMES} )
    # Check that we have not already called a find_package with the transitive dependency
    if(NOT ${_DEPENDENCY}_FOUND)
        find_dependency(${_DEPENDENCY} REQUIRED ${${_DEPENDENCY}_FIND_MODE})
    endif()
endforeach()

set(GTestGeneric_VERSION_STRING "0.0.2")
set(GTestGeneric_INCLUDE_DIRS ${sofa_quality_INCLUDE_DIRS_RELEASE} )
set(GTestGeneric_INCLUDE_DIR ${sofa_quality_INCLUDE_DIRS_RELEASE} )
set(GTestGeneric_LIBRARIES ${sofa_quality_LIBRARIES_RELEASE} )
set(GTestGeneric_DEFINITIONS ${sofa_quality_DEFINITIONS_RELEASE} )

# Only the first installed configuration is included to avoid the collision
foreach(_BUILD_MODULE ${sofa_quality_BUILD_MODULES_PATHS_RELEASE} )
    message(${GTestGeneric_MESSAGE_MODE} "Conan: Including build module from '${_BUILD_MODULE}'")
    include(${_BUILD_MODULE})
endforeach()


