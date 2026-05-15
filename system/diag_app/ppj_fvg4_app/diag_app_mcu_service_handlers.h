#ifndef SRC_DIAG_APP_MCU_SERVICE_HANDLERS_H_
#define SRC_DIAG_APP_MCU_SERVICE_HANDLERS_H_

#include <cstdint>
#include <vector>
#include "diag_app_ipc.h"

namespace diagapp {
// Const expressions
constexpr uint8_t CONST_VALUE_ZERO = 0x00U;
constexpr uint8_t CONST_VALUE_ONE = 0x01U; 
constexpr uint8_t NEG_RESP_BYTE = 0x7FU;
constexpr uint8_t SID_0x2F = 0x2FU;
constexpr uint8_t SID_0x2F_POS_RES = 0x6FU;

// IOCBI Handler to receive incoming requests from MCU for 0x2F service
void IOCBIHandler_main(const std::vector<std::uint8_t>& rxDataFromMCU); 

// IOCBI Handlers for respective DIDs under 0x2F service, these will be trigged by IOCBI main handler
void IOCBIHandler_0xF1EE(std::uint16_t did,
                         std::uint8_t controlParameter,
                         const std::vector<std::uint8_t>& controlStateInfo);

// RDBI Handler to receive incoming requests from MCU for 0x22 service
void RDBIHandler_main(const std::vector<std::uint8_t>& rxDataFromMCU);                         
} // namespace diagapp

#endif
