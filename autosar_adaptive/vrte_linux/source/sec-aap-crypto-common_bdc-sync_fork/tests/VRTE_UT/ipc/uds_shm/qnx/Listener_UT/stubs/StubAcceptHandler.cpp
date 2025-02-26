#include "AcceptHandler.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

AcceptHandler::AcceptHandler(const Syscaller& sys): mSys{sys}
{
}

void AcceptHandler::Run(int channelId, int channelCoid, const ConnectionHandler& connHandler)
{
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
