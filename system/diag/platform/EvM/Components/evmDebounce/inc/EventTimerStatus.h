#ifndef EVENT_TIMER_STATUS_H
#define EVENT_TIMER_STATUS_H

#include <chrono>
#include <map>
#include <semaphore.h>
#include <thread>
#include <mutex>
#include "EventStatus.h"

namespace Diag
{
namespace EvM
{

class EventTimerStatus : public EventStatus
{
private:
    std::atomic<EVENT_STATUS> mStatus;
public:
    EventTimerStatus();
    EVENT_STATUS getStatus() final;
    void setStatus(uint16_t event, EVENT_STATUS status, uint32_t limit, std::function<bool(EVENT_STATUS)> cbk) final;
    // @return
    // true - need new debounce action
    // false - keep previous debounce or is matured
    bool setStatusWithoutDebounce(uint16_t event, EVENT_STATUS status, std::function<bool(EVENT_STATUS)> cbk) final;
    void setStatusWithoutAction(EVENT_STATUS status) final;
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif  // EVENT_TIMER_STATUS_H
