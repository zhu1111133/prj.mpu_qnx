//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/diag/cancellation_handler.h
/// @brief     Header for ara::diag::CancellationHandler class
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef CANCELLATION_HANDLER_H_INCLUDED
#define CANCELLATION_HANDLER_H_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

namespace ara
{
namespace diag
{

// new aproach for cancellation does not work for old existing test
// this define will be deleted if these test are also fixed
#ifdef MOCKCANCELATION_NEW_APPROACH

class MockCancellationHandler
{
public:
    MOCK_CONST_METHOD0(IsCanceled, bool());
};

static MockCancellationHandler* g_MockCancellationHandlerPtr = nullptr;

CREATE_MOCK_INSTANCE(MockCancellationHandler, g_MockCancellationHandlerPtr);

#endif

/// @brief: Header for ara::diag::CancellationHandler class. It is only used to be able to construct a
/// CancellationHandler object and be used in EcuResetRequest UT

class CancellationHandler
{
public:
    CancellationHandler() = default;

    ~CancellationHandler() = default;

    bool IsCanceled() const
    {
#ifdef MOCKCANCELATION_NEW_APPROACH
        return g_MockCancellationHandlerPtr->IsCanceled();
#else
        return true;
#endif
    }
};
}  // namespace diag
}  // namespace ara

#endif  // CANCELLATION_HANDLER_H_INCLUDED
