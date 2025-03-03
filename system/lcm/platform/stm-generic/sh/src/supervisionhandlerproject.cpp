#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "supervisionhandlerproject.hpp"

namespace stm
{
namespace sh
{
SupervisionHandlerProject::SupervisionHandlerProject(
    const std::chrono::milliseconds f_heartbeatPeriod,
    ara::phm::SupervisedEntity<ara::phm::supervised_entities::se0_stm_main::Checkpoints>& f_supervisedEntity)
    : SupervisionHandler(EventId::EventSuperVision,f_heartbeatPeriod)
    , m_supervisedEntityStm(f_supervisedEntity)

{
    LOG_INFO << "Using heartbeat period of " << f_heartbeatPeriod.count() << "ms";
}

SupervisionHandlerProject::~SupervisionHandlerProject() noexcept
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void SupervisionHandlerProject::reportAliveSupervisionHeartbeat()
{
    //LOG_DEBUG;

    m_supervisedEntityStm.ReportCheckpoint(ara::phm::supervised_entities::se0_stm_main::Checkpoints::alive);
}

}  // namespace sh
}  // namespace stm

