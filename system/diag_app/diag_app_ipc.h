#ifndef SRC_DIAG_APP_IPC_H_
#define SRC_DIAG_APP_IPC_H_
#include <vector>
#include <cstdint>

// Initialize IPC channel
bool initialize_ipc();


int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg);

#endif