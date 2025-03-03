//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      Mock_ITimeoutNotificator.hpp
 *  \brief
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Daniel Unger
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef MOCK_ITIMEOUTNOTIFICATOR_HPP_INCLUDED
#define MOCK_ITIMEOUTNOTIFICATOR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/ITimeoutNotificator.hpp"

namespace exm
{
namespace testing
{

/*! \brief
 */
class Mock_ITimeoutNotificator : public utils::ITimeoutNotificator
{
public:
    MOCK_METHOD1(TimeoutNotification, void(void* userData));
};
}
}

#endif
