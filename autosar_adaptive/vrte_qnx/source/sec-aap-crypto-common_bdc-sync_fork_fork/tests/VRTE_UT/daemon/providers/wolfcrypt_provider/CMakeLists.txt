compile_daemon_object(daemon_providers_wolfssl_keyderivfunc ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyDerivFuncImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_blockcipher ${DAEMON_DIR}/providers/wolfcrypt_provider/BlockCipherImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_hashfunc ${DAEMON_DIR}/providers/wolfcrypt_provider/HashFuncImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_streamcipher ${DAEMON_DIR}/providers/wolfcrypt_provider/StreamCipherImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_keywrapper ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyWrapperImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_rng ${DAEMON_DIR}/providers/wolfcrypt_provider/RngImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_mac ${DAEMON_DIR}/providers/wolfcrypt_provider/MacImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_encryptorpublic ${DAEMON_DIR}/providers/wolfcrypt_provider/EncryptorPublicImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_decryptorprivate ${DAEMON_DIR}/providers/wolfcrypt_provider/DecryptorPrivateImpl.cpp)
compile_daemon_object(daemon_providers_wolfssl_globals ${DAEMON_DIR}/providers/wolfcrypt_provider/Globals.cpp)
compile_daemon_object(daemon_providers_wolfssl_util ${DAEMON_DIR}/providers/wolfcrypt_provider/util/Conversions.cpp)

list(
  APPEND UT_DAEMON_SUBDIRS
  HashFunc_UT
  KeyEncapsulator_UT
  KeyDecapsulator_UT
  Mac_UT
  KeyAgree_UT
  Signer_UT
  Rng_UT
  Verifier_UT
  SigEncode_UT
  MsgRecovery_UT
  BlockCipher_UT
  StreamCipher_UT
  AuthCipher_UT
  KeyDerivFunc_UT
  CryptoProvider_UT
  DecryptorPrivate_UT
  EncryptorPublic_UT
  KeyWrapper_UT
  Factory_UT
  Util_UT
)

set(UT_DAEMON_BINS "")

foreach(UT_SUBDIR IN LISTS UT_DAEMON_SUBDIRS)
  add_subdirectory(${UT_SUBDIR})
  set(BINARY "DaemonWolfssl${UT_SUBDIR}")
  list(APPEND UT_DAEMON_BINS ${BINARY})
endforeach()

if(${DO_COVERAGE} MATCHES "True")
  codecoverage("${UT_DAEMON_BINS}")
endif()
