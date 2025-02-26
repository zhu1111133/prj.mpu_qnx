/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AlgIdFuncs.hpp"
#include "BytesUtil.hpp"
#include "CryptoGlobalMemoryPool.hpp"
#include "CryptoProviderImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "MockIOInterface.hpp"
#include "MockPrivateKey.hpp"
#include "MockSymmetricKey.hpp"
#include "ObjectAllocator.hpp"
#include "ObjectLimits.hpp"
#include "SymmetricKeyWrapperCtxImpl.hpp"
#include "UT_Utils.hpp"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "util/CommonConstants.hpp"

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

class CryptoProvider_UT : public testing::Test
{
protected:
    void* mMem{nullptr};

    void SetUp() override
    {
        mMem = malloc(GetObjectAllocator().GetNeededSize());
        GetObjectAllocator().Init(mMem, GetObjectAllocator().GetNeededSize());
    }

    void TearDown() override
    {
        free(mMem);
    }
};

TEST_F(CryptoProvider_UT, GenerateSymmetricKey)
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

TEST_F(CryptoProvider_UT, GenerateSymmetricKeyWrongAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GenerateSymmetricKey(CtxAlgId::SHA_1, 0);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GenerateSymmetricKeyInvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GenerateSymmetricKey(CtxAlgId::kCtxAlgIdStart, 0);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GenerateSymmetricKeyIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = p.GenerateSymmetricKey(KeyAlgId::kAes128, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GenerateSymmetricKey_NewIpcConnectionReturnsNull)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.GenerateSymmetricKey(KeyAlgId::kAes128, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GeneratePrivateKey)
{
    struct Expected
    {
        CryptoObjectUid coid{};
        std::uint32_t privHandleId{};
        std::uint32_t pubHandleId{};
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

    ipc.mTargetMem->KeyHandleId = expected.privHandleId;
    ipc.mTargetMem->RefKeyHandleId = expected.pubHandleId;
    ipc.mTargetMem->Coid.mCouid = expected.coid;

    for (auto algId: algIds)
    {
        auto algIdStr = p.ConvertToAlgName(algId);
        ASSERT_TRUE(algIdStr);

        auto res = p.GeneratePrivateKey(algId, kAllowDataEncryption);
        ASSERT_TRUE(res) << *algIdStr << ": " << res.Error().Message();

        const auto& privKey = res.Value();
        ASSERT_TRUE(privKey) << *algIdStr;

        auto privCoid = privKey->GetObjectId();
        ASSERT_EQ(privCoid.mCOType, CryptoObjectType::kPrivateKey);
        ASSERT_EQ(privCoid.mCouid, expected.coid);
        ASSERT_EQ(privCoid.mHandleId, expected.privHandleId);

        auto pubRes = privKey->GetPublicKey();
        ASSERT_TRUE(pubRes) << *algIdStr << ": " << pubRes.Error().Message();

        const auto& pubKey = pubRes.Value();
        ASSERT_TRUE(pubKey);

        auto pubCoid = pubKey->GetObjectId();
        ASSERT_EQ(pubCoid.mCOType, CryptoObjectType::kPublicKey);
        ASSERT_EQ(pubCoid.mCouid, expected.coid);
        ASSERT_EQ(pubCoid.mHandleId, expected.pubHandleId);
    }
}

TEST_F(CryptoProvider_UT, GeneratePrivateKeyWrongAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GeneratePrivateKey(CtxAlgId::SHA_1, 0);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GeneratePrivateKeyInvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GeneratePrivateKey(CtxAlgId::kCtxAlgIdStart, 0);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GeneratePrivateKeyIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = p.GeneratePrivateKey(KeyAlgId::kRsa2048, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GeneratePrivateKey_NewIpcConnectionReturnsNull)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.GeneratePrivateKey(KeyAlgId::kRsa2048, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GeneratePrivateKey_SecondNewIpcConnectionReturnsNull)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcConnectionFactoryWillReturnNullSecondCall obj;

    auto res = p.GeneratePrivateKey(KeyAlgId::kRsa2048, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GenerateSeed)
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

TEST_F(CryptoProvider_UT, GenerateSeedInvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GenerateSeed(CtxAlgId::kCtxAlgIdStart, 0);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GenerateSeedInvalidAlgIdUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GenerateSeed(CtxAlgId::RNG_LOCAL, kAllowDataEncryption);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GenerateSeedIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = p.GenerateSeed(KeyAlgId::kAes128, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GenerateSeed_NewIpcConnectionReturnsNull)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.GenerateSeed(KeyAlgId::kAes128, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GetSerializedSize)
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

TEST_F(CryptoProvider_UT, GetPayloadStorageSize)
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

TEST_F(CryptoProvider_UT, GetPayloadStorageSize_IncompatibleArgs)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.GetPayloadStorageSize(CryptoObjectType::kSymmetricKey, KeyAlgId::kRsa4096);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleArguments)) << res.Error().Message();

    res = p.GetPayloadStorageSize(CryptoObjectType::kSymmetricKey, KeyAlgId::kAes128);
    ASSERT_TRUE(res);
}

TEST_F(CryptoProvider_UT, AllocVolatileContainer)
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

TEST_F(CryptoProvider_UT, AllocVolatileContainerAllocationFails)
{
    std::vector<ipc::ut::IpcHelper> ioIntsIpc;
    std::vector<std::unique_ptr<IOInterfaceImpl>> ioInts{};
    for (uint i = 0; i < (kIOInterfaceCount - kVolatileTrustedContainerCount - 1); i++)
    {
        ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
        ioIntsIpc.push_back(ioiIpc);
        auto ioi = std::make_unique<IOInterfaceImpl>(ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2);
        ASSERT_TRUE(ioi);
        ioInts.push_back(std::move(ioi));
    }

    const std::size_t expectedCapacity = 42;
    std::vector<VolatileTrustedContainer::Uptr> containers;
    for (uint i = 0; i < kVolatileTrustedContainerCount; i++)
    {
        ipc::ut::IpcHelper ipcVlt{ipc::CtxID::KeySlot};
        CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                             ipc::Connection::Uptr{ipcVlt.mMock}};

        ioIntsIpc.push_back(ipcVlt);
        auto res = p.AllocVolatileContainer(expectedCapacity);
        ASSERT_TRUE(res);
        containers.push_back(std::move(res).Value());
    }

    // VolatileTrustedContainer limit reached

    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};
    ioIntsIpc.push_back(ipc);

    auto res = p.AllocVolatileContainer(expectedCapacity);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();

    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    ioIntsIpc.push_back(ioiIpc);
    auto ioi = std::make_unique<IOInterfaceImpl>(ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2);
    ASSERT_TRUE(ioi);
    ioInts.push_back(std::move(ioi));

    // IoInterface limit reached
    auto resIo = p.AllocVolatileContainer(expectedCapacity);
    ASSERT_FALSE(resIo);
    ASSERT_TRUE(resIo.CheckError(CryptoErrc::kBusyResource)) << resIo.Error().Message();
    ioInts.clear();
    ioIntsIpc.clear();
}

TEST_F(CryptoProvider_UT, AllocVolatileContainerIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = p.AllocVolatileContainer();
    ASSERT_FALSE(res);
}

TEST_F(CryptoProvider_UT, AllocVolatileContainerBackendError)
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

TEST_F(CryptoProvider_UT, AllocVolatileContainerFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateRandomGeneratorCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    auto res = p.CreateRandomGeneratorCtx(CtxAlgId::kCtxAlgIdEnd);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateRandomGeneratorCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateRandomGeneratorCtx();
    ASSERT_TRUE(res) << res.Error().Message();

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST_F(CryptoProvider_UT, CreateRandomGeneratorCtxNoRngSupported)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::PROVIDER_NOT_DEFINED,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = false;

    const auto expectedErr = CryptoErrc::kUnsupported;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    auto res = p.CreateRandomGeneratorCtx();

    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateRandomGeneratorCtxNoDefRngSupported)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::PROVIDER_NOT_DEFINED,
                         ipc::Connection::Uptr{ipc.mMock}};

    const auto expectedErr = CryptoErrc::kUnsupported;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    auto res = p.CreateRandomGeneratorCtx();
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateRandomGeneratorCtxFailConn)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    ipc.Send_SetOnce(false);

    const auto expectedErr = CryptoErrc::kRuntimeFault;
    ipc.mTargetMem->ErrorCode = static_cast<decltype(ipc.mTargetMem->ErrorCode)>(expectedErr);

    auto res = p.CreateRandomGeneratorCtx();
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateRandomGeneratorCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;
    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto res = p.CreateRandomGeneratorCtx();
    ASSERT_FALSE(res);
}

TEST_F(CryptoProvider_UT, CreateRandomGeneratorCtx_ErrorBusyResource)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    const auto expectedErr = CryptoErrc::kBusyResource;

    ipc::ut::IpcConnectionFactorySendWillFail obj;

    auto res = p.CreateRandomGeneratorCtx();
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateSymmetricBlockCipherCtx)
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

TEST_F(CryptoProvider_UT, CreateSymmetricBlockCipherCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateSymmetricKeyWrapperCtx)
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

TEST_F(CryptoProvider_UT, CreateSymmetricKeyWrapperCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateStreamCipherCtx)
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

TEST_F(CryptoProvider_UT, CreateStreamCipherCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateAuthCipherCtx)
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

TEST_F(CryptoProvider_UT, CreateAuthCipherCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateMessageAuthCodeCtx)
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

TEST_F(CryptoProvider_UT, CreateMessageAuthCodeCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateHashFunctionCtx)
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

TEST_F(CryptoProvider_UT, CreateHashFunctionCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateKeyDerivationFunctionCtx)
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

TEST_F(CryptoProvider_UT, CreateKeyDerivationFunctionCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateEncryptorPublicCtx)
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

TEST_F(CryptoProvider_UT, CreateEncryptorPublicCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateDecryptorPrivateCtx)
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

TEST_F(CryptoProvider_UT, CreateDecryptorPrivateCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateKeyEncapsulatorPublicCtx)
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

TEST_F(CryptoProvider_UT, CreateKeyEncapsulatorPublicCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateKeyDecapsulatorPrivateCtx)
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

TEST_F(CryptoProvider_UT, CreateKeyDecapsulatorPrivateCtxFailedConnect)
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

// SigEncodePrivateCtx and MsgRecoveryPublicCtx are UNSUPPORTED for now.
// Uncomment below UTs when a correct implementation will be available.
/*
TEST_F(CryptoProvider_UT, CreateSigEncodePrivateCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateSigEncodePrivateCtx(CtxAlgId::SIG_RSA_2048);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported)) << res.Error().Message();


    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateSigEncodePrivateCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateSigEncodePrivateCtx(CtxAlgId::SIG_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);
}

TEST_F(CryptoProvider_UT, CreateMsgRecoveryPublicCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateMsgRecoveryPublicCtx(CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported)) << res.Error().Message();

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();

    res = p.CreateMsgRecoveryPublicCtx(KeyAlgId::kAes128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();

    res = p.CreateMsgRecoveryPublicCtx(CtxAlgId::REC_RSA_2048);
    ASSERT_TRUE(res);

    auto& ctx = res.Value();
    ASSERT_TRUE(ctx);

}
*/

TEST_F(CryptoProvider_UT, CreateSigEncodePrivateCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateSigEncodePrivateCtx(CtxAlgId::KEYWRAP_AES_128);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateMsgRecoveryPublicCtxFailedConnect)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateMsgRecoveryPublicCtx(CtxAlgId::KEYWRAP_AES_128);
    ASSERT_FALSE(res);

    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported));
}

TEST_F(CryptoProvider_UT, CreateSignerPrivateCtx)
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

TEST_F(CryptoProvider_UT, CreateSignerPrivateCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateVerifierPublicCtx)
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

TEST_F(CryptoProvider_UT, CreateVerifierPublicCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, CreateKeyAgreementPrivateCtx)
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

TEST_F(CryptoProvider_UT, CreateKeyAgreementPrivateCtxFailedConnect)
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

TEST_F(CryptoProvider_UT, ImportSecuredObject)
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

TEST_F(CryptoProvider_UT, ImportSecuredObjectDataTooBig)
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

TEST_F(CryptoProvider_UT, ImportSecuredObjectFailedIpc)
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

TEST_F(CryptoProvider_UT, ImportSecuredObjectCtxNotInitialized)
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

TEST_F(CryptoProvider_UT, ImportSecuredObjectContainerNotWritable)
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

TEST_F(CryptoProvider_UT, ImportSecuredObjectSheLoadKey)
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

TEST_F(CryptoProvider_UT, ImportSecuredObjectSheLoadKeyFailedIpc)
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

TEST_F(CryptoProvider_UT, ImportSecuredObjectSheLoadKeyMemCopyFails)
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

TEST_F(CryptoProvider_UT, ExportSecuredObject)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectIncompatibleObject)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectCtxNotInitialized)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectIpcFails)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    auto res = p.ExportSecuredCryptoObject(1, 2, Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);

    ipc::ut::IpcHelper ipcIoi{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioi{ipc::Connection::Uptr{ipcIoi.mMock}};

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    res = p.ExportSecuredIOInterface(ioi, 3, Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
}

TEST_F(CryptoProvider_UT, ExportSecuredObjectBackendError)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectFromIOInterface)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectFromIOInterfaceIpcFails)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectFromIOInterfaceBackendError)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectFromIOInterfaceEmptyContainer)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectFromIOInterfaceModifiedResource)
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

TEST_F(CryptoProvider_UT, ExportSecuredObjectFromIOInterfaceCtxNotInitialized)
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

TEST_F(CryptoProvider_UT, ExportPublicObject)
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

TEST_F(CryptoProvider_UT, ExportPublicObjectEmptyContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioif;

    EXPECT_CALL(ioif, GetPayloadSize).WillOnce(Return(0));

    auto res = p.ExportPublicObject(ioif, Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kEmptyContainer));
}

TEST_F(CryptoProvider_UT, ExportPublicObjectMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> ioif;

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    auto res = p.ExportObject(ioif, Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
}

TEST_F(CryptoProvider_UT, ExportPublicObjectModifiedResource)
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

TEST_F(CryptoProvider_UT, ExportPublicObject_UnexpectedValue)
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
    EXPECT_CALL(ioif, GetCryptoObjectType).WillOnce(Return(CryptoObjectType::kSymmetricKey));

    auto res = p.ExportPublicObject(ioif);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnexpectedValue));
}

TEST_F(CryptoProvider_UT, ImportPublicObject)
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

TEST_F(CryptoProvider_UT, ImportPublicObjectEmptyData)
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

TEST_F(CryptoProvider_UT, ImportPublicObjectDataTooBig)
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

TEST_F(CryptoProvider_UT, ImportPublicObjectIpcFails)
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

TEST_F(CryptoProvider_UT, ImportPublicObjectBackendError)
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

TEST_F(CryptoProvider_UT, ExportPublicObjectBackendError)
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

TEST_F(CryptoProvider_UT, CreateHashDigestInvalidHashAlgId)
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

TEST_F(CryptoProvider_UT, CreateHashDigestIPCFails)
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

TEST_F(CryptoProvider_UT, CreateHashDigestMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    CryptoObject::COIdentifier coid;
    auto res = p.CreateHashDigest(CtxAlgId::SHA_1, {}, coid);
    ASSERT_FALSE(res);
}

TEST_F(CryptoProvider_UT, CreateHashDigest)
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

TEST_F(CryptoProvider_UT, CreateHashDigestNullConnection)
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

TEST_F(CryptoProvider_UT, CreateSignatureIPCFails)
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

TEST_F(CryptoProvider_UT, CreateSignatureMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    auto res = p.CreateSignature(42, {}, 1, 2);
    ASSERT_FALSE(res);
}

TEST_F(CryptoProvider_UT, CreateSignatureUnknownSignAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    auto res = p.CreateSignature(CtxAlgId::kCtxAlgIdStart, {}, key, CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateSignatureUnknownHashAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    auto res = p.CreateSignature(CtxAlgId::GMAC_AES_128, {}, key, CtxAlgId::kCtxAlgIdStart);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateSignatureInvalidSignAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    auto res = p.CreateSignature(CtxAlgId::CBC_AES_128_PKCS7, {}, key, CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateSignatureInvalidHashAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    auto res = p.CreateSignature(CtxAlgId::GMAC_AES_128, {}, key, CtxAlgId::ECB_AES_128_PKCS7);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, CreateSignatureInvalidInputSizeForValue)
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

TEST_F(CryptoProvider_UT, CreateSignatureIncompatibleSignAndHashAlgId)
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

TEST_F(CryptoProvider_UT, CreateSignatureReturn)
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

TEST_F(CryptoProvider_UT, CreateSignatureNullConnection)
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

TEST_F(CryptoProvider_UT, CreateSignatureIncompatibleSignAndKeyAlgId)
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

TEST_F(CryptoProvider_UT, LoadObjectEmptyContainer)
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

TEST_F(CryptoProvider_UT, LoadObjectWrongObjectType)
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

TEST_F(CryptoProvider_UT, LoadObjectIpcFails)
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

TEST_F(CryptoProvider_UT, LoadObjectBackendError)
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
TEST_F(CryptoProvider_UT, LoadObjectUntrustedProvider)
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

TEST_F(CryptoProvider_UT, LoadObject)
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

TEST_F(CryptoProvider_UT, LoadObjectBothPrivateAndPublicKey)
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

TEST_F(CryptoProvider_UT, LoadSymmetricKey)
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

TEST_F(CryptoProvider_UT, LoadSymmetricKeyFails)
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

TEST_F(CryptoProvider_UT, LoadSymmtricKeyWrongObjectType)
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

TEST_F(CryptoProvider_UT, LoadSymmetricConnectionFails)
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

TEST_F(CryptoProvider_UT, LoadPublicKey)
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

TEST_F(CryptoProvider_UT, LoadPublicKeyIPCFails)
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

TEST_F(CryptoProvider_UT, LoadPublicConnectionFails)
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

TEST_F(CryptoProvider_UT, LoadPublicKeyWrongObjectType)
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

TEST_F(CryptoProvider_UT, LoadPrivateKey)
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

TEST_F(CryptoProvider_UT, LoadPrivateKeyIPCFails)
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

TEST_F(CryptoProvider_UT, LoadPubConnectionFails)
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

    ipc.mTargetMem->flag_3 = true;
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

TEST_F(CryptoProvider_UT, LoadPrivConnectionFails)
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

    ipc.mTargetMem->flag_3 = true;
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

    ipc::ut::IpcConnectionFactoryWillReturnNullSecondCall o;
    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
}

TEST_F(CryptoProvider_UT, LoadPrivateKeyWrongObjectType)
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

TEST_F(CryptoProvider_UT, LoadSecretSeed)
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

TEST_F(CryptoProvider_UT, LoadSecretSeedWrongObjectType)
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

TEST_F(CryptoProvider_UT, LoadSecretSeedEmptyContainer)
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

TEST_F(CryptoProvider_UT, LoadSymmetricKeyEmptyContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(0));

    auto res = p.LoadSymmetricKey(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kEmptyContainer)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, LoadPrivateKeyEmptyContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(0));

    auto res = p.LoadPrivateKey(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kEmptyContainer)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, LoadPublicKeyKeyEmptyContainer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockIOInterface> container;

    EXPECT_CALL(container, GetPayloadSize).WillOnce(Return(0));

    auto res = p.LoadPublicKey(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kEmptyContainer)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, LoadSecretSeedModifiedResource)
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

TEST_F(CryptoProvider_UT, LoadSecretSeedConnectionFails)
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

TEST_F(CryptoProvider_UT, ConvertToAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    auto algId = p.ConvertToAlgId("dummy");
    ASSERT_EQ(algId, kAlgIdUndefined);

    algId = p.ConvertToAlgId("ECB/AES-128/PKCS7");
    ASSERT_EQ(algId, CtxAlgId::ECB_AES_128_PKCS7);
}

TEST_F(CryptoProvider_UT, ConvertToAlgName)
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

TEST_F(CryptoProvider_UT, TestExceptions)
{
    CryptoErrc kError = CryptoErrc::kErrorSubSubClass;

    ara::crypto::CryptoErrorDomain obj;

    EXPECT_THROW(obj.ThrowAsException(kError), CryptoException);

    CryptoException exp{kError};
    ASSERT_EQ(exp.Error(), kError);
}

TEST_F(CryptoProvider_UT, GetProviderId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const std::uint8_t in[8]{0x00, 0x32, 0xa1, 0xdc, 0x85, 0xf1, 0xc9, 0x78};
    std::uint8_t out[10]{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    ReadOnlyMemRegion input{in, sizeof(in)};
    ReadWriteMemRegion output{out, sizeof(out)};

    // ProviderID = wolfssl = 77 6f 6c 66 73 73 6c
    const std::vector<std::uint8_t> providerId{0x77, 0x6f, 0x6c, 0x66, 0x73, 0x73, 0x6c};
    memcpy(ipc.mTargetMem->buffType.inOut_2.data(), providerId.data(), providerId.size());

    ipc.mTargetMem->buffType.inOutSz_1 = 8;
    ipc.mTargetMem->buffType.inOutSz_2 = providerId.size();
    auto res = p.GetProviderID(input, output);
    ASSERT_EQ(res.Value(), providerId.size());
    for(std::size_t i = 0; i < providerId.size(); ++i)
    {
        ASSERT_EQ(out[i], providerId[i]);
    }
}

TEST_F(CryptoProvider_UT, GetProviderIdSmallOutputBuffer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    const std::uint8_t in[8]{0x00, 0x32, 0xa1, 0xdc, 0x85, 0xf1, 0xc9, 0x78};
    std::uint8_t out[2]{0x00, 0x32};
    ReadOnlyMemRegion input{in, sizeof(in)};
    ReadWriteMemRegion output{out, sizeof(out)};
    ipc.mTargetMem->buffType.inOutSz_1 = 8;
    ipc.mTargetMem->buffType.inOutSz_2 = 8;
    auto res = p.GetProviderID(input, output);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GetProviderIdNoInput)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    std::uint8_t out[8]{0x00, 0x32, 0xa1, 0xdc, 0x85, 0xf1, 0xc9, 0x78};
    ReadWriteMemRegion output{out, sizeof(out)};
    ipc.mTargetMem->buffType.inOutSz_2 = 8;

    auto res = p.GetProviderID(ara::core::nullopt, output);
    ASSERT_EQ(res.Value(), 8);
}

TEST_F(CryptoProvider_UT, GetProviderIdMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    ReadOnlyMemRegion input{};
    ReadWriteMemRegion output{};
    auto res = p.GetProviderID(input, output);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GetProviderIdIPCFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_1 = 8;
    const std::uint8_t in[8]{0x00, 0x32, 0xa1, 0xdc, 0x85, 0xf1, 0xc9, 0x78};
    ReadOnlyMemRegion input{in, sizeof(in)};
    ipc.Send_SetOnce(false);

    ReadWriteMemRegion output{};
    auto res = p.GetProviderID(input, output);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, GetProviderIdMemCopyOutputFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderHandler p{ipc::Connection::Uptr{ipc.mMock}};

    const std::uint8_t in[8]{0x00, 0x32, 0xa1, 0xdc, 0x85, 0xf1, 0xc9, 0x78};
    ReadOnlyMemRegion input{in, sizeof(in)};
    ReadWriteMemRegion output{};
    ipc.mTargetMem->buffType.inOutSz_1 = 8;
    ipc.mTargetMem->buffType.inOutSz_2 = 0;

    auto res = p.GetProviderID(input, output);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST_F(CryptoProvider_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    auto cp = new CryptoProviderImpl{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                     ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_TRUE(cp);
    delete cp;
}

TEST_F(CryptoProvider_UT, GenerateSymmetricKeyMaxObj)
{
    const CryptoProvider::AlgId algId{KeyAlgId::kAes128};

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

    std::vector<SymmetricKey::Uptrc> keys;

    for (uint i = 0; i < kCryptoObjectsCount; i++)
    {
        auto res = p.GenerateSymmetricKey(algId, kAllowDataEncryption);
        ASSERT_TRUE(res);
        keys.push_back(std::move(res).Value());
    }
    auto res = p.GenerateSymmetricKey(algId, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    keys.clear();
}
TEST_F(CryptoProvider_UT, LoadSymmetricKeyAllocationFails)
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

    std::vector<SymmetricKey::Uptrc> keys;

    for (uint i = 0; i < kCryptoObjectsCount; i++)
    {
        auto res = p.LoadSymmetricKey(container);
        ASSERT_TRUE(res);
        keys.push_back(std::move(res).Value());
    }

    auto res = p.LoadSymmetricKey(container);

    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    keys.clear();
}

TEST_F(CryptoProvider_UT, GeneratePrivateKeyMaxObj)
{
    struct Expected
    {
        CryptoObjectUid coid{};
        std::uint32_t privHandleId{};
        std::uint32_t pubHandleId{};
    };

    const Expected expected{
        GetCOUidForTest(1, 2, 3),
        4,
        5,
    };
    CryptoObject::COIdentifier expectedId{
        CryptoObjectType::kSymmetricKey,
        GetCOUidForTest(1, 2, 3),
        4,
    };

    const CryptoProvider::AlgId algIdSym{KeyAlgId::kAes128};
    const CryptoProvider::AlgId algId{KeyAlgId::kRsa2048};

    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->KeyHandleId = expected.privHandleId;
    ipc.mTargetMem->RefKeyHandleId = expected.pubHandleId;
    ipc.mTargetMem->Coid.mCouid = expected.coid;

    std::vector<PrivateKey::Uptrc> keys;

    for (uint i = 0; i < 4; i++)
    {
        auto res = p.GeneratePrivateKey(algId, kAllowDataEncryption);
        ASSERT_TRUE(res);
        keys.push_back(std::move(res).Value());
    }

    ipc.mTargetMem->Coid.mHandleId = expectedId.mHandleId;
    ipc.mTargetMem->Coid.mCouid = expectedId.mCouid;
    auto resSym = p.GenerateSymmetricKey(algIdSym, kAllowDataEncryption);
    ASSERT_TRUE(resSym.HasValue());

    ipc.mTargetMem->KeyHandleId = expected.privHandleId;
    ipc.mTargetMem->RefKeyHandleId = expected.pubHandleId;
    ipc.mTargetMem->Coid.mCouid = expected.coid;

    // priv key allocation fails
    auto res = p.GeneratePrivateKey(algId, kAllowDataEncryption);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();

    auto resSymTwo = p.GenerateSymmetricKey(algIdSym, kAllowDataEncryption);
    ASSERT_TRUE(resSymTwo.HasValue());

    // pub key allocation fails
    res = p.GeneratePrivateKey(algId, kAllowDataEncryption);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    keys.clear();
}

TEST_F(CryptoProvider_UT, LoadPrivateKeyAllocationFails)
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

    ipc.mTargetMem->flag_3 = true;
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

    std::vector<PrivateKey::Uptrc> keys;

    for (uint i = 0; i < 4; i++)
    {
        auto res = p.LoadPrivateKey(container);
        ASSERT_TRUE(res);
        keys.push_back(std::move(res).Value());
    }

    const CryptoProvider::AlgId algIdSym{KeyAlgId::kAes128};
    auto resSym = p.GenerateSymmetricKey(algIdSym, kAllowDataEncryption);
    ASSERT_TRUE(resSym.HasValue());

    auto res = p.LoadPrivateKey(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();

    auto resSymTwo = p.GenerateSymmetricKey(algIdSym, kAllowDataEncryption);
    ASSERT_TRUE(resSym.HasValue());

    auto resTwo = p.LoadPrivateKey(container);
    ASSERT_FALSE(resTwo);
    ASSERT_TRUE(resTwo.CheckError(CryptoErrc::kBusyResource)) << resTwo.Error().Message();
    keys.clear();
}

TEST_F(CryptoProvider_UT, LoadPublicKeyAllocationsFailure)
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

    std::vector<PublicKey::Uptrc> keys;

    for (uint i = 0; i < kCryptoObjectsCount; i++)
    {
        auto res = p.LoadPublicKey(container);
        ASSERT_TRUE(res);
        keys.push_back(std::move(res).Value());
    }
    auto res = p.LoadPublicKey(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    keys.clear();
}

TEST_F(CryptoProvider_UT, LoadObjectCreateSeedAllocationFails)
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

    std::vector<CryptoObject::Uptrc> keys;

    for (uint i = 0; i < kCryptoObjectsCount; i++)
    {
        auto res = p.LoadObject(container);
        ASSERT_TRUE(res);
        keys.push_back(std::move(res).Value());
    }
    auto res = p.LoadObject(container);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    keys.clear();
}

TEST_F(CryptoProvider_UT, GenerateSeedAllocationFails)
{
    const CryptoProvider::AlgId algId{KeyAlgId::kAes128};

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    CryptoObject::COIdentifier expectedId{
        CryptoObjectType::kSecretSeed,
        GetCOUidForTest(1, 2, 3),
        4,
    };
    ipc.mTargetMem->Coid = expectedId;

    std::vector<SecretSeed::Uptrc> keys;

    for (uint i = 0; i < kCryptoObjectsCount; i++)
    {
        auto res = p.GenerateSeed(algId, kAllowDataEncryption);
        ASSERT_TRUE(res);
        keys.push_back(std::move(res).Value());
    }
    auto res = p.GenerateSeed(algId, kAllowDataEncryption);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    keys.clear();
}

TEST_F(CryptoProvider_UT, CreateRandomGeneratorCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<RandomGeneratorCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateRandomGeneratorCtx();
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateRandomGeneratorCtx();
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateSymmetricBlockCipherCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<SymmetricBlockCipherCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateSymmetricBlockCipherCtx(CtxAlgId::ECB_AES_128_PKCS7);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateSymmetricBlockCipherCtx(CtxAlgId::ECB_AES_128_PKCS7);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateSymmetricKeyWrapperCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<SymmetricKeyWrapperCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateSymmetricKeyWrapperCtx(CtxAlgId::KEYWRAP_AES_128);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateSymmetricKeyWrapperCtx(CtxAlgId::KEYWRAP_AES_128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateStreamCipherCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<StreamCipherCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateStreamCipherCtx(CtxAlgId::CBC_AES_128_PKCS7);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateStreamCipherCtx(CtxAlgId::CBC_AES_128_PKCS7);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateAuthCipherCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<AuthCipherCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateAuthCipherCtx(CtxAlgId::GCM_AES_128);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateAuthCipherCtx(CtxAlgId::GCM_AES_128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateMessageAuthnCodeCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<MessageAuthnCodeCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateMessageAuthCodeCtx(CtxAlgId::CMAC_AES_128);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateMessageAuthCodeCtx(CtxAlgId::CMAC_AES_128);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateHashFunctionCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<HashFunctionCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateHashFunctionCtx(CtxAlgId::SHA_1);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateHashFunctionCtx(CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateKeyDerivationFunctionCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<KeyDerivationFunctionCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateKeyDerivationFunctionCtx(CtxAlgId::PBKDF2_SHA_1);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateKeyDerivationFunctionCtx(CtxAlgId::PBKDF2_SHA_1);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateEncryptorPublicCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<EncryptorPublicCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateEncryptorPublicCtx(CtxAlgId::ENC_RSA_2048);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateEncryptorPublicCtx(CtxAlgId::ENC_RSA_2048);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateDecryptorPrivateCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<DecryptorPrivateCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateDecryptorPrivateCtx(CtxAlgId::DEC_RSA_2048);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateDecryptorPrivateCtx(CtxAlgId::DEC_RSA_2048);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateKeyEncapsulatorPublicCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<KeyEncapsulatorPublicCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateKeyEncapsulatorPublicCtx(CtxAlgId::KEM_RSA_2048);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateKeyEncapsulatorPublicCtx(CtxAlgId::KEM_RSA_2048);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateKeyDecapsulatorPrivateCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<KeyDecapsulatorPrivateCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateKeyDecapsulatorPrivateCtx(CtxAlgId::KEM_RSA_2048);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateKeyDecapsulatorPrivateCtx(CtxAlgId::KEM_RSA_2048);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateSignerPrivateCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<SignerPrivateCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateSignerPrivateCtx(CtxAlgId::RSASSA_PSS_RSA_2048);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateSignerPrivateCtx(CtxAlgId::RSASSA_PSS_RSA_2048);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateVerifierPublicCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<VerifierPublicCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateVerifierPublicCtx(CtxAlgId::RSASSA_PSS_RSA_2048);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateVerifierPublicCtx(CtxAlgId::RSASSA_PSS_RSA_2048);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateKeyAgreementPrivateCtxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->flag_1 = true;

    std::vector<KeyAgreementPrivateCtx::Uptr> contexts;

    for (uint i = 0; i < kCryptoContextsCount; i++)
    {
        auto res = p.CreateKeyAgreementPrivateCtx(CtxAlgId::ECDH_256);
        ASSERT_TRUE(res);
        contexts.push_back(std::move(res).Value());
    }

    auto res = p.CreateKeyAgreementPrivateCtx(CtxAlgId::ECDH_256);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    contexts.clear();
}

TEST_F(CryptoProvider_UT, CreateSignatureAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoProviderImpl p{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                         ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
    }));

    const uint8_t value[256] = {0};
    std::vector<Signature::Uptrc> sigs;

    for (uint i = 0; i < kCryptoObjectsCount; i++)
    {
        auto res =
            p.CreateSignature(CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048, value, key, CtxAlgId::SHA_1);
        ASSERT_TRUE(res);
        sigs.push_back(std::move(res).Value());
    }
    auto res = p.CreateSignature(CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048, value, key, CtxAlgId::SHA_1);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    sigs.clear();
}

TEST_F(CryptoProvider_UT, CreateHashDigestAllocationFails)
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

    std::vector<Signature::Uptrc> sigs;

    for (uint i = 0; i < kCryptoObjectsCount; i++)
    {
        auto res = p.CreateHashDigest(CtxAlgId::SHA_1, value);
        ASSERT_TRUE(res);
        sigs.push_back(std::move(res).Value());
    }

    auto res = p.CreateHashDigest(CtxAlgId::SHA_1, value);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
    sigs.clear();
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
