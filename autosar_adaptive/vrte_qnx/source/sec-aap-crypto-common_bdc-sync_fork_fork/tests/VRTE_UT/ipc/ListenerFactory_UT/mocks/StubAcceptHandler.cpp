/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AcceptHandler.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

AcceptHandler::AcceptHandler(const Syscaller& sys, const Acl& acl): mSys{sys}, mAcl{acl}, mEvents{sys}
{
}

AcceptHandler::~AcceptHandler()
{
}

void AcceptHandler::Run(int listenFd,
                        int exitFd,
                        const InitHandler& initHandler,
                        const ConnectionHandler& connectionHandler)
{
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
