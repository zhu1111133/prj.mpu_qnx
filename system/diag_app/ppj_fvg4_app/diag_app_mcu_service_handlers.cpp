#include "diag_app_mcu_service_handlers.h"

#include <sys/wait.h>
#include <unistd.h>

#include <iostream>

namespace diagapp {
    namespace {
    constexpr std::uint16_t kDidF1EE{0xF1EEU};

    int runFixedScript(const char* scriptPath, const char* argument)
    {
        const pid_t pid = fork();
        if (pid < 0)
        {
            return -1;
        }

        if (pid == 0)
        {
            (void)execl("/bin/sh", "sh", scriptPath, argument, static_cast<char*>(nullptr));
            _exit(127);
        }

        int status = 0;
        if (waitpid(pid, &status, 0) < 0)
        {
            return -1;
        }

        if (WIFEXITED(status))
        {
            return WEXITSTATUS(status);
        }

        return -1;
    }
    }

void IOCBIHandler_main(const std::vector<std::uint8_t>& rxDataFromMCU)
{       
    // unpack received message
    const std::uint16_t did = static_cast<std::uint16_t>((static_cast<std::uint32_t>(rxDataFromMCU[1U]) << 8U) | 
                                                          static_cast<std::uint32_t>(rxDataFromMCU[2U]));
    const std::uint8_t controlParameter = rxDataFromMCU[3U];
    const std::vector<std::uint8_t> controlStateInfo(rxDataFromMCU.begin() + 4U, rxDataFromMCU.end());
    
    switch (did) // PRQA S 4018 # usage of switch is intentional as more cases are possible in future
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
            break;
        }
    }
}

void IOCBIHandler_0xF1EE(std::uint16_t did,
                         std::uint8_t controlParameter,
                         const std::vector<std::uint8_t>& controlStateInfo)
{
    // based on controlstateInfo call SSH and UART APIs and process further    
    std::uint8_t l_responseByte_SSH = 0x00U;
    std::uint8_t l_responseByte_UART = 0x00U;
    
    if(controlStateInfo[0] == 0x00U)
    {
        std::cout << "[IOCBI] SSH disable request" << std::endl;
        const int ret = runFixedScript("/etc/init.d/firewallplant.sh", "disable");
        if (ret != 0) {
            std::cerr << "[ERROR] Failed to disable SSH: " << ret << std::endl;
            l_responseByte_SSH = 0x00U;
        }
        else {
            std::cout << "[INFO] firewallplant.sh executed successfully to disable SSH" << std::endl;
            l_responseByte_SSH = 0x01U;
        }
    }
    if(controlStateInfo[0] == 0x01U)
    {
        std::cout << "[IOCBI] SSH enable request" << std::endl;
        const int ret = runFixedScript("/etc/init.d/firewallplant.sh", "enable");
        if (ret != 0) {
            std::cerr << "[ERROR] Failed to enable SSH: " << ret << std::endl;
            l_responseByte_SSH = 0x00U;
        }
        else {
            std::cout << "[INFO] firewallplant.sh executed successfully to enable SSH" << std::endl;
            l_responseByte_SSH = 0x01U;
        }
    }
    if(controlStateInfo[1] == 0x00U)
    {
        std::cout << "[IOCBI] UART disable request" << std::endl;
        const int ret = runFixedScript("/bin/enable_uart.sh", "default");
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
        const int ret = runFixedScript("/bin/enable_uart.sh", "rx_enabled");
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
    // Positive response message
    const std::uint16_t responseMsg_did = did;
    response_msg.push_back(SID_0x2F_POS_RES); // 0x6F
    response_msg.push_back(static_cast<uint8_t>(responseMsg_did >> BITS_PER_BYTE));  // DID high byte 
    response_msg.push_back(static_cast<uint8_t>(responseMsg_did & G_CONST_MASK_VALUE)); // DID low byte
    response_msg.push_back(controlParameter); // Control Parameter
    response_msg.push_back(l_responseByte_SSH);
    response_msg.push_back(l_responseByte_UART);
    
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

void RDBIHandler_main(const std::vector<std::uint8_t>& /*rxDataFromMCU*/)
{
    return;
}
} // namespace diagapp
