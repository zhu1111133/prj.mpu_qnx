/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "MockCryptoObject.hpp"
#include "MockHashFunctionCtx.hpp"
#include "MockIOInterface.hpp"
#include "MockPublicKey.hpp"
#include "SymmetricKeyImpl.hpp"
#include "entry_point.h"

using namespace api::utils;

static const uint8_t kMessage[9]{0x00};

static const ara::crypto::ReadOnlyMemRegion kMemRegion{kMessage, sizeof(kMessage)};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class SymmetricKeyImpl_UT : public testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST_F(SymmetricKeyImpl_UT, GetAllowedUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto allowedUsage = key.GetAllowedUsage();
    ASSERT_EQ(allowedUsage, kAllowDataEncryption);
}

TEST_F(SymmetricKeyImpl_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto primitiveId = key.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST_F(SymmetricKeyImpl_UT, IsSession_GetDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isSession = key.IsSession();
    ASSERT_FALSE(isSession);
}

TEST_F(SymmetricKeyImpl_UT, IsSession_SetSession)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setSession(true);

    auto isSession = key.IsSession();
    ASSERT_TRUE(isSession);
}

TEST_F(SymmetricKeyImpl_UT, IsExportable_GetDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isExportable = key.IsExportable();
    ASSERT_FALSE(isExportable);
}

TEST_F(SymmetricKeyImpl_UT, IsExportable_SetExportable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setExportable(true);

    auto isExportable = key.IsExportable();
    ASSERT_TRUE(isExportable);
}

TEST_F(SymmetricKeyImpl_UT, GetObjectId_GetDefalut)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = key.GetObjectId();

    ASSERT_TRUE(objectId.mCouid.IsNil());
}

TEST_F(SymmetricKeyImpl_UT, GetObjectId_GetDefaluttest)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = key.GetObjectId();

    ASSERT_TRUE(objectId.mCouid.SourceIsNil());
}

TEST_F(SymmetricKeyImpl_UT, GetObjectId_SetObjId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    CryptoObjectUid uidObject;
    uidObject.mVersionStamp = 1;

    CryptoObject::COIdentifier identifier;

    identifier.mCouid = uidObject;

    key.setCOIdentifier(identifier);

    auto objectId = key.GetObjectId();
    ASSERT_EQ(key.getCOIdentifier().mCouid, identifier.mCouid);
    ASSERT_FALSE(objectId.mCouid.IsNil());
}

TEST_F(SymmetricKeyImpl_UT, HasDependence)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto dependence = key.HasDependence();

    auto type = dependence.mCOType;
    auto couid = dependence.mCouid;
    auto handleId = dependence.mHandleId;

    ASSERT_EQ(type, CryptoObjectType::kUndefined);
    ASSERT_EQ(couid, CryptoObjectUid{});
    ASSERT_EQ(handleId, 0);
}

TEST_F(SymmetricKeyImpl_UT, GetPayloadSize_GetDefaultSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto size = key.GetPayloadSize();
    ASSERT_EQ(size, 0);
}

TEST_F(SymmetricKeyImpl_UT, GetPayloadSize_SetSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setActualKeySize(9);

    auto size = key.GetPayloadSize();
    ASSERT_EQ(size, 9);
}

TEST_F(SymmetricKeyImpl_UT, Save_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SymmetricKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    ipc::ut::IpcHelper ipc2{ipc::CtxID::IoInterface};
    IOInterfaceImpl interface{ipc::Connection::Uptr{ipc2.mMock}, 0, 0};

    auto isSaved = key.Save(interface);
    ASSERT_TRUE(isSaved) << "Error : " << isSaved.Error().Message();

    ASSERT_TRUE(isSaved.HasValue());
}

TEST_F(SymmetricKeyImpl_UT, Downcast)
{
    CryptoObjectUid uidObject;
    uidObject.mVersionStamp = 1;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 0;
    identifier.mCouid = uidObject;

    NiceMock<MockCryptoObject>* cryptoObject = new NiceMock<MockCryptoObject>();
    EXPECT_CALL(*cryptoObject, GetObjectId).WillRepeatedly(Return(identifier));

    CryptoObject::Uptrc cryptoObjPtr(cryptoObject);

    auto concreteObj = SymmetricKeyImpl::Downcast<cryp::SymmetricKey>(std::move(cryptoObjPtr));

    ASSERT_NE(nullptr, concreteObj.Value());
}

TEST_F(SymmetricKeyImpl_UT, Downcast_InvalidObject)
{
    CryptoObject::Uptrc cryptoObjPtr(nullptr);

    auto concreteObj = SymmetricKeyImpl::Downcast<cryp::SymmetricKey>(std::move(cryptoObjPtr));

    ASSERT_EQ(nullptr, concreteObj.Value());
}

TEST_F(SymmetricKeyImpl_UT, DowncastTest)
{
    CryptoObjectUid uidObject;
    uidObject.mVersionStamp = 0;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kUndefined;
    identifier.mHandleId = 0;
    identifier.mCouid = uidObject;

    NiceMock<MockCryptoObject>* cryptoObject = new NiceMock<MockCryptoObject>();
    EXPECT_CALL(*cryptoObject, GetObjectId).WillRepeatedly(Return(identifier));

    CryptoObject::Uptrc cryptoObjPtr(cryptoObject);

    auto concreteObj = SymmetricKeyImpl::Downcast<cryp::SymmetricKey>(std::move(cryptoObjPtr));

    ASSERT_FALSE(concreteObj.HasValue());

    ASSERT_TRUE(concreteObj.CheckError(CryptoErrc::kBadObjectType));
}

TEST_F(SymmetricKeyImpl_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    auto key = new SymmetricKeyImpl{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    ASSERT_TRUE(key);
    delete key;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
