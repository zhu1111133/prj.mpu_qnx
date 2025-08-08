#include "system_chardev.h"
#include "hb_comm_isp.h"

#include "system_types.h"
#include "system_control.h"
#include "acamera.h"
#include "acamera_control_config.h"
#include "acamera_frame_consumer.h"
#include "system_chardev.h"
#include "isp.h"
#include "isp_drv.h"
#include "acamera_cmd_queues_config.h"
#include "isp_supply_driver.h"
#include "isp_vpf_driver.h"
#include "isp_debug.h"
#include "init.h"
#include "osal.h"
#include "camsys.h"

static DEVICE_ATTR(isp_hblank, 0664, isp_show_blanking, isp_set_blanking);
static DEVICE_ATTR(v3a, S_IRUGO | S_IWUSR, isp_v3a_show, isp_v3a_store);

static DEVICE_ATTR(isp_cim_crc, 0664, NULL, isp_set_cim_crc);

VPF_LOADING_SHOW_MACRO(isp, isp_hw_ctx_t, loading);
VPF_LOADING_STORE_MACRO(isp, isp_hw_ctx_t, loading);

static DEVICE_ATTR(loading, 0660, isp_loading_show, isp_loading_store);/*PRQA S 4501,0636*/

static struct attribute *debug_attributes[] = {
	&dev_attr_v3a.attr,
	&dev_attr_isp_hblank.attr,
	&dev_attr_isp_cim_crc.attr,
	&dev_attr_loading.attr,
	NULL,
};

static struct attribute_group isp_attr_group = {
	.attrs	= debug_attributes,
};



int32_t isp_get_hw_id_os(void *data, uint32_t *phw_id)
{
	int32_t rc = 0;
	struct platform_device *pdev;
	struct device_node *dnode;

	pdev = (struct platform_device *)data;
	dnode = pdev->dev.of_node;
	rc = of_property_read_u32(dnode, "id", phw_id);
	if (rc < -1) {
		LOG(LOG_ERR, "id read is fail(%d)", rc);
	}
	return rc;
}

int32_t isp_get_platform_resource_os(struct platform_device *pdev, uint32_t hw_id, 
		resource_size_t *start, resource_size_t *end )
{
	struct resource *mem_res = NULL;

	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		LOG(LOG_ERR, "[hw%d]Failed to get io memory region(%pK)", hw_id, mem_res);
		return -EBUSY;
	}
	*start = mem_res->start;
	*end = mem_res->end;
	return 0;
}

int32_t isp_get_platform_irq_os(isp_fw_ctx_t *p_fw_ctx, struct platform_device *pdev, 
		uint32_t hw_id, uint32_t i)
{
	for (i = 0; i < MAX_ISP_IRQ_CNT; i++) {
		p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i] = platform_get_irq(pdev, i);
		if (p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i] < 0) {
			LOG(LOG_ERR, "[hw%d]Failed to get irq_num[%d]:%d",
			    hw_id, i, p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i]);
			return -EBUSY;
		}
	}
	p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_flags = (IRQF_TRIGGER_HIGH & IRQF_TRIGGER_MASK) | IRQF_NO_THREAD;
	p_fw_ctx->hw_ctx[hw_id].ctx_attach = p_fw_ctx->attach.ctx_attach[hw_id];
	return 0;
}

int32_t isp_create_sysfs_os(isp_fw_ctx_t *p_fw_ctx, uint32_t hw_id)
{
	int32_t rc = 0;

	rc = sysfs_create_group(&p_fw_ctx->hw_ctx[hw_id].pdev->dev.kobj, &isp_attr_group);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]create device file failed, rc = %d\n", hw_id, rc);
	}

	return rc;
}

void isp_destroy_sysfs_os(isp_hw_ctx_t *p_hw_ctx )
{

    return;
}

static char isp_of_node[ISP_MAX_NUM][32] = {"isp", "isp_hw1"};

void *isp_thread(void *arg)
{
	u32 index;
	int ret = 0;
	char path[128];
	struct platform_device *pdev = NULL;
	struct camsys_thread_entity* isp_entity = (struct camsys_thread_entity *)arg;
	if (isp_entity == NULL) {
		vio_err("isp_entity is null\n");
		return NULL;
	}

	index = isp_entity->index;
	ret = snprintf(path, sizeof(path), "/sys/class/vps/isp%d_src/", index);
	if (ret > 0) {
		pdev = qnx_drv_register_device_sysfs(isp_of_node[index], NULL, isp_platform_probe, path);
		if (pdev) {
			LOG(LOG_INFO, "pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
		} else {
			LOG(LOG_ERR, "Can not find pym%d device\n", index);
		}
	}
	isp_entity->func_driver_remove = fw_module_remove;
	isp_entity->pdev[index]= pdev;
	return ((void *)0);
}
