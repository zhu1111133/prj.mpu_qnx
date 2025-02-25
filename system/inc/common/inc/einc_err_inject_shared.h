/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef _EINC_ERR_INJECT_SHARED_H_
#define _EINC_ERR_INJECT_SHARED_H_ /*PRQA S 5003 ++*/

#include <string>

namespace wave3 {
namespace einc {

//Error inject setting in shared memory
const std::string ERR_INJECT_SEM_NAME = "/einc_err_inject_sem";
const std::string ERR_INJECT_SHM_NAME = "/einc_err_inject_shm";

const uint8_t INJECT_OK  = 0;
const uint8_t INJECT_ERR = 1;

const uint8_t INJECT_UPLINK   = 0;
const uint8_t INJECT_DOWNLINK = 1;

const uint8_t INJECT_ASYNC = 0;
const uint8_t INJECT_SSYNC = 1;

typedef struct {
    uint8_t inject_dir; /** 0 - recv from MCU  1 - send to MCU*/
    uint8_t inject_trx_mode; /** 0 - async transmission mode  1 - sync transmission mode*/
    uint8_t inject_node_id;
    uint8_t inject_ch_id;
    uint8_t inject_idx; /**1-E2E counter error  2-E2E CRC error  3-EINC link lost  4-TRX error  5-System error*/
    uint8_t inject_ret;
} ErrInjectShmT;

}
}

#endif
