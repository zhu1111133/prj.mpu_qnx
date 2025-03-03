//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/eh/mock_ieventhandler.hpp
/// @brief     Mock for class "CIEventHandler"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_IEVENTHANDLER_HPP_INCLUDED
#define MOCK_IEVENTHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/types.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
class Mock_CIEventHandler
{
public:
    MOCK_METHOD3(intRegisterAtEventHandler, EStdReturnType(CIExternalInterface&, const String&, bool));
    MOCK_METHOD3(intRemoveClientAtEventHandler, EStdReturnType(CIExternalInterface&, const String&, bool));
    MOCK_METHOD3(registerClient, void(CIEventAcceptor*, const String&, bool));
    MOCK_METHOD1(registerClient, void(sh::CISupervisionHandler*));
    MOCK_METHOD2(getEventInfo, String(const uint64_t, const String&));
    MOCK_METHOD2(acceptEvent, void(const uint64_t, const String&));
};

Mock_CIEventHandler* g_mockCIEventHandler = nullptr;
CREATE_MOCK_INSTANCE(Mock_CIEventHandler, g_mockCIEventHandler);

class CIEventHandlerMockDelegate : public CIEventHandler
{
public:
    CIEventHandlerMockDelegate() {}
    EStdReturnType intRegisterAtEventHandler(CIExternalInterface& ehClient, const String& f_name, bool f_isSupervised)
    {
        return g_mockCIEventHandler->intRegisterAtEventHandler(ehClient, f_name, f_isSupervised);
    }

    EStdReturnType
    intRemoveClientAtEventHandler(CIExternalInterface& ehClient, const String& f_name, bool f_isSupervised) override
    {
        return g_mockCIEventHandler->intRemoveClientAtEventHandler(ehClient, f_name, f_isSupervised);
    }

    void registerClient(CIEventAcceptor* f_eventAcceptor, const String& f_name, bool f_isSupervised) override
    {
        g_mockCIEventHandler->registerClient(f_eventAcceptor, f_name, f_isSupervised);
    }

    void registerClient(sh::CISupervisionHandler* f_ish) override
    {
        g_mockCIEventHandler->registerClient(f_ish);
    }

    String getEventInfo(const uint64_t f_event, const String& f_data) override
    {
        return g_mockCIEventHandler->getEventInfo(f_event, f_data);
    }

    void acceptEvent(const uint64_t f_event, const String& f_data) override
    {
        g_mockCIEventHandler->acceptEvent(f_event, f_data);
    }
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_IEVENTHANDLER_HPP_INCLUDED
