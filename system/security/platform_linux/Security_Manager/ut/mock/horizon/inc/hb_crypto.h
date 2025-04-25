#pragma once

#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

int hb_get_hwrng(void *buf, size_t len);

#ifdef __cplusplus
}
#endif