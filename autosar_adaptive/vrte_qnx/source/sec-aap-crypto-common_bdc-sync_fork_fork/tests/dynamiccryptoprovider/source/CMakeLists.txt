set(LIB_NAME_1 cryptoprovider_1)
set(LIB_NAME_2 cryptoprovider_2)
set(LIB_NAME_3 cryptoprovider_nc)

message(STATUS "Configure ${LIB_NAME_1} ${LIB_NAME_2} ${LIB_NAME_3} in ${CMAKE_BUILD_TYPE}")

set(SOURCE_FILES AuthCipherImpl.cpp
    BlockCipherImpl.cpp
    CryptoProviderImpl.cpp
    DecryptorPrivateImpl.cpp
    EncryptorPublicImpl.cpp
    Factory.cpp
    Globals.cpp
    HashFuncImpl.cpp
    KeyAgreeImpl.cpp
    KeyDecapsulatorImpl.cpp
    KeyDerivFuncImpl.cpp
    KeyEncapsulatorImpl.cpp
    KeyWrapperImpl.cpp
    MacImpl.cpp
    MsgRecoveryImpl.cpp
    RngImpl.cpp
    SigEncodeImpl.cpp
    SignerImpl.cpp
    StreamCipherImpl.cpp
    VerifierImpl.cpp
    EphemeralKeyStorageImpl.cpp
    PersistentKeyStorageImpl.cpp
    HardwareKeyStorageImpl.cpp
)

add_library(${LIB_NAME_1} SHARED sampleprovider_1.cpp ${SOURCE_FILES})
target_compile_options(${LIB_NAME_1} PRIVATE -Werror)

add_library(${LIB_NAME_2} SHARED sampleprovider_2.cpp ${SOURCE_FILES})
target_compile_options(${LIB_NAME_2} PRIVATE -Werror)

add_library(${LIB_NAME_3} SHARED sampleprovider_3.cpp ${SOURCE_FILES})
target_compile_options(${LIB_NAME_3} PRIVATE -Werror)

target_include_directories(${LIB_NAME_1} PRIVATE
  .
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/
)

target_include_directories(${LIB_NAME_2} PRIVATE
  .
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/
)

target_include_directories(${LIB_NAME_3} PRIVATE
  .
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/
)

install (TARGETS ${LIB_NAME_1} ${LIB_NAME_2} ${LIB_NAME_3} DESTINATION share/test/bin/providerlibs)
