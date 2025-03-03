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
    name_attach_t* ch = sys.name_attach(nullptr, kCryptoServiceChannel, 0U);
    if (ch == nullptr)
    {
        CLOG_ERROR("name_attach: %s", strerror(errno));
        return nullptr;
    }
    return ch;
}

} // namespace

ListenerImpl::ListenerImpl(const Syscaller& sys): Listener(), mSys{sys}, mAcceptHandler{sys}
{
}

ListenerImpl::~ListenerImpl()
{
    static_cast<void>(Deinit());
}

void ListenerImpl::Start(const ConnectionHandler& handler)
{
    std::thread t{
        &AcceptHandler::Run,
        &mAcceptHandler,
        mChannel->chid,
        mChannelCoid,
        handler,
    };

    mAcceptThread = std::move(t);
}

void ListenerImpl::Stop()
{
    static_cast<void>(Deinit());

    mAcceptThread.join();

    CLOG_INFO("Listener stopped");
}

bool ListenerImpl::Init()
{
    auto channel = CreateChannel(mSys);
    if (channel == nullptr)
    {
        return false;
    }
    mChannel = channel;

    // create connection to pass it to handler thread for exit notification
    auto coid =
        mSys.ConnectAttach(0U, 0, mChannel->chid, static_cast<unsigned>(_NTO_SIDE_CHANNEL), 0);
    if (coid == -1)
    {
        CLOG_ERROR("ConnectAttach: %s", strerror(errno));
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
        CLOG_ERROR("ConnectDetach: %s", strerror(errno));
    }

    if (mSys.name_detach(mChannel, 0U) == -1)
    {
        CLOG_ERROR("name_detach: %s", strerror(errno));
    }

    mChannel = nullptr;

    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
