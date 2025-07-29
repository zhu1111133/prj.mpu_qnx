//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Mock_ITimeoutServices.hpp
/// @brief      Mock for ITimeoutServices
/// @copyright  Robert Bosch GmbH  2019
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
