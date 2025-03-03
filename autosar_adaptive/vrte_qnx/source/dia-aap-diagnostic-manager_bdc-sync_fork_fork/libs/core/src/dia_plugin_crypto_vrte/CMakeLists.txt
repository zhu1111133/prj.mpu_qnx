# \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_plugin_crypto_vrte VERSION 0.1.0)

####

set (
   SOURCE_H
   dia_CryptoAdapterVrte.h
   dia_PluginCryptoVrte.h
)

set (
   SOURCE_CPP
   dia_PluginCryptoVrte.cpp
   dia_CryptoAdapterVrte.cpp
)

dia_declare_plugin_target (
   NAMESPACE "cryptoVrte"
   ENTRY_CLASS_FILE_NAME "dia_PluginCryptoVrte"
   ENTRY_OBJECT_CLASS_NAME "PluginCryptoVrte"
   DEPENDENCIES "dia_plugin_crypto"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_plugin_crypto
)

add_subdirectory (utests)
