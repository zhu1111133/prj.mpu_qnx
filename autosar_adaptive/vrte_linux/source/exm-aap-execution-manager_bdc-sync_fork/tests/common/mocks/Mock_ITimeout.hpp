//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      Mock_ITimeout.hpp
 *  \brief     Interface Mock: Mock implementation which defines the Interface between Timeout <-> APL AppInstanceLauncher
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _MOCK_ITIMEOUT_HPP_INCLUDED
#define _MOCK_ITIMEOUT_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/ITimeout.hpp"

namespace exm
{
namespace testing
{

/*! \class    Fake_ITimeout
 *  \brief    A fake class which implements an ITimeout just enough to enable testing.
 */
class Fake_ITimeout : public exm::utils::ITimeout
{
    exm::StdReturnType Start(uint32_t timeoutMs, exm::utils::ITimeoutNotificator& notification, void* userData) override
    {
        return exm::StdReturnType::OK;
    };

    exm::StdReturnType Cancel() override
    {
        return exm::StdReturnType::OK;
    };
};

/*! \brief Mock class which defines the Interface between Timeout <-> APL AppInstanceLauncher
 */
class Mock_ITimeout : public utils::ITimeout
{
    public:
        /*! Start
         *
         * \param[in]  timeoutMs              Timeout in ms
         * \param[in]  notificator            Timout notificator
         * \param[in]  userData               Pointer to userdata
         *
         * \return  StdReturnType

         * \retval  OK              OK
         * \retval  GENERAL_ERROR   Error occurred
         */
        MOCK_METHOD3(Start, StdReturnType( uint32_t timeoutMs, utils::ITimeoutNotificator &notificator, void* userData));

         /*! Cancel
         *
         * \return  StdReturnType
         * \retval  OK              OK
         * \retval  GENERAL_ERROR   Error occurred
         */
        MOCK_METHOD0(Cancel, StdReturnType());
};

}
}

#endif
