#ifndef _HWMON_FAULT_INJECTION_H_
#define _HWMON_FAULT_INJECTION_H_/*PRQA S 5003, 2519, 2512, 0204, 2521 EOF*/
#include <list>
#include <memory>
#include <pthread.h>
#include "Object.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace testinject {
namespace proxy {
class SWTestInjectProxy;
} // namespace proxy
} // namespace testinject
} // namespace wave3
} // namespace bosch
} // namespace com
using namespace com::bosch::wave3::testinject::proxy;

namespace bosch {
namespace hwmonitor {
namespace injection {
class FaultInjection;

class FaultInjectionMgr : public common::HWMObject
{
enum class ESubscriberStates : uint8_t
{
    SM_WAIT_FOR_SERVICE = 0u,
    SM_SERVICE_FOUND,
    SM_SERVICE_NOT_SUBSCRIBED,
    SM_SERVICE_SUBSCRIBING,
    SM_SERVICE_POLL_SAMPLES_AND_PROCESS,
    SM_EXIT,
    SM_INVALID
};
public:

    FaultInjectionMgr(); /*PRQA S 1800 EOF*/
    ~FaultInjectionMgr() override = default;

    bool initialize();
    void release();

    bool start();
    void stop();


protected:
    static void *runThr(void *);

    void run();

    void receiveHandler();

    uint8_t handleEvent(uint8_t eventId, uint32_t idx);

private:
    bool _stop;
    pthread_t _thread;
    ESubscriberStates _state;
    ESubscriberStates _preState = ESubscriberStates::SM_INVALID;
    std::shared_ptr<SWTestInjectProxy> _proxy;

    std::list<FaultInjection*> _injections;

    DISABLE_COPY(FaultInjectionMgr)
};

} // namespace injection
} // namespace hwmonitor
} // namespace bosch

#endif //_HWMON_FAULT_INJECTION_H_
