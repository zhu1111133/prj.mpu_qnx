//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef MOCK_ARA_PHM_SUPERVISED_ENTITY_H_
#define MOCK_ARA_PHM_SUPERVISED_ENTITY_H_

#include "ara/phm/supervised_entity.h"
#include "ara/phm/supervised_entities/se_alive_supervision_exm.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
namespace phm
{

class MockSupervisedEntity : public ara::phm::SupervisedEntity<ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints>
{
public:
    using ara::phm::SupervisedEntity<ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints>::SupervisedEntity;
        MOCK_METHOD1(ReportCheckpoint, void(ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints checkpointId));
};

static std::unique_ptr<ara::phm::MockSupervisedEntity> s_mockSupervisedEntity_p{};
static bool s_runtime_error_flg = false;
static bool s_bad_alloc_flg = false;

template <>
void ara::phm::SupervisedEntity<ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints>::ReportCheckpoint(ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints checkpointId) const noexcept
{
    return s_mockSupervisedEntity_p->ReportCheckpoint(checkpointId);
}

template <>
ara::phm::SupervisedEntity<ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints>::SupervisedEntity(const ara::core::InstanceSpecifier& instance) noexcept(false)
{
        (void)instance;
        if(s_runtime_error_flg)
        {
            throw std::runtime_error("Could not find Supervised Entity instance specifier in the configuration file");
        }
        if(s_bad_alloc_flg)
        {
            throw std::bad_alloc{};
        }
}

}  // namespace phm
}  // namespace ara
#endif
