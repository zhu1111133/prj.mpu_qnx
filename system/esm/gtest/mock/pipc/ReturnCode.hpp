#ifndef PIPC_RETURNCODE_HPP
#define PIPC_RETURNCODE_HPP

#include <cstddef>
#include <cstdint>

namespace pipc
{
enum class ReturnCode : uint8_t
{
    // General errors
    kOk = 0,
    kGeneralError,
    kInvalidInput,
    kBusy,
    kPermissionDenied,
    kExists,
    kNotAvailable,
    kAlreadyInUse,
    kCallbackAlreadyRegistered,
    kMaxSamplesReached,
    kSampleIdOutOfRange,
    kSequenceCounterMismatch,
    kLoanAlreadyReclaimed,
    kLoanStillHasDebitors,
    kOutOfMemory,
    kQueueEmpty,
    kQueueFull,
    // PIMP errors
    kQueueStateCorrupt,
    kQueuePayloadCorrupt,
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
    static const char* strings[] = {"Ok",                        // 0
                                    "GeneralError",              // 1
                                    "InvalidInput",              // 2
                                    "Busy",                      // 3
                                    "PermissionDenied",          // 4
                                    "Exists",                    // 5
                                    "NotAvailable",              // 6
                                    "AlreadyInUse",              // 7
                                    "CallbackAlreadyRegistered", // 8
                                    "MaxSamplesReached",         // 9
                                    "SampleIdOutOfRange",        // 10
                                    "SequenceCounterMismatch",   // 11
                                    "LoanAlreadyReclaimed",      // 12
                                    "LoanStillHasDebitors",      // 13
                                    "OutOfMemory",               // 14
                                    "QueueEmpty",                // 15
                                    "QueueFull",                 // 16
                                    "QueueStateCorrupt",         // 17
                                    "QueuePayloadCorrupt",       // 18
                                    "NetworkError",              // 19
                                    "TransportError",            // 20
                                    "PortInUse",                 // 21
                                    "PortOutOfBounds",           // 22
                                    "SessionError",              // 23
                                    "NotConnected",              // 24
                                    "AppError",                  // 25
                                    "InvalidSubscriptionMsg",    // 26
                                    "ExecutorAlreadyRegistered", // 27
                                    "NoExecutorRegistered",      // 28
                                    "SdInvalidInput",            // 29
                                    "SdIamGrantDenied",          // 30
                                    "SdRegistryFull",            // 31
                                    "SdAlreadyRegistered",       // 32
                                    "SdFailToAddPermission",     // 33
                                    "UnknownCode"};

    constexpr size_t lastIdx = (sizeof(strings) / sizeof(const char*)) - 1U;
    size_t n = static_cast<size_t>(code);
    n                        = (n < lastIdx) ? n : lastIdx;

    return strings[n];
}

} // namespace pipc

#endif // PIPC_RETURNCODE_HPP
