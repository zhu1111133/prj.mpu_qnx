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
/// @file      tests/VRTE_UT/mocks/include/bosch/vrte/stm/fgm/mock_ifunctiongroup.hpp
/// @brief     Mock for class "CIFunctionGroup"
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_MOCK_IFUNCTIONGROUP_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_MOCK_IFUNCTIONGROUP_HPP_INCLUDED

#include "bosch/vrte/stm/fgm/ifunctiongroup.hpp"
#include "bosch/vrte/stm/mock_base.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

/// @brief Mock class for CIFunctionGroup
///
/// The mock is NOT a subclass of CIFunctionGroup, because it is not passed to
/// a unit under test via dependency injection, but only used in the global
/// mock object (g_mockCIFunctionGroup).
///
/// In order to pass an object to another function or class, we use a delegate object
/// (CIFunctionGroupMockDelegate) which will forward all method calls to our global
/// mock object.
/// This is a required indirection, when we need to pass a mocked object as unique_ptr.
class Mock_CIFunctionGroup
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
    MOCK_METHOD1(setState, void(const std::string& f_state));
    MOCK_CONST_METHOD0(getName, const std::string&());
};

Mock_CIFunctionGroup* g_mockCIFunctionGroup = nullptr;

class CIFunctionGroupMockDelegate : public CIFunctionGroup
{
public:
    void acceptEvent(const uint64_t f_event, const std::string& f_data)
    {
        g_mockCIFunctionGroup->acceptEvent(f_event, f_data);
    }

    void setState(const std::string& f_state)
    {
        g_mockCIFunctionGroup->setState(f_state);
    }

    const std::string& getName() const
    {
        return g_mockCIFunctionGroup->getName();
    }
};

CREATE_MOCK_INSTANCE(Mock_CIFunctionGroup, g_mockCIFunctionGroup);

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_MOCK_IFUNCTIONGROUP_HPP_INCLUDED
