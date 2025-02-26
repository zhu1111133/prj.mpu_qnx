# \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_plugin_crypto_vrte_UT VERSION 0.1.0)

# add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_Test_main.cpp
   dia_UTPluginCrypto.cpp
   dia_UTServer.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "cryptoVrte"
   ENTRY_CLASS_FILE_NAME "dia_PluginCryptoVrte"
   ENTRY_OBJECT_CLASS_NAME "PluginCryptoVrte"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_plugin_crypto_vrte
      dia_plugin_crypto
      dia_plugin_crypto_UT_mocks
)
