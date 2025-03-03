//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef _EXECUTIONCLIENTIMPL_HPP_INCLUDED
#define _EXECUTIONCLIENTIMPL_HPP_INCLUDED

#include "mocks/Mock_IExecutionClientExt.hpp"
#include <gmock/gmock.h>

namespace bosch
{
namespace vrte
{
namespace exm
{
class ExecutionClientExtMock : public Mock_IExecutionClientExt
{
public:
    /// @brief Destructor
    virtual ~ExecutionClientExtMock();

    /// @brief Constructor
    ExecutionClientExtMock();
private:
};
} /* namespace exm */
} /* namespace vrte */
} /* namespace bosch */
#endif
