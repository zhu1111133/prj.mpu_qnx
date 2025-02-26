# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_core VERSION 0.1.0)

set (CMAKE_CXX_STANDARD 17)

set (UCORE_SDK_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR})

list (APPEND CMAKE_MODULE_PATH "${UCORE_SDK_ROOT_DIR}/CMakeModules/")

# Generator expression to check for compilers that support -Werror
# set (COMPILER_SUPPORTS_WERROR $<OR:$<CXX_COMPILER_ID:QCC>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>)

if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
   message (VERBOSE "Use uCore Configuration definition file.")
   # We are the toplevel makefile and not included via add_subdirectory()
   include (CMakeConfigurationDefinitions.cmake)
   include (Documentation)

   # Allow usage of deprecated APIs with a warning instead of error.
   # This is to have a transition period if some API that we depend on gets deprecated.
   add_compile_options(
      "$<${COMPILER_SUPPORTS_WERROR}:-Wno-error=deprecated-declarations>"
   )
endif ()

include (VerboseOutput)
include (PluginSet)
include (CGen)
include (DiagnosticsPlugin)
include (InstallDirs)
include (CodeCoverage)

message (VERBOSE "CMAKE_SYSTEM_NAME          " ${CMAKE_SYSTEM_NAME})
message (VERBOSE "C complier                 " ${CMAKE_C_COMPILER})
message (VERBOSE "C complier version         " ${CMAKE_C_COMPILER_VERSION})
message (VERBOSE "CXX complier               " ${CMAKE_CXX_COMPILER})
message (VERBOSE "CXX complier version       " ${CMAKE_CXX_COMPILER_VERSION})
message (VERBOSE "CMAKE_ROOT                 " ${CMAKE_ROOT})
message (VERBOSE "CMAKE_BINARY_DIR           " ${CMAKE_BINARY_DIR})
message (VERBOSE "CMAKE_SOURCE_DIR           " ${CMAKE_SOURCE_DIR})
message (VERBOSE "CMAKE_CURRENT_BINARY_DIR   " ${CMAKE_CURRENT_BINARY_DIR})
message (VERBOSE "CMAKE_CURRENT_SOURCE_DIR   " ${CMAKE_CURRENT_SOURCE_DIR})
message (VERBOSE "PROJECT_BINARY_DIR         " ${PROJECT_BINARY_DIR})
message (VERBOSE "PROJECT_SOURCE_DIR         " ${PROJECT_SOURCE_DIR})
message (VERBOSE "CMAKE_HOME_DIRECTORY       " ${CMAKE_HOME_DIRECTORY})
message (VERBOSE "CMAKE_INSTALL_PREFIX       " ${CMAKE_INSTALL_PREFIX})
message (VERBOSE "CMAKE_MODULE_PATH          " ${CMAKE_MODULE_PATH})
message (VERBOSE "CMAKE_CURRENT_LIST_DIR     " ${CMAKE_CURRENT_LIST_DIR})
message (VERBOSE "UCORE_SDK_ROOT_DIR         " ${UCORE_SDK_ROOT_DIR})
#message (VERBOSE "SMC_GEN_TOOL               " ${SMC_GEN_TOOL})

if (BUILD_COVERAGE STREQUAL "gcov")
   set_coverage_flags ()
endif ()

if (NOT GTEST_FOUND)
   include (GTest)
endif ()

add_subdirectory (dia_ukernel)

#
# Add all directories to be included in the build - The dependent plugins must be added before the dependee (we assume
# that every subdir creates a project)
#
if (BUILD_DIA_COREPLUGIN_PROPS)
   add_subdirectory (dia_coreplugin_props)
else ()
   message (VERBOSE "Plugin dia_coreplugin_props disabled")
endif (BUILD_DIA_COREPLUGIN_PROPS)

if (BUILD_DIA_COREPLUGIN_DYNAMIC_LOADER)
   add_subdirectory (dia_coreplugin_dynamic_loader)
else ()
   message (VERBOSE "Plugin dia_coreplugin_dynamic_loader disabled")
endif (BUILD_DIA_COREPLUGIN_DYNAMIC_LOADER)

if (BUILD_DIA_COREPLUGIN_COMMAND)
   add_subdirectory (dia_coreplugin_command)
else ()
   message (VERBOSE "Plugin dia_coreplugin_command disabled")
endif (BUILD_DIA_COREPLUGIN_COMMAND)

if (BUILD_DIA_COREPLUGIN_ROUTINES)
   add_subdirectory (dia_coreplugin_routines)
else ()
   message (VERBOSE "Plugin dia_coreplugin_routines disabled")
endif (BUILD_DIA_COREPLUGIN_ROUTINES)

if (BUILD_DIA_COREPLUGIN_ENGINE)
   add_subdirectory (dia_coreplugin_engine)
else ()
   message (VERBOSE "Plugin dia_coreplugin_engine disabled")
endif (BUILD_DIA_COREPLUGIN_ENGINE)

if (BUILD_DIA_COREPLUGIN_DOIP)
   add_subdirectory (dia_coreplugin_doip)
else ()
   message (VERBOSE "Plugin dia_coreplugin_doip disabled")
endif (BUILD_DIA_COREPLUGIN_DOIP)

if (BUILD_DIA_COREPLUGIN_UPDOWNLOAD)
   add_subdirectory (dia_coreplugin_updownload)
else ()
   message (VERBOSE "Plugin dia_coreplugin_updownload disabled")
endif (BUILD_DIA_COREPLUGIN_UPDOWNLOAD)

if (BUILD_DIA_COREPLUGIN_UDD)
   add_subdirectory (dia_coreplugin_udd)
else ()
   message (VERBOSE "Plugin dia_coreplugin_udd disabled")
endif (BUILD_DIA_COREPLUGIN_UDD)

if (BUILD_DIA_COREPLUGIN_ECURESET)
   add_subdirectory (dia_coreplugin_ecureset)
else ()
   message (VERBOSE "Plugin dia_coreplugin_ecureset disabled")
endif (BUILD_DIA_COREPLUGIN_ECURESET)

if (BUILD_DIA_COREPLUGIN_DEM_BASE)
   add_subdirectory (dia_coreplugin_dem_base)
else ()
   message (VERBOSE "Plugin dia_coreplugin_dem_base disabled")
endif (BUILD_DIA_COREPLUGIN_DEM_BASE)

if (BUILD_DIA_COREPLUGIN_DEM_SRVHDL)
   add_subdirectory (dia_coreplugin_dem_srvhdl)
else ()
   message (VERBOSE "Plugin dia_coreplugin_dem_srvhdl disabled")
endif (BUILD_DIA_COREPLUGIN_DEM_SRVHDL)

if (BUILD_DIA_COREPLUGIN_SECURITY)
   add_subdirectory (dia_coreplugin_security)
else ()
   message (VERBOSE "Plugin dia_coreplugin_security disabled")
endif (BUILD_DIA_COREPLUGIN_SECURITY)

if (BUILD_DIA_COREADAPTER_TRACE)
   add_subdirectory (dia_coreadapter_trace)
else ()
   message (VERBOSE "Plugin dia_coreadapter_trace disabled")
endif (BUILD_DIA_COREADAPTER_TRACE)

if (BUILD_DIA_COREADAPTER_TRACE_ARALOG)
   add_subdirectory( dia_coreadapter_trace_aralog )
else ()
   message (VERBOSE "Plugin dia_coreadapter_trace_aralog disabled")
endif (BUILD_DIA_COREADAPTER_TRACE_ARALOG)

if (BUILD_DIA_COREADAPTER_APP_STATE_MANAGEMENT)
   add_subdirectory (dia_coreadapter_app_state_management)
else ()
   message (VERBOSE "Plugin dia_coreadapter_app_state_management disabled")
endif (BUILD_DIA_COREADAPTER_APP_STATE_MANAGEMENT)

if (BUILD_DIA_COREPLUGIN_SRVHDL_INTERNAL)
   add_subdirectory (dia_coreplugin_srvhdl_internal)
else ()
   message (VERBOSE "Plugin dia_coreplugin_srvhdl_internal disabled")
endif (BUILD_DIA_COREPLUGIN_SRVHDL_INTERNAL)

if (BUILD_DIA_COREPLUGIN_ROE)
   add_subdirectory (dia_coreplugin_roe)
else ()
   message (VERBOSE "Plugin dia_coreplugin_roe disabled")
endif (BUILD_DIA_COREPLUGIN_ROE)

if (BUILD_DIA_PLUGIN_PERSISTENCE)
   add_subdirectory (dia_plugin_persistence)
else ()
   message (VERBOSE "Plugin dia_coreplugin_persistence disabled")
endif (BUILD_DIA_PLUGIN_PERSISTENCE)


if (BUILD_COVERAGE STREQUAL "gcov")
   declare_coverage_target ()
endif ()

if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
   # We are the toplevel makefile and not included via add_subdirectory()
   include (TargetCompileDefinitions.cmake)
endif ()

include (CMakePackageConfigHelpers)

write_basic_package_version_file (
   "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
   VERSION "${PROJECT_VERSION}"
   COMPATIBILITY AnyNewerVersion
)

configure_package_config_file (
   ${CMAKE_CURRENT_SOURCE_DIR}/Config.cmake.in
   "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
   INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/${PROJECT_NAME}/cmake/
   NO_CHECK_REQUIRED_COMPONENTS_MACRO
)

if (SDK_INSTALL)
   install (FILES "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
                  "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/${PROJECT_NAME}/cmake/
   )
endif ()

set (CPACK_GENERATOR "DEB")
set (CPACK_DEBIAN_PACKAGE_MAINTAINER "David Mainzer <david.mainzer@de.bosch.com>")
include (CPack)