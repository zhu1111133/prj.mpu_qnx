/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

// **<Configuration>**

// C1
const char* kWrongAlgId{"WRONG"};
// C2
const char* kLocalRng{"RNG/LOCAL"};
// C3
const char* kGlobalRng{"RNG/GLOBAL"};
// C4
const char* kKdfAlgId{"PBKDF2,SHA-1"};
// C5
const char* kHashFuncAlgId{"SHA-1"};
// C6
const char* kMacAlgId{"GMAC/AES-128"};
// C7
const char* kBlockCipherAlgId{"ECB/AES-128/PKCS7"};
// C8
const char* kStreamCipherAlgId{"CTR/AES-128"};
// C9
const char* kAuthCipherAlgId{"GCM/AES-128"};
// C10
const char* kKeyWrapperAlgId{"KEYWRAP/AES-128"};
// C11
const char* kVerifierAlgId{"RSASSA/PSS,RSA-2048"};
// C12
const char* kSignerPrivateAlgId{"RSASSA/PSS,SHA-1,RSA-2048"};
// C13
const char* kSigEncodeAlgId{"SIG/RSA-2048"};
// C14
const char* kMsgRecoveryAlgId{"REC/RSA-2048"};
// C15
const char* kEncryptorAlgId{"ENC/RSA-2048"};
// C16
const char* kKeyEncapsulatorAlgId{"KEM/RSA-2048"};
// C17
const char* kSignatureAlgId{"RSASSA/PSS,RSA-2048"};
// C18
const std::uint8_t kSignatureData[256] = {0xf8};
// C19
const std::uint8_t kDigest[] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01,
                                0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01, 0x02, 0x03};
// C20
const std::uint8_t kInvalidDigest[] = {0x00, 0x01, 0x02, 0x03, 0x04};
// C21
const char* kKeyAlgId{"RSA-2048"};
// C22
const char* kIncompatibleKeyAlgId{"ED25519"};
// C23
const char* kShaAlgId{"SHA-512"};
// C24
const char* kKeyAgreementAlgId{"ECDH-256"};
// C25
const char* kAesKeyAlgId{"AES-128"};
// C26
const char* kCurveKeyAlgId{"CURVE25519"};
// C27
const auto kInstanceSpecifier{api::utils::kWolfsslInstanceSpecifier};

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(CryptoProviderContextCreationAPIs, QT_1)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdKdf = provider->ConvertToAlgId(kKdfAlgId);
    ASSERT_NE(algIdKdf, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdGlobal = provider->ConvertToAlgId(kGlobalRng);
    ASSERT_NE(algIdGlobal, kAlgIdUndefined);

    // Step 2
    auto randomGenerator = provider->CreateRandomGeneratorCtx(123456789);
    ASSERT_FALSE(randomGenerator.HasValue());
    ASSERT_TRUE(randomGenerator.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    randomGenerator = provider->CreateRandomGeneratorCtx(algIdKdf);
    ASSERT_FALSE(randomGenerator.HasValue());
    ASSERT_TRUE(randomGenerator.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    randomGenerator = provider->CreateRandomGeneratorCtx(algIdLocal);
    ASSERT_TRUE(randomGenerator.HasValue()) << "Error : " << randomGenerator.Error().Message();

    // Step 5
    randomGenerator = provider->CreateRandomGeneratorCtx(algIdGlobal);
    ASSERT_TRUE(randomGenerator.HasValue()) << "Error : " << randomGenerator.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_2)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);
    ASSERT_EQ(algIdWrong, kAlgIdAny);
    ASSERT_EQ(algIdWrong, kAlgIdDefault);
    ASSERT_EQ(algIdWrong, kAlgIdNone);

    auto algIdKdf = provider->ConvertToAlgId(kKdfAlgId);
    ASSERT_NE(algIdKdf, kAlgIdUndefined);
    ASSERT_NE(algIdKdf, kAlgIdAny);
    ASSERT_NE(algIdKdf, kAlgIdDefault);
    ASSERT_NE(algIdKdf, kAlgIdNone);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    // Step 2
    auto kdf = provider->CreateKeyDerivationFunctionCtx(algIdWrong);
    ASSERT_FALSE(kdf.HasValue());
    ASSERT_TRUE(kdf.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    kdf = provider->CreateKeyDerivationFunctionCtx(algIdLocal);
    ASSERT_FALSE(kdf.HasValue());
    ASSERT_TRUE(kdf.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    kdf = provider->CreateKeyDerivationFunctionCtx(algIdKdf);
    ASSERT_TRUE(kdf.HasValue()) << "Error : " << kdf.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_3)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdHash = provider->ConvertToAlgId(kHashFuncAlgId);
    ASSERT_NE(algIdHash, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    // Step 2
    auto hash = provider->CreateHashFunctionCtx(algIdWrong);
    ASSERT_FALSE(hash.HasValue());
    ASSERT_TRUE(hash.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    hash = provider->CreateHashFunctionCtx(algIdLocal);
    ASSERT_FALSE(hash.HasValue());
    ASSERT_TRUE(hash.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    hash = provider->CreateHashFunctionCtx(algIdHash);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_4)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdHash = provider->ConvertToAlgId(kHashFuncAlgId);
    ASSERT_NE(algIdHash, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    // Step 2
    auto hashDigest = provider->CreateHashDigest(algIdWrong, kDigest);
    ASSERT_FALSE(hashDigest.HasValue());
    ASSERT_TRUE(hashDigest.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    hashDigest = provider->CreateHashDigest(algIdLocal, kDigest);
    ASSERT_FALSE(hashDigest.HasValue());
    ASSERT_TRUE(hashDigest.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    hashDigest = provider->CreateHashDigest(algIdHash, kInvalidDigest);
    ASSERT_FALSE(hashDigest.HasValue());
    ASSERT_TRUE(hashDigest.CheckError(CryptoErrc::kInvalidInputSize));

    // Step 5
    hashDigest = provider->CreateHashDigest(algIdHash, kDigest);
    ASSERT_TRUE(hashDigest.HasValue()) << "Error : " << hashDigest.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_5)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdMac = provider->ConvertToAlgId(kMacAlgId);
    ASSERT_NE(algIdMac, kAlgIdUndefined);

    // Step 2
    auto mac = provider->CreateMessageAuthCodeCtx(algIdWrong);
    ASSERT_FALSE(mac.HasValue());
    ASSERT_TRUE(mac.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    mac = provider->CreateMessageAuthCodeCtx(algIdLocal);
    ASSERT_FALSE(mac.HasValue());
    ASSERT_TRUE(mac.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    mac = provider->CreateMessageAuthCodeCtx(algIdMac);
    ASSERT_TRUE(mac.HasValue()) << "Error : " << mac.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_6)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdBlockCipher = provider->ConvertToAlgId(kBlockCipherAlgId);
    ASSERT_NE(algIdBlockCipher, kAlgIdUndefined);

    // Step 2
    auto blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdWrong);
    ASSERT_FALSE(blockCipher.HasValue());
    ASSERT_TRUE(blockCipher.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdLocal);
    ASSERT_FALSE(blockCipher.HasValue());
    ASSERT_TRUE(blockCipher.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    blockCipher = provider->CreateSymmetricBlockCipherCtx(algIdBlockCipher);
    ASSERT_TRUE(blockCipher.HasValue()) << "Error : " << blockCipher.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_7)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdStreamCipher = provider->ConvertToAlgId(kStreamCipherAlgId);
    ASSERT_NE(algIdStreamCipher, kAlgIdUndefined);

    // Step 2
    auto streamCipher = provider->CreateStreamCipherCtx(algIdWrong);
    ASSERT_FALSE(streamCipher.HasValue());
    ASSERT_TRUE(streamCipher.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    streamCipher = provider->CreateStreamCipherCtx(algIdLocal);
    ASSERT_FALSE(streamCipher.HasValue());
    ASSERT_TRUE(streamCipher.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    streamCipher = provider->CreateStreamCipherCtx(algIdStreamCipher);
    ASSERT_TRUE(streamCipher.HasValue()) << "Error : " << streamCipher.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_8)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdAuthCipher = provider->ConvertToAlgId(kAuthCipherAlgId);
    ASSERT_NE(algIdAuthCipher, kAlgIdUndefined);

    // Step 2
    auto authCipher = provider->CreateAuthCipherCtx(algIdWrong);
    ASSERT_FALSE(authCipher.HasValue());
    ASSERT_TRUE(authCipher.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    authCipher = provider->CreateAuthCipherCtx(algIdLocal);
    ASSERT_FALSE(authCipher.HasValue());
    ASSERT_TRUE(authCipher.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    authCipher = provider->CreateAuthCipherCtx(algIdAuthCipher);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_9)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdKeyWrapper = provider->ConvertToAlgId(kKeyWrapperAlgId);
    ASSERT_NE(algIdKeyWrapper, kAlgIdUndefined);

    // Step 2
    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(algIdWrong);
    ASSERT_FALSE(keyWrapper.HasValue());
    ASSERT_TRUE(keyWrapper.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    keyWrapper = provider->CreateSymmetricKeyWrapperCtx(algIdLocal);
    ASSERT_FALSE(keyWrapper.HasValue());
    ASSERT_TRUE(keyWrapper.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    keyWrapper = provider->CreateSymmetricKeyWrapperCtx(algIdKeyWrapper);
    ASSERT_TRUE(keyWrapper.HasValue()) << "Error : " << keyWrapper.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_10)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdVerifier = provider->ConvertToAlgId(kVerifierAlgId);
    ASSERT_NE(algIdVerifier, kAlgIdUndefined);

    // Step 2
    auto verifier = provider->CreateVerifierPublicCtx(algIdWrong);
    ASSERT_FALSE(verifier.HasValue());
    ASSERT_TRUE(verifier.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    verifier = provider->CreateVerifierPublicCtx(algIdLocal);
    ASSERT_FALSE(verifier.HasValue());
    ASSERT_TRUE(verifier.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    verifier = provider->CreateVerifierPublicCtx(algIdVerifier);
    ASSERT_TRUE(verifier.HasValue()) << "Error : " << verifier.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_11)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdSigner = provider->ConvertToAlgId(kSignerPrivateAlgId);
    ASSERT_NE(algIdSigner, kAlgIdUndefined);

    // Step 2
    auto signer = provider->CreateSignerPrivateCtx(algIdWrong);
    ASSERT_FALSE(signer.HasValue());
    ASSERT_TRUE(signer.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    signer = provider->CreateSignerPrivateCtx(algIdLocal);
    ASSERT_FALSE(signer.HasValue());
    ASSERT_TRUE(signer.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    signer = provider->CreateSignerPrivateCtx(algIdSigner);
    ASSERT_TRUE(signer.HasValue()) << "Error : " << signer.Error().Message();
}

// SigEncodePrivateCtx and MsgRecoveryPublicCtx are UNSUPPORTED for now.
// Uncomment below QTs when a correct implementation will be available.

/*
TEST(CryptoProviderContextCreationAPIs, QT_12)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdSigEncode = provider->ConvertToAlgId(kSigEncodeAlgId);
    ASSERT_NE(algIdSigEncode, kAlgIdUndefined);

    auto sigEncode = provider->CreateSigEncodePrivateCtx(algIdWrong);
    ASSERT_FALSE(sigEncode.HasValue());
    ASSERT_TRUE(sigEncode.CheckError(CryptoErrc::kUnsupported));

    // Step 2
    auto sigEncode = provider->CreateSigEncodePrivateCtx(algIdWrong);
    ASSERT_FALSE(sigEncode.HasValue());
    ASSERT_TRUE(sigEncode.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    sigEncode = provider->CreateSigEncodePrivateCtx(algIdLocal);
    ASSERT_FALSE(sigEncode.HasValue());
    ASSERT_TRUE(sigEncode.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    sigEncode = provider->CreateSigEncodePrivateCtx(algIdSigEncode);
    ASSERT_TRUE(sigEncode.HasValue()) << "Error : " << sigEncode.Error().Message();

}

TEST(CryptoProviderContextCreationAPIs, QT_13)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdMsgRecovery = provider->ConvertToAlgId(kMsgRecoveryAlgId);
    ASSERT_NE(algIdMsgRecovery, kAlgIdUndefined);

    auto msgRecovery = provider->CreateMsgRecoveryPublicCtx(algIdWrong);
    ASSERT_FALSE(msgRecovery.HasValue());
    ASSERT_TRUE(msgRecovery.CheckError(CryptoErrc::kUnsupported));

    // Step 2
    auto msgRecovery = provider->CreateMsgRecoveryPublicCtx(algIdWrong);
    ASSERT_FALSE(msgRecovery.HasValue());
    ASSERT_TRUE(msgRecovery.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    msgRecovery = provider->CreateMsgRecoveryPublicCtx(algIdLocal);
    ASSERT_FALSE(msgRecovery.HasValue());
    ASSERT_TRUE(msgRecovery.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    msgRecovery = provider->CreateMsgRecoveryPublicCtx(algIdMsgRecovery);
    ASSERT_TRUE(msgRecovery.HasValue()) << "Error : " << msgRecovery.Error().Message();

}
*/

TEST(CryptoProviderContextCreationAPIs, QT_14)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdEncryptor = provider->ConvertToAlgId(kEncryptorAlgId);
    ASSERT_NE(algIdEncryptor, kAlgIdUndefined);

    // Step 2
    auto encryptor = provider->CreateEncryptorPublicCtx(algIdWrong);
    ASSERT_FALSE(encryptor.HasValue());
    ASSERT_TRUE(encryptor.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    encryptor = provider->CreateEncryptorPublicCtx(algIdLocal);
    ASSERT_FALSE(encryptor.HasValue());
    ASSERT_TRUE(encryptor.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    encryptor = provider->CreateEncryptorPublicCtx(algIdEncryptor);
    ASSERT_TRUE(encryptor.HasValue()) << "Error : " << encryptor.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_15)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdEncapsulator = provider->ConvertToAlgId(kKeyEncapsulatorAlgId);
    ASSERT_NE(algIdEncapsulator, kAlgIdUndefined);

    // Step 2
    auto encapsulator = provider->CreateKeyEncapsulatorPublicCtx(algIdWrong);
    ASSERT_FALSE(encapsulator.HasValue());
    ASSERT_TRUE(encapsulator.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    encapsulator = provider->CreateKeyEncapsulatorPublicCtx(algIdLocal);
    ASSERT_FALSE(encapsulator.HasValue());
    ASSERT_TRUE(encapsulator.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    encapsulator = provider->CreateKeyEncapsulatorPublicCtx(algIdEncapsulator);
    ASSERT_TRUE(encapsulator.HasValue()) << "Error : " << encapsulator.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_16)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdDecapsulator = provider->ConvertToAlgId(kKeyEncapsulatorAlgId);
    ASSERT_NE(algIdDecapsulator, kAlgIdUndefined);

    // Step 2
    auto decapsulator = provider->CreateKeyDecapsulatorPrivateCtx(algIdWrong);
    ASSERT_FALSE(decapsulator.HasValue());
    ASSERT_TRUE(decapsulator.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    decapsulator = provider->CreateKeyDecapsulatorPrivateCtx(algIdLocal);
    ASSERT_FALSE(decapsulator.HasValue());
    ASSERT_TRUE(decapsulator.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    decapsulator = provider->CreateKeyDecapsulatorPrivateCtx(algIdDecapsulator);
    ASSERT_TRUE(decapsulator.HasValue()) << "Error : " << decapsulator.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_17)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdKey = provider->ConvertToAlgId(kKeyAlgId);
    ASSERT_NE(algIdKey, kAlgIdUndefined);

    auto algIdKeyNok = provider->ConvertToAlgId(kIncompatibleKeyAlgId);
    ASSERT_NE(algIdKeyNok, kAlgIdUndefined);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdGlobal = provider->ConvertToAlgId(kGlobalRng);
    ASSERT_NE(algIdGlobal, kAlgIdUndefined);

    auto algIdHash = provider->ConvertToAlgId(kHashFuncAlgId);
    ASSERT_NE(algIdHash, kAlgIdUndefined);

    auto algIdSignature = provider->ConvertToAlgId(kSignatureAlgId);
    ASSERT_NE(algIdSignature, kAlgIdUndefined);

    auto algIdSha = provider->ConvertToAlgId(kShaAlgId);
    ASSERT_NE(algIdSha, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kAesKeyAlgId);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto privKey = provider->GeneratePrivateKey(algIdKey, kAllowSignature);
    ASSERT_TRUE(privKey.HasValue()) << "Error : " << privKey.Error().Message();
    auto& privKeyRes = privKey.Value();

    // Step 3
    auto privKeyNok = provider->GeneratePrivateKey(algIdKeyNok, kAllowSignature);
    ASSERT_TRUE(privKeyNok.HasValue()) << "Error : " << privKeyNok.Error().Message();
    auto& privKeyNokRes = privKeyNok.Value();

    // Step 4
    auto signature = provider->CreateSignature(algIdWrong, kSignatureData, *privKeyRes, algIdHash);
    ASSERT_FALSE(signature.HasValue());
    ASSERT_TRUE(signature.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 5
    signature = provider->CreateSignature(algIdGlobal, kSignatureData, *privKeyRes, algIdHash);
    ASSERT_FALSE(signature.HasValue());
    ASSERT_TRUE(signature.CheckError(CryptoErrc::kInvalidArgument));

    // Step 6
    signature = provider->CreateSignature(algIdSignature, kSignatureData, *privKeyRes, algIdGlobal);
    ASSERT_FALSE(signature.HasValue());
    ASSERT_TRUE(signature.CheckError(CryptoErrc::kInvalidArgument));

    // Step 7
    signature = provider->CreateSignature(algIdSignature, kInvalidDigest, *privKeyRes, algIdHash);
    ASSERT_FALSE(signature.HasValue());
    ASSERT_TRUE(signature.CheckError(CryptoErrc::kInvalidInputSize));

    // Step 8
    signature = provider->CreateSignature(algIdSignature, kSignatureData, *privKeyRes, algIdSha);
    ASSERT_FALSE(signature.HasValue());
    ASSERT_TRUE(signature.CheckError(CryptoErrc::kIncompatibleArguments));

    // Step 9
    signature =
        provider->CreateSignature(algIdSignature, kSignatureData, *privKeyNokRes, algIdHash);
    ASSERT_FALSE(signature.HasValue()) << "Error : " << signature.Error().Message();
    ASSERT_TRUE(signature.CheckError(CryptoErrc::kIncompatibleArguments));

    // Step 10
    signature = provider->CreateSignature(algIdSignature, kSignatureData, *privKeyRes, algIdHash);
    ASSERT_TRUE(signature.HasValue()) << "Error : " << signature.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_18)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdAgree = provider->ConvertToAlgId(kKeyAgreementAlgId);
    ASSERT_NE(algIdAgree, kAlgIdUndefined);

    auto algIdCurve = provider->ConvertToAlgId(kCurveKeyAlgId);
    ASSERT_NE(algIdCurve, kAlgIdUndefined);

    // Step 2
    auto keyAgree = provider->CreateKeyAgreementPrivateCtx(algIdWrong);
    ASSERT_FALSE(keyAgree.HasValue());
    ASSERT_TRUE(keyAgree.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    keyAgree = provider->CreateKeyAgreementPrivateCtx(algIdLocal);
    ASSERT_FALSE(keyAgree.HasValue());
    ASSERT_TRUE(keyAgree.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    keyAgree = provider->CreateKeyAgreementPrivateCtx(algIdAgree);
    ASSERT_TRUE(keyAgree.HasValue()) << "Error : " << keyAgree.Error().Message();

    // Step 5
    auto privKey = provider->GeneratePrivateKey(algIdCurve, kAllowDataEncryption);
    ASSERT_TRUE(privKey.HasValue()) << "Error : " << privKey.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_19)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdAes = provider->ConvertToAlgId(kAesKeyAlgId);
    ASSERT_NE(algIdAes, kAlgIdUndefined);

    // Step 2
    auto symKey = provider->GenerateSymmetricKey(algIdWrong, kAllowDataDecryption);
    ASSERT_FALSE(symKey.HasValue());
    ASSERT_TRUE(symKey.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    symKey = provider->GenerateSymmetricKey(algIdLocal, kAllowDataDecryption);
    ASSERT_FALSE(symKey.HasValue());
    ASSERT_TRUE(symKey.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    symKey = provider->GenerateSymmetricKey(algIdAes, kAllowDataDecryption);
    ASSERT_TRUE(symKey.HasValue()) << "Error : " << symKey.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_20)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdLocal = provider->ConvertToAlgId(kLocalRng);
    ASSERT_NE(algIdLocal, kAlgIdUndefined);

    auto algIdKey = provider->ConvertToAlgId(kKeyAlgId);
    ASSERT_NE(algIdKey, kAlgIdUndefined);

    // Step 2
    auto privKey = provider->GeneratePrivateKey(algIdWrong, kAllowDataEncryption);
    ASSERT_FALSE(privKey.HasValue());
    ASSERT_TRUE(privKey.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    privKey = provider->GeneratePrivateKey(algIdLocal, kAllowDataEncryption);
    ASSERT_FALSE(privKey.HasValue());
    ASSERT_TRUE(privKey.CheckError(CryptoErrc::kInvalidArgument));

    // Step 4
    privKey = provider->GeneratePrivateKey(algIdKey, kAllowDataEncryption);
    ASSERT_TRUE(privKey.HasValue()) << "Error : " << privKey.Error().Message();

    // Step 5
    auto isExportable = privKey.Value()->IsExportable();
    ASSERT_FALSE(isExportable);
}

TEST(CryptoProviderContextCreationAPIs, QT_21)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    auto algIdWrong = provider->ConvertToAlgId(kWrongAlgId);
    ASSERT_EQ(algIdWrong, kAlgIdUndefined);

    auto algIdKey = provider->ConvertToAlgId(kKeyAlgId);
    ASSERT_NE(algIdKey, kAlgIdUndefined);

    // Step 2
    auto seed = provider->GenerateSeed(algIdWrong, kAllowSignature);
    ASSERT_FALSE(seed.HasValue());
    ASSERT_TRUE(seed.CheckError(CryptoErrc::kUnknownIdentifier));

    // Step 3
    seed = provider->GenerateSeed(algIdKey, kAllowSignature);
    ASSERT_TRUE(seed.HasValue()) << "Error : " << seed.Error().Message();
}

TEST(CryptoProviderContextCreationAPIs, QT_22)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Step 2
    auto algIdAuth = provider->ConvertToAlgId(kAuthCipherAlgId);
    ASSERT_NE(algIdAuth, kAlgIdUndefined);

    // Step 3
    auto authCipher = provider->CreateAuthCipherCtx(algIdAuth);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();

    auto& authCipherRes = authCipher.Value();
    ASSERT_TRUE(authCipherRes);

    // Step 4
    auto cryptoPrimitiveId = authCipherRes->GetCryptoPrimitiveId();
    ASSERT_NE(cryptoPrimitiveId, nullptr);

    // Step 5
    auto primitiveId = cryptoPrimitiveId->GetPrimitiveId();

    // Step 6
    ASSERT_EQ(primitiveId, algIdAuth);

    // Step 7
    auto primitiveName = cryptoPrimitiveId->GetPrimitiveName();

    // Step 8
    ASSERT_EQ(primitiveName, "GCM/AES-128");

    // Step 9
    auto& myProvider = authCipherRes->MyProvider();

    // Step 10
    auto cipher = myProvider.CreateAuthCipherCtx(algIdAuth);
    ASSERT_TRUE(authCipher.HasValue()) << "Error : " << authCipher.Error().Message();

    auto& cipherRes = cipher.Value();
    ASSERT_TRUE(cipherRes);
}

TEST(CryptoProviderContextCreationAPIs, QT_23)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Step 2
    auto algId = provider->ConvertToAlgId(kShaAlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    // Step 3
    auto algIdName = provider->ConvertToAlgName(algId);
    ASSERT_EQ(algIdName.Value(), "SHA-512") << "AlgId : " << algIdName.Value();
}

TEST(CryptoProviderContextCreationAPIs, QT_24)
{
    // Step 1
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    // Step 2
    std::array<uint8_t, 32> retBuff;
    ara::crypto::ReadWriteMemRegion ret{retBuff};
    // ASCII representation of WOLFSSL
    std::uint8_t wolfsslAscii[] = {0x57, 0x4F, 0x4C, 0x46, 0x53, 0x53, 0x4C};

    auto res = provider->GetProviderID(ara::core::nullopt, ret);
    ASSERT_TRUE(api::utils::bytes::eq(wolfsslAscii, sizeof(wolfsslAscii), ret.data(), res.Value()));

     // Step 3
    auto dummyProvider = LoadCryptoProvider(api::utils::kDummyCPInstanceSpecifier);
    ASSERT_TRUE(dummyProvider);

    // Step 4
    res = dummyProvider->GetProviderID(ara::core::nullopt, ret);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported));
}

} // namespace qt
} // namespace crypto
} // namespace ara
