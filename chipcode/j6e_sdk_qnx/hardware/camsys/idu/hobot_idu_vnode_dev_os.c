#include <osal.h>
#include <vio_config.h>
#include <hobot_vpf_manager.h>
#include "vio_framemgr.h"
#include "vio_node_api.h"
#include <idu_cfg.h>

#include <hb_idu_common.h>
#include <hb_idu_hw.h>
#include <hb_mipi_dsi_host.h>

#include "hobot_idu_vnode_ops.h"
#include "hobot_idu_vnode_dev.h"
#include "hobot_idu_vnode_debug.h"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
uint32_t g_rst_en;

/**
 * @NO{S12E01C11}
 * @brief idu isr handle interface
 *
 * @param[in] irq: irq number
 * @param[in] data: file to handle
 * @param[out] None
 *
 * @retval "= 1": hanled interrupt
 *
 * @data_read None
 * @data_updated None
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static irqreturn_t idu_vnode_isr(int this_irq, void *data)
{
	idu_vnode_isr_inter(this_irq, data);
	return IRQ_HANDLED;
}
uint32_t idu_get_rst_en_os(void)
{
	return (uint32_t)g_rst_en;
}
void idu_init_vps_osdev_os(struct vpf_device *vpf, struct hobot_idu_dev *idu)
{
	vpf->iommu_dev = &idu->osdev.pdev->dev;
}
struct device *idu_get_dev_os(struct hobot_idu_dev *idu)
{
	return &idu->osdev.pdev->dev;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_irq_init_os(struct hobot_idu_dev *idu, void *pdata)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct platform_device *pdev = (struct platform_device *)pdata;
	struct device	     *dev = &pdev->dev;
	int32_t		port = 0;
	int32_t		ret = 0;
	int32_t		irq = 0;
	struct dc_hw *hw;
	void __iomem *base;
	struct resource *res;

	idu->osdev.pdev = pdev;

	port = of_alias_get_id(dev->of_node, "idu");
	if (port < 0 && (uint32_t)port >= IDU_DEV_NUM) {
		IDU_VNODE_ERR("Failed to get idu port(%d)", port);
		ret = -EINVAL;
		return ret;
	}
	idu->port = (uint32_t)port;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);

	base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR_OR_NULL(base)) {
		return -ENOMEM;
	}

	ret = dc_hw_set_regbase(idu->port, base);
	if (ret < 0) {
		IDU_VNODE_ERR("Failed to set register base addr.\n");
		return ret;
	}

	/* Get func IRQ  number */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	irq = platform_get_irq(pdev, 0);
	if (irq < 0) {
		IDU_VNODE_ERR("[P%d]Failed to get idu_irq(%d)", idu->port, irq);
		ret = -EBUSY;
		return ret;
	}
	idu->irq = (uint32_t)irq;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = devm_request_irq(dev, (uint32_t)idu->irq, idu_vnode_isr,
			       IRQF_TRIGGER_HIGH | IRQF_SHARED, dev_name(dev),
			       (void *)idu);
	if (ret != 0) {
		IDU_VNODE_ERR("[P%d]request_irq(IRQ_idu %d) is fail(%d)",
				 idu->port, idu->irq, ret);
	}

	hw = dc_hw_get_hw_data(idu->port);
	if (IS_ERR_OR_NULL(hw)) {
		IDU_VNODE_ERR("Failed to get dc_hw data\n");
		return -ENOMEM;
	}
	hw->port = idu->port;

	hw->dpi_clk = devm_clk_get_optional(dev, "idu_dpi");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(hw->dpi_clk)) {
		IDU_VNODE_ERR("failed to get dpi_clk source\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		return PTR_ERR(hw->dpi_clk);
	}

	hw->axi_clk = devm_clk_get_optional(dev, "idu_axi");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(hw->axi_clk)) {
		IDU_VNODE_ERR("failed to get ipi_clk source\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		return PTR_ERR(hw->axi_clk);
	}

	hw->apb_clk = devm_clk_get_optional(dev, "idu_apb");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(hw->apb_clk)) {
		IDU_VNODE_ERR("failed to get ipi_clk source\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		return PTR_ERR(hw->apb_clk);
	}

	ret = dc_hw_init(idu->port);
	if (ret != 0) {
		IDU_VNODE_ERR("Failed to init DC HW.[%d]\n", ret);
		return ret;
	}

	return ret;
}

void idu_dev_init_os(struct hobot_idu_dev* idu, void *pdata)
{
	/*empty for Linux*/
	return;
}
int32_t idu_debug_init_os(struct hobot_idu_dev *idu, void *pdata)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct platform_device *pdev = (struct platform_device *)pdata;

	idu->osdev.debugfs = hobot_idu_vnode_create_debugfs(&idu->debug, (uint8_t)idu->port);
	if (NULL == idu->osdev.debugfs) {
		IDU_VNODE_ERR("[P%d]idu_vnode create debugfs file(%d)", idu->port, ret);
		ret = -EFAULT;
		return ret;
	}

	platform_set_drvdata(pdev, (void *)idu);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_VNODE_INFO("[P%d] probe sucess\n", idu->port);
	return ret;
}

/**
 * @NO{S12E01C11}
 * @brief idu platform driver probe interface
 *
 * @param[in] pdev: platform device struct
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_idu_probe(struct platform_device *pdev)
{
	int32_t		ret;
	ret = hobot_idu_probe_inter((void*)pdev);
	return ret;

}

/**
 * @NO{S12E01C11}
 * @brief idu platform driver remove interface
 *
 * @param[in] pdev: platform device struct
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_idu_remove(struct platform_device *pdev) /*PRQA S 3673*/
{
	int32_t		      ret = 0;
	uint32_t	      i;
	struct hobot_idu_dev *idu;

	if (pdev == NULL) {
		IDU_VNODE_ERR("pdev = NULL\n");
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	idu = (struct hobot_idu_dev *)platform_get_drvdata(pdev);

	debugfs_remove(idu->osdev.debugfs);

	for (i = 0; i < IDU_MAX_DEVICE; i++) {
		vio_unregister_device_node(&idu->vps_device[i]);
	}

	osal_pr_info("%s\n", __func__);
	osal_kfree((void *)idu);

	return ret;
}

int32_t dump_file_func_os(struct frame_info *cap_frame, uint32_t index, uint32_t frame_cnt,
			  uint32_t port, uint32_t width, uint32_t height)
{
	int32_t ret = 0;
#ifdef __linux__
	struct ion_client *i_client = NULL;
	struct ion_handle *i_handle = NULL;
	void *vaddr;
	char file_name[60];
	struct file *dumpfile;
	uint32_t buf_size;
#ifndef CONFIG_PCIE_HOBOT_EP_DEV_AI
	i_client = vio_get_ion_client(0);
	if (i_client == NULL) {
		IDU_VNODE_ERR("Failed to get ion client\n");

		return -EFAULT;
	}
#endif
	i_handle = ion_import_dma_buf_with_shareid(i_client, cap_frame->ion_id[0][0]);
	if (IS_ERR_OR_NULL(i_handle)) {
		IDU_VNODE_ERR("Failed to import dma buf\n");

		return -EFAULT;
	}

	vaddr = ion_map_kernel(i_client, i_handle);
	if (IS_ERR_OR_NULL(vaddr)) {
		ion_free(i_client, i_handle);
		IDU_VNODE_ERR("Failed to map kernel\n");

		return -EFAULT;
	}

	snprintf(file_name, sizeof(file_name), "/userdata/idu%d_dump_%dx%d_nv12_i%d_f%d.yuv",
		port, width, height, index, frame_cnt);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dumpfile = filp_open(file_name, O_WRONLY | O_CREAT, 0644);
	if (IS_ERR_OR_NULL(dumpfile)) {
		ion_unmap_kernel(i_client, i_handle);
		ion_free(i_client, i_handle);
		IDU_VNODE_ERR("Failed to open: %s\n", file_name);

		return -EFAULT;
	}

	buf_size = width * height * 3U / 2U;
	ret = (int32_t)kernel_write(dumpfile, vaddr, buf_size, &dumpfile->f_pos);
	if (ret < 0)
		IDU_VNODE_ERR("Failed to write: %s (ret = %d)\n", file_name, ret);

	ion_unmap_kernel(i_client, i_handle);
	ion_free(i_client, i_handle);
	filp_close(dumpfile, NULL);
#endif
	return ret;
}