# install configuration
install(
  DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin/
  DESTINATION share/test/bin/
)

# copy configuration to build dir for local tests
file(
  COPY ${CMAKE_CURRENT_SOURCE_DIR}/bin/
  DESTINATION ${CMAKE_BINARY_DIR}/source/crypto_daemon/exe/
)
