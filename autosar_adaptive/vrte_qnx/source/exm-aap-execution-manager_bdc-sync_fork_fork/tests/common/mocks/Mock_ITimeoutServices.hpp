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

/// @file       Mock_ITimeoutServices.hpp
/// @brief      Mock for ITimeoutServices
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#ifndef MOCKS_MOCK_ITIMEOUTSERVICES_HPP_INCLUDED
#define MOCKS_MOCK_ITIMEOUTSERVICES_HPP_INCLUDED

#include "gmock/gmock.h"
#include "utils/Timeout.hpp"

namespace exm
{
namespace testing
{

/*! \class    Mock_ITimeoutServices
 *  \brief    Mock for ITimeoutServices
 */
class Mock_ITimeoutServices : public utils::ITimeoutServices
{
public:
    /// @brief Locks the server so state changes in a Timeout object can be done safely.
    /// @return OK on success, an error code on failure.
    MOCK_METHOD0(Lock, StdReturnType());

    /// @brief Unlocks the server after a state change in a Timeout object are done.
    /// @return OK on success, an error code on failure.
    MOCK_METHOD0(Unlock, StdReturnType());

    /// @brief Interrupt the server, so it processes new inputs again.
    /// @return OK on success, an error code on failure.
    MOCK_METHOD0(InterruptServer, StdReturnType());
};

} // namespace testing
} // namespace exm
#endif
