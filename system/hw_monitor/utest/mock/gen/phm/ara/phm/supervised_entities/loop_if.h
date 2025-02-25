//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright Robert Bosch GmbH 2021
// All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef ARA_PHM_SUPERVISED_ENTITIES_LOOP_IF_H
#define ARA_PHM_SUPERVISED_ENTITIES_LOOP_IF_H

#include <cstdint>


namespace ara
{
namespace phm
{
namespace supervised_entities
{

namespace loop_if
{

// Checkpoints for SupervisedEntity: loop_if
enum class Checkpoints : uint32_t
{
    SupervisionCheckpoint_Alive = 100U
};

} // namespace loop_if
} // namespace supervised_entities
} // namespace phm
} // namespace ara

#endif // ARA_PHM_SUPERVISED_ENTITIES_LOOP_IF_H


