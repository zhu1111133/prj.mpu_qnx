#ifndef HB_PROTECT_BPU_HASH_H
#define HB_PROTECT_BPU_HASH_H

#include <tee_internal_api.h>

typedef int (*hash_provider)(void *src, size_t len, void *dst);

int hb_hash(void *src, size_t len, void *dst, hash_provider provider);

#endif /*HB_PROTECT_BPU_HASH_H*/
