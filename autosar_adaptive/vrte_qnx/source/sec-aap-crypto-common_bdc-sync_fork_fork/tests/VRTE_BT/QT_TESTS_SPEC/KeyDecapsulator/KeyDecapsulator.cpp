/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"
#include <cstdint>

#include "../QT_Utils.hpp"

#include "AlgId.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/hash_function_ctx.h"
#include "base_id_types.h"
#include "cryobj/private_key.h"
#include "crypto_error_domain.h"
#include "symmetric_key_wrapper_ctx.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace qt
{
/*
| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated
| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated
*/

// C1
ara::core::InstanceSpecifier kInstanceSpecifier{api::utils::kWolfsslInstanceSpecifier};
// C2
ara::core::InstanceSpecifier kInstanceSpecifierDummy{api::utils::kDummyCPInstanceSpecifier};
// C3
const std::string kDecapsulatorAlgId = "KEM/RSA-2048,AES-128";
// C4
const std::string kPrivKeyAlgIdC4 = "RSA-2048";
// C5
const std::string kKeyDataFileC5 = "import_data/txt/sign_rsa_pkcs1.txt";
// C6
const std::string kKeyDataFileC6 = "import_data/txt/decapsulator_incompatibleObj.txt";
// C7
const std::string kKeyDataFileC7 = "import_data/txt/decapsulator_private_key_rsa_2048.txt";
// C8
const std::string kKDFAlgIdC8 = "PBKDF2,SHA-256";
// C9
const std::string kKekAlgIdC9 = "KEYWRAP/AES-128";
// C10
const std::string kKekAlgIdWrongC10 = "GMAC/AES-128";
// C11
const std::string kTargetAlgIdC11 = "AES-128";
const std::string kKeyingDataAlgIdC11 =
    "AES-128"; // keep both for the purpose of a better understanding/readability
// C12
const std::vector<std::uint8_t> kKDFSaltC12 = {
    api::utils::bytes::fromHex("81ff4d9275c517f1ce270c7485720e7d2185e2d5352c3923f01dbfc914cba9a3")};
// C13
const std::uint32_t kKDFIterationsC13 = 1100;
// C14
const std::vector<std::uint8_t> kEncapsulatedDataC14{api::utils::bytes::fromHex(
    "2de5373c640844d15efb112df329312118f1f9ed971e2c8b3f9aecb6fbbb7d0b26992a2b7ef0b3f4fcd506cd1fe721"
    "f021f88ae36380d5071c19c6da71dd75e8de40f3a40d52c19950ed1b605b84d557daad804f833b508139fbc91f9d79"
    "7ab782ba1eb7fc472d88ac33f7016f85a46b0f223aeb10395192b09180bff7d45e890b6c145f490e0fa5cf8191e843"
    "05f930691e25e1075fdca4b42656cec5a784dd6893460c15e8ba4560c177c69d97c34c9d0c8e3892fa8418388c04af"
    "ea5b4a3e1ed13b79e569dbd5c9032b10439d1c681bf204c8aba27b7285da1510138dc934fa7dce6a98de870a354eda"
    "65ed14fa00f9ee6bb6e6b29d886444abcba52261f0f93e9eb75d4f1370aac5ae46e5097b8d273f70b052f7dc95")};
// C15
const std::vector<std::uint8_t> kEmptyC15{};
// C16
const std::string kBlocKCipherAlgIdC16 = "ECB/AES-128/PKCS7";
// C17
const std::vector<std::uint8_t> kPlainTextC17{
    api::utils::bytes::fromHex("00010203000102030001020300010203")};
// C18
const std::vector<std::uint8_t> kExpectedEncryptedTextC18{
    api::utils::bytes::fromHex("df486dbad9926992bd214e6afbf3a6ca")};
// C19
const bool kSupressPaddingC19 = true;
// C20
const size_t kEncapsulatedSizeC20 = api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE;

TEST(KeyDecapsulator, QT_1)
{
    // [TS1]
    auto cryptoProvider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    // [TS2]
    auto createDecapsulatorRes = cryptoProvider->CreateKeyDecapsulatorPrivateCtx(
        cryptoProvider->ConvertToAlgId(kDecapsulatorAlgId));
    ASSERT_TRUE(createDecapsulatorRes.HasValue())
        << "[TS2] CreateKeyDecapsulatorPrivateCtx failed: "
        << createDecapsulatorRes.Error().Message();

    auto decapsulator = std::move(createDecapsulatorRes).Value();
    ASSERT_TRUE(decapsulator) << "[TS2] Invalid KeyDecapsulator";

    // [TS3]
    auto res = decapsulator->GetExtensionService();
    ASSERT_NE(res, nullptr);

    // [TS4]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto importRes =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kKeyDataFileC5);
    ASSERT_TRUE(importRes.HasValue())
        << "[TS4] ImportSecuredObject failed: " << importRes.Error().Message();

    auto privKey = std::move(importRes).Value();
    ASSERT_TRUE(privKey) << "[TS1] Invalid private key";

    // [TS5]
    auto setKeyRes = decapsulator->SetKey(*privKey);
    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kUsageViolation));

    // [TS6]
    importRes =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kKeyDataFileC6);
    ASSERT_TRUE(importRes.HasValue())
        << "[TS6] ImportSecuredObject failed: " << importRes.Error().Message();

    privKey = std::move(importRes).Value();
    ASSERT_TRUE(privKey) << "[TS1] Invalid PrivateKey";

    // [TS7]
    setKeyRes = decapsulator->SetKey(*privKey);
    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));

    // [TS8]
    importRes =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kKeyDataFileC7);
    ASSERT_TRUE(importRes.HasValue())
        << "[TS8] ImportSecuredObject failed: " << importRes.Error().Message();

    privKey = std::move(importRes).Value();
    ASSERT_TRUE(privKey) << "[TS1] Invalid private key";

    // [TS9]
    setKeyRes = decapsulator->SetKey(*privKey);
    ASSERT_TRUE(setKeyRes.HasValue()) << "[TS9] SetKey failed: " << setKeyRes.Error().Message();
}

TEST(KeyDecapsulator, QT_2)
{
    // [TS1]
    auto cryptoProvider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    // [TS2]
    auto createDecapsulatorRes = cryptoProvider->CreateKeyDecapsulatorPrivateCtx(
        cryptoProvider->ConvertToAlgId(kDecapsulatorAlgId));
    ASSERT_TRUE(createDecapsulatorRes.HasValue())
        << "[TS2] CreateKeyDecapsulatorPrivateCtx failed: "
        << createDecapsulatorRes.Error().Message();

    auto decapsulator = std::move(createDecapsulatorRes).Value();
    ASSERT_TRUE(decapsulator) << "[TS2] Invalid KeyDecapsulator";

    // [TS3]
    auto createKdfRes =
        cryptoProvider->CreateKeyDerivationFunctionCtx(cryptoProvider->ConvertToAlgId(kKDFAlgIdC8));
    ASSERT_TRUE(createKdfRes.HasValue())
        << "[TS3] CreateKeyDerivationFunctionCtx failed: " << createKdfRes.Error().Message();

    auto kdf = std::move(createKdfRes).Value();
    ASSERT_TRUE(kdf);

    // [TS4]
    auto ksp = ara::crypto::LoadKeyStorageProvider();

    auto importRes =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kKeyDataFileC7);
    ASSERT_TRUE(importRes.HasValue())
        << "[TS4] ImportSecuredObject failed: " << importRes.Error().Message();

    auto privKey = std::move(importRes).Value();
    ASSERT_TRUE(privKey) << "[TS4] Invalid private key";

    // [TS5]
    auto kdfInitRes = kdf->Init({}, cryptoProvider->ConvertToAlgId(kTargetAlgIdC11));
    ASSERT_TRUE(kdfInitRes.HasValue()) << "KDFInit failed: " << kdfInitRes.Error().Message();

    // [TS6]
    auto addSaltRes = kdf->AddSalt(kKDFSaltC12);
    ASSERT_TRUE(addSaltRes.HasValue()) << "[TS6] AddSalt failed: " << addSaltRes.Error().Message();

    // [TS7]
    auto iterRes = kdf->ConfigIterations(kKDFIterationsC13);
    ASSERT_TRUE(iterRes == kKDFIterationsC13);

    // [TS8]
    auto decapsulateRes =
        decapsulator->DecapsulateKey(kEncapsulatedDataC14,
                                     cryptoProvider->ConvertToAlgId(kKeyingDataAlgIdC11),
                                     *kdf,
                                     cryptoProvider->ConvertToAlgId(kKekAlgIdC9),
                                     {kAllowDataEncryption});

    ASSERT_TRUE(decapsulateRes.CheckError(ara::crypto::CryptoErrc::kUninitializedContext));

    // [TS9]
    auto setKeyRes = decapsulator->SetKey(*privKey);
    ASSERT_TRUE(setKeyRes.HasValue()) << "[TS9] SetKey failed: " << setKeyRes.Error().Message();

    decapsulateRes =
        decapsulator->DecapsulateKey(kEncapsulatedDataC14,
                                     cryptoProvider->ConvertToAlgId(kKeyingDataAlgIdC11),
                                     *kdf,
                                     cryptoProvider->ConvertToAlgId(kKekAlgIdWrongC10),
                                     {kAllowDataEncryption});

    ASSERT_TRUE(decapsulateRes.CheckError(ara::crypto::CryptoErrc::kInvalidArgument));

    // [TS10]
    decapsulateRes =
        decapsulator->DecapsulateKey(kEmptyC15,
                                     cryptoProvider->ConvertToAlgId(kKeyingDataAlgIdC11),
                                     *kdf,
                                     cryptoProvider->ConvertToAlgId(kKekAlgIdC9),
                                     {kAllowDataEncryption});

    ASSERT_TRUE(decapsulateRes.CheckError(ara::crypto::CryptoErrc::kInvalidInputSize));
}

TEST(KeyDecapsulator, QT_3)
{
    // [TS1]
    auto cryptoProvider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    // [TS2]
    auto createDecapsulatorRes = cryptoProvider->CreateKeyDecapsulatorPrivateCtx(
        cryptoProvider->ConvertToAlgId(kDecapsulatorAlgId));
    ASSERT_TRUE(createDecapsulatorRes.HasValue())
        << "[TS2] CreateKeyDecapsulatorPrivateCtx failed: "
        << createDecapsulatorRes.Error().Message();

    auto decapsulator = std::move(createDecapsulatorRes).Value();
    ASSERT_TRUE(decapsulator) << "[TS2] Invalid KeyDecapsulator";

    // [TS3]
    auto encapsulatedSize = decapsulator->GetEncapsulatedSize();
    ASSERT_EQ(encapsulatedSize, kEncapsulatedSizeC20);

    // [TS4]
    auto createKdfRes =
        cryptoProvider->CreateKeyDerivationFunctionCtx(cryptoProvider->ConvertToAlgId(kKDFAlgIdC8));
    ASSERT_TRUE(createKdfRes.HasValue())
        << "[TS4] CreateKeyDerivationFunctionCtx failed: " << createKdfRes.Error().Message();

    auto kdf = std::move(createKdfRes).Value();
    ASSERT_TRUE(kdf);

    // [TS5]
    auto kdfInitRes = kdf->Init({}, cryptoProvider->ConvertToAlgId(kTargetAlgIdC11));
    ASSERT_TRUE(kdfInitRes.HasValue()) << "KDFInit failed: " << kdfInitRes.Error().Message();

    //[TS6]
    auto addSaltRes = kdf->AddSalt(kKDFSaltC12);
    ASSERT_TRUE(addSaltRes.HasValue()) << "[TS6] AddSalt failed: " << addSaltRes.Error().Message();

    // [TS7]
    auto iterRes = kdf->ConfigIterations(kKDFIterationsC13);
    ASSERT_TRUE(iterRes == kKDFIterationsC13);

    // [TS8]
    auto ksp = ara::crypto::LoadKeyStorageProvider();

    auto importRes =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kKeyDataFileC7);
    ASSERT_TRUE(importRes.HasValue())
        << "[TS8] ImportSecuredObject failed: " << importRes.Error().Message();

    auto privKey = std::move(importRes).Value();
    ASSERT_TRUE(privKey) << "[TS1] Invalid private key";

    // [TS9]
    auto setKeyRes = decapsulator->SetKey(*privKey);
    ASSERT_TRUE(setKeyRes.HasValue()) << "[TS9] SetKey failed: " << setKeyRes.Error().Message();

    // [TS10]
    auto decapsulateRes =
        decapsulator->DecapsulateKey(kEncapsulatedDataC14,
                                     cryptoProvider->ConvertToAlgId(kKeyingDataAlgIdC11),
                                     *kdf,
                                     cryptoProvider->ConvertToAlgId(kKekAlgIdC9),
                                     {kAllowDataEncryption});

    ASSERT_TRUE(decapsulateRes.HasValue())
        << "[TS10] Decapsulate failed: " << decapsulateRes.Error().Message();

    auto decapsulatedKey = std::move(decapsulateRes).Value();
    ASSERT_TRUE(decapsulatedKey) << "[TS4] Invalid SymmetricKey";

    // [TS11]
    auto createBlkCipherRes = cryptoProvider->CreateSymmetricBlockCipherCtx(
        cryptoProvider->ConvertToAlgId(kBlocKCipherAlgIdC16));
    ASSERT_TRUE(createBlkCipherRes.HasValue())
        << "[TS11] CreateSymmetricBlockCipherCtx failed: " << createBlkCipherRes.Error().Message();

    auto blkCipher = std::move(createBlkCipherRes).Value();
    ASSERT_TRUE(blkCipher) << "[TS5] Invalid SymmetricBlockCipherCtx";

    // [TS12]
    auto blkCipherSetKeyRes = blkCipher->SetKey(*decapsulatedKey);
    ASSERT_TRUE(blkCipherSetKeyRes.HasValue())
        << "[TS12] SetKey failed: " << blkCipherSetKeyRes.Error().Message();

    // [TS13]
    auto processBlkRes =
        blkCipher->ProcessBlock({kPlainTextC17.data(), kPlainTextC17.size()}, kSupressPaddingC19);

    ASSERT_TRUE(processBlkRes.HasValue())
        << "[TS13] ProcessBlock failed: " << processBlkRes.Error().Message();

    auto encrypted = processBlkRes.Value();

    ASSERT_TRUE(api::utils::bytes::eq(encrypted, kExpectedEncryptedTextC18))
        << "[TS13] Encrypted data does not match expected";
}

TEST(KeyDecapsulator, QT_4)
{
    // [TS1]
    auto cryptoProvider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    // [TS2]
    auto createDecapsulatorRes = cryptoProvider->CreateKeyDecapsulatorPrivateCtx(
        cryptoProvider->ConvertToAlgId(kDecapsulatorAlgId));
    ASSERT_TRUE(createDecapsulatorRes.HasValue())
        << "[TS2] CreateKeyDecapsulatorPrivateCtx failed: "
        << createDecapsulatorRes.Error().Message();

    auto decapsulator = std::move(createDecapsulatorRes).Value();
    ASSERT_TRUE(decapsulator) << "[TS2] Invalid KeyDecapsulator";

    // [TS3]
    auto createKdfRes =
        cryptoProvider->CreateKeyDerivationFunctionCtx(cryptoProvider->ConvertToAlgId(kKDFAlgIdC8));
    ASSERT_TRUE(createKdfRes.HasValue())
        << "[TS3] CreateKeyDerivationFunctionCtx failed: " << createKdfRes.Error().Message();

    auto kdf = std::move(createKdfRes).Value();
    ASSERT_TRUE(kdf);

    // [TS4]
    auto ksp = ara::crypto::LoadKeyStorageProvider();

    auto importRes =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kKeyDataFileC7);
    ASSERT_TRUE(importRes.HasValue())
        << "[TS1] ImportSecuredObject failed: " << importRes.Error().Message();

    auto privKey = std::move(importRes).Value();
    ASSERT_TRUE(privKey) << "[TS1] Invalid private key";

    // [TS5]
    auto kdfInitRes = kdf->Init({}, cryptoProvider->ConvertToAlgId(kTargetAlgIdC11));
    ASSERT_TRUE(kdfInitRes.HasValue()) << "KDFInit failed: " << kdfInitRes.Error().Message();

    // [TS6]
    auto addSaltRes = kdf->AddSalt(kKDFSaltC12);
    ASSERT_TRUE(addSaltRes.HasValue()) << "[TS3] AddSalt failed: " << addSaltRes.Error().Message();

    // [TS7]
    auto iterRes = kdf->ConfigIterations(kKDFIterationsC13);
    ASSERT_TRUE(iterRes == kKDFIterationsC13);

    // [TS8]
    auto decapsulateRes =
        decapsulator->DecapsulateSeed(kEncapsulatedDataC14, {kAllowDataEncryption});

    ASSERT_TRUE(decapsulateRes.CheckError(ara::crypto::CryptoErrc::kUninitializedContext));

    // [TS9]
    auto setKeyRes = decapsulator->SetKey(*privKey);
    ASSERT_TRUE(setKeyRes.HasValue()) << "[TS2] SetKey failed: " << setKeyRes.Error().Message();

    // [TS10]
    decapsulateRes = decapsulator->DecapsulateSeed(kEmptyC15, {kAllowDataEncryption});

    ASSERT_TRUE(decapsulateRes.CheckError(ara::crypto::CryptoErrc::kInvalidInputSize));

    // [TS11]
    decapsulateRes = decapsulator->DecapsulateSeed(kEncapsulatedDataC14, {kAllowDataEncryption});

    ASSERT_TRUE(decapsulateRes.HasValue())
        << "[TS4] Decapsulate failed: " << decapsulateRes.Error().Message();

    auto decapsulatedSeed = std::move(decapsulateRes).Value();
    ASSERT_TRUE(decapsulatedSeed) << "[TS4] Invalid SymmetricKey";
}

TEST(KeyDecapsulator, QT_5)
{
    // [TS1]
    auto cryptoProvider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    // [TS2]
    auto algId = cryptoProvider->ConvertToAlgId(kDecapsulatorAlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto createDecapsulatorRes = cryptoProvider->CreateKeyDecapsulatorPrivateCtx(algId);
    ASSERT_TRUE(createDecapsulatorRes.HasValue())
        << "[TS2] CreateKeyDecapsulatorPrivateCtx failed: "
        << createDecapsulatorRes.Error().Message();

    auto decapsulator = std::move(createDecapsulatorRes).Value();
    ASSERT_TRUE(decapsulator) << "[TS1] Invalid KeyDecapsulator";

    // [TS3]
    auto dummyProvider = LoadCryptoProvider(kInstanceSpecifierDummy);
    ASSERT_TRUE(dummyProvider);

    // [TS4]
    auto generateRes =
        dummyProvider->GeneratePrivateKey(cryptoProvider->ConvertToAlgId(kPrivKeyAlgIdC4),
                                          kAllowKeyImporting);
    ASSERT_TRUE(generateRes.HasValue())
        << "[TS1] GeneratePublicKey failed: " << generateRes.Error().Message();

    auto& privateKey = generateRes.Value();
    ASSERT_TRUE(privateKey);

    // [TS5]
    auto setKeyRes = decapsulator->SetKey(*privateKey);
    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));
}
} // namespace qt
} // namespace crypto
} // namespace ara
