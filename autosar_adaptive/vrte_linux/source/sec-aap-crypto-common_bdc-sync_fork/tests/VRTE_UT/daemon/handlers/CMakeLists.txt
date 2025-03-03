list(APPEND UT_DAEMON_SUBDIRS
  CryptoProviderRegistry_UT
  AuthCipher_UT
  HashFunc_UT
  IOInterface_UT
  DecryptorPrivate_UT
  EncryptorPublic_UT
  KeyAgree_UT
  BlockCipher_UT
  KeyDerivFunc_UT
  KeyEncapsulator_UT
  CryptoProvider_UT
  KeyWrapper_UT
  KeyDecapsulator_UT
  Mac_UT
  StreamCipher_UT
  SigEncode_UT
  MsgRecovery_UT
  Rng_UT
  Signer_UT
  Verifier_UT
  X509Provider_UT
  KeySlot_UT
  CryptoObject_UT
  KeyStorageProvider_UT
  Certificate_UT
)

set(UT_DAEMON_BINS "")

foreach(UT_SUBDIR IN LISTS UT_DAEMON_SUBDIRS)
  add_subdirectory(${UT_SUBDIR})
  set(BINARY "DaemonHandlers${UT_SUBDIR}")
  list(APPEND UT_DAEMON_BINS ${BINARY})
endforeach()

if(${DO_COVERAGE} MATCHES "True")
  codecoverage("${UT_DAEMON_BINS}")
endif()
