#ifndef __ERROR_LIST__
#define __ERROR_LIST__

#include <stdarg.h>
#include <string.h>

typedef enum __server_error_e {
    EErrorOk = 0,
    EErrorFatal,
    EErrorInvalidParameters,
    EErrorNoMemory,
    EErrorNoMoreData,
    EErrorNoFreeSpace,
    EErrorNoEnoughBuffer,
    EErrorUnsupported,
    EErrorNotImplemented,
    EErrorDeviceError,
    EErrorInvalidValue,
    EErrorNotInitialized,
    EErrorTimeout,
    EErrorNotChanged,
    EErrorImmediateActionHandled
} server_error_t;

#endif // __ATL_ERROR__
