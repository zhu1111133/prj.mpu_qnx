# \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_plugin_crypto VERSION 0.1.0)

set (
   SOURCE_H
   dia_CertificateManager.h
   dia_CryptoContext.h
   dia_CryptoManager.h
   dia_CryptoTypes.h
   dia_ICryptoAdapter.h
   dia_PluginCrypto.h
)

set (
   SOURCE_CPP
   dia_CertificateManager.cpp
   dia_CryptoContext.cpp
   dia_CryptoManager.cpp
   dia_PluginCrypto.cpp
)

dia_declare_plugin_target (
   NAMESPACE "crypto"
   ENTRY_CLASS_FILE_NAME "dia_PluginCrypto"
   ENTRY_OBJECT_CLASS_NAME "PluginCrypto"
   WARNING_AS_ERROR
)

add_subdirectory (utests)
