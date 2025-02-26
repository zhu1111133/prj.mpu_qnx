//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/include/bosch/vrte/stm/eh/mock_externalinterface.h
/// @brief     Mock for eh::CIExternalInterface
/// @copyright Robert Bosch GmbH 2022-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_MOCK_EXTERNALINTERFACE_H_INCLUDED
#define BOSCH_VRTE_STM_EH_MOCK_EXTERNALINTERFACE_H_INCLUDED

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace testing
{

class CMockExternalInterface : public CIExternalInterface
{
public:
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const std::string&));
};

}  // namespace testing
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_MOCK_EXTERNALINTERFACE_H_INCLUDED
