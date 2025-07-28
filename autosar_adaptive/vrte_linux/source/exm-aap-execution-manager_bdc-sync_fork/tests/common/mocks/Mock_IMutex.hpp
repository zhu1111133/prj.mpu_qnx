//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      Mock_IMutex.hpp
 *  \brief     Interface Mock: Mock implementation which defines the Interface between Mutex <-> MutexGuard
 *  \copyright Robert Bosch GmbH  2019
 *  \author    Yohan Pistor
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _MOCK_IMUTEX_HPP_INCLUDED
#define _MOCK_IMUTEX_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/IMutex.hpp"

namespace exm
{
namespace testing
{

/*! \brief Mock class which defines the Interface between Mutex <-> MutexGuard
 */
class Mock_IMutex : public utils::IMutex
{
    public:
         /*! Lock
         *
         * \return  StdReturnType
         * \retval  OK              OK
         * \retval  GENERAL_ERROR   Error occurred
         */
        MOCK_METHOD0(Lock, StdReturnType());

        /*! TryLock
        *
        * \return  StdReturnType
        * \retval  OK              OK
        * \retval  GENERAL_ERROR   Error occurred
        */
       MOCK_METHOD0(TryLock, StdReturnType());


         /*! Unlock
         *
         * \return  StdReturnType
         * \retval  OK              OK
         * \retval  GENERAL_ERROR   Error occurred
         */
        MOCK_METHOD0(Unlock, StdReturnType());
};

}
}

#endif
