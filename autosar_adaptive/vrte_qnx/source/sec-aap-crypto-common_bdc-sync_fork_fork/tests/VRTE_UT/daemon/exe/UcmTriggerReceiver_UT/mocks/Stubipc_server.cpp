#include "ucm/lib/ipc/ipc_server.h"
#include <iostream>
#include <string>
#include <cstring>

namespace bosch {
namespace vrte  {
namespace ucm   {
namespace lib   {
namespace ipc   {

IPC_Server::IPC_Server(const std::string& servername,
                       const std::string& clientname)
            : a_clientname_{}
{
    
}

IPC_Server::~IPC_Server()
{
    
}

void IPC_Server::listen() noexcept
{
       
}

void IPC_Server::callback(IPC_Message&&) noexcept
{
    
}

}    // namespace ipc
}    // namespace lib
}    // namespace ucm
}    // namespace vrte
} 
