//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      StartupStateStarter.hpp
/// @brief     Mock of StartupStateStarter
/// @author    Cristian Filip
//====================================================================================
#ifndef STARTUPSTATESTARTER_HPP_
#define STARTUPSTATESTARTER_HPP_

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "fgm/IFuncGroup.hpp"
#include "fgm/IFuncGroupNotificator.hpp"
#include "rep/ICriticalError.hpp"
#include "utils/Expectations.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "utils/ITimeoutServer.hpp"
#include "apl/IAppInstPropertiesAccessor.hpp"

#include <memory>

namespace exm
{

namespace em
{

class StartupStateStarter;
extern std::unique_ptr<StartupStateStarter> g_mockStartupStateStarter;

class StartupStateStarter : public IFuncGroupNotificator, public utils::ITimeoutNotificator
{
public:
    MOCK_METHOD(
            StdReturnType, StartTransitionMock, (utils::ITimeoutServer&, fga::IFuncGroupUniqueIdTranslator&, IFuncGroup&, uint32_t), ());
    MOCK_METHOD(void, FuncGroupStateChangedMock, (const FuncGroupId, const FuncGroupStateId), ());
    MOCK_METHOD(void, FuncGroupStateChangedMock, (const FuncGroupId, const FuncGroupStateId, ::bosch::vrte::exm::StateClientResult&), ());
    MOCK_METHOD(void, TimeoutNotificationMock, (void*), ());
    MOCK_METHOD(StdReturnType, SetMachineFGStartupResultMock, (IFuncGroup&), (const));

    StartupStateStarter(utils::Expectations& waitForStartup, rep::ICriticalError& repRef, apl::IAppInstPropertiesAccessor& processAccessor)
    {
        (void)waitForStartup;
        (void)repRef;
        (void)processAccessor;
    };

    ~StartupStateStarter() override = default;

    StartupStateStarter(const StartupStateStarter& other) = delete;

    StartupStateStarter& operator=(const StartupStateStarter& other) = delete;

    StartupStateStarter(StartupStateStarter&&) = delete;
    StartupStateStarter& operator=(StartupStateStarter&&) = delete;

    StdReturnType
    StartTransition(utils::ITimeoutServer& timeServer, fga::IFuncGroupUniqueIdTranslator& translator, IFuncGroup& fgm, uint32_t timeoutMs)
    {
        return g_mockStartupStateStarter->StartTransitionMock(timeServer, translator, fgm, timeoutMs);
    }

    void FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state) override
    {
        return g_mockStartupStateStarter->FuncGroupStateChangedMock(group, state);
    }

    void FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state, ::bosch::vrte::exm::StateClientResult& cause) override
    {
        return g_mockStartupStateStarter->FuncGroupStateChangedMock(group, state, cause);
    }

    void TimeoutNotification(void* userData) override
    {
        return g_mockStartupStateStarter->TimeoutNotificationMock(userData);
    }

    StdReturnType SetMachineFGStartupResult(IFuncGroup& fgm) const
    {
        return g_mockStartupStateStarter->SetMachineFGStartupResultMock(fgm);
    }
};

} // namespace em
} // namespace exm

#endif // STARTUPSTATESTARTER_HPP_
