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
 *  \author    Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
#ifndef MOCK_IEXECUTIONCLIENT_R1911_HPP_INCLUDED
#define MOCK_IEXECUTIONCLIENT_R1911_HPP_INCLUDED

#include "gmock/gmock.h"
#include "ara/exec/IExecutionClient.hpp"

namespace exm
{

namespace testing
{

class Mock_IExecutionClient_R1911 : public ::ara::exec::IExecutionClient
{
public:
    MOCK_CONST_METHOD1(ReportExecutionState, ::ara::core::Result<void>(ara::exec::ExecutionState state));
};

} // namespace testing

} // namespace exm

#endif
