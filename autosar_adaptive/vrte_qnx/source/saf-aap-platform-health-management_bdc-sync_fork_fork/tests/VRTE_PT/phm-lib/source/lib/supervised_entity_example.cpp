//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "supervised_entity_example.hpp"

#include <unistd.h>

// The following part is typically auto generated this example is *.cpp API demonstration only.
namespace ara
{
namespace phm
{
namespace supervised_entities
{
namespace executable
{
namespace rootswcomponent
{
ara::core::StringView prototype0InstancePath("Executable/RootSwComponent/Prototype0");
ara::core::InstanceSpecifier prototype0Instance = ara::core::InstanceSpecifier::Create(prototype0InstancePath).Value();

}  // namespace rootswcomponent
}  // namespace executable
}  // namespace supervised_entities
}  // namespace phm
}  // namespace ara
// End simulated auto generation

namespace example
{

SupervisedEntityExample::SupervisedEntityExample(void) :
    supervisedEntity(ara::phm::supervised_entities::executable::rootswcomponent::prototype0Instance)
{
}

void SupervisedEntityExample::doTask(void)
{
    /// @note ReportCheckpoint is NOT thread safe if required e.g. std::lock_guard must be added.
    supervisedEntity.ReportCheckpoint(ara::phm::supervised_entities::entity_0::Checkpoints::SE0_CP_Initial);
    sleep(1);
    supervisedEntity.ReportCheckpoint(ara::phm::supervised_entities::entity_0::Checkpoints::SE0_CP_Final);
}

}  // namespace example
