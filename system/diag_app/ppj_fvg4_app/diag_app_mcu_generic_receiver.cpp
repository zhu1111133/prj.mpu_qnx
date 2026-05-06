#include "diag_app_ipc.h"
#include "diag_app_mcu_service_handlers.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

namespace diagapp {
namespace {
constexpr std::size_t kMcuRxMaxLen{MAX_RESP_BUFFER_SIZE};
constexpr std::int32_t kMcuRxTimeoutMs{1800};
constexpr std::uint8_t kMcuRxServiceId_2F{0x2FU};
constexpr std::uint8_t kMcuRxServiceId_22{0x22U};
}

void ProcessIncomingMcuMessage()
{
    if (ipc_impl::g_ipc_ready.load(std::memory_order_acquire) == false)
    {
        return;
    }

    std::vector<std::uint8_t> rxBuffer{}; // receiver buffer to store incoming message from MCU

    const IpcResult rxResult = ipc_receive_msg(rxBuffer, kMcuRxMaxLen, kMcuRxTimeoutMs);

    if (rxResult == IpcResult::Timeout)
    {
        std::cerr << "[IPC MCU RX] Timeout while receiving MCU message" << std::endl;
        return;
    }

    if (rxResult != IpcResult::Ok)
    {
        std::cerr << "[IPC MCU RX] Failed to receive MCU message" << std::endl;
        return;
    }

    if (rxBuffer.empty())
    {
        return;
    }

    // unpack received message
    switch(rxBuffer[ARRAY_INDEX_0]) {
        case kMcuRxServiceId_2F: // Received data via IPC is from 0x2F service
        {
            // fwd request to respective DID handler
            IOCBIHandler_main(rxBuffer);
            break;
        }
        case kMcuRxServiceId_22: // Received data via IPC is from 0x22 service
        {
            RDBIHandler_main(rxBuffer);
            break;
        }
        default:
        {
            std::cerr << "[IPC RX] Received message with unrecognized service ID" << std::hex << std::uppercase << static_cast<unsigned int>(rxBuffer[0]) << std::endl;
            break;
        }
    }
    return;
    std::ostringstream payloadHex{};
    payloadHex << std::hex << std::uppercase << std::setfill('0');
    for (std::size_t idx = 0U; idx < rxBuffer.size(); ++idx)
    {
        payloadHex << std::setw(2) << static_cast<unsigned int>(rxBuffer[idx]);
        if ((idx + 1U) < rxBuffer.size())
        {
            payloadHex << ' ';
        }
    }

    std::cout << "[IPC RX] MCU->MPU payload(" << rxBuffer.size() << " bytes): "
              << payloadHex.str() << std::endl;
}

} // namespace diagapp
