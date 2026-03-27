#include <vector>
#include <cstdint>
#include <atomic>
#include "diag_app_ipc.h"

using diagapp::POS_RESP_READ_DID;
using diagapp::MPU_DID;

std::atomic<bool> g_ipc_is_ready{true};

// Test control variable for MC/DC
int g_test_ipc_mode = 0;


int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg)
{
    response_msg.clear();
    if (g_test_ipc_mode == 1) {
        
        response_msg.push_back(0x00); // Not POS_RESP_READ_DID
        response_msg.push_back(0x00);
        response_msg.push_back(0x00);
        response_msg.push_back(0x00);
        return 4;
    }
    if (g_test_ipc_mode == 2) {
        // Test mode for Control DTC Setting (subfunction 0x02)
        response_msg.push_back(0xC5); // POS_RESP_CONTROL_DTC
        response_msg.push_back(0x42); // response data
        return 2;
    }
    // Default: normal response
    response_msg.push_back(POS_RESP_READ_DID); 
    response_msg.push_back(static_cast<uint8_t>(MPU_DID >> 8));   
    response_msg.push_back(static_cast<uint8_t>(MPU_DID & 0xFF)); 
    response_msg.push_back(0x09); 
    return static_cast<int>(response_msg.size()); 
}
