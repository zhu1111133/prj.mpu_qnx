/**
 * @swcomponent resource-monitor
 * @{
 * @file CpuMonitor.h
 * @brief This header file contains class and methods for performing the Actions when memory threshold is reached
 * @copyright (C) 2023 Robert Bosch GmbH.
 *            The reproduction, distribution and utilization of this file as
 *            well as the communication of its contents to others without express
 *            authorization is prohibited. Offenders will be held liable for the
 *            payment of damages. All rights reserved in the event of the grant
 *            of a patent, utility model or design.
 * @}
 */

#ifndef _HWMON_CPU_MONITOR_H_
#define _HWMON_CPU_MONITOR_H_ /*PRQA S 5003, 0204 , 4079, 1800 EOF*/

#include <string>
#include <pthread.h>
#include "Object.h"
#include "hwmonitor_diag_proxy.hpp"

namespace bosch {
namespace hwmonitor {

/**
 * Abstract class for CpuMonitor class to support unit testing using gtest framework
 *
 */
class ICpuMonitor
{
public:
    virtual ~ICpuMonitor() = default;
    virtual bool initialize(uint64_t threshold) = 0;
    virtual void release() = 0;
    virtual void actionHandlerThreadFunction() = 0;
};

struct CpuTimeInfo {
    std::string coreName;
    int64_t user;
    int64_t nice;
    int64_t system;
    int64_t idle;
    int64_t iowait;
    int64_t irq;
    int64_t softirq;
    int64_t steal;
    int64_t guest;
    int64_t guest_nice;
    int64_t totalTime;
};

/**
 * Implementation of CpuMonitor class
 *
 * CpuMonitor is responsible for performing action corresponding
 * to the threshold
 *
 */
class CpuMonitor: public common::HWMObject, public ICpuMonitor
{
public:
    CpuMonitor();
    ~CpuMonitor() override = default;
    bool initialize(uint64_t threshold) override;
    void release() override;
    void actionHandlerThreadFunction() override;
protected:
    static void * threadRun(void *);
    int32_t calculate_idle_load(const int32_t& calc_interval);
    int32_t get_idle_sutime(uint64_t* const ptime, const int32_t& core_num);
    int32_t get_idle_sutime(std::vector<CpuTimeInfo>& timeInfo, const int32_t& core_num);
private:
    bool _stop;
    int32_t _chid;
    int32_t _coid;
    uint64_t _threshold;
    pthread_t _actionHandlerThread;
    int32_t _timeCount;
    bool _reportEnable;
    bool _warnStatus;
    CommuClient _diag_proxy;
    int32_t _bootTimeWait;

    DISABLE_COPY(CpuMonitor)
};

}
}
#endif /* _HWMON_CPU_MONITOR_H_ */
