//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef SUPERVISED_ENTITY_EXAMPLE_HPP_INCLUDED
#define SUPERVISED_ENTITY_EXAMPLE_HPP_INCLUDED

#include "ara/phm/supervised_entity.h"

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

extern ara::core::StringView prototype0InstancePath;
extern ara::core::InstanceSpecifier prototype0Instance;

}  // namespace rootswcomponent
}  // namespace executable
namespace entity_0
{

// Checkpoints for SupervisedEntity: se0
enum class Checkpoints : uint32_t
{
    SE0_CP_Initial = 0U,
    SE0_CP_Final = 1U,
};

}  // namespace entity_0
}  // namespace supervised_entities
}  // namespace phm
}  // namespace ara
// End simulated auto generation

namespace example
{

class SupervisedEntityExample
{
public:
    SupervisedEntityExample(void);

    void doTask(void);

private:
    ara::phm::SupervisedEntity<ara::phm::supervised_entities::entity_0::Checkpoints> supervisedEntity;
};

}  // namespace example

#endif
