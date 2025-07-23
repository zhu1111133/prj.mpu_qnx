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
 *  \brief     Interface Mock: REP <-> APL AppInstanceLauncher
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _MOCK_IAPPLICATIONERROR_HPP_INCLUDED
#define _MOCK_IAPPLICATIONERROR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/AppInstId.hpp"
#include "rep/IApplicationError.hpp"

namespace exm
{
namespace testing
{

/*! \class    IApplicationError
 *  \brief    Mock class which defines the Interface between the APL and the REP
 */
class Mock_IApplicationError : public rep::IApplicationError
{
    public:
        MOCK_METHOD3(report, void(const ApplicationError errortype, const AppInstId appid, const void* const errordata));

};

}
}

#endif
