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
 *  \brief     Interface Mock: REP <-> Any other component
 *  \copyright Robert Bosch GmbH  2018
 *  \author    baetz
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _MOCK_ICRITICALERROR_HPP_INCLUDED
#define _MOCK_ICRITICALERROR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "rep/ICriticalError.hpp"

namespace exm
{
namespace testing
{

/*! \class    Mock_ICriticalError
 *  \brief    Mock class which defines the Interface between the APL and the REP
 */
class Mock_ICriticalError : public rep::ICriticalError
{
public:
    /**
     * \brief Report critical error mock.
     *
     * \param[in]   errortype       Type of error as defined in ICriticalError.
     *
     * \return void
     */
    MOCK_METHOD1(report, void(const CriticalError errortype));

};

}
}

#endif
