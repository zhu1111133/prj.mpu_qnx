/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_vdsp_dev.c
 *
 * @NO{S05E05C01}
 * @ASIL{B}
 */

#include "hobot_vdsp.h"

#define VDSP_RPMSG_RECV_TIMEOUT_DEFAULT (500)  // unit:ms
#define VDSP_UNMAP_DELAY_DEFAULT (1000)  // unit:ms
#define VDSP_WITH_UNMAP_DELAY (0)
#define VDSP_NO_UNMAP_DELAY (1)

#define VDSP_MSG_MODE_OFF (0)
#define VDSP_MSG_MODE_ON (1)

struct vdsp_file_open_pdata {
	struct file *filp;
	struct miscdevice *miscdev;
	struct list_head reader_list;
	wait_queue_head_t poll_wq;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	DECLARE_KFIFO(notification_fifo, hb_vdsp_notification_t, roundup_pow_of_two(5));

	// msg connection info
	int32_t cid;                /**< unique id for connection */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	pid_t pid;                  /**< store process id */
	osal_atomic_t msg_send_cnt; /**< used by sequence id generate */
};

struct vdsp_delay_work_item {
	struct list_head item_list_head;
	struct vdsp_filp_info *filp_info;
	ktime_t expire_time;
};

static int32_t vdsp_update_ipcf_msg_mode(struct hobot_vdsp_dev_data* pdata, hb_vdsp_notification_t *notification);

static struct hobot_vdsp_dev_data *g_vdsp_dev_data[VDSPMAX_IDX];

#ifdef __QNX__
static int32_t hobot_vdsp_suspend(struct device *dev);
static int32_t hobot_vdsp_resume(struct device *dev);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hb_powman_pm_ops pm_ops = {
	.suspend = hobot_vdsp_suspend,
	.resume = hobot_vdsp_resume,
};
#endif

static struct hobot_vdsp_dev_data* get_vdsp_dev_data(int32_t dsp_id)
{
	return g_vdsp_dev_data[dsp_id];
}

static inline struct hobot_vdsp_dev_data* miscdev_2_dev_data(struct miscdevice *miscdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return (struct hobot_vdsp_dev_data *)container_of(miscdev, struct hobot_vdsp_dev_data, miscdev);
}

static inline struct vdsp_file_open_pdata* filp_2_open_pdata(
	struct file *filp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return (struct vdsp_file_open_pdata *)filp->private_data;
}

static inline struct hobot_vdsp_dev_data* filp_2_dev_data(struct file *filp)
{
	struct vdsp_file_open_pdata *pdata = filp_2_open_pdata(filp);
	struct hobot_vdsp_dev_data *vdev = miscdev_2_dev_data(pdata->miscdev);

	return vdev;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp filp info create
 *
 * @param[in] vdev: vdsp device driver_data
 * @param[in] filp: file pointer
 *
 * @retval vdsp_filp_info: succeed
 * @retval other: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct vdsp_filp_info *vdsp_filp_info_create(struct hobot_vdsp_dev_data *vdev,
	struct file *filp)
{
	struct vdsp_filp_info *vdsp_filp_data;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	vdsp_filp_data = (struct vdsp_filp_info *)kzalloc(sizeof(struct vdsp_filp_info), GFP_KERNEL);
	if (NULL == vdsp_filp_data) {
		dev_err(vdev->dev, "%s vdsp%d Can't alloc vdsp filp data mem\n",
			__func__, vdev->dsp_id);
		return NULL;
	}

	kref_init(&vdsp_filp_data->ref);
	vdsp_filp_data->vdev = vdev;
	vdsp_filp_data->filp = filp;
	vdsp_filp_data->vdsp_smmu_root = RB_ROOT;

	return vdsp_filp_data;
}

static inline int32_t vdsp_ion_iommu_map(struct hobot_vdsp_dev_data *vdev,
	struct device *dev, struct ion_dma_buf_data *dma,
	struct ion_client *client, int32_t hb_fd, int32_t iommu_prot)
{
#if defined __QNX__
	struct ion_handle *ion_hndl = ion_import_dma_buf_with_shareid(vdev->vdsp_ion_client, hb_fd);
	if (IS_ERR(ion_hndl)) {
		return -EFAULT;
	}
	return ion_iommu_map_ion_handle(dev, dma, client, ion_hndl, iommu_prot);
#else
	return ion_iommu_map_ion_fd(dev, dma, client, hb_fd, iommu_prot);
#endif
}

static inline void vdsp_ion_iommu_unmap(struct device *dev, struct ion_dma_buf_data *buf_data)
{
#if defined __QNX__
	struct ion_client *ion_client = buf_data->client;
	struct ion_handle *ion_handle = buf_data->ion_handle;

	ion_iommu_unmap_ion_handle(dev, buf_data);
	ion_free(ion_client, ion_handle);
#else
	ion_iommu_unmap_ion_fd(dev, buf_data);
#endif
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp filp info destroy by kref
 *
 * @param[in] vdsp_kref: kref of vdsp filp info
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void vdsp_filp_info_destroy(struct vdsp_filp_info *vdsp_filp_data)
{
	struct hobot_vdsp_dev_data *vdev = vdsp_filp_data->vdev;
	struct vdsp_smmu_info *smmu_entry;
	struct rb_node *nsmmu;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (!RB_EMPTY_NODE(&vdsp_filp_data->filpnode)) {
		for (nsmmu = rb_first(&vdsp_filp_data->vdsp_smmu_root); nsmmu != NULL; ) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			smmu_entry = rb_entry(nsmmu, struct vdsp_smmu_info, smmunode);
			nsmmu = rb_next(nsmmu);
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			if (!RB_EMPTY_NODE(&smmu_entry->smmunode)) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
				//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
				//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
				dev_dbg(vdev->dev, "%s-%d vdsp%d fd-%d, va=0x%llx, size=0x%llx iova:%llx\n", __func__, __LINE__,
					vdev->dsp_id, smmu_entry->mem_fd, smmu_entry->mem_va, smmu_entry->mem_size, smmu_entry->dmabuf.dma_addr);
				vdsp_ion_iommu_unmap(vdev->dev, &smmu_entry->dmabuf);
				rb_erase(&smmu_entry->smmunode, &vdsp_filp_data->vdsp_smmu_root);
				kfree(smmu_entry);
			}
		}
	}

	kfree(vdsp_filp_data);
}

static size_t vdsp_list_size(const struct list_head *head)
{
	size_t count = 0;
	const struct list_head *pos;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	list_for_each(pos, head)
		count++;

	return count;
}

static struct vdsp_filp_info* vdsp_ref_to_filp_info(struct kref *vdsp_kref)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct vdsp_filp_info *vdsp_filp_data = container_of(vdsp_kref, struct vdsp_filp_info, ref);
	return vdsp_filp_data;
}

static void vdsp_filp_info_cleanup(struct kref *vdsp_kref)
{
	struct vdsp_filp_info *vdsp_filp_data = vdsp_ref_to_filp_info(vdsp_kref);
	vdsp_filp_info_destroy(vdsp_filp_data);
}

static void vdsp_delay_work(struct work_struct *work)
{
	struct delayed_work *dwork = to_delayed_work(work);
	struct hobot_vdsp_dev_data *vdev = container_of(dwork, struct hobot_vdsp_dev_data, dwork);
	struct vdsp_delay_work_item *work_item, *tmp_item;
	ktime_t cur_ktime = ktime_get_boottime();

	mutex_lock(&vdev->vdsp_smmu_lock);

	list_for_each_entry_safe(work_item, tmp_item, &vdev->unmap_delay_list, item_list_head) {
		if (!ktime_after(cur_ktime, work_item->expire_time)) {
			continue;
		}
		list_del(&work_item->item_list_head);
		dev_info(vdev->dev, "destroy delay(%dms) filp_info:%pK done, list_size:%ld\n",
			vdev->unmap_delay, work_item->filp_info, vdsp_list_size(&vdev->unmap_delay_list));
		vdsp_filp_info_destroy(work_item->filp_info);
		kfree(work_item);
	}

	if (vdsp_list_size(&vdev->unmap_delay_list) > 0u) {
		tmp_item = list_first_entry(&vdev->unmap_delay_list, struct vdsp_delay_work_item, item_list_head);
		queue_delayed_work(vdev->wq, &vdev->dwork,
			msecs_to_jiffies((unsigned int)ktime_ms_delta(tmp_item->expire_time, cur_ktime)));
	}

	mutex_unlock(&vdev->vdsp_smmu_lock);
}

static void vdsp_queue_delayed_work(
	struct hobot_vdsp_dev_data *vdev, struct vdsp_filp_info *vdsp_filp_data)
{
	bool rc = false;
	struct vdsp_delay_work_item *item = kzalloc(sizeof(*item), GFP_KERNEL);

	INIT_LIST_HEAD(&item->item_list_head);
	item->filp_info = vdsp_filp_data;
	item->expire_time = ktime_add_ms(ktime_get_boottime(), vdev->unmap_delay);
	list_add_tail(&item->item_list_head, &vdev->unmap_delay_list);

	rc = queue_delayed_work(vdev->wq, &vdev->dwork, msecs_to_jiffies(vdev->unmap_delay));
	dev_info(vdev->dev, "destroy delay(%dms) filp_info:%pK start, list_size:%ld, qrc:%d\n",
		vdev->unmap_delay, item->filp_info, vdsp_list_size(&vdev->unmap_delay_list), rc);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief try to destroy vdsp filp info by vdsp_kref
 *
 * @param[in] vdsp_filp_data: data of vdsp filp info
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_filp_info_put(struct vdsp_filp_info *vdsp_filp_data, int32_t delay_flag)
{
	int32_t ret = 0;
	struct hobot_vdsp_dev_data *vdev = vdsp_filp_data->vdev;

	// remove filpnode from vdsp_filp_root first
	rb_erase(&vdsp_filp_data->filpnode, &vdev->vdsp_filp_root);

	if ((VDSP_WITH_UNMAP_DELAY == delay_flag) && (0u != vdev->unmap_delay)) {
		vdsp_queue_delayed_work(vdev, vdsp_filp_data);
	} else {
		ret = kref_put(&vdsp_filp_data->ref, vdsp_filp_info_cleanup);
	}

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp filp info add to rbtree
 *
 * @param[in] vdev: vdsp device driver_data
 * @param[in] vdsp_filp_info: data of vdsp filp info
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_filp_info_add(struct hobot_vdsp_dev_data *vdev,
	struct vdsp_filp_info * vdsp_filp_data)
{
	struct rb_node *parent = NULL;
	struct rb_node **p;
	struct vdsp_filp_info *entry;

	p = &vdev->vdsp_filp_root.rb_node;
	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		entry = rb_entry(parent, struct vdsp_filp_info, filpnode);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)vdsp_filp_data->filp < (uint64_t)entry->filp) {
			p = &(*p)->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		} else if ((uint64_t)vdsp_filp_data->filp > (uint64_t)entry->filp) {
			p = &(*p)->rb_right;
		} else {
			dev_err(vdev->dev, "%s-%d: vdsp%d failed.\n",
				__func__, __LINE__, vdev->dsp_id);
			return -EINVAL;
		}
	}
	rb_link_node(&vdsp_filp_data->filpnode, parent, p);
	rb_insert_color(&vdsp_filp_data->filpnode, &vdev->vdsp_filp_root);

	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief lookup vdsp filp info from rbtree
 *
 * @param[in] vdev: vdsp device driver_data
 * @param[in] filp: file pointer
 *
 * @retval vdsp_filp_info: succeed
 * @retval other: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct vdsp_filp_info *vdsp_filp_info_lookup(struct hobot_vdsp_dev_data *vdev,
	struct file *filp)
{
	struct vdsp_filp_info *entry;
	struct rb_node *n = vdev->vdsp_filp_root.rb_node;

	while (n != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		entry = rb_entry(n, struct vdsp_filp_info, filpnode);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)filp < (uint64_t)entry->filp)
			n = n->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if ((uint64_t)filp > (uint64_t)entry->filp)
			n = n->rb_right;
		else
			return entry;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(vdev->dev, "%s vdsp%d Can't lookup vdsp filp data.\n",
		__func__, vdev->dsp_id);
	return NULL;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp smmu info create
 *
 * @param[in] vdsp_filp_data: data of vdsp filp info
 * @param[in] fdmem: file descriptor of allocated mem
 * @param[in] va: virtual address of allocated mem
 * @param[in] size: map size
 *
 * @retval vdsp_smmu_info: succeed
 * @retval other: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct vdsp_smmu_info *vdsp_smmu_info_create(struct vdsp_filp_info *vdsp_filp_data,
	int32_t fdmem, uint64_t va, uint64_t size)
{
	struct vdsp_smmu_info *vdsp_smmu_data;
	struct hobot_vdsp_dev_data *vdev = vdsp_filp_data->vdev;
	int32_t vdsp_id = vdev->dsp_id;
	struct device *pdev = vdev->dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	vdsp_smmu_data = (struct vdsp_smmu_info *)kzalloc(sizeof(struct vdsp_smmu_info), GFP_KERNEL);
	if (NULL == vdsp_smmu_data) {
		dev_err(pdev, "%s vdsp%d Can't alloc vdsp smmu data mem\n", __func__, vdsp_id);
		return NULL;
	}

	kref_init(&vdsp_smmu_data->ref);
	vdsp_smmu_data->filpinfo = vdsp_filp_data;
	vdsp_smmu_data->mem_fd = fdmem;
	vdsp_smmu_data->mem_va = va;
	vdsp_smmu_data->mem_size = size;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(pdev, "%s-%d vdsp%d fd-%d, va=0x%llx, size=0x%llx.\n", __func__, __LINE__,
		vdsp_id, fdmem, va, size);
	return vdsp_smmu_data;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp smmu info destroy by kref
 *
 * @param[in] vdsp_kref: kref of vdsp smmu info
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_smmu_info_destroy(struct kref *vdsp_kref)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct vdsp_smmu_info *vdsp_smmu_data =
			container_of(vdsp_kref, struct vdsp_smmu_info, ref);
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct hobot_vdsp_dev_data *vdev = vdsp_smmu_data->filpinfo->vdev;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(vdev->dev, "%s-%d vdsp%d fd-%d, va=0x%llx, size=0x%llx.\n", __func__, __LINE__,
		vdev->dsp_id, vdsp_smmu_data->mem_fd, vdsp_smmu_data->mem_va, vdsp_smmu_data->mem_size);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (!RB_EMPTY_NODE(&vdsp_smmu_data->smmunode))
		rb_erase(&vdsp_smmu_data->smmunode, &vdsp_smmu_data->filpinfo->vdsp_smmu_root);

	kfree(vdsp_smmu_data);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp smmu info add to rbtree
 *
 * @param[in] vdev: vdsp device driver_data
 * @param[in] vdsp_smmu_data: data of vdsp smmu info
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t vdsp_smmu_info_add(struct vdsp_smmu_info * vdsp_smmu_data)
{
	struct vdsp_filp_info *vdsp_filp_data = vdsp_smmu_data->filpinfo;
	struct hobot_vdsp_dev_data *vdev = vdsp_filp_data->vdev;
	struct rb_node *parent = NULL;
	struct rb_node **p;
	struct vdsp_smmu_info *entry;

	p = &vdsp_filp_data->vdsp_smmu_root.rb_node;
	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		entry = rb_entry(parent, struct vdsp_smmu_info, smmunode);

		if (vdsp_smmu_data->mem_fd < entry->mem_fd) {
			p = &(*p)->rb_left;
		} else if (vdsp_smmu_data->mem_fd > entry->mem_fd) {
			p = &(*p)->rb_right;
		} else {
			dev_err(vdev->dev, "%s: vdsp%d mem_fd %d failed\n", __func__,
				vdev->dsp_id, vdsp_smmu_data->mem_fd);
			return -EINVAL;
		}
	}
	rb_link_node(&vdsp_smmu_data->smmunode, parent, p);
	rb_insert_color(&vdsp_smmu_data->smmunode, &vdsp_filp_data->vdsp_smmu_root);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(vdev->dev, "%s-%d vdsp%d fd-%d, va=0x%llx, size=0x%llx.\n", __func__, __LINE__,
		vdev->dsp_id, vdsp_smmu_data->mem_fd, vdsp_smmu_data->mem_va, vdsp_smmu_data->mem_size);
	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief lookup vdsp smmu info from rbtree
 *
 * @param[in] vdev: vdsp device driver_data
 * @param[in] fdmem: file descriptor of allocated mem
 *
 * @retval vdsp_smmu_info: succeed
 * @retval other: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct vdsp_smmu_info *vdsp_smmu_info_lookup(struct vdsp_filp_info *vdsp_filp_data,
	int32_t fdmem)
{
	struct rb_node *n = vdsp_filp_data->vdsp_smmu_root.rb_node;
	struct vdsp_smmu_info *entry;

	while (n != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		entry = rb_entry(n, struct vdsp_smmu_info, smmunode);
		if (fdmem < entry->mem_fd)
			n = n->rb_left;
		else if (fdmem > entry->mem_fd)
			n = n->rb_right;
		else
			return entry;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(vdsp_filp_data->vdev->dev, "%s vdsp%d Can't lookup vdsp smmu data: fdmem-%d\n",
		__func__, vdsp_filp_data->vdev->dsp_id, fdmem);
	return NULL;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief try to destroy vdsp smmu info by kref
 *
 * @param[in] vdsp_smmu_data: data of vdsp smmu info
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_smmu_info_put(struct vdsp_smmu_info *vdsp_smmu_data)
{
	int32_t ret = 0;
	struct hobot_vdsp_dev_data *vdev = vdsp_smmu_data->filpinfo->vdev;

	mutex_lock(&vdev->vdsp_smmu_lock);
	ret = kref_put(&vdsp_smmu_data->ref, vdsp_smmu_info_destroy);
	mutex_unlock(&vdev->vdsp_smmu_lock);

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp smmu info destroy all
 *
 * @param[in] vdev: vdsp device driver_data
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void vdsp_smmu_info_destroy_all(struct hobot_vdsp_dev_data *vdev)
{
	struct vdsp_filp_info *filp_entry;
	struct rb_node *nfilp;

	mutex_lock(&vdev->vdsp_smmu_lock);

	for (nfilp = rb_first(&vdev->vdsp_filp_root); nfilp != NULL;) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		filp_entry = rb_entry(nfilp, struct vdsp_filp_info, filpnode);
		nfilp = rb_next(nfilp);
		vdsp_filp_info_put(filp_entry, VDSP_NO_UNMAP_DELAY);
	}

	mutex_unlock(&vdev->vdsp_smmu_lock);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp smmu map corresponding to ion fd
 *
 * @param[in] vdev: vdsp device driver_data
 * @param[in] fdmem: file descriptor of allocated mem
 * @param[in] va: virtual address of allocated mem
 * @param[in] size: map size
 * @param[out] smmuiova: mapped device address by the smmu
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_smmu_map_ionfd(struct file *filp,
	int32_t fdmem, uint64_t va, uint64_t size, uint64_t *smmuiova)
{
	int32_t ret = 0;
	struct hobot_vdsp_dev_data *vdev = filp_2_dev_data(filp);
	struct vdsp_filp_info *vdsp_filp_data;
	struct vdsp_smmu_info *vdsp_smmu_data;
	int32_t vdsp_id = vdev->dsp_id;
	struct device *pdev = vdev->dev;
	struct mutex *plock = (struct mutex *)&vdev->vdsp_smmu_lock;
	struct ion_dma_buf_data *pdmabuf;

	mutex_lock(plock);

	vdsp_filp_data = vdsp_filp_info_lookup(vdev, filp);
	if (IS_ERR_OR_NULL(vdsp_filp_data)) {
		mutex_unlock(plock);
		dev_err(pdev, "vdsp%d Failed to lookup filp rbtree.\n", vdsp_id);
		return -EINVAL;
	}

	vdsp_smmu_data = vdsp_smmu_info_create(vdsp_filp_data, fdmem, va, size);
	if (NULL == vdsp_smmu_data) {
		mutex_unlock(plock);
		dev_err(pdev, "%s: vdsp%d smmu info create error[%ld]\n",
			__func__, vdsp_id, PTR_ERR(vdsp_smmu_data));
		return -ENOMEM;
	}
	pdmabuf = &vdsp_smmu_data->dmabuf;

	ret = vdsp_ion_iommu_map(
		vdev, pdev, pdmabuf, vdev->vdsp_ion_client, fdmem, IOMMU_WRITE | IOMMU_READ);
	if (ret < 0) {
		kfree((void *)vdsp_smmu_data);
		mutex_unlock(plock);
		dev_err(pdev, "vdsp%d Failed to map smmu.\n", vdsp_id);
		return -EFAULT;
	}

	ret = vdsp_smmu_info_add(vdsp_smmu_data);
	if (ret < 0) {
		vdsp_ion_iommu_unmap(pdev, pdmabuf);
		kfree((void *)vdsp_smmu_data);
		mutex_unlock(plock);
		dev_err(pdev, "vdsp%d Failed to add smmu rbtree.\n", vdsp_id);
		return -EFAULT;
	}

	*smmuiova = pdmabuf->dma_addr;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(pdev, "%s-%d vdsp%d fdmem-%d, va=0x%llx, size=0x%llx iova=0x%llx.\n",
		__func__, __LINE__, vdsp_id, fdmem, (uint64_t)va, size, *smmuiova);

	mutex_unlock(plock);

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp smmu unmap corresponding to ion fd
 *
 * @param[in] vdev: vdsp device driver_data
 * @param[in] fdmem: file descriptor of allocated mem
 * @param[in] va: virtual address of allocated mem
 * @param[in] size: map size
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_smmu_unmap_ionfd(struct file *filp,
    int32_t fdmem, uint64_t va, uint64_t size)
{
	int32_t ret = 0;
	struct hobot_vdsp_dev_data *vdev = filp_2_dev_data(filp);
	struct vdsp_filp_info *vdsp_filp_data;
	struct vdsp_smmu_info *vdsp_smmu_data;
	int32_t vdsp_id = vdev->dsp_id;
	struct device *pdev = vdev->dev;
	struct mutex *plock = (struct mutex *)&vdev->vdsp_smmu_lock;

	mutex_lock(plock);

	vdsp_filp_data = vdsp_filp_info_lookup(vdev, filp);
	if (IS_ERR_OR_NULL(vdsp_filp_data)) {
		mutex_unlock(plock);
		dev_err(pdev, "vdsp%d Failed to lookup filp rbtree.\n", vdsp_id);
		return -EINVAL;
	}

	vdsp_smmu_data = vdsp_smmu_info_lookup(vdsp_filp_data, fdmem);
	if (IS_ERR_OR_NULL(vdsp_smmu_data)) {
		mutex_unlock(plock);
		dev_err(pdev, "vdsp%d Failed to lookup smmu rbtree.\n", vdsp_id);
		return -EINVAL;
	}

	if ((fdmem != vdsp_smmu_data->mem_fd)
		|| (va != vdsp_smmu_data->mem_va)
		|| (size != vdsp_smmu_data->mem_size)) {
		mutex_unlock(plock);
		dev_err(pdev, "vdsp%d Failed to match input(%d, 0x%llx, 0x%llx) <-> expect(%d, 0x%llx, 0x%llx)\n",
			vdsp_id, fdmem, va, size, vdsp_smmu_data->mem_fd,
			vdsp_smmu_data->mem_va, vdsp_smmu_data->mem_size);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(pdev, "%s-%d vdsp%d fdmem-%d, va=0x%llx, size=0x%llx iova=0x%llx\n",
		__func__, __LINE__, vdsp_id, fdmem, (uint64_t)va, size, vdsp_smmu_data->dmabuf.dma_addr);

	vdsp_ion_iommu_unmap(pdev, &vdsp_smmu_data->dmabuf);

	mutex_unlock(plock);

	ret = vdsp_smmu_info_put(vdsp_smmu_data);
	if (ret < 0) {
		dev_err(pdev, "vdsp%d Failed to destroy smmu info\n", vdsp_id);
		return -EFAULT;
	}

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp smmu int
 *
 * @param[in] vdev: vdsp device driver_data
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_smmu_init(struct hobot_vdsp_dev_data *vdev)
{
	char str_ionc[VDSP_PATH_BUF_SIZE] = {0};
	struct ion_device *local_hb_ion_dev;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (dma_set_coherent_mask(vdev->dev, DMA_BIT_MASK(32))) {
		dev_err(vdev->dev, "%s: vdsp%d DMA mask 32bit fail.\n", __func__, vdev->dsp_id);
		return -EFAULT;
	} else {
		dev_info(vdev->dev, "%s: vdsp%d DMA mask 32bit.\n", __func__, vdev->dsp_id);
	}

	snprintf(str_ionc, VDSP_PATH_BUF_SIZE, "%s%d", VDSP_DEV_NAME, vdev->dsp_id);
	local_hb_ion_dev = hobot_ion_get_ion_device();
	vdev->vdsp_ion_client = ion_client_create(local_hb_ion_dev, str_ionc);
	if (IS_ERR((void *)vdev->vdsp_ion_client)) {
		dev_err(vdev->dev, "%s: vdsp%d create ion client failed!!\n", __func__, vdev->dsp_id);
		return -ENOMEM;
	}

	vdev->vdsp_filp_root = RB_ROOT;
	mutex_init(&vdev->vdsp_smmu_lock);

	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp smmu deint
 *
 * @param[in] vdev: vdsp device driver_data
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_smmu_deinit(struct hobot_vdsp_dev_data *vdev)
{
	vdsp_smmu_info_destroy_all(vdev);
	ion_client_destroy(vdev->vdsp_ion_client);
	mutex_destroy(&vdev->vdsp_smmu_lock);
}

static int32_t vdsp_poll_notifier(int32_t dsp_id, struct hb_vdsp_notification *notification)
{
	int32_t ret;
	struct hobot_vdsp_dev_data* vdev = get_vdsp_dev_data(dsp_id);
	struct vdsp_file_open_pdata *pdata;

	dev_info(vdev->dev, "vdsp%d notification type %s(%d)\n",
		 dsp_id, hobot_remoteproc_vdsp_notification_str(notification), notification->type);

	mutex_lock(&vdev->vdsp_smmu_lock);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	list_for_each_entry(pdata, &vdev->readers, reader_list) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
		kfifo_in(&pdata->notification_fifo, notification, 1);
#if defined __QNX__
		vdsp_dev_notify_trigger(pdata->filp);
#else
		wake_up_interruptible(&pdata->poll_wq);
#endif
	}

	if (notification->type == HB_VDSP_NOTIFICATION_RUNNING) {
		vdsp_send_trace_shm(vdev);
	}

	ret = vdsp_update_ipcf_msg_mode(vdev, notification);

	mutex_unlock(&vdev->vdsp_smmu_lock);

	return ret;
}

static int32_t vdsp_ipcf_init(struct hobot_vdsp_dev_data *pdata)
{
	int32_t ret = 0;
	const char *ipcf_devname = "/dev/ipcdrv";

#if defined __QNX__
	ipcf_handle handle = -EINVAL;
	handle = open(ipcf_devname, O_RDWR);
	if (handle < 0) {
		ret = -EFAULT;
	}
#else
	ipcf_handle handle = NULL;
	handle = filp_open(ipcf_devname, O_RDWR, 0);
	if (IS_ERR_OR_NULL(handle)) {
		ret = -EFAULT;
	}
#endif

	if (0 == ret) {
		pdata->msg_ctx.ipcf_hndl = handle;
	} else {
		dev_err(pdata->dev, "open '%s' failed with ret:%d\n", ipcf_devname, ret);
	}

	return ret;
}

static void vdsp_ipcf_deinit(struct hobot_vdsp_dev_data *pdata)
{
	ipcf_handle handle = pdata->msg_ctx.ipcf_hndl;

#if defined __QNX__
	if (handle >= 0) {
		close(handle);
	}
#else
	if (!IS_ERR_OR_NULL(handle)) {
		filp_close(handle, NULL);
	}
#endif
}

static int vdsp_ioctl_ipcf(
	struct hobot_vdsp_dev_data *pdata, int request, uint8_t *data, uint32_t length)
{
	int32_t ret = 0;
	ipcf_handle handle;

	if (NULL == pdata) {
		pr_err("invalid vdsp pdata\n");
		return -EFAULT;
	}

	handle = pdata->msg_ctx.ipcf_hndl;
#if defined __QNX__
	if (handle < 0) {
#else
	if (IS_ERR_OR_NULL(handle)) {
#endif
		dev_warn(pdata->dev, "invalid ipcf handler, cannot ioctl to ipcf drv\n");
		return -EFAULT;
	}

#if defined __QNX__
	int32_t __ret_value = 0;
	ret = devctl(handle, request, (void*)data, length, &__ret_value);
	ret = (ret == EOK) ? __ret_value : -ret;
	errno = -ret;
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = vfs_ioctl(handle, request, (unsigned long)data);
#endif

	return ret;
}

static int32_t vdsp_msg_mode_ipcf_ctrl(
	struct hobot_vdsp_dev_data *pdata, int32_t msg_mode)
{
	struct ipcf_vdsp_ctrl ipcf_ctrl = {
		.dsp_id = (uint32_t)pdata->dsp_id,
		.enable_flag = (uint32_t)msg_mode,
	};
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return vdsp_ioctl_ipcf(pdata, IPCF_VDSP_MSG_CTRL, (uint8_t*)&ipcf_ctrl, sizeof(ipcf_ctrl));
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static int32_t vdsp_update_ipcf_msg_mode(struct hobot_vdsp_dev_data* pdata, hb_vdsp_notification_t *notification)
{
	int32_t ret = 0;
	int32_t rc;
	uint32_t fw_msg_mode = 0;
	int32_t msg_mode = -1;
	struct hobot_vdsp_msg_ctx *msg_ctx = &pdata->msg_ctx;

	if (HB_VDSP_NOTIFICATION_RUNNING == notification->type) {
		rc = vdsp_get_fw_msg_mode_from_core(pdata, &fw_msg_mode);
		if (rc == 0 && fw_msg_mode == (uint32_t)VDSP_MSG_MODE_ON) {
			msg_mode = VDSP_MSG_MODE_ON;
		}

		if (0u != notification->msg_mode && fw_msg_mode != (uint32_t)VDSP_MSG_MODE_ON) {
			dev_err(pdata->dev, "vdsp%d fw boot with msg mode request but fw_msg_mode is not on\n", pdata->dsp_id);
			return -EINVAL;
		}
	} else if (HB_VDSP_NOTIFICATION_OFFLINE == notification->type) {
		if (VDSP_MSG_MODE_ON == msg_ctx->ipcf_ctrl_msg_mode) {
			msg_mode = VDSP_MSG_MODE_OFF;
		}
	} else {
		// not care
	}

	if (msg_mode >= 0) {
		rc = vdsp_msg_mode_ipcf_ctrl(pdata, msg_mode);
		if (rc < 0) {
			dev_err(pdata->dev, "vdsp%d ipcf ctrl msg_mode:%d failed\n", pdata->dsp_id, msg_mode);
		} else {
			msg_ctx->ipcf_ctrl_msg_mode = msg_mode;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t vdsp_msg_create_connection(
	struct hobot_vdsp_dev_data *pdata, uint32_t cid, uint32_t pid)
{
	struct ipcf_vdsp_ctrl ctrl = {
		.dsp_id = (uint32_t)pdata->dsp_id,
		.pid = pid,
		.cid = cid,
	};
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return vdsp_ioctl_ipcf(pdata, IPCF_VDSP_MSG_CONN_CREATE, (uint8_t *)&ctrl, sizeof(ctrl));
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t vdsp_msg_destroy_connection(
	struct hobot_vdsp_dev_data *pdata, uint32_t cid, uint32_t pid, int32_t cleanup)
{
	struct ipcf_vdsp_ctrl ctrl = {
		.dsp_id = (uint32_t)pdata->dsp_id,
		.pid = pid,
		.cid = cid,
		.cleanup = cleanup,
	};
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return vdsp_ioctl_ipcf(pdata, IPCF_VDSP_MSG_CONN_DESTROY, (uint8_t *)&ctrl, sizeof(ctrl));
}

static int32_t vdsp_msg_send_to_ipcf(
	struct hobot_vdsp_dev_data *pdata, const uint8_t *data, uint32_t length)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return vdsp_ioctl_ipcf(pdata, IPCF_VDSP_MSG_SEND, (uint8_t *)data, length);
}

static int32_t vdsp_msg_recv_from_ipcf(
	struct hobot_vdsp_dev_data *pdata, uint8_t *data, uint32_t length, int32_t timeout)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return vdsp_ioctl_ipcf(pdata, IPCF_VDSP_MSG_RECV, data, length);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t vdsp_msg_recv_abort(int32_t vdsp_id, uint32_t cid)
{
	struct ipcf_vdsp_ctrl ctrl = {
		.dsp_id = (uint32_t)vdsp_id,
		.cid = cid,
	};
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return vdsp_ioctl_ipcf(
		get_vdsp_dev_data(vdsp_id), IPCF_VDSP_MSG_RECV_ABORT, (uint8_t *)&ctrl, sizeof(ctrl));
}

static int32_t copy_to_user_with_offset(
	void __user *dest, const void *src, size_t size, loff_t offset)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
    void __user *target = dest + offset;

    if (offset < 0) {
        return -EINVAL;
    }

    if (copy_to_user(target, src, size)) {
        return -EFAULT;
    }

    return 0;
}

static void vdsp_msg_hdr_set_vdsp_id(struct vdsp_msg_hdr *msg_hdr, uint32_t vdsp_id)
{
#if defined __QNX__
	msg_hdr->dsp_id = vdsp_id;
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	copy_to_user_with_offset(msg_hdr, &vdsp_id, sizeof(msg_hdr->dsp_id), offsetof(struct vdsp_msg_hdr, dsp_id));
#endif
}

static void vdsp_msg_hdr_set_cid(struct vdsp_msg_hdr *msg_hdr, uint32_t cid)
{
#if defined __QNX__
	msg_hdr->cid = cid;
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	copy_to_user_with_offset(msg_hdr, &cid, sizeof(msg_hdr->cid), offsetof(struct vdsp_msg_hdr, cid));
#endif
}

static void vdsp_msg_hdr_set_seq(struct vdsp_msg_hdr *msg_hdr, uint32_t seq)
{
#if defined __QNX__
	msg_hdr->seq = seq;
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	copy_to_user_with_offset(msg_hdr, &seq, sizeof(msg_hdr->seq), offsetof(struct vdsp_msg_hdr, seq));
#endif
}

static int32_t vdsp_msg_hdr_dup(struct vdsp_msg_hdr *msg_hdr, struct vdsp_msg_hdr *msg_hdr_cache)
{
	if (0 == access_ok((const void *)msg_hdr, sizeof(*msg_hdr))) {
		memcpy(msg_hdr_cache, msg_hdr, sizeof(*msg_hdr));
	} else if (copy_from_user(msg_hdr_cache, msg_hdr, sizeof(*msg_hdr_cache))) {
		pr_err("vdsp%d %s copy_from_user failed\n", msg_hdr_cache->dsp_id, __func__);
		return -EFAULT;
	} else {
		//
	}

	return 0;
}

static int32_t vdsp_msg_send_real(
	struct file *filp, struct vdsp_msg_hdr *msg_hdr)
{
	int32_t ret = 0;
	struct vdsp_msg_hdr msg_hdr_cache;

	struct hobot_vdsp_dev_data *vdev = filp_2_dev_data(filp);
	struct vdsp_file_open_pdata* open_pdata = filp_2_open_pdata(filp);

	osal_atomic_inc(&open_pdata->msg_send_cnt);
	vdsp_msg_hdr_set_vdsp_id(msg_hdr, (uint32_t)vdev->dsp_id);
	vdsp_msg_hdr_set_cid(msg_hdr, (uint32_t)open_pdata->cid);
	vdsp_msg_hdr_set_seq(msg_hdr, (uint32_t)osal_atomic_read(&open_pdata->msg_send_cnt));

	ret = vdsp_msg_hdr_dup(msg_hdr, &msg_hdr_cache);
	if (ret < 0) {
		return ret;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = vdsp_msg_send_to_ipcf(
		vdev, (uint8_t *)msg_hdr, sizeof(*msg_hdr) + msg_hdr_cache.payload_size);
	if (ret > 0) {
		osal_atomic_inc(&vdev->msg_ctx.send_cnt_cur);
	}

	return ret;
}

static int32_t vdsp_msg_recv_msg_real(
	struct file *filp, struct vdsp_msg_hdr *msg_hdr)
{
	int32_t ret = 0;
	struct vdsp_msg_hdr msg_hdr_cache;

	struct hobot_vdsp_dev_data *vdev = filp_2_dev_data(filp);
	struct vdsp_file_open_pdata *open_pdata = filp_2_open_pdata(filp);

	ret = vdsp_msg_hdr_dup(msg_hdr, &msg_hdr_cache);
	if (ret < 0) {
		return ret;
	}

	vdsp_msg_hdr_set_vdsp_id(msg_hdr, (uint32_t)vdev->dsp_id);
	vdsp_msg_hdr_set_cid(msg_hdr, (uint32_t)open_pdata->cid);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = vdsp_msg_recv_from_ipcf(
		vdev, (uint8_t *)msg_hdr, sizeof(*msg_hdr) + msg_hdr_cache.payload_size, msg_hdr_cache.timeout);
	if (ret > 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		ret -= sizeof(*msg_hdr);
		osal_atomic_inc(&vdev->msg_ctx.recv_cnt_cur);
	}

	return ret;
}

static int32_t vdsp_msg_alloc_cid(struct hobot_vdsp_dev_data *pdata, uint32_t *cid)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	uint32_t idx = osal_find_first_zero_bit((uint64_t *)&pdata->msg_ctx.cid_bitmap, VDSP_MSG_CID_MAX_NUM);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(pdata->dev, "vdsp%d msg alloc cid(%d)\n", pdata->dsp_id, idx);
	if (idx < VDSP_MSG_CID_MAX_NUM) {
		osal_set_bit(idx, (uint64_t *)&pdata->msg_ctx.cid_bitmap);
		*cid = idx;
	} else {
		ret = -EFAULT;
		dev_err(pdata->dev, "vdsp%d msg alloc fail cid(%d) out of range[0,%d)\n",
			pdata->dsp_id, idx, VDSP_MSG_CID_MAX_NUM);
	}

	return ret;
}

static int32_t vdsp_msg_free_cid(struct hobot_vdsp_dev_data *pdata, uint32_t *cid)
{
	int32_t ret = 0;
	size_t bit_num = sizeof(pdata->msg_ctx.cid_bitmap) * 8u;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(pdata->dev, "vdsp%d msg free cid(%d)\n", pdata->dsp_id, *cid);
	if (*cid < bit_num) {
		osal_clear_bit(*cid, (uint64_t *)&pdata->msg_ctx.cid_bitmap);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		*cid = VDSP_MSG_INVALID_CID;
	} else {
		ret = -EFAULT;
		dev_err(pdata->dev, "vdsp%d msg free fail cid(%d) out of range[0,%ld)\n",
			pdata->dsp_id, *cid, bit_num);
	}

	return ret;
}

static inline bool vdsp_is_valid_msg_cid(struct vdsp_file_open_pdata* open_pdata)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return open_pdata->cid != VDSP_MSG_INVALID_CID;
}

static int32_t vdsp_msg_connection_create(struct file *filp)
{
	int32_t ret = -EINVAL;
	struct vdsp_file_open_pdata *open_pdata = filp_2_open_pdata(filp);
	struct hobot_vdsp_dev_data *pdata = filp_2_dev_data(filp);
	struct hobot_vdsp_msg_ctx *msg_ctx = &pdata->msg_ctx;

	mutex_lock(&msg_ctx->msg_ctx_lock);

	if (!vdsp_is_valid_msg_cid(open_pdata)) {
		if (0 == vdsp_msg_alloc_cid(pdata, &open_pdata->cid)) {
			ret = vdsp_msg_create_connection(pdata, (uint32_t)open_pdata->cid, (uint32_t)open_pdata->pid);
			if (ret < 0) {
				vdsp_msg_free_cid(pdata, &open_pdata->cid);
				dev_err(pdata->dev, "vdsp%d cid:%d create connection failed and msg mode off\n",
					pdata->dsp_id, open_pdata->cid);
			} else {
				ret = 0;
			}
		} else {
			dev_err(pdata->dev, "vdsp%d msg alloc cid failed\n", pdata->dsp_id);
		}
	} else {
		dev_err(pdata->dev, "vdsp%d cid:%d connection already created\n",
			pdata->dsp_id, open_pdata->cid);
	}

	mutex_unlock(&msg_ctx->msg_ctx_lock);

	return ret;
}

static int32_t vdsp_msg_connection_destroy(struct file *filp)
{
	int32_t ret = -EINVAL;
	int32_t status;
	struct vdsp_file_open_pdata* open_pdata = filp_2_open_pdata(filp);
	struct hobot_vdsp_dev_data* pdata = filp_2_dev_data(filp);
	struct hobot_vdsp_msg_ctx *msg_ctx = &pdata->msg_ctx;
	uint32_t cid = (uint32_t)open_pdata->cid;

	mutex_lock(&msg_ctx->msg_ctx_lock);

	if (vdsp_is_valid_msg_cid(open_pdata)) {
		(void)hobot_remoteproc_get_vdsp_status(pdata->dsp_id, &status);
		ret = vdsp_msg_destroy_connection(pdata, cid, (uint32_t)open_pdata->pid, (0 == status) ? 0 : 1);
		if (ret != 0) {
			dev_err(pdata->dev, "vdsp%d cid:%d destroy connection failed\n", pdata->dsp_id, cid);
		} else {
			vdsp_msg_free_cid(pdata, &open_pdata->cid);
			ret = 0;
		}
	} else {
		dev_err(pdata->dev, "vdsp%d cid:%d connection already destroy\n", pdata->dsp_id, cid);
	}

	mutex_unlock(&msg_ctx->msg_ctx_lock);

	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t vdsp_get_cid_from_open_pdata(struct vdsp_file_open_pdata *open_pdata)
{
	return (uint32_t)open_pdata->cid;
}

static int32_t vdsp_file_open_pdata_init(
	struct vdsp_file_open_pdata *open_pdata, struct file *filp, struct hobot_vdsp_dev_data *pdata)
{
	int32_t ret = 0;
	struct hobot_vdsp_msg_ctx *msg_ctx = &pdata->msg_ctx;

	open_pdata->pid = current->pid;
	open_pdata->filp = filp;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	open_pdata->miscdev = (struct miscdevice *)filp->private_data;
	filp->private_data = open_pdata;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	INIT_KFIFO(open_pdata->notification_fifo);
	init_waitqueue_head(&open_pdata->poll_wq);
	INIT_LIST_HEAD(&open_pdata->reader_list);

	mutex_lock(&msg_ctx->msg_ctx_lock);
	open_pdata->cid = VDSP_MSG_INVALID_CID;
	osal_atomic_set(&open_pdata->msg_send_cnt, 0);
	mutex_unlock(&msg_ctx->msg_ctx_lock);

	return ret;
}

static int32_t vdsp_file_open_pdata_deinit(
	struct vdsp_file_open_pdata *open_pdata, struct file *filp, struct hobot_vdsp_dev_data *vdev)
{
	int32_t ret = 0;
	struct hobot_vdsp_dev_data* pdata = filp_2_dev_data(filp);
	struct hobot_vdsp_msg_ctx *msg_ctx = &pdata->msg_ctx;
	int32_t send_cnt_total;
	int32_t recv_cnt_total;

	if (vdsp_is_valid_msg_cid(open_pdata)) {
		vdsp_msg_connection_destroy(filp);
	}

	mutex_lock(&msg_ctx->msg_ctx_lock);
	if (0u == pdata->msg_ctx.cid_bitmap) {
		send_cnt_total = osal_atomic_read(&msg_ctx->send_cnt_total);
		send_cnt_total += osal_atomic_read(&msg_ctx->send_cnt_cur);
		recv_cnt_total = osal_atomic_read(&msg_ctx->recv_cnt_total);
		recv_cnt_total += osal_atomic_read(&msg_ctx->recv_cnt_cur);
		osal_atomic_set(&pdata->msg_ctx.send_cnt_total, send_cnt_total);
		osal_atomic_set(&pdata->msg_ctx.recv_cnt_total, recv_cnt_total);
		osal_atomic_set(&pdata->msg_ctx.send_cnt_cur, 0);
		osal_atomic_set(&pdata->msg_ctx.recv_cnt_cur, 0);
	}
	mutex_unlock(&msg_ctx->msg_ctx_lock);

	return ret;
}

static int32_t vdsp_get_msg_status(struct hobot_vdsp_dev_data *pdata, int32_t *status)
{
	int32_t rc;
	uint32_t fw_msg_mode = 0;
	int32_t msg_status = (int32_t)VDSP_MSG_DISABLED;
	struct hobot_vdsp_msg_ctx *msg_ctx = &pdata->msg_ctx;
	int32_t send_cnt_cur, recv_cnt_cur;

	mutex_lock(&msg_ctx->msg_ctx_lock);
	rc = vdsp_get_fw_msg_mode_from_core(pdata, &fw_msg_mode);
	if (rc == 0 && fw_msg_mode == (uint32_t)VDSP_MSG_MODE_ON) {
		send_cnt_cur = osal_atomic_read(&msg_ctx->send_cnt_cur);
		recv_cnt_cur = osal_atomic_read(&msg_ctx->recv_cnt_cur);
		if (send_cnt_cur == recv_cnt_cur) {
			msg_status = (int32_t)VDSP_MSG_IDLE;
		} else {
			msg_status = (int32_t)VDSP_MSG_BUSY;
		}
	}
	mutex_unlock(&msg_ctx->msg_ctx_lock);

	return copy_to_user_with_offset(status, &msg_status, sizeof(msg_status), 0);
}

static int32_t vdsp_msg_send_msg(
	struct file *filp, struct vdsp_msg_hdr *msg_hdr)
{
	struct vdsp_file_open_pdata* open_pdata = filp_2_open_pdata(filp);
	struct hobot_vdsp_dev_data* vdev = filp_2_dev_data(filp);

	if (VDSP_MSG_MODE_ON != vdev->msg_ctx.ipcf_ctrl_msg_mode) {
		dev_err(vdev->dev, "msg send failed due to not on\n");
		return -EINVAL;
	}

	if (!vdsp_is_valid_msg_cid(open_pdata)) {
		dev_err(vdev->dev, "msg send failed due to not on\n");
		return -EINVAL;
	}

	return vdsp_msg_send_real(filp, msg_hdr);
}

static int32_t vdsp_msg_recv_msg(
	struct file *filp, struct vdsp_msg_hdr *msg_hdr)
{
	struct vdsp_file_open_pdata* open_pdata = filp_2_open_pdata(filp);
	struct hobot_vdsp_dev_data* vdev = filp_2_dev_data(filp);

	if (VDSP_MSG_MODE_ON != vdev->msg_ctx.ipcf_ctrl_msg_mode) {
		dev_err(vdev->dev, "msg recv failed due to not on\n");
		return -EINVAL;
	}

	if (!vdsp_is_valid_msg_cid(open_pdata)) {
		dev_err(vdev->dev, "msg recv failed due to not create connection\n");
		return -EINVAL;
	}

	return vdsp_msg_recv_msg_real(filp, msg_hdr);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static const char *vdsp_ioctl_cmd_str(int32_t cmd)
{
	const char *ret = "UNKNOWN";
	const static struct {
		int cmd;
		const char *str;
	}str_table[] = {
		//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ERR_STR(name) { (int)(name), #name }
		ERR_STR(VDSP_IOCTL_MAGIC),
		ERR_STR(VDSP_IOCTL_START_VDSP),
		ERR_STR(VDSP_IOCTL_STOP_VDSP),
		ERR_STR(VDSP_IOCTL_GET_VDSP_STATUS),
		ERR_STR(VDSP_IOCTL_RESET_VDSP),
		ERR_STR(VDSP_IOCTL_SET_FIRMWARE_PATH),
		ERR_STR(VDSP_IOCTL_SET_FIRMWARE_NAME),
		ERR_STR(VDSP_IOCTL_MEM_ALLOC),
		ERR_STR(VDSP_IOCTL_MEM_FREE),
		ERR_STR(VDSP_IOCTL_MMU_MAP),
		ERR_STR(VDSP_IOCTL_MMU_UNMAP),
		ERR_STR(VDSP_IOCTL_GET_VERSION_INFO),
		ERR_STR(VDSP_IOCTL_STL_RESET_VDSP),
		ERR_STR(VDSP_IOCTL_START_VDSP_WITH_MSG_MODE),
		ERR_STR(VDSP_IOCTL_MSG_STATUS_GET),
		ERR_STR(VDSP_IOCTL_MSG_CONNECTION_CREATE),
		ERR_STR(VDSP_IOCTL_MSG_CONNECTION_DESTROY),
		ERR_STR(VDSP_IOCTL_MSG_SEND),
		ERR_STR(VDSP_IOCTL_MSG_RECV),
#undef ERR_STR
	};

	for (uint32_t idx = 0; idx < sizeof(str_table)/sizeof(str_table[0]); ++idx) {
		if (cmd == str_table[idx].cmd) {
			ret = str_table[idx].str;
			break;
		}
	}

	return ret;
}

/**
 * @NO{S05E05C01I}
 * @ASIL{B}
 * @brief vdsp acore driver open
 *
 * @param[in] filinode: inode struct
 * @param[in] filp: the filp struct
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int vdsp_char_open(struct inode *filinode, struct file *filp)
{
	int32_t ret = 0;
	struct vdsp_filp_info *vdsp_filp_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct hobot_vdsp_dev_data *vdev =
		(struct hobot_vdsp_dev_data *)container_of(filp->private_data,
		struct hobot_vdsp_dev_data, miscdev);

	mutex_lock(&vdev->vdsp_smmu_lock);

	vdsp_filp_data = vdsp_filp_info_lookup(vdev, filp);
	if (IS_ERR_OR_NULL(vdsp_filp_data)) {
		dev_dbg(vdev->dev, "vdsp%d will create filp rbtree.\n", vdev->dsp_id);
	} else {
		kref_get(&vdsp_filp_data->ref);
		mutex_unlock(&vdev->vdsp_smmu_lock);
		dev_info(vdev->dev, "vdsp%d find filp rbtree, ref inc.\n", vdev->dsp_id);
		return 0;
	}

	vdsp_filp_data = vdsp_filp_info_create(vdev, filp);
	if (NULL == vdsp_filp_data) {
		mutex_unlock(&vdev->vdsp_smmu_lock);
		dev_err(vdev->dev, "%s: vdsp%d filp info create error[%ld]\n",
			__func__, vdev->dsp_id, PTR_ERR(vdsp_filp_data));
		return -ENOMEM;
	}

	ret = vdsp_filp_info_add(vdev, vdsp_filp_data);
	if (ret < 0) {
		kfree((void *)vdsp_filp_data);
		mutex_unlock(&vdev->vdsp_smmu_lock);
		dev_err(vdev->dev, "vdsp%d Failed to add filp rbtree.\n", vdev->dsp_id);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	struct vdsp_file_open_pdata *dev_data = kzalloc(sizeof(*dev_data), GFP_KERNEL);
	if (NULL != dev_data) {
		(void)vdsp_file_open_pdata_init(dev_data, filp, vdev);
		list_add_tail(&dev_data->reader_list, &vdev->readers);
	} else {
		(void)vdsp_filp_info_put(vdsp_filp_data, VDSP_NO_UNMAP_DELAY);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		kfree((void *)vdsp_filp_data);
		ret = -ENOMEM;
	}

	mutex_unlock(&vdev->vdsp_smmu_lock);

	return ret;
}

static int vdsp_char_release(struct inode *filinode, struct file *filp)
{
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct vdsp_file_open_pdata *pdata = (struct vdsp_file_open_pdata *)filp->private_data;
	struct hobot_vdsp_dev_data *vdev = filp_2_dev_data(filp);
	struct vdsp_filp_info *vdsp_filp_data;

	mutex_lock(&vdev->vdsp_smmu_lock);

	vdsp_file_open_pdata_deinit(pdata, filp, vdev);

	list_del(&pdata->reader_list);
	kfree(filp->private_data);

	vdsp_filp_data = vdsp_filp_info_lookup(vdev, filp);
	if (IS_ERR_OR_NULL(vdsp_filp_data)) {
		mutex_unlock(&vdev->vdsp_smmu_lock);
		dev_err(vdev->dev, "vdsp%d Failed to lookup filp rbtree.\n", vdev->dsp_id);
		return -EINVAL;
	}

	ret = vdsp_filp_info_put(vdsp_filp_data, VDSP_WITH_UNMAP_DELAY);
	if (ret < 0) {
		dev_err(vdev->dev, "vdsp%d Failed to destroy filp info\n", vdev->dsp_id);
		ret = -EFAULT;
	}

	mutex_unlock(&vdev->vdsp_smmu_lock);

	return ret;
}

/**
 * @NO{S05E05C01I}
 * @ASIL{B}
 * @brief vdsp acore driver read callback
 *
 * @param[in] filp: the file struct
 * @param[in] buffer: read out buffer
 * @param[in] length: length of buffer
 * @param[in] offset: read offset
 *
 * @retval ">=0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vdsp_char_read(struct file *filp,
	char __user *buffer, size_t length, loff_t *offset)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct vdsp_file_open_pdata *pdata = (struct vdsp_file_open_pdata *)filp->private_data;
	uint32_t copied = 0;
	uint32_t copy_size = (uint32_t)sizeof(hb_vdsp_notification_t);

	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	int err = kfifo_to_user(&pdata->notification_fifo, buffer, copy_size, &copied);
	if (err < 0 || copied != copy_size) {
		return err;
	}
	return (ssize_t)copied;
}

/**
 * @NO{S05E05C01I}
 * @ASIL{B}
 * @brief vdsp acore driver write callback
 *
 * @param[in] filp: the file struct
 * @param[in] buffer: write buffer
 * @param[in] length: length of buffer
 * @param[in] offset: write offset
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vdsp_char_write(struct file *filp,
	const char *buffer, size_t length, loff_t *offset)
{
	return 0;
}

/**
 * @NO{S05E05C01I}
 * @ASIL{B}
 * @brief vdsp acore driver poll
 *
 * @param[in] filp: the filp struct
 * @param[in] wait: the poll wait
 *
 * @retval "= 0": sleep in wait table
 * @retval "> 0": event occur
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static unsigned int vdsp_char_poll(struct file *filp, poll_table *wait)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct vdsp_file_open_pdata *pdata = (struct vdsp_file_open_pdata *)filp->private_data;
	uint32_t mask = 0;

	poll_wait(filp, &pdata->poll_wq, wait);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!kfifo_is_empty(&pdata->notification_fifo)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		mask = (POLLIN | POLLRDNORM);
	}

	return mask;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp acore driver wake up
 *
 * @param[in] dsp_id: the filp struct
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_char_wake_up_poll(struct work_struct *work)
{
	return;
}

/**
 * @NO{S05E05C01I}
 * @ASIL{B}
 * @brief vdsp acore driver ioctl
 *
 * @param[in] filp: the filp struct
 * @param[in] cmd: the operation cmd
 * @param[in] arg: additional data to pass to ioctl
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static long vdsp_char_ioctl(struct file *filp, unsigned int cmd,
	long unsigned int arg)
{
	int32_t ret = 0;
	struct hobot_vdsp_dev_data *vdev = filp_2_dev_data(filp);

	union {
		struct vdsp_info_version_data version_info;
		struct vdsp_info_ctl ctl_info;
		struct vdsp_info_smmu_data smmu_info;
#ifdef CONFIG_HOBOT_VDSP_STL
		struct vdsp_stl_info_ctl stl_info;
#endif
		struct vdsp_msg_hdr msg_hdr;
		int32_t vdsp_msg_mode;
	} data;
	memset(&data, 0x00, sizeof(data));

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (_IOC_SIZE(cmd) > (uint32_t)sizeof(data)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		dev_err(vdev->dev, "%s: vdsp%d arg size=%d > data size=%ld",
			__func__, vdev->dsp_id, _IOC_SIZE(cmd), sizeof(data));
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	if (copy_from_user(&data, (void __user *)arg, (uint64_t)_IOC_SIZE(cmd))) {
		dev_err(vdev->dev, "%s: vdsp%d copy_from_user failed", __func__, vdev->dsp_id);
		return -EFAULT;
	}

	switch(cmd) {
	case VDSP_IOCTL_MSG_SEND: {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		struct vdsp_msg_hdr *msg_hdr = (struct vdsp_msg_hdr *)arg;
		ret = vdsp_msg_send_msg(filp, msg_hdr);
		break;
	}
	case VDSP_IOCTL_MSG_RECV: {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		struct vdsp_msg_hdr *msg_hdr = (struct vdsp_msg_hdr *)arg;
		ret = vdsp_msg_recv_msg(filp, msg_hdr);
		break;
	}
	case VDSP_IOCTL_MSG_STATUS_GET: {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		int32_t *status = (int32_t *)arg;
		ret = vdsp_get_msg_status(vdev, status);
		break;
	}
	case VDSP_IOCTL_MSG_CONNECTION_CREATE: {
		mutex_lock(&vdev->vdsp_smmu_lock);
		ret = vdsp_msg_connection_create(filp);
		mutex_unlock(&vdev->vdsp_smmu_lock);
		break;
	}
	case VDSP_IOCTL_MSG_CONNECTION_DESTROY: {
		mutex_lock(&vdev->vdsp_smmu_lock);
		ret = vdsp_msg_connection_destroy(filp);
		mutex_unlock(&vdev->vdsp_smmu_lock);
		break;
	}
	case VDSP_IOCTL_START_VDSP_WITH_MSG_MODE: {
		(void)memset(vdev->vpathname, 0x00, VDSP_PATHNAME_BUF_SIZE);
		if (data.ctl_info.pathnamelen > 0) {
#if defined __QNX__
			(void)strncpy(vdev->vpathname, data.ctl_info.pathname, data.ctl_info.pathnamelen);
#else
			if (copy_from_user(vdev->vpathname, (void __user *)data.ctl_info.pathname,
				(uint32_t)data.ctl_info.pathnamelen)) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				dev_err(vdev->dev, "%s: vdsp%d copy_from_user failed", __func__, vdev->dsp_id);
				return -EFAULT;
			}
#endif
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(vdev->dev, "%s-%d: vdsp%d start timeout=%d pathname=%s %d.\n",
			__func__, __LINE__, vdev->dsp_id, data.ctl_info.timeout,
			vdev->vpathname, data.ctl_info.pathnamelen);
		if (VDSP_BOOT_MODE_ASYNC == data.ctl_info.timeout) {
			queue_work(vdev->wq, &(vdev->work_poll));
		}

		ret = hobot_remoteproc_boot_vdsp_with_msg_mode(data.ctl_info.dsp_id,
			data.ctl_info.timeout, vdev->vpathname);
		break;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_START_VDSP:
	{
		(void)memset(vdev->vpathname, 0x00, VDSP_PATHNAME_BUF_SIZE);
		if (data.ctl_info.pathnamelen > 0) {
#if defined __QNX__
			(void)strncpy(vdev->vpathname, data.ctl_info.pathname, data.ctl_info.pathnamelen);
#else
			if (copy_from_user(vdev->vpathname, (void __user *)data.ctl_info.pathname,
				(uint32_t)data.ctl_info.pathnamelen)) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				dev_err(vdev->dev, "%s: vdsp%d copy_from_user failed", __func__, vdev->dsp_id);
				return -EFAULT;
			}
#endif
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(vdev->dev, "%s-%d: vdsp%d start timeout=%d pathname=%s %d.\n",
			__func__, __LINE__, vdev->dsp_id, data.ctl_info.timeout,
			vdev->vpathname, data.ctl_info.pathnamelen);
		if (VDSP_BOOT_MODE_ASYNC == data.ctl_info.timeout) {
			queue_work(vdev->wq, &(vdev->work_poll));
		}

		ret = hobot_remoteproc_boot_vdsp(data.ctl_info.dsp_id,
			data.ctl_info.timeout, vdev->vpathname);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_SET_FIRMWARE_PATH:
	{
		(void)memset(vdev->vpathname, 0x00, VDSP_PATHNAME_BUF_SIZE);
#if defined __QNX__
		(void)strncpy(vdev->vpathname, data.ctl_info.pathname, data.ctl_info.pathnamelen);
#else
		if (copy_from_user(vdev->vpathname, (void __user *)data.ctl_info.pathname, (uint32_t)data.ctl_info.pathnamelen)) {
			dev_err(vdev->dev, "%s: vdsp%d copy_from_user failed", __func__, vdev->dsp_id);
			return -EFAULT;
		}
#endif
		ret = hb_rproc_set_vdsp_fwpath(data.ctl_info.dsp_id, vdev->vpathname);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_SET_FIRMWARE_NAME:
	{
		(void)memset(vdev->vpathname, 0x00, VDSP_PATHNAME_BUF_SIZE);
#if defined __QNX__
		(void)strncpy(vdev->vpathname, data.ctl_info.pathname, data.ctl_info.pathnamelen);
#else
		if (copy_from_user(vdev->vpathname, (void __user *)data.ctl_info.pathname, (uint32_t)data.ctl_info.pathnamelen)) {
			dev_err(vdev->dev, "%s: vdsp%d copy_from_user failed", __func__, vdev->dsp_id);
			return -EFAULT;
		}
#endif
		ret = hb_rproc_set_vdsp_fwname(data.ctl_info.dsp_id, vdev->vpathname);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_GET_VDSP_STATUS:
	{
		ret = vdsp_get_status_from_core(vdev, &data.ctl_info.status);
		if (0 == ret) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			if (copy_to_user((void __user *)arg, &data, (uint64_t)_IOC_SIZE(cmd))) {
				dev_err(vdev->dev, "%s:%d vdsp%d get status copy_to_user failed.",
					__func__, __LINE__, vdev->dsp_id);
				return -EFAULT;
			}
		}
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_STOP_VDSP:
	{
		cancel_work(&(vdev->work_poll));
		ret = hobot_remoteproc_shutdown_vdsp(data.ctl_info.dsp_id);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_RESET_VDSP:
	{
		cancel_work(&(vdev->work_poll));
		ret = hobot_remoteproc_reset_vdsp(data.ctl_info.dsp_id);
		break;
	}
#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_STL_RESET_VDSP:
	{
		ret = hobot_remoteproc_stl_reset_vdsp(data.stl_info.dsp_id,
			&data.stl_info.reset_cnt);
		if (0 == ret) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			if (copy_to_user((void __user *)arg, &data, (uint64_t)_IOC_SIZE(cmd))) {
				dev_err(vdev->dev, "%s:%d vdsp%d reset_cnt copy_to_user failed.",
					__func__, __LINE__, vdev->dsp_id);
				return -EFAULT;
			}
		}
		break;
	}
#endif
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_MEM_ALLOC:
	{
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(vdev->dev, "%s:%d vdsp%d mem alloc and smmu map.",
			__func__, __LINE__, vdev->dsp_id);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_MEM_FREE:
	{
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(vdev->dev, "%s:%d vdsp%d mem free and smmu unmap.",
			__func__, __LINE__, vdev->dsp_id);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_MMU_MAP:
	{
		ret = vdsp_smmu_map_ionfd(filp, data.smmu_info.smmufd, data.smmu_info.va,
			data.smmu_info.size, &data.smmu_info.smmuiova);
		if (0 == ret) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			if (copy_to_user((void __user *)arg, &data, (uint64_t)_IOC_SIZE(cmd))) {
				dev_err(vdev->dev, "%s:%d vdsp%d smmu info copy_to_user failed.",
					__func__, __LINE__, vdev->dsp_id);
				return -EFAULT;
			}
		}
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_MMU_UNMAP:
	{
		ret = vdsp_smmu_unmap_ionfd(filp,
			data.smmu_info.smmufd, data.smmu_info.va, data.smmu_info.size);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case VDSP_IOCTL_GET_VERSION_INFO:
	{
		data.version_info.major = VDSP_DRIVER_API_VERSION_MAJOR;
		data.version_info.minor = VDSP_DRIVER_API_VERSION_MINOR;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
		if (copy_to_user((void __user *)arg, &data, (uint64_t)_IOC_SIZE(cmd))) {
			dev_err(vdev->dev, "%s:%d vdsp%d version copy_to_user failed.",
				__func__, __LINE__, vdev->dsp_id);
			return -EFAULT;
		}
		break;
	}
	default:
		dev_err(vdev->dev, "%s: vdsp%d invalid ioctl cmd:0x%x\n", __func__, vdev->dsp_id, cmd);
		ret = -EINVAL;
		break;
	}

	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_err(vdev->dev, "%s: vdsp%d cmd:0x%x(\"%s\") ret=%d\n",
			__func__, vdev->dsp_id, cmd, vdsp_ioctl_cmd_str(cmd), ret);
		if (cmd != VDSP_IOCTL_MSG_SEND && cmd != VDSP_IOCTL_MSG_RECV) {
			return -EFAULT;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct file_operations vdsp_fops = {
	.open = vdsp_char_open,
	.release = vdsp_char_release,
	.read = vdsp_char_read,
	.write = vdsp_char_write,
	.poll = vdsp_char_poll,
	.unlocked_ioctl = vdsp_char_ioctl,
	.compat_ioctl = vdsp_char_ioctl
};

/* sysfs attr groups */
extern const struct attribute_group vdsp_ctrl_attr_group;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct attribute_group *vdsp_attr_groups[] = {
	&vdsp_ctrl_attr_group,
	NULL,
};

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp state init
 *
 * @param[in] vdev: vdsp device driver_data
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static int32_t vdsp_state_init(struct hobot_vdsp_dev_data *vdev)
{
	int32_t ret = 0;

	vdev->vdsp_state.is_wwdt_enable = 0;
	vdev->vdsp_state.loglevel = INFO_TYPE_LEVEL;
	vdev->vdsp_state.is_trace_on = 0;
	vdev->vdsp_state.uart_switch = 1;
	vdev->rpmsg_recv_timeout = VDSP_RPMSG_RECV_TIMEOUT_DEFAULT;
	mutex_init(&vdev->rpmsg_lock);

	vdev->unmap_delay = VDSP_UNMAP_DELAY_DEFAULT;
	INIT_LIST_HEAD(&vdev->unmap_delay_list);

	mutex_init(&vdev->msg_ctx.msg_ctx_lock);
	vdev->msg_ctx.cid_bitmap = 0u;
	vdev->msg_ctx.ipcf_ctrl_msg_mode = 0;
	osal_atomic_set(&vdev->msg_ctx.send_cnt_cur, 0);
	osal_atomic_set(&vdev->msg_ctx.recv_cnt_cur, 0);
	osal_atomic_set(&vdev->msg_ctx.send_cnt_total, 0);
	osal_atomic_set(&vdev->msg_ctx.recv_cnt_total, 0);

	ret = vdsp_ipcf_init(vdev);
	if (0 != ret) {
		dev_err(vdev->dev, "ipcf init failed with ret:%d\n", ret);
	}

	return 0;
}

static int32_t vdsp_state_deinit(struct hobot_vdsp_dev_data *pdata)
{
	vdsp_ipcf_deinit(pdata);

	return 0;
}

#ifdef CONFIG_HOBOT_VDSP_STL
static uint16_t vdsp_get_stl_module_id(struct hobot_vdsp_dev_data *pdata)
{
	if (NULL == pdata) {
		pr_err("vdsp cannot get stl module id with null pdata\n");
		return (uint16_t)ModuleId_Invalid;
	}
	return (0 == pdata->dsp_id) ? (uint16_t)ModuleId_Vdsp0 : (uint16_t)ModuleId_Vdsp1;
}
#endif

static const struct of_device_id hobot_vdsp_dt_ids[] = {
	{ .compatible = "hobot,vdsp0", },
	{ .compatible = "hobot,vdsp1", },
	{ /* sentinel */ }
};

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp acore driver probe
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_vdsp_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	char wq_name[VDSP_PATH_BUF_SIZE] = {0};
	const struct of_device_id *device_id = NULL;
	struct hobot_vdsp_dev_data *pdata = NULL;
#ifdef __QNX__
	struct hb_powman *powman;
	char name[VDSP_NAME_LEN];
#endif

	dev_info(&pdev->dev, "%s start\n", __func__);

	device_id = of_match_device(hobot_vdsp_dt_ids, &pdev->dev);
	if (NULL == device_id) {
		dev_err(&pdev->dev, "%s invalid match device\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	pdata = (struct hobot_vdsp_dev_data *)kzalloc(sizeof(struct hobot_vdsp_dev_data),
		GFP_KERNEL);
	if (NULL == pdata) {
		dev_err(&pdev->dev, "%s Can't alloc vdsp dev data mem\n", __func__);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	pdata->vpathname = (char *)kzalloc(VDSP_PATHNAME_BUF_SIZE, GFP_KERNEL);
	if (NULL == pdata->vpathname) {
		dev_err(&pdev->dev, "%s Can't alloc vdsp fw pathname mem\n", __func__);
		kfree(pdata);
		return -ENOMEM;
	}

	if (0 == strcmp(device_id->compatible, "hobot,vdsp0")) {
		pdata->dsp_id = VDSP0_IDX;

	} else {
		pdata->dsp_id = VDSP1_IDX;
	}
	platform_set_drvdata(pdev, pdata);
	pdata->dev = &pdev->dev;

#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)diag_report_probe_sta(vdsp_get_stl_module_id(pdata), MODULE_STATE_BEGIN);
#endif

	ret = vdsp_smmu_init(pdata);
	if (ret < 0) {
		dev_err(&pdev->dev, "%s vdsp%d vdsp_smmu_init failed\n", __func__, pdata->dsp_id);
		kfree(pdata->vpathname);
		kfree(pdata);
		return ret;
	}

	pdata->miscdev.minor = MISC_DYNAMIC_MINOR;
	if (VDSP0_IDX == pdata->dsp_id) {
		pdata->miscdev.name	= VDSP0_DEV_NAME;
	} else if (VDSP1_IDX == pdata->dsp_id) {
		pdata->miscdev.name	= VDSP1_DEV_NAME;
	} else {
		dev_err(&pdev->dev, "invalid dsp_id:%d\n", pdata->dsp_id);
	}
	pdata->miscdev.fops	= &vdsp_fops;
	pdata->miscdev.groups = vdsp_attr_groups;

#if defined __linux__
	ret = misc_register(&pdata->miscdev);
	if (ret != 0) {
		dev_err(&pdev->dev, "vdsp%d Register vdsp char device failed\n", pdata->dsp_id);
		vdsp_smmu_deinit(pdata);
		kfree(pdata->vpathname);
		kfree(pdata);
		return ret;
	}
#endif
	dev_set_drvdata(pdata->miscdev.this_device, pdata);

	init_waitqueue_head(&pdata->poll_wait);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	INIT_WORK(&(pdata->work_poll), vdsp_char_wake_up_poll);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	INIT_DELAYED_WORK(&(pdata->dwork), vdsp_delay_work);

	snprintf(wq_name, sizeof(wq_name), "vdsp%d_wq", pdata->dsp_id);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	pdata->wq = create_singlethread_workqueue(wq_name);
	if (NULL == pdata->wq) {
		dev_err(&pdev->dev, "vdsp%d create_singlethread_workqueue %s error\n", pdata->dsp_id, wq_name);
		vdsp_smmu_deinit(pdata);
		misc_deregister(&pdata->miscdev);
		kfree(pdata->vpathname);
		kfree(pdata);
		return ret;
	}

#ifdef __QNX__
	snprintf(name, VDSP_NAME_LEN, "hbp_vdsp%d", pdata->dsp_id);
	powman = hb_powman_register(&pdev->dev, name, (int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 100, &pm_ops);
	if (IS_ERR_OR_NULL(powman)) {
		dev_err(&pdev->dev, "%s(%d): Failed to register hobot power manangement\n", __func__, __LINE__);
		destroy_workqueue(pdata->wq);
		vdsp_smmu_deinit(pdata);
		misc_deregister(&pdata->miscdev);
		kfree(pdata->vpathname);
		kfree(pdata);

		return (int32_t)PTR_ERR(powman);
	}
	pdata->powman = powman;
#endif

	(void)vdsp_state_init(pdata);

	g_vdsp_dev_data[pdata->dsp_id] = pdata;
	INIT_LIST_HEAD(&pdata->readers);
	(void)hobot_remoteproc_set_notifier(pdata->dsp_id, vdsp_poll_notifier);

#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)diag_report_probe_sta(vdsp_get_stl_module_id(pdata), MODULE_STATE_END);
#endif

	dev_info(&pdev->dev, "%s vdsp%d Registered successfully\n", __func__, pdata->dsp_id);

	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp acore driver suspend
 *
 * @param[in] dev: device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vdsp_suspend(struct device *dev)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata =
		(struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)diag_report_suspend_sta(vdsp_get_stl_module_id(pdata), MODULE_STATE_BEGIN);
#endif

	dev_info(dev, "%s vdsp%d\n", __func__, pdata->dsp_id);

#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)diag_report_suspend_sta(vdsp_get_stl_module_id(pdata), MODULE_STATE_END);
#endif

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp acore driver resume
 *
 * @param[in] dev: device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vdsp_resume(struct device *dev)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata =
		(struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)diag_report_resume_sta(vdsp_get_stl_module_id(pdata), MODULE_STATE_BEGIN);
#endif

	dev_info(dev, "%s vdsp%d\n", __func__, pdata->dsp_id);

#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)diag_report_resume_sta(vdsp_get_stl_module_id(pdata), MODULE_STATE_END);
#endif

	return ret;
}

#ifdef __linux__
static const struct dev_pm_ops hobot_vdsp_pm_ops = {
	SET_SYSTEM_SLEEP_PM_OPS(hobot_vdsp_suspend, hobot_vdsp_resume) /*PRQA S ALL*/
};
#endif

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp acore driver remove
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vdsp_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata =
		(struct hobot_vdsp_dev_data *)dev_get_drvdata(&pdev->dev);

	vdsp_state_deinit(pdata);
	(void)hobot_remoteproc_set_notifier(pdata->dsp_id, NULL);

#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)diag_report_remove_sta(vdsp_get_stl_module_id(pdata), MODULE_STATE_BEGIN);
#endif

	dev_info(pdata->dev, "%s vdsp%d\n", __func__, pdata->dsp_id);

#ifdef __QNX__
	hb_powman_unregister(pdata->powman);
#endif
	destroy_workqueue(pdata->wq);
	misc_deregister(&pdata->miscdev);
	vdsp_smmu_deinit(pdata);

	#ifdef CONFIG_HOBOT_VDSP_STL
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		(void)diag_report_remove_sta(vdsp_get_stl_module_id(pdata), MODULE_STATE_END);
	#endif

	kfree(pdata->vpathname);
	kfree(pdata);

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct platform_driver hobot_vdsp_driver = {
	.driver = {
		.owner = THIS_MODULE,
		.name = "hobot-vdsp",
		.of_match_table = hobot_vdsp_dt_ids,
#if defined __linux__
		.pm	= &hobot_vdsp_pm_ops,
#endif
	},
	.probe = hobot_vdsp_probe,
	.remove = hobot_vdsp_remove,
};

#if defined __linux__
/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp acore driver register
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init hobot_vdsp_init(void)
{
	int32_t ret = 0;

	pr_info("%s start\n", __func__);

	ret = platform_driver_register(&hobot_vdsp_driver);
	if (ret)
		pr_err("%s platform_driver_register error\n", __func__);

	pr_info("%s end\n", __func__);

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp acore driver unregister
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_vdsp_exit(void)
{
	pr_info("%s start\n", __func__);
	platform_driver_unregister(&hobot_vdsp_driver);
	pr_info("%s end\n", __func__);
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
module_init(hobot_vdsp_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
module_exit(hobot_vdsp_exit);

MODULE_VERSION(HB_VDSP_DRIVER_VERSION_STR);
MODULE_DESCRIPTION("Hobot VDSP Acore Drivers");
MODULE_LICENSE("GPL");
#endif
