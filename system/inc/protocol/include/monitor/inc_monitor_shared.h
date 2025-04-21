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

#ifndef INC_MONITOR_SHARED_H
#define INC_MONITOR_SHARED_H

#include <string>

namespace platform {
namespace inc {

const std::string MON_SEM_NAME = "_monitor_sem";
const std::string MON_SHM_NAME = "_monitor_shm";
const std::string INJECT_SEM_NAME = "_inject_sem";
const std::string INJECT_SHM_NAME = "_inject_shm";

constexpr size_t MON_SHM_NUM_CHANNEL          = 10;
constexpr size_t MON_SHM_NUM_MSG_PER_CHANNEL  = 10;

constexpr uint8_t INJECT_OK  = 0;
constexpr uint8_t INJECT_ERR = 1;


typedef struct {
    uint16_t ch_msg_id;
    uint64_t down_count;
    uint64_t down_err_count;
    uint64_t up_count;
    uint64_t up_err_count;
} MonitorShmTransceiveStatT;

typedef struct {
    uint64_t  min_delay;
    uint64_t  max_delay;
} MonitorShmTransceiveDelaySetT;

constexpr size_t MON_SHM_LEN_ERR_LIST = 12;

typedef struct {
    int32_t      err_code;
    uint8_t  err_msg_id;
    uint8_t  err_ch;
    uint64_t err_ts;
} MonitorShmTransceiveErrT;

constexpr uint8_t MON_CMD_INVALID          = 0;
constexpr uint8_t MON_CMD_QRY_TRANS_STATUS = 1;
constexpr uint8_t MON_CMD_QRY_TRANS_DELAY  = 2;
constexpr uint8_t MON_CMD_QRY_EINC_ERR     = 3;

typedef struct {
    uint8_t cmd; //0 - init, 1 - req transceive status, 2 - req err status, 3 - req delay status
} MonitorShmCmdT;

typedef struct {
    uint8_t node_id;
    MonitorShmCmdT monitor_cmd; 
    MonitorShmTransceiveStatT  trans_stat[MON_SHM_NUM_CHANNEL * MON_SHM_NUM_MSG_PER_CHANNEL];
    MonitorShmTransceiveDelaySetT  delay_stat;
    MonitorShmTransceiveErrT       err_stat[MON_SHM_LEN_ERR_LIST];
} MonitorShmT;

typedef struct {
    uint8_t inject_node_id;
    uint8_t inject_ch_id;
    bool    inject_dir;       /** 0 - INC_UP      1 - INC_DOWN*/
    bool    inject_trx_mode;  /** 0 - INC_Async   1 - INC_Sync*/
    uint8_t inject_fault;      /**1-E2E counter error  2-E2E CRC error  3-EINC link lost  4-TRX error  5-System error*/
    uint8_t inject_ret;
} ErrInjectShmT;

}
}

#endif
