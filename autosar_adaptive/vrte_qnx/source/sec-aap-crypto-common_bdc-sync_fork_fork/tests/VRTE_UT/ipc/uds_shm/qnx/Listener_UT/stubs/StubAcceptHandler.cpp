/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "AcceptHandler.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

AcceptHandler::AcceptHandler(const Syscaller& sys, const Acl& acl): mSys{sys}, mAcl{acl}
{
}

void AcceptHandler::Run(int channelId,
                        int channelCoid,
                        const InitHandler& initHandler,
                        const ConnectionHandler& connectionHandler)
{
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
