#ifndef EVENT_COUNT_STATUS_H
#define EVENT_COUNT_STATUS_H

#include "EventStatus.h"

namespace Diag
{
namespace EvM
{

class EventCountStatus : public EventStatus
{
private:
    std::atomic<EVENT_STATUS> mStatus;
    std::atomic_uint32_t mCount;
public:
    EventCountStatus();
    EVENT_STATUS getStatus() final;
    void setStatus(uint16_t event, EVENT_STATUS status, uint32_t limit, std::function<bool(EVENT_STATUS)> cbk) final;
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif
