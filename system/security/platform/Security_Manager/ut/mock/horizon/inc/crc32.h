#pragma once

#include <stddef.h>
#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned long int ulong;

ulong crc32(ulong crc, unsigned char *p, size_t len);

#ifdef __cplusplus
}
#endif