#include "AcceptHandler.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

AcceptHandler::AcceptHandler(const Syscaller& sys): mSys{sys}, mEvents{sys}
{
}

AcceptHandler::~AcceptHandler()
{
}

void AcceptHandler::Run(int listenFd, int exitFd, const ConnectionHandler& connHandler)
{
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
