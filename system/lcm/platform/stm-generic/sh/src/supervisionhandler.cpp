#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "supervisionhandler.hpp"

namespace stm
{
namespace sh
{

SupervisionHandler::SupervisionHandler(EventId event_id, std::chrono::milliseconds f_heartbeatTimeoutMs)
    : ISupervisionHandler()
    , m_alivesupervison(event_id, *this, f_heartbeatTimeoutMs)
{
    LOG_DEBUG;
}

void SupervisionHandler::Stop() const/*PRQA S 4211*/
{
    m_alivesupervison.stopHeartbeatTimer();
}

void SupervisionHandler::DeInit()
{
    m_alivesupervison.DeInit();
}

void SupervisionHandler::handleEvent(uint64_t f_event, const std::string& f_data)
{
    m_alivesupervison.handleEvent(f_event, f_data);
}

void SupervisionHandler::Run()
{
    LOG_DEBUG;
     //Start the periodic heartbeat timer by sending the expiration event for the initial kick
    m_alivesupervison.handleEvent(HEARTBEAT_TIMER_EXPIRED,"");
}

}  // namespace sh
}  // namespace stm
