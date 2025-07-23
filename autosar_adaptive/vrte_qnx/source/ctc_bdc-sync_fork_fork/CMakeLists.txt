cmake_minimum_required(VERSION 3.20)

project(ctc)

set(CMAKE_VERBOSE_MAKEFILE ON)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)


set(CTC_CONFIG_DIR "${CMAKE_INSTALL_LIBDIR}/cmake")


# globbing
file(GLOB CTC_SOURCES RELATIVE ${CMAKE_SOURCE_DIR} "ctc/hota/*.c")
message("Files: ${CTC_SOURCES}")

add_library(ctchota SHARED
    ${CTC_SOURCES}
    )


install(
  TARGETS ctchota
  EXPORT ctchotaTargets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  )

install(
  EXPORT ctchotaTargets
  FILE ctc-targets.cmake
  NAMESPACE ctc::
  DESTINATION "${CTC_CONFIG_DIR}/coverage/"
  )

configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake/coverage-config.cmake.in"
  "${PROJECT_BINARY_DIR}/${CTC_CONFIG_DIR}/coverage-config.cmake"
  INSTALL_DESTINATION "${CTC_CONFIG_DIR}/coverage"
  )

# TODO - disabled because no version is set - check if version comes from conan
# automatically
#
# write_basic_package_version_file(
# "${PROJECT_BINARY_DIR}/${CTC_CONFIG_DIR}/coverage-config-version.cmake"
# COMPATIBILITY AnyNewerVersion )

install(
  FILES
    "${PROJECT_BINARY_DIR}/${CTC_CONFIG_DIR}/coverage-config.cmake"
    # "${PROJECT_BINARY_DIR}/${CTC_CONFIG_DIR}/coverage-config-version.cmake"
  DESTINATION "${CTC_CONFIG_DIR}/coverage"
  )
