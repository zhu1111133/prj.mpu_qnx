/// @copyright 2022 DENSO CORPORATION. All rights reserved.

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

ListenerImpl::ListenerImpl(const Syscaller& sys, const Acl& acl): mSys{sys}, mAcceptHandler{sys, acl}
{
}

ListenerImpl::~ListenerImpl()
{
}

void ListenerImpl::Start(const InitHandler& initHandler, const ConnectionHandler& connectionHandler)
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
