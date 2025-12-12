#include <vector>
#include <cstdint>
#include <atomic>
#include "diag_app_ipc.h"


std::atomic<bool> g_ipc_is_ready{true};


int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg)
{
   
    response_msg.clear();
    response_msg.push_back(POS_RESP_READ_DID); 
    response_msg.push_back(static_cast<uint8_t>(MPU_DID >> 8));   
    response_msg.push_back(static_cast<uint8_t>(MPU_DID & 0xFF)); 
    response_msg.push_back(0x09); 
    
    return static_cast<int>(response_msg.size()); 
}
