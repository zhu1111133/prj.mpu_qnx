//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/phm/supervised_entities/se0_stm_main.h
/// @brief     Stub implementation of Checkpoints class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=======================================================================================================================================================

#ifndef ARA_PHM_SUPERVISED_ENTITIES_SE0_STM_MAIN_H_
#define ARA_PHM_SUPERVISED_ENTITIES_SE0_STM_MAIN_H_

#include <cstdint>

namespace ara
{
namespace phm
{
namespace supervised_entities
{

namespace se0_stm_main
{

// Checkpoints for SupervisedEntity: se0_stm_main
enum class Checkpoints : uint32_t
{
    se0_stm_main_start = 1U,
    se0_stm_main_final = 2U,
    alive              = 3U
};

}  // namespace se0_stm_main
}  // namespace supervised_entities
}  // namespace phm
}  // namespace ara

#endif  // ARA_PHM_SUPERVISED_ENTITIES_SE0_STM_MAIN_H_
