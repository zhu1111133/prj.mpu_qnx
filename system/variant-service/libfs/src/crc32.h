#ifndef CRC32_H
#define CRC32_H
#include <stdint.h>
#include <string.h>     /* PRQA S 1014 EOF #RB_DEVIATION_PJ-W3_qacpp_1014 */

#ifdef  __cplusplus
extern "C" {
#endif

uint32_t do_crc32(uint32_t crc, const void *buf, size_t size);

#ifdef  __cplusplus
}
#endif
#endif
