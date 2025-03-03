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

TEST(CryptoHandlerCommon, Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoHandlerCommon h{ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_TRUE(h.setKey(ipc::ReqID::SetKey, 42));
    ASSERT_TRUE(h.setSeed(ipc::ReqID::SetKey, 42));

    const uint8_t data[20]{0};
    ASSERT_TRUE(h.digestCompare(ipc::ReqID::SetKey, {data, sizeof(data)}));
}

TEST(CryptoHandlerCommon, SetKeyWithTransform)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoHandlerCommon h{ipc::Connection::Uptr{ipc.mMock}};

    CryptoTransform transform = CryptoTransform::kEncrypt;

    ASSERT_TRUE(h.setKey(ipc::ReqID::SetKey, 42, transform));

    // Send fails
    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

    ASSERT_FALSE(h.setKey(ipc::ReqID::SetKey, 42, transform));
}

TEST(CryptoHandlerCommon, IpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoHandlerCommon h{ipc::Connection::Uptr{ipc.mMock}};

    const std::array<uint8_t, 16> digest{};

    // Send fails
    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

    ASSERT_FALSE(h.setKey(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.setSeed(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.digestCompare(ipc::ReqID::SetKey, digest));

    // Recv fails
    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(true));
    EXPECT_CALL(*ipc.mMock, Recv).WillRepeatedly(Return(false));

    ASSERT_FALSE(h.setKey(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.setSeed(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.digestCompare(ipc::ReqID::SetKey, digest));

    // Ipc error
    EXPECT_CALL(*ipc.mMock, Recv).WillRepeatedly(Invoke([](void* buf, size_t& size) -> bool {
        ipc::IPCResponse* rsp = static_cast<ipc::IPCResponse*>(buf);
        rsp->returnCode = ipc::IPCReturnCode::DAEMON_REQ_FAILED;
        return true;
    }));

    ASSERT_FALSE(h.setKey(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.setSeed(ipc::ReqID::SetKey, 42));
    ASSERT_FALSE(h.digestCompare(ipc::ReqID::SetKey, digest));

    // Other error
    EXPECT_CALL(*ipc.mMock, Recv).WillRepeatedly(Invoke([](void* buf, size_t& size) -> bool {
        ipc::IPCResponse* rsp = static_cast<ipc::IPCResponse*>(buf);
        rsp->returnCode = ipc::IPCReturnCode::NO_ERROR;
        return true;
    }));

    ipc.mTargetMem->ErrorCode =
        static_cast<decltype(ipc.mTargetMem->ErrorCode)>(CryptoErrc::kBruteForceRisk);

    ASSERT_FALSE(h.digestCompare(ipc::ReqID::SetKey, digest));
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
