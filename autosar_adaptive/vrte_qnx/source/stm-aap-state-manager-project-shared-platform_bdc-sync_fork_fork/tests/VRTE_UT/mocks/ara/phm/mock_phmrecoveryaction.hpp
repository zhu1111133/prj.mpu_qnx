//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/phm/mock_phmrecoveryaction.hpp
/// @brief     Header for ara::phm::RecoveryAction class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PHMRECOVERYACTION_HPP_INCLUDED
#define MOCK_PHMRECOVERYACTION_HPP_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace ara
{
namespace phm
{

RecoveryAction::RecoveryAction(ara::core::InstanceSpecifier const&) {}

}  // namespace phm
}  // namespace ara

#endif  // MOCK_PHMRECOVERYACTION_HPP_INCLUDED
