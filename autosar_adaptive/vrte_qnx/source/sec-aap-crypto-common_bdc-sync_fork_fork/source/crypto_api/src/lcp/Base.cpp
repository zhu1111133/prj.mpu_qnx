/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "Base.hpp"

#include "CryptoLog.hpp"
#include "MutexProtected.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{
namespace
{
uint64_t NextConnectionId()
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static MutexProtected<uint64_t> counter{0UL};
    return counter.WithUnique([](auto& v) -> uint64_t {
        const uint64_t connectionId{v};
        if (v == std::numeric_limits<std::uint64_t>::max())
        {
            v = 0U;
        }
        else
        {
            ++v;
        }
        return connectionId;
    });
}

} // namespace

Base::Base(ipc::CtxID ctxId, ipc::crypto_providers::CryptoProviderId provider, CryptoAlgId algId):
    Connection(),
    mData{std::make_unique<ipc::CryptoDataType>()},
    mCtxId{ctxId},
    mProvider{provider},
    mConnectionId{NextConnectionId()},
    mAlgId{algId}
{
}

ipc::CryptoDataType* Base::GetTargetMem() const
{
    return mData.get();
}

ipc::CtxID Base::GetCtxId() const
{
    return mCtxId;
}

ipc::crypto_providers::CryptoProviderId Base::GetServiceProvider() const
{
    return mProvider;
}

std::uint64_t Base::GetConnectionID() const
{
    return mConnectionId;
}

bool Base::GetPeerCredentials(ipc::PeerCredentials& credentials) const
{
    static_cast<void>(credentials); // static_cast added to avoid SCA warnings (unused_parameter)
    return false;
}

bool Base::Send(const void* buf, size_t bufSize)
{
    static_cast<void>(bufSize); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!mSvcHandler)
    {
        LOG_ERROR << "handler is null";
        return false;
    }

    if (buf == nullptr)
    {
        LOG_ERROR << "buffer is empty";
        return false;
    }

    const ipc::IPCRequest* req{static_cast<const ipc::IPCRequest*>(buf)};

    mErr = mSvcHandler->handleClientRequest(*req);

    return true;
}

bool Base::Recv(void* buf, size_t& bufSize)
{
    static_cast<void>(bufSize); // static_cast added to avoid SCA warnings (unused_parameter)

    if (buf == nullptr)
    {
        LOG_ERROR << "buffer is empty";
        return false;
    }

    ipc::IPCResponse* rsp{static_cast<ipc::IPCResponse*>(buf)};

    rsp->returnCode = mErr;

    return true;
}

CryptoAlgId Base::GetAlgId() const
{
    return mAlgId;
}

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
