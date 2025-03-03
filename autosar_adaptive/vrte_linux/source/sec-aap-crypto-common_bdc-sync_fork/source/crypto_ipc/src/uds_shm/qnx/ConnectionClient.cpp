#include "ConnectionClient.hpp"

#include <string>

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

ConnectionClient::ConnectionClient(const Syscaller& sys,
                                   CtxID ctxId,
                                   crypto_providers::CryptoProviderId provider,
                                   CryptoAlgId algId):
    ConnectionImpl{sys}
{
    mCtxId = ctxId;
    mServiceProvider = provider;
    mAlgId = algId;
}

ConnectionClient::~ConnectionClient()
{
    static_cast<void>(Deinit());
}

bool ConnectionClient::Init()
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
        CLOG_ERROR("ConnectDetach: %s", strerror(errno));
    }

    mCoid = -1;

    if (!shm::Close(mSys, mShm))
    {
        return false;
    }

    return true;
}

bool ConnectionClient::performHandshake()
{
    auto coid = mSys.name_open(kCryptoServiceChannel, 0);
    if (coid == -1)
    {
        CLOG_ERROR("name_open: %s", strerror(errno));
        return false;
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
    // clang-format on
    Message<IPCHandshakeRequest> req;
    req.type = MessageType::kHandshake;
    req.payload = IPCHandshakeRequest{mCtxId, mServiceProvider, mAlgId};

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
    // clang-format on
    Message<HandshakeResponse> rsp;

    auto rc = mSys.MsgSend(coid, &req, sizeof(req), &rsp, sizeof(rsp));
    if (rc == -1)
    {
        static_cast<void>(mSys.name_close(coid));
        CLOG_ERROR("MsgSend: %s", strerror(errno));
        return false;
    }

    const auto shmName = shm::CreateShmFilename(rsp.payload.base.connectionId);

    bool status = false;
    std::tie(mShm, status) = shm::Open(mSys, shmName, sizeof(CryptoDataType));
    if (!status)
    {
        static_cast<void>(mSys.name_close(coid));
        return false;
    }

    if (mSys.name_close(coid) == -1)
    {
        CLOG_ERROR("name_close: %s", strerror(errno));
        return false;
    }

    // create channel
    mCoid = mSys.ConnectAttach(0U,
                               rsp.payload.pid,
                               rsp.payload.channelId,
                               static_cast<unsigned>(_NTO_SIDE_CHANNEL),
                               0);
    if (mCoid == -1)
    {
        CLOG_ERROR("ConnectAttach: %s", strerror(errno));
        return false;
    }

    mConnectionId = rsp.payload.base.connectionId;

    return true;
}

bool ConnectionClient::Send(const void* buf, size_t bufSize)
{
    if (buf == nullptr)
    {
        CLOG_ERROR("null buffer");
        return false;
    }
    if (bufSize > sizeof(mReq.payload))
    {
        CLOG_ERROR("in buffer too big: %zu, %zu", bufSize, sizeof(mReq.payload));
        return false;
    }

    static_cast<void>(memcpy(&mReq.payload, buf, bufSize));

    return true;
}

bool ConnectionClient::Recv(void* buf, size_t& bufSize)
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
    // clang-format on
    Message<IPCResponse> rsp;

    if (buf == nullptr)
    {
        CLOG_ERROR("null buffer");
        return false;
    }
    if (sizeof(rsp.payload) > bufSize)
    {
        CLOG_ERROR("payload bigger than out buffer: %zu, %zu", sizeof(rsp.payload), bufSize);
        return false;
    }

    auto rc = mSys.MsgSend(mCoid, &mReq, sizeof(mReq), &rsp, sizeof(rsp));
    if (rc == -1)
    {
        CLOG_ERROR("MsgSend: %s", strerror(errno));
        return false;
    }

    bufSize = sizeof(rsp.payload);
    static_cast<void>(memcpy(buf, &rsp.payload, bufSize));

    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
