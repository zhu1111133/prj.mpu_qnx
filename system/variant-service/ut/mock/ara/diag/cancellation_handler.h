//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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

namespace ara
{
namespace diag
{

/// @brief: Header for ara::diag::CancellationHandler class. It is only used to be able to construct a
/// CancellationHandler object and be used in EcuResetRequest UT

class CancellationHandler
{
public:
    CancellationHandler() = default;

    ~CancellationHandler() = default;

    bool IsCanceled()
    {
        // Always return true for testing purposes, no implementation at DIAG neither
        return true;
    }
};
}  // namespace diag
}  // namespace ara

#endif  // CANCELLATION_HANDLER_H_INCLUDED
