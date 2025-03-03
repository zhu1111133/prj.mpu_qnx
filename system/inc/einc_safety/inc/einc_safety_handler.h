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

#ifndef _EINC_SAFETY_HANDLER_H_
#define _EINC_SAFETY_HANDLER_H_ /*PRQA S 5003 ++*/

#include <map>
#include <vector>
#include <memory>

#include <chrono>
#include <thread>
#include <mutex>

namespace wave3 {
namespace einc {

const uint8_t COMM_MODE_ASYNC = 0;
const uint8_t COMM_MODE_SYNC  = 1;

//only report safety error if the error occurs up to 2 times
const uint32_t SAFETY_ERROR_REPORT_THRESHOLD = 2; 

typedef struct {
    uint8_t origin_node;
    uint8_t ch_id;
    uint8_t msg_id;
    uint32_t timeout; //unit ms
    bool monitored;
} CyclicMsgT;

class MonitorCyclicMsg {
public:
    explicit MonitorCyclicMsg(const CyclicMsgT& c_msg);
    ~MonitorCyclicMsg();
    void startMonitor();
    void stopMonitor();
    void resetLeftTime();
    void raiseTimeoutError(uint8_t node_id, uint8_t ch_id, uint8_t msg_id);
private:
    MonitorCyclicMsg(const MonitorCyclicMsg&);
    MonitorCyclicMsg& operator=(const MonitorCyclicMsg&);

    CyclicMsgT  _cyclicMsg;
    uint32_t  _left_time;
    int32_t   _expiry_max_times;
    bool _in_monitor;
};

class EincSafetyHandler {
public:
    static EincSafetyHandler* getInstance();
    void init();
    void start();
    void stop();
    void parseSafetyConfig();
    void insertSafetyDebounceMap(uint8_t node_id, uint8_t ch_id);
    void setupSafetyDebounceMap();
    bool errorExceedThreshold(uint32_t error_code);
    void raiseSafetyError(int32_t intl_err, uint8_t node_id, uint8_t ch_id, uint8_t comm_mode);
    uint32_t internalToSafetyErr(int32_t intl_err, uint8_t node_id, uint8_t ch_id, uint8_t comm_mode);
    void setRecvCyclicMsg(uint8_t origin, uint8_t ch_id, uint8_t msg_id);
private:
    EincSafetyHandler() = default;
    ~EincSafetyHandler() = default;

    EincSafetyHandler(const EincSafetyHandler&);
    EincSafetyHandler& operator=(const EincSafetyHandler&);

    static EincSafetyHandler* _instance;
    static std::once_flag   _flag;
    
    static std::vector<CyclicMsgT>  _vec_cyclic_msg_config;
    std::map<uint32_t, std::shared_ptr<MonitorCyclicMsg>>  _map_mon_cyclic_msg;

    std::map<uint32_t, uint32_t>  _map_safety_debounce;
};

}
}

#endif
