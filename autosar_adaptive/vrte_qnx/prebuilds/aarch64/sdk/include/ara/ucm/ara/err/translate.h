//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/ara/err/translate.h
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

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace err {

::ara::ucm::UCMErrorErrc translate(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
TransferStart(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
TransferData(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
TransferExit(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
DeleteTransfer(const ucm::lib::err::Error& error) noexcept;
::ara::ucm::UCMErrorErrc
DeleteTransfer(ucm::lib::ara::ARATypes::ApplicationErrorsType error) noexcept;

::ara::ucm::UCMErrorErrc
ProcessSwPackage(const ucm::lib::err::Error& error) noexcept;
::ara::ucm::UCMErrorErrc
ProcessSwPackage(ucm::lib::ara::ARATypes::ApplicationErrorsType error) noexcept;

::ara::ucm::UCMErrorErrc
RevertProcessedSwPackages(const ucm::lib::err::Error& error) noexcept;
::ara::ucm::UCMErrorErrc RevertProcessedSwPackages(
    ucm::lib::ara::ARATypes::ApplicationErrorsType error) noexcept;

::ara::ucm::UCMErrorErrc
GetSwProcessProgress(const ucm::lib::err::Error& error) noexcept;
::ara::ucm::UCMErrorErrc GetSwProcessProgress(
    ucm::lib::ara::ARATypes::ApplicationErrorsType error) noexcept;

::ara::ucm::UCMErrorErrc Cancel(const ucm::lib::err::Error& error) noexcept;
::ara::ucm::UCMErrorErrc
Cancel(ucm::lib::ara::ARATypes::ApplicationErrorsType error) noexcept;

::ara::ucm::UCMErrorErrc Activate(const ucm::lib::err::Error& error) noexcept;
::ara::ucm::UCMErrorErrc
Activate(ucm::lib::ara::ARATypes::ApplicationErrorsType error) noexcept;

::ara::ucm::UCMErrorErrc Rollback(const ucm::lib::err::Error& error) noexcept;
::ara::ucm::UCMErrorErrc
Rollback(ucm::lib::ara::ARATypes::ApplicationErrorsType error) noexcept;

::ara::ucm::UCMErrorErrc Finish(const ucm::lib::err::Error& error) noexcept;
::ara::ucm::UCMErrorErrc
Finish(ucm::lib::ara::ARATypes::ApplicationErrorsType error) noexcept;

::ara::ucm::UCMErrorErrc GetHistory(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
GetSwClusterInfo(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
GetSwClusterChangeInfo(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
GetSwPackages(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
GetSwClusterDescription(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
StmStartUpdateSession(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
StmStopUpdateSession(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
StmRequestUpdateSession(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
StmPrepareUpdate(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
StmVerifyUpdate(const ucm::lib::err::Error& error) noexcept;

::ara::ucm::UCMErrorErrc
StmPrepareRollback(const ucm::lib::err::Error& error) noexcept;

}  // namespace err
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_ARA_ERR__TRANSLATE_H_
