/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_ion_iommu: " fmt

#include <linux/device.h>
#include <linux/err.h>
#include <linux/file.h>
#include <linux/init.h>
#include <linux/list.h>
#include <linux/dma-buf.h>
#include <linux/vmalloc.h>
#include <linux/slab.h>
#include "../ion/ion.h"

#include "hobot_ion_iommu.h"
#include "hobot_iovmm.h"

#if defined(CONFIG_HOBOT_IOMMU)
static struct ion_iovm_map *ion_buffer_iova_create(const struct ion_buffer *buffer,
		struct device *dev, enum dma_data_direction dir, int32_t iommu_prot)
{
	/* Must be called under buffer->lock held */
	struct ion_iovm_map *iovm_map;

	/* code review D6: Dynamic alloc memory to record mapped ion memory */
	iovm_map = (struct ion_iovm_map *)kzalloc(sizeof(struct ion_iovm_map), GFP_ATOMIC);
	if (iovm_map == NULL) {
		dev_err(dev, "%s: Failed to allocate ion_iovm_map for %s\n",
			__func__, dev_name(dev));
		return (struct ion_iovm_map *)ERR_PTR(-ENOMEM);
	}

	iovm_map->iova = hobot_iovmm_map_sg(dev, buffer->hb_sg_table->sgl, buffer->size,
						dir, iommu_prot);

	if (IS_ERR_VALUE(iovm_map->iova)) {/*PRQA S 2895*//*kernel function*/
		dev_err(dev, "%s: Unable to allocate IOVA for %s, ret = %llu.\n",
			__func__, dev_name(dev), iovm_map->iova);
		kfree((void *)iovm_map);
		return (struct ion_iovm_map *)ERR_PTR(-EFAULT);
	}

	iovm_map->dev = dev;
	iovm_map->domain = hobot_iovmm_get_domain_from_dev(dev);
	iovm_map->map_cnt = 1;
	iovm_map->size = buffer->size;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
	dev_dbg(dev, "%s: new map added for dev %s, iova %pa\n", __func__,/*PRQA S 1294, 0685*//*kernel function*/
			dev_name(dev), &iovm_map->iova);

	return iovm_map;
}

static dma_addr_t ion_iovmm_map_dma_buf(const struct dma_buf_attachment *attachment,
			enum dma_data_direction direction,
			int32_t iommu_prot)
{
	struct dma_buf *dmabuf = attachment->dmabuf;
	struct ion_buffer *buffer = (struct ion_buffer *)dmabuf->priv;
	struct ion_iovm_map *iovm_map;
	struct iommu_domain *domain;

	domain = hobot_iovmm_get_domain_from_dev(attachment->dev);
	if (domain == NULL) {
		(void)pr_err("%s: invalid iommu device.\n", __func__);
		return (dma_addr_t)-ENODEV; /* PRQA S 2895 */
	}

	mutex_lock(&buffer->lock);

	iovm_map = ion_buffer_iova_create(buffer, attachment->dev,
					direction, iommu_prot);

	if (IS_ERR_OR_NULL((const void *)iovm_map)) {
		(void)pr_err("%s: Failed to create iova.\n", __func__);
		mutex_unlock(&buffer->lock);
		return (dma_addr_t)PTR_ERR((void *)iovm_map);
	}

	list_add_tail(&iovm_map->list, &buffer->iovas);
	mutex_unlock(&buffer->lock);

	return iovm_map->iova;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS]
static void ion_iovmm_unmap_dma_buf(
	const struct dma_buf_attachment *attachment, dma_addr_t iova)
{
	int32_t ret;
	struct ion_iovm_map *this_map = NULL;
	struct ion_iovm_map *iovm_map;
	struct device *dev = attachment->dev;
	struct ion_buffer *buffer = (struct ion_buffer *)attachment->dmabuf->priv;
	struct iommu_domain *domain;

	domain = hobot_iovmm_get_domain_from_dev(attachment->dev);
	if (domain == NULL) {
		(void)pr_err("%s: invalid iommu device\n", __func__);
		return;
	}

	mutex_lock(&buffer->lock);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	list_for_each_entry(iovm_map, &buffer->iovas, list) {/*PRQA S 0497*//*pointer manipulation*/
		if ((domain == iovm_map->domain) && (iova == iovm_map->iova)) {
			if (iovm_map->map_cnt > 0U)
				iovm_map->map_cnt--;
			this_map = iovm_map;
			break;
		}
	}

	if (this_map == NULL) {
		(void)pr_warn("%s: IOVA 0x%llx is not found for %s\n",
			__func__, iova, dev_name(dev));
		mutex_unlock(&buffer->lock);
		return;
	}
	if (this_map->map_cnt == 0U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
		pr_debug("%s: unmap previous %pa for dev %s\n",/*PRQA S 0685, 1294*//*kernel function*/
			__func__, &this_map->iova, dev_name(this_map->dev));
		ret = hobot_iovmm_unmap_sg(this_map->dev, this_map->iova, this_map->size);
		if (ret != 0) {
			(void)pr_err("%s: Failed to unmap previous %pa for dev %s\n",
				__func__, &this_map->iova, dev_name(this_map->dev));
		}
		list_del(&this_map->list);
		kfree((void *)this_map);
	}

	mutex_unlock(&buffer->lock);
}

static int32_t do_fd_ion_import_dma_buf(struct ion_dma_buf_data *dma,
				struct ion_client *client, int32_t fd) {
	dma->ion_handle = ion_import_dma_buf(client, fd);
	if (IS_ERR_OR_NULL((void *)dma->ion_handle)) {
		(void)pr_err("%s: ion_import_dma_buf(fd=%d) failed: %ld\n", __func__,
			fd, PTR_ERR((void *)dma->ion_handle));
		return -1;
	}
	return 0;
}

static int32_t do_fd_dma_buf_get(struct ion_dma_buf_data *dma,
				struct ion_client *client, int32_t fd) {
	dma->dma_buf = dma_buf_get(fd);
	if (IS_ERR_OR_NULL((void *)dma->dma_buf)) {
		(void)pr_err("%s: dma_buf_get(fd=%d) failed: %ld\n", __func__,
			fd, PTR_ERR((void *)dma->dma_buf));
		ion_free(client, dma->ion_handle);
		return -1;
	}
	return 0;
}

static int32_t do_fd_dma_buf_attach(struct ion_dma_buf_data *dma,
				struct ion_client *client, struct device *dev) {
	dma->attachment = dma_buf_attach(dma->dma_buf, dev);
	if (IS_ERR_OR_NULL((void *)dma->attachment)) {
		dev_err(dev, "%s: dma_buf_attach() failed: %ld\n", __func__,
				PTR_ERR((void *)dma->attachment));
		dma_buf_put(dma->dma_buf);
		ion_free(client, dma->ion_handle);
		return -1;
	}
	return 0;
}

static int32_t do_fd_dma_buf_map_attachment(struct ion_dma_buf_data *dma,
				struct ion_client *client) {
	dma->sg_table = dma_buf_map_attachment(dma->attachment, DMA_TO_DEVICE);
	if (IS_ERR_OR_NULL((void *)dma->sg_table)) {
		(void)pr_err("%s: dma_buf_map_attachment() failed: %ld\n", __func__,
				PTR_ERR((void *)dma->sg_table));
		dma_buf_detach(dma->dma_buf, dma->attachment);
		dma_buf_put(dma->dma_buf);
		ion_free(client, dma->ion_handle);
		return -1;
	}
	return 0;
}

static int32_t do_fd_ion_iovmm_map_dma_buf(struct ion_dma_buf_data *dma,
				struct ion_client *client, int32_t iommu_prot) {
	dma->dma_addr = ion_iovmm_map_dma_buf(dma->attachment,
			DMA_TO_DEVICE, iommu_prot);
	if (IS_ERR_VALUE(dma->dma_addr)) {/*PRQA S 2895*//*kernel function*/
		(void)pr_err("%s: Unable to map ion fd, ret = %llu.\n",
			__func__, dma->dma_addr);
		dma_buf_unmap_attachment(dma->attachment, dma->sg_table, DMA_TO_DEVICE);
		dma_buf_detach(dma->dma_buf, dma->attachment);
		dma_buf_put(dma->dma_buf);
		ion_free(client, dma->ion_handle);
		return (int32_t)dma->dma_addr;
	}
	return 0;
}

int32_t ion_iommu_map_ion_fd(struct device *dev,
		struct ion_dma_buf_data *dma, struct ion_client *client,
		int32_t fd, int32_t iommu_prot)
{
	int32_t ret;

	if ((dev == NULL) || (dma == NULL) || (client == NULL)) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return -EINVAL;
	}

	ret = do_fd_ion_import_dma_buf(dma, client, fd);
	if (ret != 0) {
		return ret;
	}

	ret = do_fd_dma_buf_get(dma, client, fd);
	if (ret != 0) {
		return ret;
	}

	ret = do_fd_dma_buf_attach(dma, client, dev);
	if (ret != 0) {
		return ret;
	}

	ret = do_fd_dma_buf_map_attachment(dma, client);
	if (ret != 0) {
		return ret;
	}

	ret = do_fd_ion_iovmm_map_dma_buf(dma, client, iommu_prot);
	if (ret != 0) {
		return ret;
	}

	dma->client = client;
	return 0;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_map_ion_fd);/*PRQA S 0307*//*kernel declaration*/

/* code review E1: No need to return value */
void ion_iommu_unmap_ion_fd(struct device *dev,
		struct ion_dma_buf_data *dma)
{
	if ((dma == NULL) || (dev == NULL) ||
		(dma->attachment == NULL) || (dma->sg_table == NULL) ||
		(dma->ion_handle == NULL) || (dma->dma_buf == NULL) ||
		(dma->client == NULL)) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return;
	}

	ion_iovmm_unmap_dma_buf(dma->attachment, dma->dma_addr);

	dma_buf_unmap_attachment(dma->attachment, dma->sg_table,
			DMA_TO_DEVICE);

	dma_buf_detach(dma->dma_buf, dma->attachment);
	dma_buf_put(dma->dma_buf);
	ion_free(dma->client, dma->ion_handle);
	(void)memset((void *)dma, 0, sizeof(struct ion_dma_buf_data));
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_unmap_ion_fd);/*PRQA S 0307*//*kernel declaration*/

static dma_addr_t ion_iovmm_map_ion_handle(struct device *dev,
			const struct ion_handle *handle,
			enum dma_data_direction direction,
			int32_t iommu_prot)
{
	struct ion_buffer *buffer =  handle->buffer;
	struct ion_iovm_map *iovm_map;
	struct iommu_domain *domain;

	domain = hobot_iovmm_get_domain_from_dev(dev);
	if (domain == NULL) {
		(void)pr_err("%s: invalid iommu device.\n", __func__);
		return (dma_addr_t)-ENODEV; /* PRQA S 2895 *//*kernel macro*/
	}

	mutex_lock(&buffer->lock);

	iovm_map = ion_buffer_iova_create(buffer, dev,
					direction, iommu_prot);

	if (IS_ERR_OR_NULL((const void *)iovm_map)) {
		(void)pr_err("%s: Failed to create iova.\n", __func__);
		mutex_unlock(&buffer->lock);
		return (dma_addr_t)PTR_ERR((void *)iovm_map);
	}

	list_add_tail(&iovm_map->list, &buffer->iovas);
	mutex_unlock(&buffer->lock);

	return iovm_map->iova;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS]
static void ion_iovmm_unmap_ion_handle(
	struct device *dev, const struct ion_handle *handle, dma_addr_t iova)
{
	int32_t ret;
	struct ion_iovm_map *this_map = NULL;
	struct ion_iovm_map *iovm_map;
	struct ion_buffer *buffer = handle->buffer;
	struct iommu_domain *domain;

	domain = hobot_iovmm_get_domain_from_dev(dev);
	if (domain == NULL) {
		(void)pr_err("%s: invalid iommu device\n", __func__);
		return;
	}

	mutex_lock(&buffer->lock);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	list_for_each_entry(iovm_map, &buffer->iovas, list) {/*PRQA S 0497*//*pointer manipulation*/
		if ((domain == iovm_map->domain) && (iova == iovm_map->iova)) {
			if (iovm_map->map_cnt > 0U)
				iovm_map->map_cnt--;
			this_map = iovm_map;
			break;
		}
	}

	if (this_map == NULL) {
		(void)pr_warn("%s: IOVA 0x%llx is not found for %s\n",
			__func__, iova, dev_name(dev));
		mutex_unlock(&buffer->lock);
		return;
	}
	if (this_map->map_cnt == 0U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
		pr_debug("%s: unmap previous %pa for dev %s\n",/*PRQA S 0685, 1294*//*kernel function*/
			__func__, &this_map->iova, dev_name(this_map->dev));
		ret = hobot_iovmm_unmap_sg(this_map->dev, this_map->iova, this_map->size);
		if (ret != 0) {
			(void)pr_err("%s: Failed to unmap previous %pa for dev %s\n",
				__func__, &this_map->iova, dev_name(this_map->dev));
		}
		list_del(&this_map->list);
		kfree((void *)this_map);
	}

	mutex_unlock(&buffer->lock);
}

int32_t ion_iommu_map_ion_handle(struct device *dev,
		struct ion_dma_buf_data *dma, struct ion_client *client,
		struct ion_handle *handle, int32_t iommu_prot)
{
	if ((dev == NULL) || (dma == NULL) || (client == NULL) || (handle == NULL) ||
		(handle->buffer == NULL)) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return -EINVAL;
	}

	dma->ion_handle = handle;
	dma->sg_table = handle->buffer->hb_sg_table;
	dma->dma_addr = ion_iovmm_map_ion_handle(dev, handle, DMA_TO_DEVICE, iommu_prot);
	if (IS_ERR_VALUE(dma->dma_addr)) {/*PRQA S 2895*//*kernel function*/
		dev_err(dev, "%s: Unable to map handle IOVA for %s, ret = %llu.\n",
			__func__, dev_name(dev), dma->dma_addr);
		return (int32_t)dma->dma_addr;
	}

	dma->client = client;
	return 0;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_map_ion_handle);/*PRQA S 0307*//*kernel declaration*/

/* code review E1: No need to return value */
void ion_iommu_unmap_ion_handle(struct device *dev,
		struct ion_dma_buf_data *dma)
{
	if ((dma == NULL) || (dev == NULL) ||
		(dma->sg_table == NULL) || (dma->ion_handle == NULL) ||
		(dma->client == NULL)) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return;
	}

	ion_iovmm_unmap_ion_handle(dev, dma->ion_handle, dma->dma_addr);

	(void)memset((void *)dma, 0, sizeof(struct ion_dma_buf_data));
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_unmap_ion_handle);/*PRQA S 0307, 0777*//*kernel declaration*/

int32_t ion_iommu_map_ion_phys(struct device *dev,
		phys_addr_t pyhs_addr, size_t size, dma_addr_t *iova, int32_t iommu_prot)
{
	int32_t ret = 0;

	if ((dev == NULL) || (iova == NULL) || (size == 0U)) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return -EINVAL;
	}

	*iova = hobot_iovmm_map_page(dev, pyhs_addr, size,
				DMA_TO_DEVICE, iommu_prot);

	if (IS_ERR_VALUE(*iova)) {/*PRQA S 2895*//*kernel function*/
		dev_err(dev, "%s: Unable to map phys IOVA for %s, ret=%d.\n",
			__func__, dev_name(dev), (int32_t)*iova);
		return (int32_t)*iova;
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_map_ion_phys);/*PRQA S 0307*//*kernel declaration*/

/* code review E1: No need to return value */
void ion_iommu_unmap_ion_phys(struct device *dev,
		dma_addr_t iova, size_t size)
{
	if (dev == NULL) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return;
	}

	(void)hobot_iovmm_unmap_page(dev, iova, size);
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_unmap_ion_phys);/*PRQA S 0307, 0777*//*kernel declaration*/

int32_t ion_iommu_reset_mapping(struct device *dev) {
	if (dev == NULL) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return -ENODEV;
	}

	//return hobot_iovmm_reset_mapping(dev);
	return 0;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_reset_mapping);/*PRQA S 0307*//*kernel declaration*/

int32_t ion_iommu_save_mapping(struct device *dev) {
	if (dev == NULL) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return -ENODEV;
	}

	//return hobot_iovmm_save_mapping(dev);
	return 0;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_save_mapping);/*PRQA S 0307*//*kernel declaration*/

int32_t ion_iommu_restore_mapping(struct device *dev) {
	if (dev == NULL) {
		(void)pr_err("%s: Invalid input parameters!\n", __func__);
		return -ENODEV;
	}

	//return hobot_iovmm_restore_mapping(dev);
	return 0;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_restore_mapping);/*PRQA S 0307*//*kernel declaration*/

#else
int32_t ion_iommu_map_ion_fd(struct device *dev,
		struct ion_dma_buf_data *dma, struct ion_client *client,
		int32_t fd, int32_t iommu_prot)
{
	return -1;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_map_ion_fd);

/* code review E1: No need to return value */
void ion_iommu_unmap_ion_fd(struct device *dev,
		struct ion_dma_buf_data *dma)
{
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_unmap_ion_fd);

int32_t ion_iommu_map_ion_handle(struct device *dev,
		struct ion_dma_buf_data *dma, struct ion_client *client,
		struct ion_handle *handle, int32_t iommu_prot)
{
	return -1;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_map_ion_handle);

/* code review E1: No need to return value */
void ion_iommu_unmap_ion_handle(struct device *dev,
		struct ion_dma_buf_data *dma)
{
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_unmap_ion_handle);

int32_t ion_iommu_map_ion_phys(struct device *dev,
		phys_addr_t pyhs_addr, size_t size, dma_addr_t *iova, int32_t iommu_prot)
{
	return -1;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_map_ion_phys);

/* code review E1: No need to return value */
void ion_iommu_unmap_ion_phys(struct device *dev,
		dma_addr_t iova, size_t size)
{
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(ion_iommu_unmap_ion_phys);

int32_t ion_iommu_reset_mapping(struct device *dev)
{
	return -1;
}
EXPORT_SYMBOL(ion_iommu_reset_mapping);

int32_t ion_iommu_save_mapping(struct device *dev) {
	return -1;
}
EXPORT_SYMBOL(ion_iommu_save_mapping);

int32_t ion_iommu_restore_mapping(struct device *dev) {
	return -1;
}
EXPORT_SYMBOL(ion_iommu_restore_mapping);

#endif
