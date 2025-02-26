//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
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
    MOCK_METHOD3(SetState, ::bosch::vrte::exm::StateClientResult(const char* const funcGroup, const char* const funcGroupState, ::bosch::vrte::exm::IStateClientNotificator& notifier));

    MOCK_METHOD2(SetState, ::bosch::vrte::exm::StateClientResult(const TransitionRequests& request, ::bosch::vrte::exm::IStateClientNotificator& notifier));

    MOCK_METHOD4(GetState, ::bosch::vrte::exm::StateClientResult(const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier));

    MOCK_METHOD5(GetState, ::bosch::vrte::exm::StateClientResult(const char* const funcGroup, char* const funcGroupState, uint32_t funcGroupStateMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier, uint32_t timeout));

    MOCK_METHOD4(GetExecutionError, ::bosch::vrte::exm::StateClientResult(const char* const funcGroup, char* const process, uint32_t ProcessNameMaxSize, ::bosch::vrte::exm::IStateClientNotificator& notifier));

};

} // namespace testing

} // namespace exm

#endif // _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED
