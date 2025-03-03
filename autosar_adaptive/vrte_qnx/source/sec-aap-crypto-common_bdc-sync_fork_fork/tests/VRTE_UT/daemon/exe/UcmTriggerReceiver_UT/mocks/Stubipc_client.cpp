#include "ucm/lib/ipc/ipc_client.h"
#include <string>
#include "exm/ucm/ipc/exm_mqconf.h"

namespace bosch {
namespace vrte  {
namespace ucm   {
namespace lib   {
namespace ipc   {

IPC_Client::IPC_Client(const std::string& servername,
                       const std::string& clientname,
                       uint64_t uuid)
    : uuid_{uuid}
{
    
}

IPC_Client::IPC_Client(uint64_t uuid)
    : IPC_Client{UCM_MQIPC_SERVER_NAME, UCM_MQIPC_CLIENT_NAME, uuid}
{
}


IPC_Client::~IPC_Client()
{
  
}

std::error_condition IPC_Client::send() noexcept
{   
    auto err = EINTR;
    return std::generic_category().default_error_condition(err);
}

IPC_Message IPC_Client::ping() noexcept
{
     return IPC_Message(cln_.buffer);
}

IPC_Message IPC_Client::kill() noexcept
{
     return IPC_Message(cln_.buffer);
}

}    // namespace ipc
}    // namespace lib
}    // namespace ucm
}    // namespace vrte
}    // namespace bosch
