#ifndef _HSM_LOG_INTERFACE_H_
#define _HSM_LOG_INTERFACE_H_

#include <stdint.h>

typedef struct {
        void *logStartPtr;
        uint32_t logSize;
        uint32_t cmd;
} hsmLogSrv_t;

#endif // _HSM_LOG_INTERFACE_H_