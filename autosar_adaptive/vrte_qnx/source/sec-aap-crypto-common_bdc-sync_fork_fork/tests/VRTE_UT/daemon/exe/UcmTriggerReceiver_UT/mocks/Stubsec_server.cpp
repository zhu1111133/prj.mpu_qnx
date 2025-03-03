#include "sec/ucm/ipc/sec_server.h"
#include "CryptoLog.hpp"

namespace bosch {
namespace vrte  {
namespace sec   {
namespace ucm   {
namespace ipc   {

SEC_Server::SEC_Server(callback_type&& callback)
    : bosch::vrte::ucm::lib::ipc::IPC_Server(
            UCM_MQIPC_SERVER_NAME,
            UCM_MQIPC_CLIENT_NAME)
    , callback_(std::move(callback))
{
    struct ucm_ipcmsg cmsg;
    bosch::vrte::ucm::lib::ipc::IPC_Message message{cmsg};
    
    SEC_Server::callback(std::move(message));

}

void SEC_Server::callback(
        bosch::vrte::ucm::lib::ipc::IPC_Message&& msg) noexcept
{
   std::string swc = "test";
   bool ok = callback_(SEC_Message::Action::kUpdate,swc);
   if(ok)
   {
      LOG_INFO << "Result kSuccess";
   }
}

}    // namespace ipc
}    // namespace ucm
}    // namespace exm
}    // namespace vrte
}    // namespace bosch
