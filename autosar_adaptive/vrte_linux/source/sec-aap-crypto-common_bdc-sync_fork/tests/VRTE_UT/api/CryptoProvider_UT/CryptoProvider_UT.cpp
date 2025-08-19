#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AlgIdFuncs.hpp"
#include "BytesUtil.hpp"
#include "CryptoProviderImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "MockIOInterface.hpp"
#include "MockPrivateKey.hpp"
#include "MockSymmetricKey.hpp"
#include "SymmetricKeyWrapperCtxImpl.hpp"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "util/CommonConstants.hpp"

#include "UT_Utils.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
using namespace api::utils;

namespace
{
CryptoObjectUid GetCOUidForTest(uint64_t id1, uint64_t id2, uint64_t id3)
{
    Uuid uuid;
    uuid.mQwordMs = id1;
    uuid.mQwordLs = id2;
    CryptoObjectUid couid;
    couid.mGeneratorUid = uuid;
    couid.mVersionStamp = id3;
    return couid;
}

} // namespace

TEST(CryptoProvider, GenerateSymmetricKey)
{
    const std::vector<CryptoProvider::AlgId> algIds{
        KeyAlgId::kAes128,
        KeyAlgId::kAes192,
        KeyAlgId::kAes256,
    };

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    CryptoObject::COIdentifier expectedId{
        CryptoObjectType::kSymmetricKey,
        GetCOUidForTest(1, 2, 3),
        4,
    };
    ipc.mTargetMem->Coid.mHandleId = expectedId.mHandleId;
    ipc.mTargetMem->Coid.mCouid = expectedId.mCouid;

    for (auto algId: algIds)
    {
        auto algIdStr = p.ConvertToAlgName(algId);
        ASSERT_TRUE(algIdStr);

        auto res = p.GenerateSymmetricKey(algId, kAllowDataEncryption);
        ASSERT_TRUE(res) << *algIdStr << ": " << res.Error().Message();

        auto& key = res.Value();
        ASSERT_TRUE(key) << *algIdStr;

        auto objId = key->GetObjectId();
        ASSERT_EQ(objId.mCOType, expectedId.mCOType) << *algIdStr;
        ASSERT_EQ(objId.mHandleId, expectedId.mHandleId) << *algIdStr;
        ASSERT_EQ(objId.mCouid, expectedId.mCouid) << *algIdStr;
    }
}

TEST(CryptoProvider, GenerateSymmetricKeyWrongAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GenerateSymmetricKey(CtxAlgId::SHA_1, 0);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST(CryptoProvider, GenerateSymmetricKeyInvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GenerateSymmetricKey(CtxAlgId::kCtxAlgIdStart, 0);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST(CryptoProvider, GenerateSymmetricKeyIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = p.GenerateSymmetricKey(KeyAlgId::kAes128, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST(CryptoProvider, GeneratePrivateKey)
{
    struct Expected
    {
        CryptoObjectUid Coid;
        std::uint32_t PrivHandleId;
        std::uint32_t PubHandleId;
    };

    const Expected expected{
        GetCOUidForTest(1, 2, 3),
        4,
        5,
    };

    const std::vector<CryptoProvider::AlgId> algIds{

        KeyAlgId::kRsa2048,
        KeyAlgId::kRsa3072,
        KeyAlgId::kRsa4096,
        KeyAlgId::kEd25519,
        KeyAlgId::kSecp256R1,
        KeyAlgId::kCurve25519,
    };

    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->KeyHandleId = expected.PrivHandleId;
    ipc.mTargetMem->RefKeyHandleId = expected.PubHandleId;
    ipc.mTargetMem->Guid_1 = expected.Coid.mGeneratorUid;
    ipc.mTargetMem->algId = expected.Coid.mVersionStamp;

    for (auto algId: algIds)
    {
        auto algIdStr = p.ConvertToAlgName(algId);
        ASSERT_TRUE(algIdStr);

        auto res = p.GeneratePrivateKey(algId, kAllowDataEncryption);
        ASSERT_TRUE(res) << *algIdStr << ": " << res.Error().Message();

        auto& privKey = res.Value();
        ASSERT_TRUE(privKey) << *algIdStr;

        auto privCoid = privKey->GetObjectId();
        ASSERT_EQ(privCoid.mCOType, CryptoObjectType::kPrivateKey);
        ASSERT_EQ(privCoid.mCouid, expected.Coid);
        ASSERT_EQ(privCoid.mHandleId, expected.PrivHandleId);

        auto pubRes = privKey->GetPublicKey();
        ASSERT_TRUE(pubRes) << *algIdStr << ": " << pubRes.Error().Message();

        auto& pubKey = pubRes.Value();
        ASSERT_TRUE(pubKey);

        auto pubCoid = pubKey->GetObjectId();
        ASSERT_EQ(pubCoid.mCOType, CryptoObjectType::kPublicKey);
        ASSERT_EQ(pubCoid.mCouid, expected.Coid);
        ASSERT_EQ(pubCoid.mHandleId, expected.PubHandleId);
    }
}

TEST(CryptoProvider, GeneratePrivateKeyWrongAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GeneratePrivateKey(CtxAlgId::SHA_1, 0);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST(CryptoProvider, GeneratePrivateKeyInvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GeneratePrivateKey(CtxAlgId::kCtxAlgIdStart, 0);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST(CryptoProvider, GeneratePrivateKeyIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = p.GeneratePrivateKey(KeyAlgId::kRsa2048, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST(CryptoProvider, GenerateSeed)
{
    const std::vector<CryptoProvider::AlgId> algIds{KeyAlgId::kAes128,
                                                    KeyAlgId::kAes192,
                                                    KeyAlgId::kAes256};

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    CryptoObject::COIdentifier expectedId{
        CryptoObjectType::kSecretSeed,
        GetCOUidForTest(1, 2, 3),
        4,
    };
    ipc.mTargetMem->Coid = expectedId;

    for (auto algId: algIds)
    {
        auto algIdStr = p.ConvertToAlgName(algId).Value();

        auto res = p.GenerateSeed(algId, kAllowDataEncryption);
        ASSERT_TRUE(res) << algIdStr << ": " << res.Error().Message();

        auto& seed = res.Value();
        ASSERT_TRUE(seed) << algIdStr;

        auto objId = seed->GetObjectId();
        ASSERT_EQ(objId.mCOType, expectedId.mCOType) << algIdStr;
        ASSERT_EQ(objId.mHandleId, expectedId.mHandleId) << algIdStr;
        ASSERT_EQ(objId.mCouid, expectedId.mCouid) << algIdStr;
    }
}

TEST(CryptoProvider, GenerateSeedInvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GenerateSeed(CtxAlgId::kCtxAlgIdStart, 0);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST(CryptoProvider, GenerateSeedInvalidAlgIdUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GenerateSeed(CtxAlgId::RNG_LOCAL, kAllowDataEncryption);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST(CryptoProvider, GenerateSeedIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = p.GenerateSeed(KeyAlgId::kAes128, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST(CryptoProvider, GetSerializedSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GetSerializedSize(CryptoObjectType::kSymmetricKey, CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.GetSerializedSize(CryptoObjectType::kSymmetricKey, KeyAlgId::kAes128);
    ASSERT_TRUE(res);
}

TEST(CryptoProvider, GetPayloadStorageSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GetPayloadStorageSize(CryptoObjectType::kSymmetricKey, CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.GetPayloadStorageSize(CryptoObjectType::kSymmetricKey, KeyAlgId::kAes128);
    ASSERT_TRUE(res);
}

TEST(CryptoProvider, AllocVolatileContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto c1 = p.AllocVolatileContainer();
    ASSERT_TRUE(c1) << c1.Error().Message();
    ASSERT_EQ(c1.Value()->GetIOInterface().GetCapacity(), kMaxCryptoObjectCapacity);

    const std::size_t expectedCapacity = 42;
    auto c2 = p.AllocVolatileContainer(expectedCapacity);
    ASSERT_TRUE(c2) << c2.Error().Message();
    ASSERT_EQ(c2.Value()->GetIOInterface().GetCapacity(), expectedCapacity);

    std::pair<CryptoProvider::AlgId, CryptoObjectType> objDef{KeyAlgId::kAes128,
                                                              CryptoObjectType::kSymmetricKey};
    auto c3 = p.AllocVolatileContainer(objDef);
    ASSERT_FALSE(c3);
}

TEST(CryptoProvider, AllocVolatileContainerIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = p.AllocVolatileContainer();
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, AllocVolatileContainerBackendError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kBruteForceRisk;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    auto res = p.AllocVolatileContainer();

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, AllocVolatileContainerFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;
    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.AllocVolatileContainer();
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateRandomGeneratorCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateRandomGeneratorCtx(CtxAlgId::kCtxAlgIdEnd);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateRandomGeneratorCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateRandomGeneratorCtx();
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateRandomGeneratorCtxNoRngIsSupported)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::PROVIDER_NOT_DEFINED,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateRandomGeneratorCtx();
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST(CryptoProvider, CreateRandomGeneratorCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kBusyResource;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateRandomGeneratorCtx();
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSymmetricBlockCipherCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateSymmetricBlockCipherCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateSymmetricBlockCipherCtx(CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateSymmetricBlockCipherCtx(CtxAlgId::ECB_AES_128_PKCS7);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateSymmetricBlockCipherCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    auto res = p.CreateSymmetricBlockCipherCtx(CtxAlgId::ECB_AES_128_PKCS7);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSymmetricKeyWrapperCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateSymmetricKeyWrapperCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateSymmetricKeyWrapperCtx(CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateSymmetricKeyWrapperCtx(CtxAlgId::KEYWRAP_AES_128);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateSymmetricKeyWrapperCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateSymmetricKeyWrapperCtx(CtxAlgId::KEYWRAP_AES_128);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateStreamCipherCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateStreamCipherCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateStreamCipherCtx(CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateStreamCipherCtx(CtxAlgId::CBC_AES_128_PKCS7);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateStreamCipherCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateStreamCipherCtx(CtxAlgId::CBC_AES_128_PKCS7);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateAuthCipherCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateAuthCipherCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateAuthCipherCtx(CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateAuthCipherCtx(CtxAlgId::GCM_AES_128);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateAuthCipherCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateAuthCipherCtx(CtxAlgId::GCM_AES_128);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateMessageAuthCodeCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateMessageAuthCodeCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateMessageAuthCodeCtx(CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateMessageAuthCodeCtx(CtxAlgId::CMAC_AES_128);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateMessageAuthCodeCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateMessageAuthCodeCtx(CtxAlgId::CMAC_AES_128);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateHashFunctionCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateHashFunctionCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateHashFunctionCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateHashFunctionCtx(CtxAlgId::SHA_1);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateHashFunctionCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateHashFunctionCtx(CtxAlgId::SHA_1);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateKeyDerivationFunctionCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateKeyDerivationFunctionCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateKeyDerivationFunctionCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateKeyDerivationFunctionCtx(CtxAlgId::PBKDF2_SHA_1);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateKeyDerivationFunctionCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateKeyDerivationFunctionCtx(CtxAlgId::PBKDF2_SHA_1);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateEncryptorPublicCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateEncryptorPublicCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateEncryptorPublicCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateEncryptorPublicCtx(CtxAlgId::ENC_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateEncryptorPublicCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    auto res = p.CreateEncryptorPublicCtx(CtxAlgId::ENC_RSA_2048);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateDecryptorPrivateCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateDecryptorPrivateCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateDecryptorPrivateCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateDecryptorPrivateCtx(CtxAlgId::DEC_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateDecryptorPrivateCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateDecryptorPrivateCtx(CtxAlgId::DEC_RSA_2048);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateKeyEncapsulatorPublicCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateKeyEncapsulatorPublicCtx(CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateKeyEncapsulatorPublicCtx(KeyAlgId::kAes128);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateKeyEncapsulatorPublicCtx(CtxAlgId::KEM_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateKeyEncapsulatorPublicCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateKeyEncapsulatorPublicCtx(CtxAlgId::KEM_RSA_2048);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateKeyDecapsulatorPrivateCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateKeyDecapsulatorPrivateCtx(CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateKeyDecapsulatorPrivateCtx(KeyAlgId::kAes128);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateKeyDecapsulatorPrivateCtx(CtxAlgId::KEM_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateKeyDecapsulatorPrivateCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateKeyDecapsulatorPrivateCtx(CtxAlgId::KEM_RSA_2048);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSigEncodePrivateCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    // CreateMsgRecoveryPublicCtx() will return kUnsuporrted untill a correct implementation will be
    // available
    auto res = p.CreateSigEncodePrivateCtx(CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported)) << res.Error().Message();

    // Uncomment the below steps when a correct implementation will be available
    /*

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateSigEncodePrivateCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateSigEncodePrivateCtx(CtxAlgId::SIG_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);

    */
}

TEST(CryptoProvider, CreateSigEncodePrivateCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    // const auto expectedErr = CryptoErrc::kRuntimeFault;

    auto res = p.CreateSigEncodePrivateCtx(CtxAlgId::SIG_RSA_2048);
    ASSERT_FALSE(res);

    // CreateSigEncodePrivateCtx() will return kUnsuporrted untill a correct implementation will be
    // available
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported));

    // Uncomment the below step when a correct implementation will be available
    // ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateMsgRecoveryPublicCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    // CreateMsgRecoveryPublicCtx() will return kUnsuporrted untill a correct implementation will be
    // available
    auto res = p.CreateMsgRecoveryPublicCtx(CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported)) << res.Error().Message();

    /*
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateMsgRecoveryPublicCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateMsgRecoveryPublicCtx(CtxAlgId::REC_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);

    */
}

TEST(CryptoProvider, CreateMsgRecoveryPublicCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    // const auto expectedErr = CryptoErrc::kRuntimeFault;

    auto res = p.CreateMsgRecoveryPublicCtx(CtxAlgId::REC_RSA_2048);
    ASSERT_FALSE(res);

    // CreateSigEncodePrivateCtx() will return kUnsuporrted untill a correct implementation will be
    // available
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported));

    // Uncomment the below step when a correct implementation will be available
    // ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSignerPrivateCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateSignerPrivateCtx(CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateSignerPrivateCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateSignerPrivateCtx(CtxAlgId::RSASSA_PSS_RSA_2048);
    ASSERT_TRUE(res);
    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateSignerPrivateCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateSignerPrivateCtx(CtxAlgId::RSASSA_PSS_RSA_2048);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateVerifierPublicCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateVerifierPublicCtx(CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateVerifierPublicCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateVerifierPublicCtx(CtxAlgId::RSASSA_PSS_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateVerifierPublicCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateVerifierPublicCtx(CtxAlgId::RSASSA_PSS_RSA_2048);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateKeyAgreementPrivateCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateKeyAgreementPrivateCtx(CtxAlgId::kCtxAlgIdStart);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateKeyAgreementPrivateCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateKeyAgreementPrivateCtx(CtxAlgId::ECDH_256);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST(CryptoProvider, CreateKeyAgreementPrivateCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kRuntimeFault;

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateKeyAgreementPrivateCtx(CtxAlgId::ECDH_256);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, ImportSecuredObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    {
        EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
        EXPECT_CALL(kek, GetObjectId)
            .WillRepeatedly(Return(CryptoObject::COIdentifier{
                CryptoObjectType::kSymmetricKey,
                CryptoObjectUid{},
                0,
            }));
        EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
            return aPrimitive;
        }));
        auto res = wrapper.SetKey(kek, CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioif{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};
    ioif.setIsWriteable(true);
    ioiIpc.mTargetMem->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ioiIpc.mTargetMem->offset = 1;

    const std::vector<std::uint8_t>
        serialized{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        serialized.size(),
        kAllowDataEncryption,
        CryptoObjectType::kSymmetricKey,
    };

    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    auto importRes =
        p.ImportSecuredObject(ioif, serialized, wrapper, true, CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(importRes) << importRes.Error().Value() << ": " << importRes.Error().Message();

    ASSERT_EQ(ioif.GetCryptoObjectType(), expectedContentProps.mObjectType);
    ASSERT_EQ(ioif.GetPayloadSize(), expectedContentProps.mObjectSize);
    ASSERT_EQ(ioif.GetPrimitiveId(), expectedContentProps.mAlgId);
    ASSERT_EQ(ioif.GetAllowedUsage(), expectedContentProps.mContentAllowedUsage);
}

TEST(CryptoProvider, ImportSecuredObjectDataTooBig)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    {
        EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
        EXPECT_CALL(kek, GetObjectId)
            .WillRepeatedly(Return(CryptoObject::COIdentifier{
                CryptoObjectType::kSymmetricKey,
                CryptoObjectUid{},
                0,
            }));
        EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
            return aPrimitive;
        }));
        auto res = wrapper.SetKey(kek, CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioif{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};
    ioif.setIsWriteable(true);
    ioiIpc.mTargetMem->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ioiIpc.mTargetMem->offset = 1;

    std::vector<std::uint8_t> serialized;
    serialized.resize(ipc::MAX_SHM_SIZE + 1);

    auto importRes =
        p.ImportSecuredObject(ioif, serialized, wrapper, true, CryptoObjectType::kSymmetricKey);
    ASSERT_FALSE(importRes);
}

TEST(CryptoProvider, ImportSecuredObjectFailedIpc)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    {
        EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
        EXPECT_CALL(kek, GetObjectId)
            .WillRepeatedly(Return(CryptoObject::COIdentifier{
                CryptoObjectType::kSymmetricKey,
                CryptoObjectUid{},
                0,
            }));
        EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
            return aPrimitive;
        }));
        auto res = wrapper.SetKey(kek, CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioif{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};
    ioif.setIsWriteable(true);
    ioiIpc.mTargetMem->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ioiIpc.mTargetMem->offset = 1;

    const std::vector<std::uint8_t>
        serialized{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    ipc.Send_SetOnce(false);

    auto importRes =
        p.ImportSecuredObject(ioif, serialized, wrapper, true, CryptoObjectType::kSymmetricKey);
    ASSERT_FALSE(importRes);
    ASSERT_TRUE(importRes.CheckError(CryptoErrc::kRuntimeFault)) << importRes.Error().Message();
}

TEST(CryptoProvider, ImportSecuredObjectCtxNotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{KeyAlgId::kAes128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockIOInterface> ioif;

    const std::vector<std::uint8_t>
        serialized{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    auto res =
        p.ImportSecuredObject(ioif, serialized, wrapper, true, CryptoObjectType::kSymmetricKey);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompleteArgState)) << res.Error().Message();
}

TEST(CryptoProvider, ImportSecuredObjectContainerNotWritable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    NiceMock<MockSymmetricKey> kek;
    EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(kek, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    wrapper.SetKey(kek, CryptoTransform::kDecrypt);

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, IsWritable).WillOnce(Return(false));

    const std::vector<std::uint8_t>
        serialized{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    auto res =
        p.ImportSecuredObject(ioif, serialized, wrapper, true, CryptoObjectType::kSymmetricKey);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnreservedResource)) << res.Error().Message();
}

TEST(CryptoProvider, ImportSecuredObjectSheLoadKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::SHE_LOAD_KEY,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    {
        EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
        EXPECT_CALL(kek, GetObjectId)
            .WillRepeatedly(Return(CryptoObject::COIdentifier{
                CryptoObjectType::kSymmetricKey,
                CryptoObjectUid{},
                0,
            }));
        EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
            return aPrimitive;
        }));
        auto res = wrapper.SetKey(kek, CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioif{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};
    ioif.setIsWriteable(true);
    ioiIpc.mTargetMem->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ioiIpc.mTargetMem->offset = 1;

    const std::vector<std::uint8_t> serialized(64, 42);

    ipc.mTargetMem->buffType.inOutSz_2 = 48;
    auto importRes =
        p.ImportSecuredObject(ioif, serialized, wrapper, true, CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(importRes) << importRes.Error().Message();
}

TEST(CryptoProvider, ImportSecuredObjectSheLoadKeyFailedIpc)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::SHE_LOAD_KEY,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    {
        EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
        EXPECT_CALL(kek, GetObjectId)
            .WillRepeatedly(Return(CryptoObject::COIdentifier{
                CryptoObjectType::kSymmetricKey,
                CryptoObjectUid{},
                0,
            }));
        EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
            return aPrimitive;
        }));
        auto res = wrapper.SetKey(kek, CryptoTransform::kDecrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioif{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};
    ioif.setIsWriteable(true);
    ioiIpc.mTargetMem->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ioiIpc.mTargetMem->offset = 1;

    const std::vector<std::uint8_t> serialized(64, 42);

    ipc.Send_SetOnce(false);

    auto importRes =
        p.ImportSecuredObject(ioif, serialized, wrapper, true, CryptoObjectType::kSymmetricKey);
    ASSERT_FALSE(importRes);
    ASSERT_TRUE(importRes.CheckError(CryptoErrc::kRuntimeFault)) << importRes.Error().Message();
}

TEST(CryptoProvider, ImportSecuredObjectSheLoadKeyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioif{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};

    auto importRes = p.SHELoadKey({}, ioif, CryptoObjectType::kSymmetricKey, 1, true);
    ASSERT_FALSE(importRes);

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    const std::array<std::uint8_t, 64> serialized{};
    importRes = p.SHELoadKey(serialized, ioif, CryptoObjectType::kSymmetricKey, 1, true);
    ASSERT_FALSE(importRes);
}

TEST(CryptoProvider, ExportSecuredObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> obj;

    EXPECT_CALL(obj, IsExportable).WillOnce(Return(true));

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(kek, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto voidRes = wrapper.SetKey(kek, CryptoTransform::kEncrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    const std::vector<std::uint8_t> expected{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    ipc.mTargetMem->buffType.inOutSz_1 = expected.size();
    memcpy(ipc.mTargetMem->buffType.inOut_1.data(), expected.data(), expected.size());

    auto res = p.ExportSecuredObject(obj, wrapper);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& wrappedObj = res.Value();

    ASSERT_TRUE(bytes::eq(wrappedObj, expected));
}

TEST(CryptoProvider, ExportSecuredObjectIncompatibleObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl ctx{KeyAlgId::kAes128, &p, ipc::Connection::Uptr{wrapperIpc.mMock}};

    EXPECT_CALL(key, IsExportable).WillOnce(Return(false));

    auto res = p.ExportSecuredObject(key, ctx);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject)) << res.Error().Message();
}

TEST(CryptoProvider, ExportSecuredObjectCtxNotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl ctx{KeyAlgId::kAes128, &p, ipc::Connection::Uptr{wrapperIpc.mMock}};

    EXPECT_CALL(key, IsExportable).WillOnce(Return(true));

    auto res = p.ExportSecuredObject(key, ctx);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompleteArgState)) << res.Error().Message();
}

TEST(CryptoProvider, ExportSecuredObjectIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> obj;

    EXPECT_CALL(obj, IsExportable).WillOnce(Return(true));

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(kek, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto voidRes = wrapper.SetKey(kek, CryptoTransform::kEncrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    ipc.Send_SetOnce(false);

    auto res = p.ExportSecuredObject(obj, wrapper);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, ExportSecuredObjectMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    auto res = p.ExportSecuredCryptoObject(1, 2, Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    res = p.ExportSecuredIOInterface(1, 2, 3, Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, ExportSecuredObjectBackendError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> obj;

    EXPECT_CALL(obj, IsExportable).WillOnce(Return(true));

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(kek, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto voidRes = wrapper.SetKey(kek, CryptoTransform::kEncrypt);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    const auto expectedErr = CryptoErrc::kBruteForceRisk;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    auto res = p.ExportSecuredObject(obj, wrapper);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, ExportSecuredObjectFromIOInterface)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    {
        EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
        EXPECT_CALL(kek, GetObjectId)
            .WillRepeatedly(Return(CryptoObject::COIdentifier{
                CryptoObjectType::kSymmetricKey,
                CryptoObjectUid{},
                0,
            }));
        EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
            return aPrimitive;
        }));
        auto res = wrapper.SetKey(kek, CryptoTransform::kEncrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    const std::vector<std::uint8_t> expected{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    ipc.mTargetMem->buffType.inOutSz_1 = expected.size();
    memcpy(ipc.mTargetMem->buffType.inOut_1.data(), expected.data(), expected.size());

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(expected.size()));
    EXPECT_CALL(ioif, IsValid).WillOnce(Return(true));

    auto res = p.ExportSecuredObject(ioif, wrapper);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& wrappedObj = res.Value();

    ASSERT_TRUE(bytes::eq(wrappedObj, expected));
}

TEST(CryptoProvider, ExportSecuredObjectFromIOInterfaceIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    {
        EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
        EXPECT_CALL(kek, GetObjectId)
            .WillRepeatedly(Return(CryptoObject::COIdentifier{
                CryptoObjectType::kSymmetricKey,
                CryptoObjectUid{},
                0,
            }));
        EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
            return aPrimitive;
        }));
        auto res = wrapper.SetKey(kek, CryptoTransform::kEncrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioif, IsValid).WillOnce(Return(true));

    ipc.Send_SetOnce(false);

    auto res = p.ExportSecuredObject(ioif, wrapper);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, ExportSecuredObjectFromIOInterfaceBackendError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{CtxAlgId::KEYWRAP_AES_128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockSymmetricKey> kek;
    {
        EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
        EXPECT_CALL(kek, GetObjectId)
            .WillRepeatedly(Return(CryptoObject::COIdentifier{
                CryptoObjectType::kSymmetricKey,
                CryptoObjectUid{},
                0,
            }));
        EXPECT_CALL(kek, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
            return aPrimitive;
        }));
        auto res = wrapper.SetKey(kek, CryptoTransform::kEncrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioif, IsValid).WillOnce(Return(true));

    const auto expectedErr = CryptoErrc::kBruteForceRisk;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    auto res = p.ExportSecuredObject(ioif, wrapper);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, ExportSecuredObjectFromIOInterfaceEmptyContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{KeyAlgId::kAes128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(0));

    auto res = p.ExportSecuredObject(ioif, wrapper);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kEmptyContainer)) << res.Error().Message();
}

TEST(CryptoProvider, ExportSecuredObjectFromIOInterfaceModifiedResource)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{KeyAlgId::kAes128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioif, IsValid).WillOnce(Return(false));

    auto res = p.ExportSecuredObject(ioif, wrapper);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kModifiedResource)) << res.Error().Message();
}

TEST(CryptoProvider, ExportSecuredObjectFromIOInterfaceCtxNotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper wrapperIpc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl wrapper{KeyAlgId::kAes128,
                                       &p,
                                       ipc::Connection::Uptr{wrapperIpc.mMock}};

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioif, IsValid).WillOnce(Return(true));

    auto res = p.ExportSecuredObject(ioif, wrapper);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompleteArgState)) << res.Error().Message();
}

TEST(CryptoProvider, ExportPublicObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> expected{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    ipc.mTargetMem->buffType.inOutSz_1 = expected.size();
    memcpy(ipc.mTargetMem->buffType.inOut_1.data(), expected.data(), expected.size());

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(expected.size()));
    EXPECT_CALL(ioif, IsValid).WillOnce(Return(true));
    EXPECT_CALL(ioif, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kSignature));

    auto res = p.ExportPublicObject(ioif);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& exportedObj = res.Value();

    ASSERT_TRUE(bytes::eq(exportedObj, expected));
}

TEST(CryptoProvider, ExportPublicObjectEmptyContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(0));

    auto res = p.ExportPublicObject(ioif);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kEmptyContainer));
}

TEST(CryptoProvider, ExportPublicObjectMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioif;

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    auto res = p.ExportObject(ioif, Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, ExportPublicObjectModifiedResource)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioif, IsValid).WillOnce(Return(false));

    auto res = p.ExportPublicObject(ioif);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kModifiedResource));
}

TEST(CryptoProvider, ImportPublicObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioif{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};
    ioif.setIsWriteable(true);
    ioiIpc.mTargetMem->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ioiIpc.mTargetMem->offset = 1;

    const std::vector<std::uint8_t>
        serialized{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        serialized.size(),
        kAllowDataEncryption,
        CryptoObjectType::kSymmetricKey,
    };

    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    auto importRes = p.ImportPublicObject(ioif, serialized, CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(importRes) << importRes.Error().Value() << ": " << importRes.Error().Message();

    ASSERT_EQ(ioif.GetCryptoObjectType(), expectedContentProps.mObjectType);
    ASSERT_EQ(ioif.GetPayloadSize(), expectedContentProps.mObjectSize);
    ASSERT_EQ(ioif.GetPrimitiveId(), expectedContentProps.mAlgId);
    ASSERT_EQ(ioif.GetAllowedUsage(), expectedContentProps.mContentAllowedUsage);
}

TEST(CryptoProvider, ImportPublicObjectEmptyData)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioif{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};
    ioif.setIsWriteable(true);
    ioiIpc.mTargetMem->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ioiIpc.mTargetMem->offset = 1;

    ReadOnlyMemRegion serialized{};

    auto importRes = p.ImportPublicObject(ioif, serialized, CryptoObjectType::kSymmetricKey);
    ASSERT_FALSE(importRes) << importRes.Error().Value() << ": " << importRes.Error().Message();
}

TEST(CryptoProvider, ImportPublicObjectDataTooBig)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;

    std::vector<uint8_t> data;
    data.resize(ipc::MAX_SHM_SIZE + 1);
    auto res = p.ImportPublicObject(ioi, data);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, ImportPublicObjectIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;

    ipc.Send_SetOnce(false);

    const std::vector<uint8_t> data{1, 2, 3};
    auto res = p.ImportPublicObject(ioi, data);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST(CryptoProvider, ImportPublicObjectBackendError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;

    const auto expectedErr = CryptoErrc::kBruteForceRisk;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    const std::vector<uint8_t> data{1, 2, 3};
    auto res = p.ImportPublicObject(ioi, data);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, ExportPublicObjectBackendError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;
    EXPECT_CALL(ioi, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioi, IsValid).WillOnce(Return(true));
    EXPECT_CALL(ioi, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kSignature));

    const auto expectedErr = CryptoErrc::kBruteForceRisk;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    auto res = p.ExportPublicObject(ioi);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST(CryptoProvider, CreateHashDigestInvalidHashAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateHashDigest(CtxAlgId::kCtxAlgIdStart, {});

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateHashDigest(KeyAlgId::kAes128, {});
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    const std::vector<std::uint8_t> value{0, 1, 2, 3, 4};
    res = p.CreateHashDigest(CtxAlgId::SHA_1, value);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize)) << res.Error().Message();
}

TEST(CryptoProvider, CreateHashDigestIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    const std::vector<std::uint8_t> value{0,  1,  2,  3,  4,  5,  6,  7,  8,  9,
                                          10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    auto res = p.CreateHashDigest(CtxAlgId::SHA_1, value);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST(CryptoProvider, CreateHashDigestMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    CryptoObject::COIdentifier coid;
    auto res = p.CreateHashDigest(CtxAlgId::SHA_1, {}, coid);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, CreateHashDigest)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> value{0,  1,  2,  3,  4,  5,  6,  7,  8,  9,
                                          10, 11, 12, 13, 14, 15, 16, 17, 18, 19};

    CryptoObject::COIdentifier expectedCoid = {
        CryptoObjectType::kSignature,
        GetCOUidForTest(1, 2, 3),
        4,
    };

    ipc.mTargetMem->Coid = expectedCoid;

    auto res = p.CreateHashDigest(CtxAlgId::SHA_1, value);
    ASSERT_TRUE(res);

    auto& sig = res.Value();

    ASSERT_EQ(sig->GetPayloadSize(), value.size());
    ASSERT_EQ(sig->GetObjectId().mCOType, expectedCoid.mCOType);
    ASSERT_EQ(sig->GetObjectId().mHandleId, expectedCoid.mHandleId);
    ASSERT_EQ(sig->GetObjectId().mCouid, expectedCoid.mCouid);
}

TEST(CryptoProvider, CreateHashDigestNullConnection)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> value{0,  1,  2,  3,  4,  5,  6,  7,  8,  9,
                                          10, 11, 12, 13, 14, 15, 16, 17, 18, 19};

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateHashDigest(CtxAlgId::SHA_1, value);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}

TEST(CryptoProvider, CreateSignatureIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    const uint8_t value[16] = {0};

    auto res = p.CreateSignature(CtxAlgId::GMAC_AES_128, value, key);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, CreateSignatureMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    uint32_t outSignId = 0;
    auto res = p.GenerateSignature(ipc::ReqID::SignatureGenerate, 42, {}, 1, 2, outSignId);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, CreateSignatureUnknownSignAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    auto res = p.CreateSignature(CtxAlgId::kCtxAlgIdStart, {}, key, CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSignatureUnknownHashAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    auto res = p.CreateSignature(CtxAlgId::GMAC_AES_128, {}, key, CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSignatureInvalidSignAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    auto res = p.CreateSignature(CtxAlgId::CBC_AES_128_PKCS7, {}, key, CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSignatureInvalidHashAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    auto res = p.CreateSignature(CtxAlgId::GMAC_AES_128, {}, key, CtxAlgId::ECB_AES_128_PKCS7);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSignatureInvalidInputSizeForValue)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    const uint8_t value[32] = {0};
    auto res = p.CreateSignature(CtxAlgId::GMAC_AES_128, value, key);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSignatureIncompatibleSignAndHashAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    const uint8_t value[64] = {0};
    auto res = p.CreateSignature(CtxAlgId::EDDSA_ED25519, value, key, CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleArguments)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSignatureReturn)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
    }));

    const uint8_t value[256] = {0};
    auto res = p.CreateSignature(CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048, value, key, CtxAlgId::SHA_1);
    ASSERT_TRUE(res.HasValue());
}

TEST(CryptoProvider, CreateSignatureNullConnection)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
    }));
    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    const uint8_t value[256] = {0};
    auto res = p.CreateSignature(CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048, value, key, CtxAlgId::SHA_1);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST(CryptoProvider, CreateSignatureIncompatibleSignAndKeyAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    const uint8_t value[64] = {0};

    auto res = p.CreateSignature(CtxAlgId::EDDSA_ED25519, value, key, CtxAlgId::SHA_512);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleArguments)) << res.Error().Message();
}

TEST(CryptoProvider, LoadObjectEmptyContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(0));

    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kEmptyContainer)) << res.Error().Message();
}

TEST(CryptoProvider, LoadObjectWrongObjectType)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(container, IsValid).WillOnce(Return(true));
    EXPECT_CALL(container, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kUndefined));

    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST(CryptoProvider, LoadObjectIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(container, IsValid).WillOnce(Return(true));

    ipc.Send_SetOnce(false);

    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST(CryptoProvider, LoadObjectBackendError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(container, IsValid).WillOnce(Return(true));

    const auto expectedErr = CryptoErrc::kInvalidInputSize;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

#ifdef USE_LOCAL_PROVIDER
TEST(CryptoProvider, LoadObjectUntrustedProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_LOCAL_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject)) << res.Error().Message();
}
#endif

TEST(CryptoProvider, LoadObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<CryptoObjectType> objectTypes{
        CryptoObjectType::kSymmetricKey,
        CryptoObjectType::kPrivateKey,
        CryptoObjectType::kPublicKey,
        CryptoObjectType::kSecretSeed,
    };

    for (auto t: objectTypes)
    {
        keys::KeySlotContentProps expectedContentProps{
            GetCOUidForTest(1, 2, 1),
            KeyAlgId::kAes128,
            42,
            kAllowDataEncryption,
            t,
        };

        ipc.mTargetMem->flag_3 = false;
        ipc.mTargetMem->ContentProps1 = expectedContentProps;

        ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
        std::uint32_t handleId{0};
        std::uint64_t instanceHandleId{0};

        // IsValid = true
        ipcIO.mTargetMem->offset = true;

        IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
        container.setCOIdentifier(
            {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
        container.setPayloadSize(expectedContentProps.mObjectSize);

        auto res = p.LoadObject(container);
        ASSERT_TRUE(res) << res.Error().Message();

        auto& obj = res.Value();

        ASSERT_EQ(obj->GetObjectId().mCOType, expectedContentProps.mObjectType);
        ASSERT_EQ(obj->GetPayloadSize(), expectedContentProps.mObjectSize);
    }
}

TEST(CryptoProvider, LoadObjectBothPrivateAndPublicKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kPrivateKey,
    };

    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    keys::KeySlotContentProps expectedContentPropsPub{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kPublicKey,
    };

    ipc.mTargetMem->flag_3 = true;
    ipc.mTargetMem->ContentProps2 = expectedContentPropsPub;

    ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
    std::uint32_t handleId{0};
    std::uint64_t instanceHandleId{0};

    // IsValid = true
    ipcIO.mTargetMem->offset = true;

    IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
    container.setCOIdentifier(
        {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
    container.setPayloadSize(expectedContentProps.mObjectSize);

    auto res = p.LoadObject(container);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& obj = res.Value();

    ASSERT_EQ(obj->GetObjectId().mCOType, expectedContentProps.mObjectType);
    ASSERT_EQ(obj->GetPayloadSize(), expectedContentProps.mObjectSize);
}

TEST(CryptoProvider, LoadSymmetricKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kSymmetricKey,
    };

    ipc.mTargetMem->flag_3 = false;
    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
    std::uint32_t handleId{0};
    std::uint64_t instanceHandleId{0};

    // IsValid = true
    ipcIO.mTargetMem->offset = true;

    IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
    container.setCOIdentifier(
        {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
    container.setPayloadSize(expectedContentProps.mObjectSize);

    auto res = p.LoadSymmetricKey(container);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& obj = res.Value();

    ASSERT_EQ(obj->GetObjectId().mCOType, expectedContentProps.mObjectType);
    ASSERT_EQ(obj->GetPayloadSize(), expectedContentProps.mObjectSize);
}

TEST(CryptoProvider, LoadSymmetricKeyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;
    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(container, IsValid).WillOnce(Return(true));
    EXPECT_CALL(container, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kSymmetricKey));

    ipc.Send_SetOnce(false);

    auto res = p.LoadSymmetricKey(container);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, LoadSymmtricKeyWrongObjectType)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;

    EXPECT_CALL(ioi, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioi, IsValid).WillOnce(Return(true));
    EXPECT_CALL(ioi, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kUndefined));

    auto res = p.LoadSymmetricKey(ioi);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject));
}

TEST(CryptoProvider, LoadSymmetricConnectionFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kSymmetricKey,
    };

    ipc.mTargetMem->flag_3 = false;
    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
    std::uint32_t handleId{0};
    std::uint64_t instanceHandleId{0};

    // IsValid = true
    ipcIO.mTargetMem->offset = true;

    IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
    container.setCOIdentifier(
        {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
    container.setPayloadSize(expectedContentProps.mObjectSize);

    ipc::ut::IpcConnectionFactoryWillReturnNull o;
    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, LoadPublicKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kPublicKey,
    };

    ipc.mTargetMem->flag_3 = false;
    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
    std::uint32_t handleId{0};
    std::uint64_t instanceHandleId{0};

    // IsValid = true
    ipcIO.mTargetMem->offset = true;

    IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
    container.setCOIdentifier(
        {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
    container.setPayloadSize(expectedContentProps.mObjectSize);

    auto res = p.LoadPublicKey(container);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& obj = res.Value();

    ASSERT_EQ(obj->GetObjectId().mCOType, expectedContentProps.mObjectType);
    ASSERT_EQ(obj->GetPayloadSize(), expectedContentProps.mObjectSize);
}

TEST(CryptoProvider, LoadPublicKeyIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;
    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(container, IsValid).WillOnce(Return(true));
    EXPECT_CALL(container, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kPublicKey));

    ipc.Send_SetOnce(false);

    auto res = p.LoadPublicKey(container);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, LoadPublicConnectionFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kPublicKey,
    };

    ipc.mTargetMem->flag_3 = false;
    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
    std::uint32_t handleId{0};
    std::uint64_t instanceHandleId{0};

    // IsValid = true
    ipcIO.mTargetMem->offset = true;

    IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
    container.setCOIdentifier(
        {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
    container.setPayloadSize(expectedContentProps.mObjectSize);

    ipc::ut::IpcConnectionFactoryWillReturnNull o;
    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, LoadPublicKeyWrongObjectType)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;

    EXPECT_CALL(ioi, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioi, IsValid).WillOnce(Return(true));
    EXPECT_CALL(ioi, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kUndefined));

    auto res = p.LoadPublicKey(ioi);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject));
}

TEST(CryptoProvider, LoadPrivateKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kPrivateKey,
    };

    ipc.mTargetMem->flag_3 = false;
    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
    std::uint32_t handleId{0};
    std::uint64_t instanceHandleId{0};

    // IsValid = true
    ipcIO.mTargetMem->offset = true;

    IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
    container.setCOIdentifier(
        {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
    container.setPayloadSize(expectedContentProps.mObjectSize);

    auto res = p.LoadPrivateKey(container);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& obj = res.Value();

    ASSERT_EQ(obj->GetObjectId().mCOType, expectedContentProps.mObjectType);
    ASSERT_EQ(obj->GetPayloadSize(), expectedContentProps.mObjectSize);
}

TEST(CryptoProvider, LoadPrivateKeyIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;
    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(container, IsValid).WillOnce(Return(true));
    EXPECT_CALL(container, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kPrivateKey));

    ipc.Send_SetOnce(false);

    auto res = p.LoadPrivateKey(container);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, LoadPrivateConnectionFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kPrivateKey,
    };

    ipc.mTargetMem->flag_3 = false;
    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
    std::uint32_t handleId{0};
    std::uint64_t instanceHandleId{0};

    // IsValid = true
    ipcIO.mTargetMem->offset = true;

    IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
    container.setCOIdentifier(
        {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
    container.setPayloadSize(expectedContentProps.mObjectSize);

    ipc::ut::IpcConnectionFactoryWillReturnNull o;
    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, LoadPrivateKeyWrongObjectType)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;

    EXPECT_CALL(ioi, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioi, IsValid).WillOnce(Return(true));
    EXPECT_CALL(ioi, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kUndefined));

    auto res = p.LoadPrivateKey(ioi);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject));
}

TEST(CryptoProvider, LoadSecretSeed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;

    EXPECT_CALL(ioi, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioi, IsValid).WillOnce(Return(true));
    EXPECT_CALL(ioi, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kSecretSeed));

    auto res = p.LoadSecretSeed(ioi);
    ASSERT_TRUE(res) << res.Error().Message();
}

TEST(CryptoProvider, LoadSecretSeedWrongObjectType)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioi;

    EXPECT_CALL(ioi, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(ioi, IsValid).WillOnce(Return(true));
    EXPECT_CALL(ioi, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kUndefined));

    auto res = p.LoadSecretSeed(ioi);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject));
}

TEST(CryptoProvider, LoadSecretSeedEmptyContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(0));

    auto res = p.LoadSecretSeed(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kEmptyContainer)) << res.Error().Message();
}

TEST(CryptoProvider, LoadSecretSeedModifiedResource)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(42));
    EXPECT_CALL(container, IsValid).WillOnce(Return(false));

    auto res = p.LoadSecretSeed(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kModifiedResource)) << res.Error().Message();
}

TEST(CryptoProvider, LoadSecretSeedConnectionFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    keys::KeySlotContentProps expectedContentProps{
        GetCOUidForTest(1, 2, 1),
        KeyAlgId::kAes128,
        42,
        kAllowDataEncryption,
        CryptoObjectType::kSecretSeed,
    };

    ipc.mTargetMem->flag_3 = false;
    ipc.mTargetMem->ContentProps1 = expectedContentProps;

    ipc::ut::IpcHelper ipcIO{ipc::CtxID::IoInterface};
    std::uint32_t handleId{0};
    std::uint64_t instanceHandleId{0};

    // IsValid = true
    ipcIO.mTargetMem->offset = true;

    IOInterfaceImpl container{ipc::Connection::Uptr{ipcIO.mMock}, handleId, instanceHandleId};
    container.setCOIdentifier(
        {expectedContentProps.mObjectType, expectedContentProps.mObjectUid, 42});
    container.setPayloadSize(expectedContentProps.mObjectSize);

    ipc::ut::IpcConnectionFactoryWillReturnNull o;
    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
}

TEST(CryptoProvider, ConvertToAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto algId = p.ConvertToAlgId("dummy");
    ASSERT_EQ(algId, kAlgIdUndefined);

    algId = p.ConvertToAlgId("ECB/AES-128/PKCS7");
    ASSERT_EQ(algId, CtxAlgId::ECB_AES_128_PKCS7);
}

TEST(CryptoProvider, ConvertToAlgName)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.ConvertToAlgName(kAlgIdUndefined);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.ConvertToAlgName(CtxAlgId::ECB_AES_128_PKCS7);
    ASSERT_TRUE(res) << res.Error().Message();

    auto& algName = res.Value();
    ASSERT_STREQ(algName.c_str(), "ECB/AES-128/PKCS7");
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
