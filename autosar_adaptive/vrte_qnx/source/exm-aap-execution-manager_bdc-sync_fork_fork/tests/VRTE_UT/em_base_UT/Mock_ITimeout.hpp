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
/// @file      Mock_ITimeout.hpp
/// @brief     Interface Mock: Mock implementation which defines the Interface between Timeout <-> APL AppInstanceLauncher
/// @author    Arnaud Riess
//====================================================================================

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
        // Consume unused parameters
        static_cast<void>(timeoutMs);
        static_cast<void>(notification);
        static_cast<void>(userData);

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
    MOCK_METHOD3(Start, StdReturnType(uint32_t timeoutMs, utils::ITimeoutNotificator& notificator, void* userData));

    /*! Cancel
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD0(Cancel, StdReturnType());
};

} // namespace testing
} // namespace exm

#endif
