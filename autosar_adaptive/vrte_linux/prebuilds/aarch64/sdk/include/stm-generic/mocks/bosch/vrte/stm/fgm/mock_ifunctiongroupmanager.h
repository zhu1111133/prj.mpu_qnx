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
/// @file      tests/VRTE_UT/mocks/include/bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.h
/// @brief     Mock class for CIFunctionGroupManager
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_MOCK_IFUNCTIONGROUPMANAGER_H_INCLUDED
#define BOSCH_VRTE_STM_FGM_MOCK_IFUNCTIONGROUPMANAGER_H_INCLUDED

#include "bosch/vrte/stm/fgm/ifunctiongroupmanager.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{
namespace testing
{

class CMockIFunctionGroupManager : public fgm::CIFunctionGroupManager
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
};

}  // namespace testing
}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_MOCK_IFUNCTIONGROUPMANAGER_H_INCLUDED
