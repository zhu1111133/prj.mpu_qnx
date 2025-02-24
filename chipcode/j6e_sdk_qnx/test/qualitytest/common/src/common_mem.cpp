#include "common_mem.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "CommonHbmem"

/*
 * @brief hbmem malloc.
 * @param [in] uint64_t size, Byte
 * @return hb_mem_common_buf_t
 */
hb_mem_common_buf_t malloc_hbmem(uint64_t size) {
  int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
  int32_t ret;
  hb_mem_common_buf_t com_buf = {
      0,
  };

  ret = hb_mem_module_open();
  if (ret != 0) {
    test_err(TAG, "hbmem open module failed !");
  }
  ret = hb_mem_alloc_com_buf(size, flags, &com_buf);
  if (ret != 0) {
    test_err(TAG, "hbmem malloc failed !");
  }
  return com_buf;
}
/*
 * @brief hbmem free.
 * @param [in] hb_mem_common_buf_t buffer
 */
void free_hbmem(hb_mem_common_buf_t buffer) {
  int32_t ret;
  ret = hb_mem_free_buf(buffer.fd);
  if (ret != 0) {
    test_err(TAG, "hbmem free failed !");
  }
  ret = hb_mem_module_close();
  if (ret != 0) {
    test_err(TAG, "hbmem close module failed !");
  }
}
