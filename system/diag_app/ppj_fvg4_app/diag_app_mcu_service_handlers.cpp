#include "diag_app_mcu_service_handlers.h"

#include <iostream>

namespace diagapp {
    namespace {
    constexpr std::uint16_t kDidF1EE{0xF1EEU};
    }

void IOCBIHandler_main(const std::vector<std::uint8_t>& rxDataFromMCU)
{
    std::cout << "[IPC MCU RX] Diag App Entered IOCBIHandler_main byte1" << std::hex << std::uppercase << static_cast<unsigned int>(rxDataFromMCU[0]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App Entered IOCBIHandler_main byte2" << std::hex << std::uppercase << static_cast<unsigned int>(rxDataFromMCU[1]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App Entered IOCBIHandler_main byte3" << std::hex << std::uppercase << static_cast<unsigned int>(rxDataFromMCU[2]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App Entered IOCBIHandler_main byte4" << std::hex << std::uppercase << static_cast<unsigned int>(rxDataFromMCU[3]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App Entered IOCBIHandler_main byte5" << std::hex << std::uppercase << static_cast<unsigned int>(rxDataFromMCU[4]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App Entered IOCBIHandler_main byte6" << std::hex << std::uppercase << static_cast<unsigned int>(rxDataFromMCU[5]) << std::endl;        
    // unpack received message
    const std::uint16_t did = static_cast<std::uint16_t>((static_cast<std::uint16_t>(rxDataFromMCU[1U]) << 8U) |
                                                                 static_cast<std::uint16_t>(rxDataFromMCU[2U]));
    const std::uint8_t controlParameter = rxDataFromMCU[3U];
    const std::vector<std::uint8_t> controlStateInfo(rxDataFromMCU.begin() + 4U, rxDataFromMCU.end());
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_main did" << std::hex << std::uppercase << static_cast<unsigned int>(did) << std::endl;
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_main controlParameter" << std::hex << std::uppercase << static_cast<unsigned int>(controlParameter) << std::endl;
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_main controlStateInfo byte1" << std::hex << std::uppercase << static_cast<unsigned int>(controlStateInfo[0]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_main controlStateInfo byte2" << std::hex << std::uppercase << static_cast<unsigned int>(controlStateInfo[1]) << std::endl;
    
    switch (did)
    {
        case kDidF1EE:
        {
            std::cout << "[IPC MCU RX] Diag App Entered IOCBIHandler_main case f1ee" << std::endl;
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
    std::uint8_t l_responseByte_SSH = 0x00U;
    std::uint8_t l_responseByte_UART = 0x00U;

    // if(controlStateInfo[0] == 0x00U)
    // {
    //     std::cout << "[IOCBI] SSH disable request" << std::endl;
    //     const int ret = system("sh /etc/init.d/firewall.sh");
    //     if (ret != 0) {
    //         std::cerr << "[ERROR] Failed to disable SSH: " << ret << std::endl;
    //         l_responseByte_SSH = 0x00U;
    //     }
    //     else {
    //         std::cout << "[INFO] firewallplant.sh executed successfully to disable SSH" << std::endl;
    //         l_responseByte_SSH = 0x01U;
    //     }
    // }
    // if(controlStateInfo[0] == 0x01U)
    // {
    //     std::cout << "[IOCBI] SSH enable request" << std::endl;
    //     const int ret = system("sh /etc/init.d/firewallplant.sh");
    //     if (ret != 0) {
    //         std::cerr << "[ERROR] Failed to enable SSH: " << ret << std::endl;
    //         l_responseByte_SSH = 0x00U;
    //     }
    //     else {
    //         std::cout << "[INFO] firewallplant.sh executed successfully to enable SSH" << std::endl;
    //         l_responseByte_SSH = 0x01U;
    //     }
    // }
    if(controlStateInfo[1] == 0x00U)
    {
        std::cout << "[IOCBI] UART disable request" << std::endl;
        const int ret = system("sh /system/bin/enable_uart.sh default");
        if (ret != 0) {
            std::cerr << "[ERROR] Failed to disable UART: " << ret << std::endl;
            l_responseByte_UART = 0x00U;
        }
        else {
            std::cout << "[INFO] enable_uart.sh executed successfully to disable UART" << std::endl;
            l_responseByte_UART = 0x01U;
        }
    }
    if(controlStateInfo[1] == 0x01U)
    {
        std::cout << "[IOCBI] UART enable request" << std::endl;
        const int ret = system("sh /system/bin/enable_uart.sh rx_enabled");
        if (ret != 0) {
            std::cerr << "[ERROR] Failed to enable UART: " << ret << std::endl;
            l_responseByte_UART = 0x00U;
        }
        else {
            std::cout << "[INFO] enable_uart.sh executed successfully to enable UART" << std::endl;
            l_responseByte_UART = 0x01U;
        }
    }    

    std::vector<std::uint8_t> response_msg;
    // Prepare response message to be sent to MCU.       
    // if(((l_responseByte_SSH == CONST_VALUE_ZERO) || (l_responseByte_SSH == CONST_VALUE_ONE)) && 
    //    ((l_responseByte_UART == CONST_VALUE_ZERO) || (l_responseByte_UART == CONST_VALUE_ONE)))
    // {
        // Positive response message
        const std::uint16_t responseMsg_did = did;
        response_msg.push_back(SID_0x2F_POS_RES); // 0x6F
        response_msg.push_back(static_cast<uint8_t>(responseMsg_did >> BITS_PER_BYTE));  // DID high byte 
        response_msg.push_back(static_cast<uint8_t>(responseMsg_did & G_CONST_MASK_VALUE)); // DID low byte
        response_msg.push_back(controlParameter); // Control Parameter
        response_msg.push_back(l_responseByte_SSH);
        response_msg.push_back(l_responseByte_UART);
    // }
    // else 
    // {
    //     // Negative response message
    //     response_msg.push_back(NEG_RESP_BYTE); // 0x7F
    //     response_msg.push_back(SID_0x2F); // 0x2F
    //     response_msg.push_back(0x31U); // replace with proper NRC       
    // }
    // Send response message to MCU via IPC
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_f1ee RB1" << std::hex << std::uppercase << static_cast<unsigned int>(response_msg[0]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_f1ee RB2" << std::hex << std::uppercase << static_cast<unsigned int>(response_msg[1]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_f1ee RB3" << std::hex << std::uppercase << static_cast<unsigned int>(response_msg[2]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_f1ee RB4" << std::hex << std::uppercase << static_cast<unsigned int>(response_msg[3]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_f1ee RB5" << std::hex << std::uppercase << static_cast<unsigned int>(response_msg[4]) << std::endl;
    std::cout << "[IPC MCU RX] Diag App IOCBIHandler_f1ee RB6" << std::hex << std::uppercase << static_cast<unsigned int>(response_msg[5]) << std::endl;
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
