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

#ifndef INC_EINC_TASK_H
#define INC_EINC_TASK_H

#include <chrono>
#include <mutex>
#include <thread>
#include <vector>
#include <functional>
#include <memory>

#include "ara/core/map.h"
#include "ara/com/types.h"

#include "einc_skeleton_impl.h"
#include "einc_log.h"

namespace wave3 {
namespace einc {

#ifdef _UT_
const int32_t TASK_LOOP_CNT = 2;
#else
const int32_t TASK_LOOP_CNT = 120;
#endif

/**
 * @brief EINC task
 * 
 * 1. Handshake with MCU
 * 2. Interfaces for sending aracom event IncData and IncStatus
 * 3. Cyclicly sending IncStatus
 */
class EincTask {
public:
    static EincTask* getInstance();
    void init();
    void start();
    void stop();
    int32_t sendEventIncData(uint8_t ch_id, uint8_t origin, 
                          const ara::core::String& channel, uint8_t msg_id, 
                          const uint8_t* msg_data, uint32_t size, int32_t status);
    void sendEventIncStatus(uint8_t ch_id);
    void sendEventIncStatusMasterMcuInd(uint8_t ch_id);
    static int32_t taskLoop(void* arg);
private:
    EincTask();
    ~EincTask()=default;
    EincTask(const EincTask&);
    EincTask& operator=(const EincTask&);

    static EincTask* _instance;
    static std::once_flag   _flag;
    bool _do_loop;

    ara::core::Map<uint8_t, std::shared_ptr<EincSkeletonImpl>>  _map_ch_id_skeleton;
};

}
}

#endif
