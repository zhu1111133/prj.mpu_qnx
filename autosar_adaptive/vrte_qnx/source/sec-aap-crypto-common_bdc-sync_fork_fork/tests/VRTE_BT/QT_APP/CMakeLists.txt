file(GLOB_RECURSE QT_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

add_crypto_qt(
  TARGET
  crypto_qtapp

  SOURCES
  ${QT_SOURCES}

  NO_INSTALL

  TESTAPP_ARGS "--gtest_filter=Cryp*"
)

# generate input files for key import
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/importfmt
  batch
  ${CMAKE_CURRENT_SOURCE_DIR}/import_data/
  ${CMAKE_CURRENT_BINARY_DIR}/import_data/

  RESULTS_VARIABLE IMPORTFMT_RESULT
  )

if (IMPORTFMT_RESULT EQUAL "0")
  message(STATUS "Inputs for key import generated succesfully")
else()
  message(FATAL_ERROR "Failed to generate inputs for key import: ${IMPORTFMT_RESULT}")
endif()

install(TARGETS crypto_qtapp DESTINATION share/test/bin/)

install(
  DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/import_data/
  DESTINATION share/test/bin/import_data/
)

install(
  DIRECTORY PersistentKeysRbQT
  DESTINATION share/test/bin
)
