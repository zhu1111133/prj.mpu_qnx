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
 *  \author    Avnish Kasbi
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
#ifndef MOCK_ISTATECLIENT_R2011_HPP_INCLUDED
#define MOCK_ISTATECLIENT_R2011_HPP_INCLUDED

#include "ara/exec/IStateClient.hpp"
#include "gmock/gmock.h"
#include "ara/core/promise.h"

namespace exm
{

namespace testing
{

class Mock_IStateClient_R2011 : public ::ara::exec::IStateClient
{
public:
    MOCK_CONST_METHOD1(SetState, ::ara::core::Future<void>(::ara::exec::FunctionGroupState const& state));
    MOCK_CONST_METHOD0(GetInitialMachineStateTransitionResult, ::ara::core::Future<void>());
    MOCK_CONST_METHOD1(GetExecutionError, ::ara::core::Result<ara::exec::ExecutionErrorEvent>(const ara::exec::FunctionGroup &functionGroup));

    /// @brief Method to return user specific error code
    /// @param[in] ErrorCode.
    ara::core::Future<void> ReturnErrorCode(ara::exec::ExecErrc ErrorCode)
    {
        ara::core::Promise<void> promise;
        promise.SetError(ErrorCode);
        return  promise.get_future();
    }

};

} // namespace testing

} // namespace exm

#endif
