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
/// @file      Mock_IstateClient.hpp
/// @brief     Mock for the IStateClient class
/// @author    Arnaud Riess
//====================================================================================

#ifndef _MOCK_ISTATECLIENT_HPP_INCLUDED
#define _MOCK_ISTATECLIENT_HPP_INCLUDED

#include "bosch/vrte/exm/IStateClient.hpp"
#include "gmock/gmock.h"

namespace exm
{

namespace testing
{

class Mock_IStateClient : public ::bosch::vrte::exm::IStateClient
{
public:
    MOCK_METHOD3(
            SetState,
            ::bosch::vrte::exm::StateClientResult(
                    const char* const funcGroup, const char* const funcGroupState, ::bosch::vrte::exm::IStateClientNotificator& notifier));

    MOCK_METHOD2(
            SetState,
            ::bosch::vrte::exm::StateClientResult(
                    const TransitionRequests& request, ::bosch::vrte::exm::IStateClientNotificator& notifier));

    MOCK_METHOD4(
            GetState,
            ::bosch::vrte::exm::StateClientResult(
                    const char* const funcGroup,
                    char* const funcGroupState,
                    uint32_t funcGroupStateMaxSize,
                    ::bosch::vrte::exm::IStateClientNotificator& notifier));

    MOCK_METHOD5(
            GetState,
            ::bosch::vrte::exm::StateClientResult(
                    const char* const funcGroup,
                    char* const funcGroupState,
                    uint32_t funcGroupStateMaxSize,
                    ::bosch::vrte::exm::IStateClientNotificator& notifier,
                    uint32_t timeout));

    MOCK_METHOD4(
            GetExecutionError,
            ::bosch::vrte::exm::StateClientResult(
                    const char* const funcGroup,
                    char* const process,
                    uint32_t ProcessNameMaxSize,
                    ::bosch::vrte::exm::IStateClientNotificator& notifier), (noexcept));
};

} // namespace testing

} // namespace exm

#endif // _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED
