#include <gtest/gtest.h>

#include "AlgId.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "MockIOInterface.hpp"
#include "SignatureImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
using namespace api::utils;

TEST(SignatureImpl, Getters)
{
    const auto expectedAlgId{KeyAlgId::kAes128};
    const auto expectedHashAlgId{CtxAlgId::SHA_1};

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SignatureImpl s(expectedAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}, expectedHashAlgId);

    ASSERT_EQ(s.GetHashAlgId(), expectedHashAlgId);
    ASSERT_EQ(s.GetCryptoPrimitiveId()->GetPrimitiveId(), expectedAlgId);

    const CryptoObject::COIdentifier expectedCoid{
        CryptoObjectType::kSignature,
        CryptoObjectUid{},
        42,
    };
    s.setCryptoObjectId(expectedCoid);
    ASSERT_EQ(s.GetObjectId().mCOType, expectedCoid.mCOType);
    ASSERT_EQ(s.GetObjectId().mCouid, expectedCoid.mCouid);
    ASSERT_EQ(s.GetObjectId().mHandleId, expectedCoid.mHandleId);

    const size_t expectedKeySize = 23;
    s.setActualKeySize(expectedKeySize);
    ASSERT_EQ(s.GetPayloadSize(), expectedKeySize);
}

TEST(SignatureImpl, Stubs)
{
    const auto expectedAlgId{KeyAlgId::kAes128};
    const auto expectedHashAlgId{CtxAlgId::SHA_1};

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SignatureImpl s(expectedAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}, expectedHashAlgId);

    s.GetRequiredHashSize();
    s.IsSession();
    s.IsExportable();
    s.HasDependence();

    ipc::ut::IpcHelper ipc2{ipc::CtxID::IoInterface};
    IOInterfaceImpl ioi{ipc::Connection::Uptr{ipc2.mMock}, 0, 0};
    s.Save(ioi);
}

TEST(SignatureImpl, ExportPublicly)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    SignatureImpl s(KeyAlgId::kAes128, nullptr, ipc::Connection::Uptr{ipc.mMock}, CtxAlgId::SHA_1);

    auto res = s.ExportPublicly(Serializable::FormatId{12345});
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier));

    res = s.ExportPublicly(Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupportedFormat));

    ipc.mTargetMem->buffType.inOutSz_1 = 32;
    res = s.ExportPublicly();
    ASSERT_TRUE(res);

    res = s.ExportPublicly(Serializable::kFormatRawValueOnly);
    ASSERT_TRUE(res);
}

TEST(SignatureImpl, ExportPubliclyFailedIpc)
{
    ipc::ut::IpcHelper ipcSig{ipc::CtxID::CryptoObject};

    SignatureImpl s(KeyAlgId::kAes128,
                    nullptr,
                    ipc::Connection::Uptr{ipcSig.mMock},
                    CtxAlgId::SHA_1);

    EXPECT_CALL(*ipcSig.mMock, Send).WillRepeatedly(Return(false));

    auto res = s.ExportPublicly();
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}

TEST(SignatureImpl, ExportPubliclyMemCopyFails)
{
    ipc::ut::IpcHelper ipcSig{ipc::CtxID::CryptoObject};

    CryptoObjectHandler s(ipc::Connection::Uptr{ipcSig.mMock});

    ipcSig.mTargetMem->buffType.inOutSz_1 = 0;
    auto res = s.ExportPublicly(1, Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
}

TEST(SignatureImpl, ExportPubliclyDaemonError)
{
    ipc::ut::IpcHelper ipcSig{ipc::CtxID::CryptoObject};

    SignatureImpl s(KeyAlgId::kAes128,
                    nullptr,
                    ipc::Connection::Uptr{ipcSig.mMock},
                    CtxAlgId::SHA_1);

    CryptoErrc expectedErr = CryptoErrc::kBruteForceRisk;
    ipcSig.mTargetMem->ErrorCode = expectedErr;
    auto res = s.ExportPublicly();
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(expectedErr));
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
