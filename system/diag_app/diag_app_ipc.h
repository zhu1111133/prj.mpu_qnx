#ifndef SRC_DIAG_APP_IPC_H_
#define SRC_DIAG_APP_IPC_H_
#include <vector>
#include <cstdint>
#include <atomic>

// Global flag to indicate the status of the IPC initialization. Set to true on success.
// Other modules should check this before attempting IPC calls.
extern std::atomic<bool> g_ipc_is_ready;

// Initialize IPC channel
bool initialize_ipc();


int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg);

#endif