include(CMakePackageConfigHelpers)

set(cmake_files_install_dir "${CMAKE_INSTALL_LIBDIR}/cmake/${cmake_package_name}" CACHE INTERNAL "")
set(generated_dir "${CMAKE_CURRENT_BINARY_DIR}/generated" CACHE INTERNAL "")
set(config_file "${generated_dir}/${cmake_package_name}Config.cmake" CACHE INTERNAL "")
set(version_file "${generated_dir}/${cmake_package_name}ConfigVersion.cmake" CACHE INTERNAL "")

write_basic_package_version_file(${version_file}
  VERSION ${CRYPTO_PACKAGE_VERSION}
  COMPATIBILITY AnyNewerVersion
  )

if(USE_ARACOM)
  set(config_file_in "${CMAKE_SOURCE_DIR}/cmake/${cmake_package_name}-aracomConfig.cmake.in")
else()
  if (USE_LOCAL_PROVIDER)
    set(config_file_in "${CMAKE_SOURCE_DIR}/cmake/${cmake_package_name}-udsshm-lcpConfig.cmake.in")
  else()
    set(config_file_in "${CMAKE_SOURCE_DIR}/cmake/${cmake_package_name}-udsshmConfig.cmake.in")
  endif()
endif()

configure_file(${config_file_in} ${config_file} @ONLY)

install(
  FILES ${version_file} ${config_file}
  DESTINATION ${cmake_files_install_dir}
  )

#install(
# EXPORT ${targets_export_name}
# NAMESPACE ${cmake_package_name}::
# DESTINATION ${cmake_files_install_dir}
# )
