# \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)

include (GNUInstallDirs)

macro (set_project_install_vars)
   if (USE_FLAT_LIB_INSTALL)
      message( VERBOSE "Flat lib installation")
      set (PROJECT_INSTALL_LIBDIR "${CMAKE_INSTALL_LIBDIR}/")
   else()
      message( VERBOSE "Preserve folder during lib installation")
      set (PROJECT_INSTALL_LIBDIR "${CMAKE_INSTALL_LIBDIR}/${PROJECT_NAME}/")
   endif ()
   set (PROJECT_INSTALL_INCLUDEDIR "${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}/")
   set (PROJECT_INSTALL_CMAKEDIR "${PROJECT_INSTALL_LIBDIR}/")
   set (PROJECT_INSTALL_BINDIR "${CMAKE_INSTALL_BINDIR}/")

   message( VERBOSE "PROJECT_INSTALL_LIBDIR:     ${PROJECT_INSTALL_LIBDIR}")
   message( VERBOSE "PROJECT_INSTALL_INCLUDEDIR: ${PROJECT_INSTALL_INCLUDEDIR}")
   message( VERBOSE "PROJECT_INSTALL_CMAKEDIR:   ${PROJECT_INSTALL_CMAKEDIR}")
   message( VERBOSE "PROJECT_INSTALL_BINDIR:     ${PROJECT_INSTALL_BINDIR}")
endmacro ()
