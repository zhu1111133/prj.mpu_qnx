/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "ListenerImpl.hpp"

#include <cerrno>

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
name_attach_t* CreateChannel(const Syscaller& sys)
{
    name_attach_t* ch{sys.name_attach(nullptr, kCryptoServiceChannel, 0U)};
    if (ch == nullptr)
    {
        LOG_ERROR << "name_attach:" << strerror(errno);
        return nullptr;
    }
    return ch;
}

} // namespace

ListenerImpl::ListenerImpl(const Syscaller& sys, const Acl& acl): Listener(), mSys{sys}, mAcl{acl}, mAcceptHandler{sys, acl}
{
}

ListenerImpl::~ListenerImpl()
{
    static_cast<void>(Deinit());
}

void ListenerImpl::Start(const InitHandler& initHandler, const ConnectionHandler& connectionHandler)
{
    std::thread t{
        &AcceptHandler::Run,
        &mAcceptHandler,
        mChannel->chid,
        mChannelCoid,
        initHandler,
        connectionHandler,
    };

    mAcceptThread = std::move(t);
}

void ListenerImpl::Stop()
{
    if (mAcceptThread.joinable())
    {
        static_cast<void>(Deinit());
        mAcceptThread.join();
    }

    LOG_INFO << "Listener stopped";
}

bool ListenerImpl::Init()
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto channel = CreateChannel(mSys);
    if (channel == nullptr)
    {
        return false;
    }
    mChannel = channel;

    // create connection to pass it to handler thread for exit notification
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto coid =
        mSys.ConnectAttach(0U, 0, mChannel->chid, static_cast<unsigned>(_NTO_SIDE_CHANNEL), 0);
    if (coid == -1)
    {
        LOG_ERROR << "ConnectAttach:" << strerror(errno);
        return false;
    }

    mChannelCoid = coid;

    return true;
}

bool ListenerImpl::Deinit()
{
    if (mChannel == nullptr)
    {
        return true;
    }

    if (mSys.ConnectDetach(mChannelCoid) == -1)
    {
        LOG_ERROR << "ConnectDetach:" << strerror(errno);
    }

    if (mSys.name_detach(mChannel, 0U) == -1)
    {
        LOG_ERROR << "name_detach:" << strerror(errno);
    }

    mChannel = nullptr;

    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
