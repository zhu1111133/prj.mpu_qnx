#include "AlgId.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "KeyImpl.hpp"
#include "MockCryptoObject.hpp"
#include "MockHashFunctionCtx.hpp"
#include "MockIOInterface.hpp"
#include "MockPublicKey.hpp"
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

TEST(KeyImpl, CheckKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isChecked = key.CheckKey();
    ASSERT_TRUE(isChecked);
}

TEST(KeyImpl, HashPublicKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    NiceMock<MockHashFunctionCtx> hashFunc;

    auto hashPublicKey = key.HashPublicKey(hashFunc);
    ASSERT_TRUE(hashPublicKey.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST(KeyImpl, GetPublicKey_NullKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto publicKey = key.GetPublicKey();
    ASSERT_FALSE(publicKey);
}

TEST(KeyImpl, GetPublicKey_Ok)
{
    ipc::ut::IpcHelper ipcPublicKey{ipc::CtxID::CryptoObject};
    auto publicKey = std::make_unique<KeyImpl>(KeyAlgId::kRsa3072,
                                               kAllowDataEncryption,
                                               nullptr,
                                               "String",
                                               ipc::Connection::Uptr{ipcPublicKey.mMock});

    ipc::ut::IpcHelper ipcPrivateKey{ipc::CtxID::CryptoObject};
    KeyImpl privateKey{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipcPrivateKey.mMock},
    };

    privateKey.setPublicKey(std::move(publicKey));

    auto publicKeyFromPrivate = privateKey.GetPublicKey();
    ASSERT_TRUE(publicKeyFromPrivate);
    ASSERT_TRUE(publicKeyFromPrivate.Value());
}

TEST(KeyImpl, GetPublicKey_NewIpcConnectionFails)
{
    ipc::ut::IpcHelper ipcPublicKey{ipc::CtxID::CryptoObject};
    auto publicKey = std::make_unique<KeyImpl>(KeyAlgId::kRsa3072,
                                               kAllowDataEncryption,
                                               nullptr,
                                               "String",
                                               ipc::Connection::Uptr{ipcPublicKey.mMock});

    ipc::ut::IpcHelper ipcPrivateKey{ipc::CtxID::CryptoObject};
    KeyImpl privateKey{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipcPrivateKey.mMock},
    };

    privateKey.setPublicKey(std::move(publicKey));

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;
    auto publicKeyFromPrivate = privateKey.GetPublicKey();
    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_FALSE(publicKeyFromPrivate);
    ASSERT_TRUE(publicKeyFromPrivate.CheckError(CryptoErrc::kRuntimeFault))
        << publicKeyFromPrivate.Error().Message();
}

TEST(KeyImpl, GetAllowedUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto allowedUsage = key.GetAllowedUsage();
    ASSERT_EQ(allowedUsage, kAllowDataEncryption);
}

TEST(KeyImpl, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto primitiveId = key.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST(KeyImpl, IsSession_GetDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isSession = key.IsSession();
    ASSERT_FALSE(isSession);
}

TEST(KeyImpl, IsSession_SetSession)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setSession(true);

    auto isSession = key.IsSession();
    ASSERT_TRUE(isSession);
}

TEST(KeyImpl, IsExportable_GetDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isExportable = key.IsExportable();
    ASSERT_FALSE(isExportable);
}

TEST(KeyImpl, IsExportable_SetExportable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setExportable(true);

    auto isExportable = key.IsExportable();
    ASSERT_TRUE(isExportable);
}

TEST(KeyImpl, GetObjectId_GetDefalut)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = key.GetObjectId();

    ASSERT_TRUE(objectId.mCouid.IsNil());
}


TEST(KeyImpl, GetObjectId_GetDefaluttest)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = key.GetObjectId();

    ASSERT_TRUE(objectId.mCouid.SourceIsNil());
}

TEST(KeyImpl, GetObjectId_SetObjId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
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

TEST(KeyImpl, ExportPublicly)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    Serializable::FormatId id = 3;

    auto exportedPublicly = key.ExportPublicly(id);
    ASSERT_TRUE(exportedPublicly.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST(KeyImpl, HasDependence)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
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

TEST(KeyImpl, GetPayloadSize_GetDefaultSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto size = key.GetPayloadSize();
    ASSERT_EQ(size, 0);
}

TEST(KeyImpl, GetPayloadSize_SetSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setActualKeySize(9);

    auto size = key.GetPayloadSize();
    ASSERT_EQ(size, 9);
}

TEST(KeyImpl, Save_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    KeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        nullptr,
        "String",
        ipc::Connection::Uptr{ipc.mMock},
    };

    ipc::ut::IpcHelper ipc2{ipc::CtxID::IoInterface};
    IOInterfaceImpl interface {
        ipc::Connection::Uptr{ipc2.mMock}, 0, 0
    };

    auto isSaved = key.Save(interface);
    ASSERT_TRUE(isSaved) << "Error : " << isSaved.Error().Message();

    ASSERT_TRUE(isSaved.HasValue());
}

TEST(KeyImpl, IpcFailures)
{
    {
        ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
        CryptoObjectHandler o{ipc::Connection::Uptr{ipc.mMock}};

        EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

        ASSERT_FALSE(o.DecrementRefCount(42));
        ASSERT_FALSE(o.IncrementRefCount(42));

        NiceMock<MockIOInterface> ioi;
        ASSERT_FALSE(o.Save(ioi, CryptoObject::COIdentifier{}));

        EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(true));

        ipc.mTargetMem->ErrorCode = CryptoErrc::kBruteForceRisk;

        ASSERT_FALSE(o.Save(ioi, CryptoObject::COIdentifier{}));
    }
    {
        ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
        CryptoObjectHandler o{ipc::Connection::Uptr{ipc.mMock}};

        ipc.Send_SetOnce(false);
        o.IncrementRefCount(1);
    }

    {
        ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
        CryptoObjectHandler o{ipc::Connection::Uptr{ipc.mMock}};

        ipc.Recv_SetOnce(false, ipc::IPCReturnCode::NO_ERROR);
        o.IncrementRefCount(1);

        ipc.Recv_SetOnce(true, ipc::IPCReturnCode::DAEMON_REQ_FAILED);
        o.IncrementRefCount(1);
    }
}

TEST(KeyImpl, Downcast)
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

    auto concreteObj = KeyImpl::Downcast<cryp::SymmetricKey>(std::move(cryptoObjPtr));

    ASSERT_NE(nullptr, concreteObj.Value());
}

TEST(KeyImpl, Downcasttest)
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

    auto concreteObj = KeyImpl::Downcast<cryp::SymmetricKey>(std::move(cryptoObjPtr));

     ASSERT_FALSE(concreteObj.HasValue());

     ASSERT_TRUE(concreteObj.CheckError(CryptoErrc::kBadObjectType));


}

TEST(KeyImpl, ErrorMessagetest)
{
    ara::core::ErrorCode Error = CryptoErrc::kErrorSubClass;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Reserved id!");
}

TEST(KeyImpl, ErrorMessagetestNoError)
{
    ara::core::ErrorCode Error = CryptoErrc::kNoError;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "No error!");
}
TEST(KeyImpl, ErrorMessagetestkBusyResource)
{

    ara::core::ErrorCode Error = CryptoErrc::kBusyResource;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Specified resource is busy!");
}

TEST(KeyImpl, ErrorMessagetestInsuffResorce)
{

    ara::core::ErrorCode Error = CryptoErrc::kInsufficientResource;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Insufficient capacity of specified resource!");
}

TEST(KeyImpl, ErrorMessagetestInvalArg)
{

    ara::core::ErrorCode Error = CryptoErrc::kInvalidArgument;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "An invalid argument value is provided!");
}

TEST(KeyImpl, ErrorMessagetestUnknowmIdentifier)
{

    ara::core::ErrorCode Error = CryptoErrc::kUnknownIdentifier;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unknown identifier is provided!");
}

TEST(KeyImpl, ErrorMessagetestInsuffCapacity)
{

    ara::core::ErrorCode Error = CryptoErrc::kInsufficientCapacity;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Insufficient capacity of the output buffer!");
}

TEST(KeyImpl, ErrorMessagetestInvalInputsize)
{
    ara::core::ErrorCode Error = CryptoErrc::kInvalidInputSize;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Invalid size of an input buffer!");
}

TEST(KeyImpl, ErrorMessagetestIncompArg)
{

    ara::core::ErrorCode Error = CryptoErrc::kIncompatibleArguments;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided values of arguments are incompatible!");
}

TEST(KeyImpl, ErrorMessagetestIOBufferInsert)
{

    ara::core::ErrorCode Error = CryptoErrc::kInOutBuffersIntersect;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Input and output buffers are intersect!");
}

TEST(KeyImpl, ErrorMessagetestBelowBoundarys)
{

    ara::core::ErrorCode Error = CryptoErrc::kBelowBoundary;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided value is below the lower boundary!");
}

TEST(KeyImpl, ErrorMessagetestAboveBoundary)
{

    ara::core::ErrorCode Error = CryptoErrc::kAboveBoundary;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided value is above the upper boundary!");
}

TEST(KeyImpl, ErrorMessagetestAuthTagNV)
{

    ara::core::ErrorCode Error = CryptoErrc::kAuthTagNotValid;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided authentication-tag cannot be verified!");
}

TEST(KeyImpl, ErrorMessagetestUnsupported)
{

    ara::core::ErrorCode Error = CryptoErrc::kUnsupported;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unsupported request (due to limitations of the implementation)!");

}

TEST(KeyImpl, ErrorMessagetestInvalUsageOrder)
{

    ara::core::ErrorCode Error = CryptoErrc::kInvalidUsageOrder;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Invalid usage order of the interface!");
}

TEST(KeyImpl, ErrorMessagetestUninitializedContext)
{

    ara::core::ErrorCode Error = CryptoErrc::kUninitializedContext;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Context of the interface was not initialized!");
}

TEST(KeyImpl, ErrorMessagetestProcessingNS)
{

    ara::core::ErrorCode Error = CryptoErrc::kProcessingNotStarted;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Data processing was not started yet!");
}

TEST(KeyImpl, ErrorMessagetestProcessingNF)
{

    ara::core::ErrorCode Error = CryptoErrc::kProcessingNotFinished;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Data processing was not finished yet!");
}

TEST(KeyImpl, ErrorMessagetestUnsupportedFormat)
{

    ara::core::ErrorCode Error = CryptoErrc::kUnsupportedFormat;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unsupported serialization format for this object type!");
}

TEST(KeyImpl, ErrorMessagetestContRestrictions)
{

    ara::core::ErrorCode Error = CryptoErrc::kContentRestrictions;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "The operation violates content restrictions of the target container!");
}

TEST(KeyImpl, ErrorMessagetestBadObjRef)
{
    ara::core::ErrorCode Error = CryptoErrc::kBadObjectReference;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Incorrect reference between objects!");
}

TEST(KeyImpl, ErrorMessagetestContDuplication)
{
    ara::core::ErrorCode Error = CryptoErrc::kContentDuplication;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided content already exists in the target storage!");
}

TEST(KeyImpl, ErrorMessagetestUnexpectedVal)
{

    ara::core::ErrorCode Error = CryptoErrc::kUnexpectedValue;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unexpected value of an argument is provided!");
}

TEST(KeyImpl, ErrorMessagetestIncompatibleObj)
{

    ara::core::ErrorCode Error = CryptoErrc::kIncompatibleObject;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "The provided object is incompatible with requested operation or its configuration!");
}

TEST(KeyImpl, ErrorMessagetestIncompleteArgState)
{

    ara::core::ErrorCode Error = CryptoErrc::kIncompleteArgState;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Incomplete state of an argument!");
}

TEST(KeyImpl, ErrorMessagetestEmptycontainer)
{

    ara::core::ErrorCode Error = CryptoErrc::kEmptyContainer;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Specified container is empty!");
}

TEST(KeyImpl, ErrorMessagetestMissArg)
{

    ara::core::ErrorCode Error = CryptoErrc::kMissingArgument;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Expected argument, but none provided!");
}

TEST(KeyImpl, ErrorMessagetestBadObjType)
{

    ara::core::ErrorCode Error = CryptoErrc::kBadObjectType;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided object has unexpected type!");
}

TEST(KeyImpl, ErrorMessagetestUsageViolation)
{
    ara::core::ErrorCode Error = CryptoErrc::kUsageViolation;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Violation of allowed usage for the object!");
}

TEST(KeyImpl, ErrorMessagetestAccessViolation)
{

    ara::core::ErrorCode Error = CryptoErrc::kAccessViolation;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Access rights violation!");

}

TEST(KeyImpl, ErrorMessagetestthrowexception)
{

    ara::crypto::CryptoErrorDomain obj;
    auto msg = obj.Name();
    ASSERT_EQ(msg, "Crypto");


}


} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
