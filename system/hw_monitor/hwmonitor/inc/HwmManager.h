#ifndef _HWMON_MANAGER_H_
#define _HWMON_MANAGER_H_ /*PRQA S 5003, 2519 EOF*/

#include <mutex>
#include <condition_variable>

#include "Object.h"

using namespace bosch::hwmonitor::common;

namespace bosch {
namespace hwmonitor {

namespace injection {
class FaultInjectionMgr;
}

class IMemoryMonitor;
class ICpuMonitor;

namespace main {

struct AppContext
{
    AppContext() : memThreshold(0),cpuThreshold(95)
    {}

    uint64_t memThreshold;
    uint64_t cpuThreshold;
};

class HWMonitorManager : public HWMObject
{
public:
    HWMonitorManager();
    virtual ~HWMonitorManager();

    bool init(const AppContext &cxt);
    void release();

    static HWMonitorManager * instance() {
        return _ins;    /*PRQA S 3854 EOF*/
    }

public:
    void exit();

    void exec();

protected:
    explicit HWMonitorManager(IMemoryMonitor *memMonitor,ICpuMonitor *cpuMonitor);

private:
    static HWMonitorManager *_ins;

    bool _stop;
    // std::condition_variable _cvMain;
    // std::mutex _mtxMain;

    IMemoryMonitor *_memMonitor;
    ICpuMonitor *_cpuMonitor;

#ifdef FAULT_INJECTION
    injection::FaultInjectionMgr *_injectionMgr;
#endif

    DISABLE_COPY(HWMonitorManager)
};


}
}
}
#endif // _HWMON_MANAGER_H_
