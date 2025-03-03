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
/// @file      Mock_IMutex.hpp
/// @brief     Interface Mock: Mock implementation which defines the Interface between Mutex <-> MutexGuard
/// @author    Yohan Pistor
//====================================================================================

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

} // namespace testing
} // namespace exm

#endif
