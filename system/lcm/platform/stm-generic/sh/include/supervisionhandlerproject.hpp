#ifndef BOSCH_VRTE_STM_SH_SUPERVISIONHANDLERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_SUPERVISIONHANDLERPROJECT_HPP_INCLUDED

#include "ara/phm/supervised_entities/se0_stm_main.h"
#include "ara/phm/supervised_entity.h"

#include "supervisionhandler.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace sh
{

class SupervisionHandlerProject : public SupervisionHandler
{
public:
    SupervisionHandlerProject(const std::chrono::milliseconds f_heartbeatPeriod,
        ara::phm::SupervisedEntity<ara::phm::supervised_entities::se0_stm_main::Checkpoints>& f_supervisedEntity);

    ~SupervisionHandlerProject() noexcept override;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(SupervisionHandlerProject);

    void reportAliveSupervisionHeartbeat() override;

protected:
    ara::phm::SupervisedEntity<ara::phm::supervised_entities::se0_stm_main::Checkpoints>& m_supervisedEntityStm;
};

}  // namespace sh
}  // namespace stm

#endif  // BOSCH_VRTE_STM_SH_SUPERVISIONHANDLERPROJECT_HPP_INCLUDED
