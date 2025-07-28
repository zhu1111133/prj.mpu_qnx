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
/// @file      Mock_IStateClientNotificator.hpp
/// @brief     Mock for the IStateClientNotificator class
/// @author    baetz
//====================================================================================

#ifndef _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED
#define _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED

#include "bosch/vrte/exm/IStateClientNotificator.hpp"
#include "gmock/gmock.h"
namespace exm
{

namespace testing
{

class Mock_IStateClientNotificator : public ::bosch::vrte::exm::IStateClientNotificator
{
public:
    MOCK_METHOD3(
            SetStatePartFinished, void(::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState));
    MOCK_METHOD2(SetStateFinished, void(::bosch::vrte::exm::StateClientResult result, uint32_t failedMessages));
    MOCK_METHOD3(
            GetStateFinished, void(::bosch::vrte::exm::StateClientResult result, const char* funcGroupState, uint32_t funcGroupStateSize));
    MOCK_METHOD3(
            GetExecutionErrorFinished, void(::bosch::vrte::exm::StateClientResult result, const char* process, uint32_t processNameSize));
};

} // namespace testing

} // namespace exm

#endif // _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED
