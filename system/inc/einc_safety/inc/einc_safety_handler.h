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

constexpr uint8_t COMM_MODE_ASYNC = 0;
constexpr uint8_t COMM_MODE_SYNC  = 1;

//only report safety error if the error occurs up to 2 times
constexpr uint32_t SAFETY_ERROR_REPORT_THRESHOLD = 2;

class EincSafetyHandler {
public:
    static EincSafetyHandler* getInstance();
    void init();
    void start();
    void stop();
    void insertSafetyDebounceMap(uint8_t node_id, uint8_t ch_id);
    void setupSafetyDebounceMap();
    bool errorExceedThreshold(uint32_t error_code);
    void raiseSafetyError(int32_t intl_err, uint8_t node_id, uint8_t ch_id);
    uint32_t internalToSafetyErr(int32_t intl_err, uint8_t node_id, uint8_t ch_id);
    void setRecvCyclicMsg(uint8_t origin, uint8_t ch_id, uint8_t msg_id);
private:
    EincSafetyHandler() = default;
    ~EincSafetyHandler() = default;

    EincSafetyHandler(const EincSafetyHandler&);
    /*Modify for qacpp-6.2.0:2051*/
    EincSafetyHandler& operator=(const EincSafetyHandler&)&;

    static EincSafetyHandler* _instance;
    static std::once_flag   _flag;

    std::map<uint32_t, uint32_t>  _map_safety_debounce;
};

}
}

#endif
