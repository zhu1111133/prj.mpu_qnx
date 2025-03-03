/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#ifndef MOCK_THROW_H
#define MOCK_THROW_H

#include "ara/core/core_error_domain.h"

static bool is_mocked_terminate_called = false;

namespace ara {
namespace core {
template <typename ExceptionType>
void MockedThrowOrTerminate(ErrorCode errorCode) {
    (void)errorCode;
    is_mocked_terminate_called = true;
}
}  // namespace core
}  // namespace ara

#define ThrowOrTerminate MockedThrowOrTerminate

#endif /* MOCK_THROW_H */
