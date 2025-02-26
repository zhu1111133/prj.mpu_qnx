/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifdef USE_UCM 
#include <sys/stat.h>
#include "CryptoLog.hpp"
#include "UcmTriggerReceiver.hpp"
#include "sec/ucm/ipc/sec_mqconf.h"
#include "sec/ucm/ipc/sec_server.h"
#include "ucm/lib/ipc/ipc_client.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
using bosch::vrte::sec::ucm::ipc::SEC_Message;
using bosch::vrte::sec::ucm::ipc::SEC_Server;
using bosch::vrte::ucm::lib::ipc::IPC_Client;
using bosch::vrte::ucm::lib::ipc::IPC_Message;

void UcmTriggerReceiver::operator()() const
{
    LOG_INFO << "RegisterForUcmTrigger";

    auto callback = [&](const SEC_Message::Action act, const std::string& swc) -> bool {
        LOG_INFO << "UCM IPC event arrived in callback";
        return secReparse(act, swc);
    };

    // disable umask to avoid permission denied
    const auto oldMask = umask(0U);
    SEC_Server server(std::move(callback));
    static_cast<void>(umask(oldMask));

    server.listen();

    LOG_INFO << "Routine terminated";
}

bool UcmTriggerReceiver::secReparse(const SEC_Message::Action act, const std::string& msg)
{
    static_cast<void>(act);
    static_cast<void>(msg);

    LOG_INFO << "Parse cfg";
    bool result = false;

    if (true)
    {
        LOG_INFO << "Dummy Parsing successful";
        result = true;
    }
    else
    {
        LOG_INFO << "Dummy Parsing failed";
        result = false;
    }

    return result;
}

void UcmTriggerReceiver::Terminate()
{
    LOG_INFO << "Terminate called during daemon exit";

    IPC_Client client(UCM_MQIPC_SERVER_NAME, UCM_MQIPC_CLIENT_NAME, UCM_MQIPC_CLIENT_UUID_TERM);

    IPC_Message kill = client.kill();
    auto sendError = client.send();
    if (sendError)
    {
        LOG_ERROR << "UCM IPC_Client send failed with error category:"
                  << sendError.category().name() << "and eror code:" << sendError.value();
    }
}

} // namespace daemon
} // namespace crypto
} // namespace ara
#endif
