#include <sys/types.h>
#include <hb_mem_mgr.h>
#include <pattern.h>
#include <format.h>
#include <hbn_vpf_interface.h>
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
int32_t disp_hb_mem_init(void);
int32_t hbn_alloc_graphic_buffer(hbn_vnode_image_t *img, uint32_t width, uint32_t height, uint32_t cached, int32_t format);
int32_t hbn_fill_image_pattern(hbn_vnode_image_t *img, enum util_fill_pattern pattern);
int32_t hbmem_alloc_display_buffer(hb_mem_graphic_buf_t * buf, uint32_t width, uint32_t height, uint32_t cached, int32_t format);

#ifdef __cplusplus
}
#endif /* __cplusplus */