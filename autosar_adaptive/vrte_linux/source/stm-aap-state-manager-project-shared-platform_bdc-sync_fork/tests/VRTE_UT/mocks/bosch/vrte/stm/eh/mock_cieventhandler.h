//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_CIEVENTHANDLER_H_INCLUDED
#define MOCK_CIEVENTHANDLER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/types.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @brief: Mock implementation of eh::CIEventHandler
class MockCIEventHandler
{
public:
    MOCK_METHOD2(getEventInfo, std::string(const uint64_t, const std::string&));
    MOCK_METHOD2(acceptEvent, void(const uint64_t, const std::string&));
    MOCK_METHOD3(intRemoveClientAtEventHandler,
                 bosch::vrte::stm::EStdReturnType(CIExternalInterface&, const std::string&, bool));
};

MockCIEventHandler* mockCIEventHandlerPtr = nullptr;

class StubCIEventHandler : public CIEventHandler
{
    bosch::vrte::stm::EStdReturnType intRegisterAtEventHandler(CIExternalInterface& /*ehClient*/,
                                                               const std::string& /*f_name*/,
                                                               bool /*f_isSupervised*/) override
    {
        return bosch::vrte::stm::EStdReturnType::OK;
    }
    void registerClient(bosch::vrte::stm::CIEventAcceptor* /*f_eventAcceptor*/,
                        const std::string& /*f_name*/,
                        bool /*f_isSupervised*/) override
    {
    }
    void        registerClient(bosch::vrte::stm::sh::CISupervisionHandler* /*f_ish*/) override {}
    std::string getEventInfo(const uint64_t f_event, const std::string& f_data = std::string())
    {
        return mockCIEventHandlerPtr->getEventInfo(f_event, f_data);
    }
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override
    {
        return mockCIEventHandlerPtr->acceptEvent(f_event, f_data);
    }
    bosch::vrte::stm::EStdReturnType intRemoveClientAtEventHandler(CIExternalInterface& ehClient,
                                                                   const std::string&   f_name,
                                                                   bool                 f_isSupervised) override
    {
        return mockCIEventHandlerPtr->intRemoveClientAtEventHandler(ehClient, f_name, f_isSupervised);
    }
};

CREATE_MOCK_INSTANCE(MockCIEventHandler, mockCIEventHandlerPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_CIEVENTHANDLER_H_INCLUDED
