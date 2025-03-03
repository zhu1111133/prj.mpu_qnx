#ifndef EXM_PIPC_RETURN_CODE_HPP
#define EXM_PIPC_RETURN_CODE_HPP

#include <cstddef>
#include <cstdint>

namespace exmpipc
{
enum class ReturnCode : uint8_t
{
    // General errors
    kOk = 0,
    kGeneralError,
    kBusy,
    kPermissionDenied,
    kExists,
    kCallbackAlreadyRegistered,
    kMaxSamplesReached,
    kSampleIdOutOfRange,
    kSequenceCounterMismatch,
    kLoanAlreadyReclaimed,
    kLoanStillHasDebitors,
    kOutOfMemory,
    // Network layer errors
    kNetworkError,
    // Transport layer errors
    kTransportError,
    kPortInUse,
    kPortOutOfBounds,
    // Session layer errors
    kSessionError,
    kNotConnected,
    // App layer errors
    kAppError,
    kInvalidSubscriptionMsg,
    kExecutorAlreadyRegistered,
    kNoExecutorRegistered,
    /* Sd error codes */
    kSdInvalidInput,
    kSdIamGrantDenied,
    kSdRegistryFull,
    kSdAlreadyRegistered,
    kSdFailToAddPermission,
};

static inline const char* ToString(ReturnCode code)
{
    static const char* strings[] = { "Ok",                        // 0
                                     "GeneralError",              // 1
                                     "Busy",                      // 2
                                     "PermissionDenied",          // 3
                                     "Exists",                    // 4
                                     "CallbackAlreadyRegistered", // 5
                                     "MaxSamplesReached",         // 6
                                     "SampleIdOutOfRange",        // 7
                                     "SequenceCounterMismatch",   // 8
                                     "LoanAlreadyReclaimed",      // 9
                                     "LoanStillHasDebitors",      // 10
                                     "OutOfMemory",               // 11
                                     "NetworkError",              // 12
                                     "TransportError",            // 13
                                     "PortInUse",                 // 14
                                     "PortOutOfBounds",           // 15
                                     "SessionError",              // 16
                                     "NotConnected",              // 17
                                     "AppError",                  // 18
                                     "InvalidSubscriptionMsg",    // 19
                                     "ExecutorAlreadyRegistered", // 20
                                     "NoExecutorRegistered",      // 21
                                     "SdInvalidInput",            // 22
                                     "SdIamGrantDenied",          // 23
                                     "SdRegistryFull",            // 24
                                     "SdAlreadyRegistered",       // 25
                                     "SdFailToAddPermission",     // 26
                                     "UnknownCode" };             // 27

    constexpr size_t lastIdx = (sizeof(strings) / sizeof(const char*)) - 1U;
    size_t n = static_cast<size_t>(code);
    n = (n < lastIdx) ? n : lastIdx;

    return strings[n];
}

} // namespace exmpipc

#endif // PIPC_RETURN_CODE_HPP
