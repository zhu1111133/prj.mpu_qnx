// Copyright [20201128] <horizon.ai>
#ifndef OTA_UTILITY_OTA_SERVICE_INC_MD5_H_
#define OTA_UTILITY_OTA_SERVICE_INC_MD5_H_

#include "md5_bsd.h"
#ifdef __cplusplus
extern "C" {
#endif

/* get dev's md5 hash */
int MD5Dev(const char *filename, unsigned char hash[16], int garbage); /* USED in ota_utils.c up_partition.c */

/* get part of dev's md5 hash */
int MD5DevPart(const char *filename, long int offset, long int checklen, /* USED in  up_partition.c */
	       unsigned char hash[16]);

#ifdef __cplusplus
} /* end extern "C" */
#endif

#endif // OTA_UTILITY_OTA_SERVICE_INC_MD5_H_
