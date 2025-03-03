find_package(core-types CONFIG REQUIRED)
find_package(wolfssl CONFIG REQUIRED)
find_package(flatcfg-lib CONFIG REQUIRED)
find_package(log-framework-if CONFIG REQUIRED)

# install config files
install(
  DIRECTORY "${CMAKE_SOURCE_DIR}/tools/GenCertMaterialBin_RB/_gen/"
  DESTINATION share/test/bin/certstore
  FILES_MATCHING
  PATTERN "*.bin"
)

add_subdirectory(QT_APP)
add_subdirectory(QT_TESTS_SPEC)
add_subdirectory(config)
