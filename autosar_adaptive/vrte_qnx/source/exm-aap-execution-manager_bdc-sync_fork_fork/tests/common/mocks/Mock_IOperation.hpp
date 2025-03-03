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
/// @file      Mock_IOperation.hpp
/// @brief     Interface Mock for IOperation
/// @author    Yohan Pistor
//====================================================================================

#ifndef _MOCK_IOPERATION_HPP_INCLUDED
#define _MOCK_IOPERATION_HPP_INCLUDED

#include "apl/IOperation.hpp"
#include "gmock/gmock.h"
#include <stdint.h>

namespace exm
{
namespace testing
{

/*! \brief Mock class for IOperation
 */
class Mock_IOperation : public apl::IOperation
{
public:
    /// @brief Get the Operation::Type.
    /// @return Type of the operation.
    MOCK_CONST_METHOD0(Get, IOperation::Type());

    /// @brief Initializes the operation. This should be called once only for each Operation
    /// objects.
    /// @param timeoutServer Reference to an object providing utils::ITimeoutServer.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    MOCK_METHOD1(Initialize, StdReturnType(utils::ITimeoutServer& timeoutServer));

    /// @brief Initiate an operation.
    /// @param op_type Type of the operation to initiate.
    /// @param notificator Where to notify when cancelled/Completed.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    MOCK_METHOD2(Initiate, StdReturnType(const IOperation::Type op_type, IAppInstanceLauncherNotificator* const notificator));

    /// @brief Re-Initiate an operation with the same notificator.
    /// @param op_type Type of the operation to initiate.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    MOCK_METHOD1(ReInitiate, StdReturnType(const IOperation::Type op_type));

    /// @brief Starts the timeout of an operation.
    /// @param time_ms Timeout value in ms.
    /// @param timeout_notificator Reference to a ITimeoutServer object.
    /// @param app_inst Pointer to the ApplicationInstance object for which we start the timeout.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    MOCK_METHOD3(
            StartTimeout,
            StdReturnType(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, apl::ApplicationInstance* app_inst));

    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    MOCK_METHOD2(Complete, StdReturnType(apl::Notifiers& notifiers, AppInstStatus status));

    /// @brief Cancel an operation.
    /// @param notifiers Where to store the cancel notification.
    /// @param skipCancelTimeout Skips the cancellation of the timeout. May be needed, if the
    /// operation was started but the timeout still not.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    MOCK_METHOD2(Cancel, StdReturnType(apl::Notifiers& notifiers, bool skipCancelTimeout));

    /// @brief Registers the timeout expiration. Shall be called, when a started timeout expires.
    MOCK_METHOD0(TimeoutExpired, void());

    MOCK_METHOD1(SetReportingFlag, void(const bool isReporting_));
};
} // namespace testing
} // namespace exm

#endif
