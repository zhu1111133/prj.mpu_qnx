/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "MockCryptoObject.hpp"
#include "MockHashFunctionCtx.hpp"
#include "MockIOInterface.hpp"
#include "MockPublicKey.hpp"
#include "PrivateKeyImpl.hpp"
#include "PublicKeyImpl.hpp"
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
class PrivateKeyImpl_UT : public testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST_F(PrivateKeyImpl_UT, GetPublicKey_NullKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto publicKey = key.GetPublicKey();
    ASSERT_FALSE(publicKey);
}

TEST_F(PrivateKeyImpl_UT, GetPublicKey_Ok)
{
    ipc::ut::IpcHelper ipcPublicKey{ipc::CtxID::CryptoObject};
    auto publicKey = std::make_unique<PublicKeyImpl>(KeyAlgId::kRsa3072,
                                                     kAllowDataEncryption,
                                                     ipc::Connection::Uptr{ipcPublicKey.mMock});

    ipc::ut::IpcHelper ipcPrivateKey{ipc::CtxID::CryptoObject};
    PrivateKeyImpl privateKey{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        std::move(publicKey),
        ipc::Connection::Uptr{ipcPrivateKey.mMock},
    };

    auto publicKeyFromPrivate = privateKey.GetPublicKey();
    ASSERT_TRUE(publicKeyFromPrivate);
    ASSERT_TRUE(publicKeyFromPrivate.Value());
}

TEST_F(PrivateKeyImpl_UT, GetPublicKey_Failed)
{
    ipc::ut::IpcHelper ipcPublicKey{ipc::CtxID::CryptoObject};

    auto publicKey = std::make_unique<PublicKeyImpl>(KeyAlgId::kRsa3072,
                                                     kAllowDataEncryption,
                                                     ipc::Connection::Uptr{ipcPublicKey.mMock});

    ipc::ut::IpcHelper ipcPrivateKey{ipc::CtxID::CryptoObject};
    PrivateKeyImpl privateKey{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        std::move(publicKey),
        ipc::Connection::Uptr{ipcPrivateKey.mMock},
    };

    EXPECT_CALL(*ipcPrivateKey.mMock, Send).WillRepeatedly(Return(false));

    auto publicKeyFromPrivate = privateKey.GetPublicKey();

    ASSERT_FALSE(publicKeyFromPrivate.HasValue());
    ASSERT_TRUE(publicKeyFromPrivate.CheckError(CryptoErrc::kRuntimeFault))
        << publicKeyFromPrivate.Error().Message();
}

TEST_F(PrivateKeyImpl_UT, GetPublicKey_NewIpcConnectionFails)
{
    ipc::ut::IpcHelper ipcPublicKey{ipc::CtxID::CryptoObject};
    auto publicKey = std::make_unique<PublicKeyImpl>(KeyAlgId::kRsa3072,
                                                     kAllowDataEncryption,
                                                     ipc::Connection::Uptr{ipcPublicKey.mMock});

    ipc::ut::IpcHelper ipcPrivateKey{ipc::CtxID::CryptoObject};
    PrivateKeyImpl privateKey{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        std::move(publicKey),
        ipc::Connection::Uptr{ipcPrivateKey.mMock},
    };

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;
    auto publicKeyFromPrivate = privateKey.GetPublicKey();
    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_FALSE(publicKeyFromPrivate);
    ASSERT_TRUE(publicKeyFromPrivate.CheckError(CryptoErrc::kRuntimeFault))
        << publicKeyFromPrivate.Error().Message();
}

TEST_F(PrivateKeyImpl_UT, GetAllowedUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto allowedUsage = key.GetAllowedUsage();
    ASSERT_EQ(allowedUsage, kAllowDataEncryption);
}

TEST_F(PrivateKeyImpl_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto primitiveId = key.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST_F(PrivateKeyImpl_UT, IsSession_GetDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isSession = key.IsSession();
    ASSERT_FALSE(isSession);
}

TEST_F(PrivateKeyImpl_UT, IsSession_SetSession)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setSession(true);

    auto isSession = key.IsSession();
    ASSERT_TRUE(isSession);
}

TEST_F(PrivateKeyImpl_UT, IsExportable_GetDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isExportable = key.IsExportable();
    ASSERT_FALSE(isExportable);
}

TEST_F(PrivateKeyImpl_UT, IsExportable_SetExportable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setExportable(true);

    auto isExportable = key.IsExportable();
    ASSERT_TRUE(isExportable);
}

TEST_F(PrivateKeyImpl_UT, GetObjectId_GetDefalut)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = key.GetObjectId();

    ASSERT_TRUE(objectId.mCouid.IsNil());
}

TEST_F(PrivateKeyImpl_UT, GetObjectId_GetDefaluttest)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = key.GetObjectId();

    ASSERT_TRUE(objectId.mCouid.SourceIsNil());
}

TEST_F(PrivateKeyImpl_UT, GetObjectId_SetObjId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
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

TEST_F(PrivateKeyImpl_UT, HasDependence)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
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

TEST_F(PrivateKeyImpl_UT, GetPayloadSize_GetDefaultSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto size = key.GetPayloadSize();
    ASSERT_EQ(size, 0);
}

TEST_F(PrivateKeyImpl_UT, GetPayloadSize_SetSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setActualKeySize(9);

    auto size = key.GetPayloadSize();
    ASSERT_EQ(size, 9);
}

TEST_F(PrivateKeyImpl_UT, Save_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PrivateKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    ipc::ut::IpcHelper ipc2{ipc::CtxID::IoInterface};
    IOInterfaceImpl interface{ipc::Connection::Uptr{ipc2.mMock}, 0, 0};

    auto isSaved = key.Save(interface);
    ASSERT_TRUE(isSaved) << "Error : " << isSaved.Error().Message();

    ASSERT_TRUE(isSaved.HasValue());
}

TEST_F(PrivateKeyImpl_UT, Save_ObjNull)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    CryptoObjectHandler o{ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_CALL(*(ipc.mMock), GetTargetMem).WillRepeatedly(Return(nullptr));

    NiceMock<MockIOInterface> ioi;

    auto res = o.Save(ioi, CryptoObject::COIdentifier{});
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << "Error : " << res.Error().Message();
}

TEST_F(PrivateKeyImpl_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    auto key = new PrivateKeyImpl{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        ipc::Connection::Uptr{ipc.mMock},
    };

    ASSERT_TRUE(key);
    delete key;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
