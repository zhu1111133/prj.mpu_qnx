#ifndef __COMMON_MEM_H__
#define __COMMON_MEM_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "common_log.h"
#include "hb_mem_mgr.h"

/*
 * @brief hbmem malloc.
 * @param [in] uint64_t size, Byte
 * @return hb_mem_common_buf_t
 */
hb_mem_common_buf_t malloc_hbmem(uint64_t size);

/*
 * @brief hbmem free.
 * @param [in] hb_mem_common_buf_t buffer
 */
void free_hbmem(hb_mem_common_buf_t buffer);

#ifdef __cplusplus
}
#endif /* End of the 'extern "C"' block */
#endif /* COM_CRYPTO_H */
