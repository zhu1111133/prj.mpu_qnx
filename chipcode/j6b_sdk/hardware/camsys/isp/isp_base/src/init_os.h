#include "isp.h"

extern int32_t isp_get_hw_id_os(void *data, uint32_t *phw_id);
extern int32_t isp_get_platform_resource_os(struct platform_device *pdev, uint32_t hw_id, 
		resource_size_t *start, resource_size_t *end );
extern int32_t isp_get_platform_irq_os(isp_fw_ctx_t *p_fw_ctx, struct platform_device *pdev, 
		uint32_t hw_id, uint32_t i);
extern int32_t isp_create_sysfs_os(isp_fw_ctx_t *p_fw_ctx, uint32_t hw_id);
extern void isp_destroy_sysfs_os(isp_hw_ctx_t *p_hw_ctx );