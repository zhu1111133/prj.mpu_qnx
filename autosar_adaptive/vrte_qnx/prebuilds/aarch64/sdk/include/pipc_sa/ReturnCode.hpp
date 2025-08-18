//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_RETURNCODE_HPP
#define PIPC_SA_RETURNCODE_HPP

#include <cstddef>
#include <cstdint>

namespace pipc_sa
{
enum class ReturnCode : uint8_t
{
    // General errors
    kOk = 0,
    kGeneralError,
    kNotInitialized,
    kInvalidInput,
    kBusy,
    kPermissionDenied,
    kPermissionAlreadyAdded,
    kExists,
    kNotAvailable,
    kAlreadyInUse,
    kBadFileDescriptor,
    kNoSuchProcess,
    kNoSuchFileOrDirectory,
    kTooManyOpenFiles,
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
    kQueueAlmostFull,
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
    kServiceNotOffered,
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
    /* Permissions array is full */
    kPermissionArrayOverflow,
};

static inline const char* ToString(ReturnCode code)
{
    static const char* strings[] = {"Ok",                        // 0
                                    "GeneralError",              // 1
                                    "NotInitialized",            // 2
                                    "InvalidInput",              // 3
                                    "Busy",                      // 4
                                    "PermissionDenied",          // 5
                                    "PermissionAlreadyAdded",    // 6
                                    "Exists",                    // 7
                                    "NotAvailable",              // 8
                                    "AlreadyInUse",              // 9
                                    "BadFileDescriptor",         // 10
                                    "NoSuchProcess",             // 11
                                    "NoSuchFileOrDirectory",     // 12
                                    "TooManyOpenFiles",          // 13
                                    "CallbackAlreadyRegistered", // 14
                                    "MaxSamplesReached",         // 15
                                    "SampleIdOutOfRange",        // 16
                                    "SequenceCounterMismatch",   // 17
                                    "LoanAlreadyReclaimed",      // 18
                                    "LoanStillHasDebitors",      // 19
                                    "OutOfMemory",               // 20
                                    "QueueEmpty",                // 21
                                    "QueueFull",                 // 22
                                    "QueueAlmostFull",           // 23
                                    "QueueStateCorrupt",         // 24
                                    "QueuePayloadCorrupt",       // 25
                                    "NetworkError",              // 26
                                    "TransportError",            // 27
                                    "PortInUse",                 // 28
                                    "PortOutOfBounds",           // 29
                                    "SessionError",              // 30
                                    "NotConnected",              // 31
                                    "ServiceNotOffered",         // 32
                                    "AppError",                  // 33
                                    "InvalidSubscriptionMsg",    // 34
                                    "ExecutorAlreadyRegistered", // 35
                                    "NoExecutorRegistered",      // 36
                                    "SdInvalidInput",            // 37
                                    "SdIamGrantDenied",          // 38
                                    "SdRegistryFull",            // 39
                                    "SdAlreadyRegistered",       // 40
                                    "SdFailToAddPermission",     // 41
                                    "PermissionArrayOverflow",   // 42
                                    "UnknownCode"};

    constexpr size_t lastIdx = (sizeof(strings) / sizeof(const char*)) - 1U;
    size_t n                 = static_cast<size_t>(code);
    n                        = (n < lastIdx) ? n : lastIdx;

    return strings[n];
}

} // namespace pipc_sa

#endif // PIPC_SA_RETURNCODE_HPP
