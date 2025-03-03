#include "ListenerImpl.hpp"

#include "MockListenerImpl.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

namespace ut
{
MockListenerImpl* MockListenerImpl::mPtr{nullptr};
}

ListenerImpl::ListenerImpl(const Syscaller& sys): mSys{sys}, mAcceptHandler{sys}
{
}

ListenerImpl::~ListenerImpl()
{
}

void ListenerImpl::Start(const ConnectionHandler& handler)
{
}

void ListenerImpl::Stop()
{
}

bool ListenerImpl::Init()
{
    return ut::MockListenerImpl::mPtr->Init();
}

bool ListenerImpl::Deinit()
{
    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
