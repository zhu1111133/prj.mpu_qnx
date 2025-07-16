/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "CryptoHandlerCommon.hpp"
#include "IpcHelper.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{

TEST(CryptoHandlerCommon_UT, Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoHandlerCommon h{ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_TRUE(h.setKey(ipc::ReqID::SetKey, 42));
    ASSERT_TRUE(h.setSeed(ipc::ReqID::SetKey, 42));

    const uint8_t data[20]{0};
    ASSERT_TRUE(h.digestCompare(ipc::ReqID::SetKey, data, sizeof(data)));
}

TEST(CryptoHandlerCommon_UT, SetKeyWithTransform)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoHandlerCommon h{ipc::Connection::Uptr{ipc.mMock}};

    CryptoTransform transform = CryptoTransform::kEncrypt;

    ASSERT_TRUE(h.setKey(ipc::ReqID::SetKey, 42, transform));

    // Send fails
    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

    ASSERT_FALSE(h.setKey(ipc::ReqID::SetKey, 42, transform));
}

TEST(CryptoHandlerCommon_UT, DigestCompareFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoHandlerCommon h{ipc::Connection::Uptr{ipc.mMock}};

    const std::array<uint8_t, 0> digest{};
    const size_t offset = 0;

    auto digestRes = h.digestCompare(ipc::ReqID::SetKey, digest, offset);
    ASSERT_FALSE(digestRes.HasValue());
    ASSERT_TRUE(digestRes.CheckError(CryptoErrc::kInvalidArgument));

}

TEST(CryptoHandlerCommon_UT, IpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoHandlerCommon h{ipc::Connection::Uptr{ipc.mMock}};

    const std::array<uint8_t, 16> digest{};
    const size_t offset = 2;

    // Send fails
    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

    ASSERT_FALSE(h.setKey(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.setSeed(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.digestCompare(ipc::ReqID::SetKey, digest, offset));

    // Recv fails
    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(true));
    EXPECT_CALL(*ipc.mMock, Recv).WillRepeatedly(Return(false));

    ASSERT_FALSE(h.setKey(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.setSeed(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.digestCompare(ipc::ReqID::SetKey, digest, offset));

    // Ipc error
    EXPECT_CALL(*ipc.mMock, Recv).WillRepeatedly(Invoke([](void* buf, size_t& size) -> bool {
        ipc::IPCResponse* rsp = static_cast<ipc::IPCResponse*>(buf);
        rsp->returnCode = ipc::IPCReturnCode::DAEMON_REQ_FAILED;
        return true;
    }));

    ASSERT_FALSE(h.setKey(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.setSeed(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.digestCompare(ipc::ReqID::SetKey, digest, offset));

    // Other error
    EXPECT_CALL(*ipc.mMock, Recv).WillRepeatedly(Invoke([](void* buf, size_t& size) -> bool {
        ipc::IPCResponse* rsp = static_cast<ipc::IPCResponse*>(buf);
        rsp->returnCode = ipc::IPCReturnCode::NO_ERROR;
        return true;
    }));

    ipc.mTargetMem->ErrorCode =
        static_cast<decltype(ipc.mTargetMem->ErrorCode)>(CryptoErrc::kBruteForceRisk);

    ASSERT_FALSE(h.digestCompare(ipc::ReqID::SetKey, digest, offset));
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
