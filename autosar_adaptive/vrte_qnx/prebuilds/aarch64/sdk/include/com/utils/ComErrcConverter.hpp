//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_UTILS_COMERRC_CONVERTER_HPP
#define COM_UTILS_COMERRC_CONVERTER_HPP

#include "ara/com/com_error_domain.h"
#include "pipc/ReturnCode.hpp"

namespace com
{
namespace utils
{
class ComErrcConverter final
{
public:
    // RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "The logic within each case is simple and does not contribute to a high complexity.", true_no_defect)
    static ::ara::com::ComErrc fromPipcReturnCode(::pipc::ReturnCode returnCode)
    {
        ::ara::com::ComErrc comErrc{::ara::com::ComErrc::kOk};

        switch (returnCode)
        {
        case ::pipc::ReturnCode::kOk:
            comErrc = ::ara::com::ComErrc::kOk;
            break;
        case ::pipc::ReturnCode::kQueueAlmostFull:
            comErrc = ::ara::com::ComErrc::kOk;
            break;
        case ::pipc::ReturnCode::kMaxSamplesReached:
            comErrc = ::ara::com::ComErrc::kSampleAllocationFailure;
            break;
        case ::pipc::ReturnCode::kServiceNotOffered:
            comErrc = ::ara::com::ComErrc::kServiceNotOffered;
            break;
        case ::pipc::ReturnCode::kGeneralError:
        case ::pipc::ReturnCode::kInvalidInput:
        case ::pipc::ReturnCode::kNotInitialized:
        case ::pipc::ReturnCode::kBusy:
        case ::pipc::ReturnCode::kPermissionDenied:
        case ::pipc::ReturnCode::kPermissionAlreadyAdded:
        case ::pipc::ReturnCode::kExists:
        case ::pipc::ReturnCode::kNotAvailable:
        case ::pipc::ReturnCode::kAlreadyInUse:
        case ::pipc::ReturnCode::kBadFileDescriptor:
        case ::pipc::ReturnCode::kNoSuchProcess:
        case ::pipc::ReturnCode::kNoSuchFileOrDirectory:
        case ::pipc::ReturnCode::kTooManyOpenFiles:
        case ::pipc::ReturnCode::kCallbackAlreadyRegistered:
        case ::pipc::ReturnCode::kSampleIdOutOfRange:
        case ::pipc::ReturnCode::kSequenceCounterMismatch:
        case ::pipc::ReturnCode::kLoanAlreadyReclaimed:
        case ::pipc::ReturnCode::kLoanStillHasDebitors:
        case ::pipc::ReturnCode::kOutOfMemory:
        case ::pipc::ReturnCode::kQueueEmpty:
        case ::pipc::ReturnCode::kQueueFull:
        case ::pipc::ReturnCode::kQueueStateCorrupt:
        case ::pipc::ReturnCode::kQueuePayloadCorrupt:
        case ::pipc::ReturnCode::kNetworkError:
        case ::pipc::ReturnCode::kTransportError:
        case ::pipc::ReturnCode::kPortInUse:
        case ::pipc::ReturnCode::kPortOutOfBounds:
        case ::pipc::ReturnCode::kSessionError:
        case ::pipc::ReturnCode::kNotConnected:
        case ::pipc::ReturnCode::kAppError:
        case ::pipc::ReturnCode::kInvalidSubscriptionMsg:
        case ::pipc::ReturnCode::kExecutorAlreadyRegistered:
        case ::pipc::ReturnCode::kNoExecutorRegistered:
        case ::pipc::ReturnCode::kSdInvalidInput:
        case ::pipc::ReturnCode::kSdIamGrantDenied:
        case ::pipc::ReturnCode::kSdRegistryFull:
        case ::pipc::ReturnCode::kSdAlreadyRegistered:
        case ::pipc::ReturnCode::kSdFailToAddPermission:
        case ::pipc::ReturnCode::kPermissionArrayOverflow:
        default:
            comErrc = ::ara::com::ComErrc::kCommunicationStackError;
            break;
        }

        return comErrc;
    }

    static ::ara::core::ErrorCode toErrorCode(::pipc::ReturnCode returnCode)
    {
        return ::ara::core::ErrorCode{fromPipcReturnCode(returnCode),
                                      static_cast<ara::com::ComErrorDomain::SupportDataType>(returnCode)};
    }
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_COMERRC_CONVERTER_HPP
