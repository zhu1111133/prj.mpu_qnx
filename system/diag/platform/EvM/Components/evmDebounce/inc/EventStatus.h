#ifndef EVENT_STATUS_H
#define EVENT_STATUS_H

#include "TimerTaskThread.h"
#include <atomic>
#include <functional>
#include "DiagType.h"

namespace Diag
{
namespace EvM
{

enum class EVENT_STATUS : uint8_t
{
    PASSED = 0,
    FAILED,
    PREPASSED,
    PREFAILED,
    INVALID
};
using NotifyMatureEvent = std::function<bool(uint16_t event, EVENT_STATUS status)>;
bool isStatusMature(EVENT_STATUS status);


class EventStatus
{
private:
    std::atomic<EVENT_STATUS> mMatureStatus;
protected:
    EventStatus();
    virtual ~EventStatus() = default;
public:
    void setMatureStatus(EVENT_STATUS status, std::function<bool(EVENT_STATUS)> cbk);
    virtual EVENT_STATUS getStatus() = 0;
    virtual void setStatus(uint16_t event, EVENT_STATUS status, uint32_t limit, std::function<bool(EVENT_STATUS)> cbk) = 0;
    // @return
    // true - need new debounce action
    // false - keep previous debounce or is matured
    virtual bool setStatusWithoutDebounce(uint16_t event, EVENT_STATUS status, std::function<bool(EVENT_STATUS)> cbk);
    virtual void setStatusWithoutAction(EVENT_STATUS status);
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif   // EVENT_STATUS_H
