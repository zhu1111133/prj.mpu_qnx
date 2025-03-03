/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "MockCryptoObject.hpp"
#include "MockHashFunctionCtx.hpp"
#include "MockIOInterface.hpp"
#include "MockPublicKey.hpp"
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
class PublicKeyImpl_UT : public testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST_F(PublicKeyImpl_UT, CheckKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isChecked = key.CheckKey();
    ASSERT_TRUE(isChecked);
}

TEST_F(PublicKeyImpl_UT, HashPublicKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    NiceMock<MockHashFunctionCtx> hashFunc;

    auto hashPublicKey = key.HashPublicKey(hashFunc);
    ASSERT_TRUE(hashPublicKey.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST_F(PublicKeyImpl_UT, GetAllowedUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto allowedUsage = key.GetAllowedUsage();
    ASSERT_EQ(allowedUsage, kAllowDataEncryption);
}

TEST_F(PublicKeyImpl_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto primitiveId = key.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST_F(PublicKeyImpl_UT, IsSession_GetDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isSession = key.IsSession();
    ASSERT_FALSE(isSession);
}

TEST_F(PublicKeyImpl_UT, IsSession_SetSession)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setSession(true);

    auto isSession = key.IsSession();
    ASSERT_TRUE(isSession);
}

TEST_F(PublicKeyImpl_UT, IsExportable_GetDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto isExportable = key.IsExportable();
    ASSERT_FALSE(isExportable);
}

TEST_F(PublicKeyImpl_UT, IsExportable_SetExportable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setExportable(true);

    auto isExportable = key.IsExportable();
    ASSERT_TRUE(isExportable);
}

TEST_F(PublicKeyImpl_UT, GetObjectId_GetDefalut)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = key.GetObjectId();

    ASSERT_TRUE(objectId.mCouid.IsNil());
}

TEST_F(PublicKeyImpl_UT, GetObjectId_GetDefaluttest)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto objectId = key.GetObjectId();

    ASSERT_TRUE(objectId.mCouid.SourceIsNil());
}

TEST_F(PublicKeyImpl_UT, GetObjectId_SetObjId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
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

TEST_F(PublicKeyImpl_UT, ExportPublicly)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    Serializable::FormatId id = 3;

    ipc.mTargetMem->buffType.inOutSz_1 = 16;

    auto exportedPublicly = key.ExportPublicly(id);
    ASSERT_TRUE(exportedPublicly);
}

TEST_F(PublicKeyImpl_UT, HasDependence)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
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

TEST_F(PublicKeyImpl_UT, GetPayloadSize_GetDefaultSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    auto size = key.GetPayloadSize();
    ASSERT_EQ(size, 0);
}

TEST_F(PublicKeyImpl_UT, GetPayloadSize_SetSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    key.setActualKeySize(9);

    auto size = key.GetPayloadSize();
    ASSERT_EQ(size, 9);
}

TEST_F(PublicKeyImpl_UT, Save_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    PublicKeyImpl key{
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

TEST_F(PublicKeyImpl_UT, Save_ObjNull)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    CryptoObjectHandler o{ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_CALL(*(ipc.mMock), GetTargetMem).WillRepeatedly(Return(nullptr));

    NiceMock<MockIOInterface> ioi;

    auto res = o.Save(ioi, CryptoObject::COIdentifier{});
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << "Error : " << res.Error().Message();
}

TEST_F(PublicKeyImpl_UT, IncrementRefCount_objUninitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::IoInterface};
    CryptoObjectHandler o{ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_CALL(*(ipc.mMock), GetTargetMem).WillRepeatedly(Return(nullptr));

    auto res = o.IncrementRefCount(42);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << "Error : " << res.Error().Message();
}

TEST_F(PublicKeyImpl_UT, IpcFailures)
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
        auto res = o.IncrementRefCount(1);
        ASSERT_FALSE(res.HasValue());
        ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault))
            << "Error : " << res.Error().Message();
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

TEST_F(PublicKeyImpl_UT, Downcast)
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

    auto concreteObj = PublicKeyImpl::Downcast<cryp::SymmetricKey>(std::move(cryptoObjPtr));

    ASSERT_NE(nullptr, concreteObj.Value());
}

TEST_F(PublicKeyImpl_UT, Downcast_InvalidObject)
{
    CryptoObject::Uptrc cryptoObjPtr(nullptr);

    auto concreteObj = PublicKeyImpl::Downcast<cryp::SymmetricKey>(std::move(cryptoObjPtr));

    ASSERT_EQ(nullptr, concreteObj.Value());
}

TEST_F(PublicKeyImpl_UT, DowncastTest)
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

    auto concreteObj = PublicKeyImpl::Downcast<cryp::SymmetricKey>(std::move(cryptoObjPtr));

    ASSERT_FALSE(concreteObj.HasValue());

    ASSERT_TRUE(concreteObj.CheckError(CryptoErrc::kBadObjectType));
}

TEST_F(PublicKeyImpl_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    auto key = new PublicKeyImpl{
        CtxAlgId::GMAC_AES_128,
        kAllowDataEncryption,
        ipc::Connection::Uptr{ipc.mMock},
    };

    ASSERT_TRUE(key);
    delete key;
}

TEST_F(PublicKeyImpl_UT, ErrorMessageErrorSubClass)
{
    ara::core::ErrorCode Error = CryptoErrc::kErrorSubClass;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Reserved id!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessageErrorSubSubClass)
{
    ara::core::ErrorCode Error = CryptoErrc::kErrorSubSubClass;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Reserved id!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessageError_UnknownError)
{
    ara::core::ErrorCode Error =
        static_cast<CryptoErrc>(static_cast<std::int32_t>(CryptoErrc::kAccessViolation) + 1);
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unknown error!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestNoError)
{
    ara::core::ErrorCode Error = CryptoErrc::kNoError;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "No error!");
}
TEST_F(PublicKeyImpl_UT, ErrorMessagetestkBusyResource)
{
    ara::core::ErrorCode Error = CryptoErrc::kBusyResource;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Specified resource is busy!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestInsuffResorce)
{
    ara::core::ErrorCode Error = CryptoErrc::kInsufficientResource;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Insufficient capacity of specified resource!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestInvalArg)
{
    ara::core::ErrorCode Error = CryptoErrc::kInvalidArgument;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "An invalid argument value is provided!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestUnknowmIdentifier)
{
    ara::core::ErrorCode Error = CryptoErrc::kUnknownIdentifier;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unknown identifier is provided!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestInsuffCapacity)
{
    ara::core::ErrorCode Error = CryptoErrc::kInsufficientCapacity;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Insufficient capacity of the output buffer!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestInvalInputsize)
{
    ara::core::ErrorCode Error = CryptoErrc::kInvalidInputSize;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Invalid size of an input buffer!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestIncompArg)
{
    ara::core::ErrorCode Error = CryptoErrc::kIncompatibleArguments;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided values of arguments are incompatible!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestIOBufferInsert)
{
    ara::core::ErrorCode Error = CryptoErrc::kInOutBuffersIntersect;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Input and output buffers are intersect!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestBelowBoundarys)
{
    ara::core::ErrorCode Error = CryptoErrc::kBelowBoundary;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided value is below the lower boundary!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestAboveBoundary)
{
    ara::core::ErrorCode Error = CryptoErrc::kAboveBoundary;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided value is above the upper boundary!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestAuthTagNV)
{
    ara::core::ErrorCode Error = CryptoErrc::kAuthTagNotValid;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided authentication-tag cannot be verified!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestUnsupported)
{
    ara::core::ErrorCode Error = CryptoErrc::kUnsupported;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unsupported request (due to limitations of the implementation)!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestInvalUsageOrder)
{
    ara::core::ErrorCode Error = CryptoErrc::kInvalidUsageOrder;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Invalid usage order of the interface!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestUninitializedContext)
{
    ara::core::ErrorCode Error = CryptoErrc::kUninitializedContext;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Context of the interface was not initialized!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestProcessingNS)
{
    ara::core::ErrorCode Error = CryptoErrc::kProcessingNotStarted;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Data processing was not started yet!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestProcessingNF)
{
    ara::core::ErrorCode Error = CryptoErrc::kProcessingNotFinished;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Data processing was not finished yet!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestUnsupportedFormat)
{
    ara::core::ErrorCode Error = CryptoErrc::kUnsupportedFormat;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unsupported serialization format for this object type!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestContRestrictions)
{
    ara::core::ErrorCode Error = CryptoErrc::kContentRestrictions;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "The operation violates content restrictions of the target container!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestBadObjRef)
{
    ara::core::ErrorCode Error = CryptoErrc::kBadObjectReference;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Incorrect reference between objects!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestContDuplication)
{
    ara::core::ErrorCode Error = CryptoErrc::kContentDuplication;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided content already exists in the target storage!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestUnexpectedVal)
{
    ara::core::ErrorCode Error = CryptoErrc::kUnexpectedValue;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Unexpected value of an argument is provided!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestIncompatibleObj)
{
    ara::core::ErrorCode Error = CryptoErrc::kIncompatibleObject;
    auto msg = Error.Message();
    ASSERT_EQ(msg,
              "The provided object is incompatible with requested operation or its configuration!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestIncompleteArgState)
{
    ara::core::ErrorCode Error = CryptoErrc::kIncompleteArgState;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Incomplete state of an argument!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestEmptycontainer)
{
    ara::core::ErrorCode Error = CryptoErrc::kEmptyContainer;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Specified container is empty!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestMissArg)
{
    ara::core::ErrorCode Error = CryptoErrc::kMissingArgument;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Expected argument, but none provided!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestBadObjType)
{
    ara::core::ErrorCode Error = CryptoErrc::kBadObjectType;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Provided object has unexpected type!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestUsageViolation)
{
    ara::core::ErrorCode Error = CryptoErrc::kUsageViolation;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Violation of allowed usage for the object!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestAccessViolation)
{
    ara::core::ErrorCode Error = CryptoErrc::kAccessViolation;
    auto msg = Error.Message();
    ASSERT_EQ(msg, "Access rights violation!");
}

TEST_F(PublicKeyImpl_UT, ErrorMessagetestthrowexception)
{
    ara::crypto::CryptoErrorDomain obj;
    auto msg = obj.Name();
    ASSERT_EQ(msg, "Crypto");
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
