#ifndef ITC_REPORTER_H
#define ITC_REPORTER_H
#include <thread>
#include <mutex>

#include "rb/diag/svi_soceventdata_proxy.h"
#include "esm/ErrorReporter.hpp"

namespace stm
{
namespace ecu
{

class ITCReporter : public ErrorReporter
{
public:
    void Init();    /*PRQA S 2135 */

    ITCReporter();
    ~ITCReporter() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
	}

    ITCReporter(const ITCReporter&) = delete;
    ITCReporter(const ITCReporter&&) = delete;
    ITCReporter& operator=(const ITCReporter&) = delete;
    ITCReporter& operator=(ITCReporter&&) = delete;

    void reportEcuModeSyncSuccess() override;
    void reportEcuModeMatched() override;   
    void reportEcuModeNotMatched() override;
    void reportEcuModeSyncFailed() override;
private:
    void setEventStatus(EventID_type eventId, EventStatus_type eventStatus);
    void setEventStatusLocked(EventID_type eventId, EventStatus_type eventStatus);

private:
    std::mutex _mtx{};
    EventStatus_type m_last_eventStatus{EventStatus_type::FAULT_STATUS_MAXVALUE};
    std::shared_ptr<rb::diag::proxy::Svi_SocEventDataProxy> m_SocEventData_Proxy{};
    struct CachedEvent
    {
        EventID_type id;
        EventStatus_type status;
    };
    std::vector<CachedEvent> _cached_events{};
};

}  // namespace eh
}  // namespace stm


#endif
