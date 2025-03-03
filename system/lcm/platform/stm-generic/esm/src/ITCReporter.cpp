#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "esm/ITCReporter.hpp"

namespace stm
{
namespace ecu
{

ITCReporter::ITCReporter()
    : ErrorReporter()
    , m_SocEventData_Proxy(nullptr)
{
}

void ITCReporter::Init()    /*PRQA S 2135*/
{
    const ara::com::InstanceIdentifier l_instance("1");
    // Declaration of find service handler as lambda
    auto l_handler = [this] (ara::com::ServiceHandleContainer<rb::diag::proxy::Svi_SocEventDataProxy::HandleType> f_container,  /*PRQA S 2008*/
                          ara::com::FindServiceHandle f_handle) -> void
    {
        // ignore not used f_handle parameter to avoid compiler warning
        std::ignore = f_handle;
        // iterate through the container, we only expect one "1" instance
        for (auto item : f_container) {
            // we only expect take the first instance
            const std::lock_guard<std::mutex> lock(_mtx);
            m_SocEventData_Proxy = std::make_shared<rb::diag::proxy::Svi_SocEventDataProxy>(item);
            for (auto& event : _cached_events) {
                setEventStatusLocked(event.id, event.status);
            }

            _cached_events.clear();
            break;
        }
    };

    LOG_DEBUG << "ITC reporter start find service";

    static_cast<void>(rb::diag::proxy::Svi_SocEventDataProxy::StartFindService(l_handler, l_instance));
}

void ITCReporter::setEventStatus(EventID_type eventId, EventStatus_type eventStatus)
{
    LOG_DEBUG;

    const std::lock_guard<std::mutex> lock(_mtx);
    if (m_SocEventData_Proxy != nullptr) {
        setEventStatusLocked(eventId, eventStatus);
    } else {
        _cached_events.push_back(CachedEvent{eventId, eventStatus});
    }
}

void ITCReporter::setEventStatusLocked(EventID_type eventId, EventStatus_type eventStatus)
{
    if (eventStatus != m_last_eventStatus) {
        m_last_eventStatus = eventStatus;
        static_cast<void>(m_SocEventData_Proxy->setEventStatus(eventId, eventStatus));
        LOG_INFO
            << "ITC status update, eventid: "
            << std::to_string(static_cast<uint16_t>(eventId))
            << " eventStatus:" << std::to_string(static_cast<uint8_t>(eventStatus));
    }
}

void ITCReporter::reportEcuModeNotMatched()
{
    LOG_DEBUG;
    //setEventStatus(EventID_type::FAULT_ECU_State_Not_Match, EventStatus_type::FAULT_STATUS_FAILED);
}

void ITCReporter::reportEcuModeSyncFailed()
{
    LOG_DEBUG;
    //setEventStatus(EventID_type::FAULT_ECU_State_Sync_Error, EventStatus_type::FAULT_STATUS_FAILED);
}

void ITCReporter::reportEcuModeSyncSuccess()
{
    LOG_DEBUG;
    //setEventStatus(EventID_type::FAULT_ECU_State_Sync_Error, EventStatus_type::FAULT_STATUS_PASSED);
}

void ITCReporter::reportEcuModeMatched()
{
    LOG_DEBUG;
    //setEventStatus(EventID_type::FAULT_ECU_State_Not_Match, EventStatus_type::FAULT_STATUS_PASSED);
}

}  // namespace pm
}  // namespace stm
