#include "ListenerFactory.hpp"

#include "MockListener.hpp"

namespace ara
{
namespace crypto
{

namespace daemon
{
namespace ut
{

bool ipcListenerFactoryWillReturnNull = false;

}
} // namespace daemon

namespace ipc
{

Listener::Uptr Listen(ListenerType type)
{
    if (daemon::ut::ipcListenerFactoryWillReturnNull)
        return nullptr;
    return std::make_unique<testing::NiceMock<ut::MockListener>>();
}

} // namespace ipc
} // namespace crypto
} // namespace ara
