//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/ara/err/translate/ucm/ara/err/translate.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_ARA_ERR__TRANSLATE_H_
#define UCMS_PLATFORM__UCM_ARA_ERR__TRANSLATE_H_

#include "ucm/lib/types.h"
#include "ucm/lib/err/error.h"

#include "ara/ucm/ucmerror_error_domain.hpp"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace err {

using UCode = ::ara::ucm::UCMErrorErrc;
using ACode = ucm::lib::ara::ARATypes::ApplicationErrorsType;

inline UCode translate(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode TransferStart(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode TransferData(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode TransferExit(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode DeleteTransfer(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode DeleteTransfer(ACode) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode ProcessSwPackage(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}
inline UCode ProcessSwPackage(ACode ) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode
RevertProcessedSwPackages(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode
RevertProcessedSwPackages(ACode) noexcept
{
    return mock::Sequence::pop<UCode >();
}

inline UCode
GetSwProcessProgress(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode
GetSwProcessProgress(ACode) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode Cancel(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode Cancel(ACode) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode Activate(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode Activate(ACode) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode Rollback(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode Rollback(ACode) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode Finish(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode Finish(ACode) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode GetHistory(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode GetSwClusterInfo(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode
GetSwClusterChangeInfo(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode GetSwPackages(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode
GetSwClusterDescription(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode
StmStartUpdateSession(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode
StmStopUpdateSession(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode
StmRequestUpdateSession(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode StmPrepareUpdate(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode StmVerifyUpdate(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

inline UCode StmPrepareRollback(const ucm::lib::err::Error&) noexcept
{
    return mock::Sequence::pop<UCode>();
}

}  // namespace err
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_ARA_ERR__TRANSLATE_H_
