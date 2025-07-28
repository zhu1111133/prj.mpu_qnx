//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/include/bosch/vrte/stm/fgm/mock_functiongroup.hpp
/// @brief     Mock for class "CFunctionGroup"
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_MOCK_FUNCTIONGROUP_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_MOCK_FUNCTIONGROUP_HPP_INCLUDED

#include "bosch/vrte/stm/fgm/functiongroup.hpp"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroup.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

class Mock_CFunctionGroup : public Mock_CIFunctionGroup
{
public:
    MOCK_METHOD5(mockConstructor,
                 void(const std::string&              f_name,
                      const std::string&              f_pluginName,
                      eh::CIEventHandler&             f_eh,
                      pluginmanager::CIPluginManager& f_pluginManager,
                      CIFunctionGroupManager&         f_fgm));
    MOCK_METHOD0(mockDestructor, void());
};

Mock_CFunctionGroup* g_mockCFunctionGroup = nullptr;

CREATE_MOCK_INSTANCE(Mock_CFunctionGroup, g_mockCFunctionGroup);

CFunctionGroup::CFunctionGroup(const std::string&              f_name,
                               const std::string&              f_pluginName,
                               eh::CIEventHandler&             f_eh,
                               pluginmanager::CIPluginManager& f_pluginManager,
                               CIFunctionGroupManager&         f_fgm)
    // Reference members have to be initialized, although we will never use them.
    : m_eh(f_eh)
    , m_pluginManager(f_pluginManager)
    , m_fgm(f_fgm)
{
    g_mockCFunctionGroup->mockConstructor(f_name, f_pluginName, f_eh, f_pluginManager, f_fgm);
}

CFunctionGroup::~CFunctionGroup()
{
    g_mockCFunctionGroup->mockDestructor();
}

void CFunctionGroup::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    g_mockCFunctionGroup->acceptEvent(f_event, f_data);
}

const std::string& CFunctionGroup::getName() const
{
    return g_mockCFunctionGroup->getName();
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_MOCK_FUNCTIONGROUP_HPP_INCLUDED
