# \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_plugin_crypto_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTCryptoContext.cpp
   dia_UTCryptoManager.cpp
   dia_UTPluginCrypto.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "crypto"
   ENTRY_CLASS_FILE_NAME "dia_PluginCrypto"
   ENTRY_OBJECT_CLASS_NAME "PluginCrypto"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_ukernel
      dia_plugin_crypto
      dia_plugin_crypto_UT_mocks
)
