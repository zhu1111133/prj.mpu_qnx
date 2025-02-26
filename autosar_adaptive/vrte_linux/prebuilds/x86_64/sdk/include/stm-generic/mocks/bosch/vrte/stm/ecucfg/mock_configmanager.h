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
/// @file      tests/VRTE_UT/mocks/include/bosch/vrte/stm/ecucfg/mock_configmanager.h
/// @brief     Mock of STM class ecucfg::CIConfigManager
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_MOCK_CONFIGMANAGER_H_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_MOCK_CONFIGMANAGER_H_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"

#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{
namespace testing
{

class CMockConfigManager : public ecucfg::CIConfigManager
{
public:
    MOCK_CONST_METHOD0(getFGDataInfoList, const std::vector<ecucfg::FunctionGroupInfo>());
    MOCK_CONST_METHOD2(getFGDataInfo, bool(FunctionGroupInfo&, const std::string&));
    MOCK_CONST_METHOD3(getFGRecoveryAction, bool(std::string&, const uint32_t, const std::string&));
    MOCK_CONST_METHOD0(getNmConfig, std::shared_ptr<CNMConfig>());
    MOCK_METHOD0(reloadEcuCfg, bool());
    MOCK_CONST_METHOD4(getStmConfigParameter,
                       bool(std::string&, const std::string&, const std::string&, const std::string&));
    MOCK_CONST_METHOD2(getDuration, std::chrono::milliseconds(const std::string&, std::chrono::milliseconds));
};

}  // namespace testing
}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_MOCK_CONFIGMANAGER_H_INCLUDED
