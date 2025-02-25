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

#ifndef _EINC_MONITOR_SHARED_H_
#define _EINC_MONITOR_SHARED_H_ /*PRQA S 5003 ++*/

#include <string>

namespace wave3 {
namespace einc {

//Monitor setting in shared memory
#ifndef _UT_
const std::string MON_SEM_NAME = "/einc_monitor_sem";
const std::string MON_SHM_NAME = "/einc_monitor_shm";
#else
const std::string MON_SEM_NAME = "/einc_monitor_sem_ut";
const std::string MON_SHM_NAME = "/einc_monitor_shm_ut";
#endif

const int32_t MON_SHM_NUM_CHANNEL          = 10;
const int32_t MON_SHM_NUM_MSG_PER_CHANNEL  = 10;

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

const int32_t MON_SHM_LEN_ERR_LIST = 12;

typedef struct {
    int32_t      err_code;
    uint8_t  err_msg_id;
    uint8_t  err_ch;
    uint64_t err_ts;
} MonitorShmTransceiveErrT;

const uint8_t MON_CMD_INVALID = 0;
const uint8_t MON_CMD_QRY_TRANS_STATUS = 1;
const uint8_t MON_CMD_QRY_TRANS_DELAY  = 2;
const uint8_t MON_CMD_QRY_EINC_ERR     = 3;

typedef struct {
    uint8_t cmd; //0 - init, 1 - req transceive status, 2 - req err status, 3 - req delay status
} MonitorShmCmdT;

typedef struct {
    MonitorShmCmdT monitor_cmd;
    MonitorShmTransceiveStatT  trans_stat_master_mcu[MON_SHM_NUM_CHANNEL * MON_SHM_NUM_MSG_PER_CHANNEL];
    MonitorShmTransceiveDelaySetT  delay_master_mcu;
    MonitorShmTransceiveDelaySetT  delay_slave_mcu;
    MonitorShmTransceiveErrT       err_stat[MON_SHM_LEN_ERR_LIST];
} MonitorShmT;

}
}

#endif
