/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "SecretSeedImpl.hpp"
#include "entry_point.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
using namespace api::utils;

static const uint8_t kMessage[10]{0x00};

static const ara::crypto::ReadOnlyMemRegion kMemRegion{kMessage, sizeof(kMessage)};

class SecretSeedImpl_UT : public testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST_F(SecretSeedImpl_UT, StubMethods)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SecretSeedImpl seed{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    ipc::ut::IpcHelper ipc2{ipc::CtxID::CryptoObject};
    SecretSeedImpl secondSeed{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc2.mMock},
    };

    ipc::ut::IpcHelper ipc3{ipc::CtxID::CryptoObject};
    IOInterfaceImpl interface{
        ipc::Connection::Uptr{ipc3.mMock},
        0,
        0,
    };

    std::int64_t steps = 0x0;

    auto clone = seed.Clone(kMemRegion);
    auto jumpFrom = seed.JumpFrom(seed, steps);
    seed.Next();
    seed.Jump(steps);
    seed.IsSession();
    seed.IsExportable();
    auto saved = seed.Save(interface);
    auto primitiveId = seed.GetCryptoPrimitiveId();

    seed ^= kMemRegion;
    seed ^= secondSeed;
}

TEST_F(SecretSeedImpl_UT, GetAllowedUsageFlags)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SecretSeedImpl seed{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto allowedUsage = seed.GetAllowedUsage();

    ASSERT_EQ(allowedUsage, kAllowDataEncryption);
}

TEST_F(SecretSeedImpl_UT, GetObjectId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SecretSeedImpl seed{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = seed.GetObjectId();

    ASSERT_EQ(objectId.mCOType, CryptoObjectType::kSecretSeed);
}

TEST_F(SecretSeedImpl_UT, HasDependence)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SecretSeedImpl seed{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto dependence = seed.HasDependence();

    ASSERT_EQ(dependence.mCOType, CryptoObjectType::kSecretSeed);
}

TEST_F(SecretSeedImpl_UT, GetPayloadSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SecretSeedImpl seed{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto payloadSize = seed.GetPayloadSize();

    ASSERT_EQ(payloadSize, 0);
}

TEST_F(SecretSeedImpl_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    auto seed = new SecretSeedImpl{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    ASSERT_TRUE(seed);
    delete seed;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
