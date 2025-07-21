# @copyright 2023 Robert Bosch GmbH. All rights reserved.


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was InstallConfig.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

####################################################################################

# set studio artifact directories before calling find_package so that @PACKAGE_@ variables aren't overridden
set_and_check(per-lib_DSLS "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls/STR.ecucfgdsl")
# No FTL files currently provided
# set_and_check(per-lib_FTLS "${PACKAGE_PREFIX_DIR}/studioartifacts/ftls/<file.ftl>")

# helpful switch for scripts that just want the DSL/FTL variables
if(per-lib_SKIP_DEPENDENCIES)
    return()
endif()


include(CMakeFindDependencyMacro)

# find all dependencies whose header files we included in our public interface
find_dependency(core-types)

# find all dependencies whose libraries we linked against
# find_dependency(core-types)  # already found above
# none of the following packages set _VERSION (except for log which sets it to ar-21-11??????)
find_dependency(flatcfg-lib)
find_dependency(crypto)
find_dependency(log-framework-if)
find_dependency(vrte_crc_lib)


# we cannot modify an existing IMPORT target
if(NOT TARGET ara::per)

    # import targets
    include("${CMAKE_CURRENT_LIST_DIR}/per-lib-targets.cmake")

    # include dependency interfaces for target
    target_include_directories(ara::per SYSTEM INTERFACE
        "${CORE_TYPES_INCLUDE_DIRS}"
    )

    # link dependency libraries to target
    # replace with IMPORTED_LINK_DEPENDENT_LIBRARIES_<CONFIG> when dependencies provide targets
    target_link_libraries(ara::per INTERFACE
        "$<LINK_ONLY:${CORE_TYPES_LIBRARIES}>"
        "$<LINK_ONLY:${flatcfg-lib_LIBRARIES}>"
        "$<LINK_ONLY:${LOG_FRAMEWORK_IF_LIBRARIES}>"
        "$<LINK_ONLY:${VRTE_CRC_LIB_LIBRARIES}>"
        "$<LINK_ONLY:${CRYPTO_LIBRARIES}>"
    )

endif()


# compatibility variables; will be removed in a future major release
set(PER_LIB_VERSION 6.6.19)
set(PER_LIB_CONFIG_DIR "${CMAKE_CURRENT_LIST_DIR}")
get_target_property(PER_LIB_INCLUDE_DIR ara::per INTERFACE_INCLUDE_DIRECTORIES)
list(GET PER_LIB_INCLUDE_DIR 0 PER_LIB_INCLUDE_DIR)
get_target_property(PER_LIB_LIBRARY ara::per LOCATION)
get_filename_component(PER_LIB_LIBRARY_DIRS "${PER_LIB_LIBRARY}" DIRECTORY)
set(PER_LIB_DSL_DIRS "${per-lib_DSLS_DIR}")
set(PER_LIB_LIBRARIES
    "${CORE_TYPES_LIBRARIES}"
    "${flatcfg-lib_LIBRARIES}"
    "${VRTE_CRC_LIB_LIBRARIES}"
    "${LOG_FRAMEWORK_IF_LIBRARIES}"
    "${CRYPTO_LIBRARIES}"
    "${PER_LIB_LIBRARY}"
)
set(PER_LIB_INCLUDE_DIRS
    "${CORE_TYPES_INCLUDE_DIRS}"
    "${flatcfg-lib_INCLUDE_DIRS}"
    "${LOG_FRAMEWORK_IF_INCLUDE_DIRS}"
    "${VRTE_CRC_LIB_INCLUDE_DIRS}"
    "${CRYPTO_INCLUDE_DIRS}"
    "${PER_LIB_INCLUDE_DIR}"
)
set(PER_LIB_FOUND True)
set(per-lib_FOUND True)
set(per-lib_DIR "${per-lib_DIR}")
set(per-lib_VERSION "${per-lib_VERSION}")
set(per-lib_VERSION_MAJOR "${per-lib_VERSION_MAJOR}")
set(per-lib_VERSION_MINOR "${per-lib_VERSION_MINOR}")
set(per-lib_VERSION_PATCH "${per-lib_VERSION_PATCH}")
set(per-lib_VERSION_TWEAK "${per-lib_VERSION_TWEAK}")
set(per-lib_VERSION_COUNT "${per-lib_VERSION_COUNT}")
