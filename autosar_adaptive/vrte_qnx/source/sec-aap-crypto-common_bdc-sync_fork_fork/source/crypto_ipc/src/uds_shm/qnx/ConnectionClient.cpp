/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "ConnectionClient.hpp"
#include "ObjectAllocator.hpp"

#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "qnx/Message.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

namespace
{

// clang-format off
// RULECHECKER_comment(2, 8, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
bool MsgSendWithTimeout(const Syscaller& sys,
                        int coid,
                        const void* smsg,
                        size_t sbytes,
                        void* rmsg,
                        size_t rbytes,
                        uint64_t timeout) noexcept
{
    // set timeout
    {
        // clang-format off
        // RULECHECKER_comment(2, 3, check_union_object, "the union is used by a QNX type - #60503 #60506", false)
        // clang-format on
        struct sigevent event
        {
        };
        event.sigev_notify = SIGEV_UNBLOCK;

        // clang-format off
        // RULECHECKER_comment(2, 1, check_enum_usage, "can't avoid since that's how flags work", true)
        // clang-format on
        const int flags{_NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY};

        const auto rc = sys.TimerTimeout(CLOCK_MONOTONIC, flags, &event, &timeout, NULL);
        if (rc == -1)
        {
            LOG_ERROR << "TimerTimeout:" << strerror(errno);
            return false;
        }
    }

    // send request and wait for response
    {
        const auto rc = sys.MsgSend(coid, smsg, sbytes, rmsg, rbytes);
        if (rc == -1)
        {
            LOG_ERROR << "MsgSend:" << strerror(errno);
            return false;
        }
    }

    return true;
}

} // namespace

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ConnectionClient::ConnectionClient(const Syscaller& sys,
                                   const Acl& acl,
                                   CtxID ctxId,
                                   crypto_providers::CryptoProviderId provider,
                                   CryptoAlgId algId,
                                   uint32_t timeout):
    ConnectionImpl{sys, acl},
    mTimeoutNs{static_cast<uint64_t>(timeout) * 1000000U} // convert ms to ns
{
    mCtxId = ctxId;
    mServiceProvider = provider;
    mAlgId = algId;
}

ConnectionClient::~ConnectionClient()
{
    static_cast<void>(Deinit());
}

bool ConnectionClient::GetPeerCredentials(PeerCredentials& credentials) const
{
    static_cast<void>(credentials);
    return false;
}

core::Result<void> ConnectionClient::Init()
{
    return performHandshake();
}

bool ConnectionClient::Deinit()
{
    if (mCoid == -1)
    {
        return true;
    }

    if (mSys.ConnectDetach(mCoid) == -1)
    {
        LOG_ERROR << "ConnectDetach:" << strerror(errno);
    }

    mCoid = -1;

    if (!shm::Close(mSys, mShm))
    {
        return false;
    }

    return true;
}

core::Result<void> ConnectionClient::performHandshake()
{
    const auto coid = mSys.name_open(kCryptoServiceChannel, 0);
    if (coid == -1)
    {
        LOG_ERROR << "name_open:" << strerror(errno);
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
    // clang-format on
    Message<IPCHandshakeRequest> req{};
    req.type = MessageType::kHandshake;
    req.payload = IPCHandshakeRequest{mCtxId, mServiceProvider, mAlgId};

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
    // clang-format on
    Message<HandshakeResponse> rsp{};

    const auto sendOk =
        MsgSendWithTimeout(mSys, coid, &req, sizeof(req), &rsp, sizeof(rsp), mTimeoutNs);
    if (!sendOk)
    {
        static_cast<void>(mSys.name_close(coid));
        LOG_ERROR << "MsgSendWithTimeout() failed";
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    if (rsp.payload.base.returnCode != IPCReturnCode::NO_ERROR)
    {
        static_cast<void>(mSys.name_close(coid));
        LOG_ERROR << "ipc handshake failed:" << IPCReturnCodeMessage(rsp.payload.base.returnCode);
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }
    if (rsp.payload.base.error != CryptoErrc::kNoError)
    {
        static_cast<void>(mSys.name_close(coid));
        LOG_ERROR << "ipc handshake failed:" << MakeErrorCode(rsp.payload.base.error, 0).Message();
        return core::Result<void>::FromError(rsp.payload.base.error);
    }

    bool status{false};
    std::tie(mShm, status) =
        shm::Open(mSys, mAcl, rsp.payload.base.connectionId, sizeof(CryptoDataType));
    if (!status)
    {
        static_cast<void>(mSys.name_close(coid));
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    if (mSys.name_close(coid) == -1)
    {
        LOG_ERROR << "name_close:" << strerror(errno);
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    // create channel
    mCoid = mSys.ConnectAttach(0U,
                               rsp.payload.pid,
                               rsp.payload.channelId,
                               static_cast<unsigned>(_NTO_SIDE_CHANNEL),
                               0);
    if (mCoid == -1)
    {
        LOG_ERROR << "ConnectAttach:" << strerror(errno);
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    mConnectionId = rsp.payload.base.connectionId;

    return {};
}

bool ConnectionClient::Send(const void* buf, size_t bufSize)
{
    if (buf == nullptr)
    {
        LOG_ERROR << "null buffer";
        return false;
    }
    if (bufSize > sizeof(mReq.payload))
    {
        LOG_ERROR << "in buffer too big:" << bufSize << sizeof(mReq.payload);
        return false;
    }

    static_cast<void>(memcpy(&mReq.payload, buf, bufSize));

    return true;
}

bool ConnectionClient::Recv(void* buf, size_t& bufSize)
{
    if (buf == nullptr)
    {
        LOG_ERROR << "null buffer";
        return false;
    }
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
    // clang-format on
    Message<IPCResponse> rsp{};

    if (sizeof(rsp.payload) > bufSize)
    {
        LOG_ERROR << "payload bigger than out buffer:" << sizeof(rsp.payload) << bufSize;
        return false;
    }

    const auto sendOk =
        MsgSendWithTimeout(mSys, mCoid, &mReq, sizeof(mReq), &rsp, sizeof(rsp), mTimeoutNs);
    if (!sendOk)
    {
        LOG_ERROR << "MsgSendWithTimeout() failed";
        return false;
    }

    bufSize = sizeof(rsp.payload);
    static_cast<void>(memcpy(buf, &rsp.payload, bufSize));

    return true;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* ConnectionClient::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocConnectionClient(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void ConnectionClient::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeConnectionClient(ptr);
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
