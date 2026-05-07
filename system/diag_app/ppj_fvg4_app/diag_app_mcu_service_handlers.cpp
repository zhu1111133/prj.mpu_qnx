#include "diag_app_mcu_service_handlers.h"

#include <iostream>

namespace diagapp {
    namespace {
    constexpr std::uint16_t kDidF1EE{0xF1EEU};
    }

void IOCBIHandler_main(const std::vector<std::uint8_t>& rxDataFromMCU)
{
    const std::uint16_t did = static_cast<std::uint16_t>((static_cast<std::uint16_t>(rxDataFromMCU[1U]) << 8U) |
                                                                 static_cast<std::uint16_t>(rxDataFromMCU[2U]));
    const std::uint8_t controlParameter = rxDataFromMCU[3U];
    const std::vector<std::uint8_t> controlStateInfo(rxDataFromMCU.begin() + 4U, rxDataFromMCU.end());

    switch (did)
    {
        case kDidF1EE:
        {
            IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);
            break;
        }
        // add more case here based on DID and call respective handlers
        // pls add ne handler declaration and definition in diag_app_mcu_service_handlers.h and diag_app_mcu_service_handlers.cpp respectively
        default:
        {
            std::cerr << "[IOCBI] Unsupported DID: 0x" << std::hex << std::uppercase
                      << static_cast<unsigned int>(did) << std::dec << std::endl;
            break;
        }
    }
}

void IOCBIHandler_0xF1EE(std::uint16_t did,
                         std::uint8_t controlParameter,
                         const std::vector<std::uint8_t>& controlStateInfo)
{
    // based on controlstateInfo call SSH and UART APIs and process further
    std::cout << "[IOCBI] DID 0x" << std::hex << std::uppercase
              << static_cast<unsigned int>(did)
              << " handler called. CP=0x"
              << static_cast<unsigned int>(controlParameter) << std::dec
              << ", CSI length=" << controlStateInfo.size() << std::endl;
    // Place holder for response byte
    std::uint8_t l_responseByte = 0x00U;

    // Prepare response message to be sent to MCU.       
    if((l_responseByte == CONST_VALUE_ZERO) || (l_responseByte == CONST_VALUE_ONE)) 
    {
        // Positive response message
        const std::uint16_t responseMsg_did = did;
        std::vector<std::uint8_t> response_msg;
        response_msg.push_back(SID_0x2F_POS_RES); // 0x6F
        response_msg.push_back(static_cast<uint8_t>(responseMsg_did >> BITS_PER_BYTE));  // DID high byte 
        response_msg.push_back(static_cast<uint8_t>(responseMsg_did & G_CONST_MASK_VALUE)); // DID low byte
        response_msg.push_back(controlParameter); // Control Parameter
        response_msg.push_back(l_responseByte);
    }
    else 
    {
        // Negative response message
        std::vector<std::uint8_t> response_msg;
        response_msg.push_back(NEG_RESP_BYTE); // 0x7F
        response_msg.push_back(SID_0x2F); // 0x2F
        response_msg.push_back(0x31U); // replace with proper NRC       
    }
    // Send response message to MCU via IPC
    const IpcResult sendResult = ipc_send_msg(response_msg);
    if (sendResult != IpcResult::Ok)
    {        
        std::cerr << "[IOCBI] Failed to send response message to MCU for DID 0xF1EE" << std::endl;
    }
     else
    {
        std::cout << "[IOCBI] Response message sent to MCU for DID 0xF1EE" << std::endl;
    }   
    return;
}

void RDBIHandler_main(const std::vector<std::uint8_t>& rxDataFromMCU)
{
    return;
}
} // namespace diagapp
