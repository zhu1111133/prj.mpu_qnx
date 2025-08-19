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
 *  \author    baetz
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
#ifndef _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED
#define _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED

#include "bosch/vrte/exm/IStateClientNotificator.hpp"
#include "gmock/gmock.h"
namespace exm {

namespace testing {

class Mock_IStateClientNotificator : public ::bosch::vrte::exm::IStateClientNotificator {
public:
    MOCK_METHOD3(SetStatePartFinished, void(::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState));
    MOCK_METHOD2(SetStateFinished, void(::bosch::vrte::exm::StateClientResult result, uint32_t failedMessages));
    MOCK_METHOD3(GetStateFinished, void(::bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState, uint32_t funcGroupStateSize));
    MOCK_METHOD3(GetExecutionErrorFinished, void(::bosch::vrte::exm::StateClientResult result, const char* process, uint32_t processNameSize));

};

}  // namespace testing

}  // namespace exm

#endif // _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED
