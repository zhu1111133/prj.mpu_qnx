#ifndef __USER_TA_HEADER_DEFINES_H
#define __USER_TA_HEADER_DEFINES_H

#include "cert_verify.h"

#define TA_UUID         CERT_VERIFY_TA_UUID

#define TA_FLAGS        (TA_FLAG_SINGLE_INSTANCE | TA_FLAG_MULTI_SESSION)

/* Cert-chain verification needs a larger stack than a typical TA;
 * mbedTLS X.509 parsing consumes a fair amount of stack. */
#define TA_STACK_SIZE   (32 * 1024)
#define TA_DATA_SIZE    (32 * 1024)

#define TA_CURRENT_TA_EXT_PROPERTIES \
    {"gp.ta.description", USER_TA_PROP_TYPE_STRING, "Cert Chain Verify TA"}, \
    { "gp.ta.version", USER_TA_PROP_TYPE_U32, &(const uint32_t){0x0001} }

#endif /* __USER_TA_HEADER_DEFINES_H */