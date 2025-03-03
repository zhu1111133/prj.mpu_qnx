/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/debugfs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/seq_file.h>
#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/fdtable.h>
#include <uapi/asm-generic/mman-common.h>
#include <linux/export.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/delay.h>
#include <linux/time.h>
#include <linux/timex.h>
#include <linux/dma-mapping.h>
#include <linux/iommu.h>
#include <linux/kthread.h>
#include <linux/jiffies.h>

#include "hobot_ion_iommu.h"
#include "../ion/ion.h"
#include "kernel_smmu/arm-smmu-v3.h"

struct smmu_test_device {
	struct miscdevice dev;	/**< the actual misc device */
	struct device *device;
	struct dentry *debug_root;
	struct mutex dma_lock;				/**< the dma transfer mutex lock */
	struct completion dma_completion;	/**< the completion of dma operation */
	wait_queue_head_t thread_wait_q;
	int32_t thread_start;
	int32_t thread_done;
};

#define MAX_SMMU_MAP_INFO_NUM	3

struct smmu_map_info {
	dma_addr_t iova;
	size_t size;
};

struct smmu_test_resource {
	struct ion_client *client1;
	struct ion_client *client2;
	struct dma_chan *dma_ch;
	struct smmu_map_info map_info[MAX_SMMU_MAP_INFO_NUM];
	int32_t fd;
	int32_t fd2;
	char *va;
};

#define CMD_LEN 32

#define HOBOT_SMMU_TEST_NUM	32

#define PG_SIZE_4K		4 * 1024

#define PERFOR_LOOP_NUM		20

#define WQTIMEOUT 30

static struct smmu_test_device *idev = NULL;
//extern struct ion_device *hb_ion_dev;
static struct smmu_test_resource *res;

uint64_t stabe_test_time;
uint32_t performance_loop_num;
uint32_t performance_thread_num;

#if defined(CONFIG_HOBOT_FPGA_J5) || defined(CONFIG_HOBOT_J5)
#define MAX_DMA_NUM	(2)
#else
#define MAX_DMA_NUM	(3)
#endif

//interface test
#define HOBOT_SMMU_INTERFACE_TEST			(0u)
#define HOBOT_SMMU_TEST_INTERFACE_ALL		(0u)
#define HOBOT_SMMU_TEST_MAP_ION_FD			(1u)
#define HOBOT_SMMU_TEST_UNMAP_ION_FD		(2u)
#define HOBOT_SMMU_TEST_MAP_ION_HANDLE		(3u)
#define HOBOT_SMMU_TEST_UNMAP_ION_HANDLE	(4u)
#define HOBOT_SMMU_TEST_MAP_PHY				(5u)
#define HOBOT_SMMU_TEST_UNMAP_PHY			(6u)
#define HOBOT_SMMU_TEST_RESET_MAPPING		(7u)
#define HOBOT_SMMU_TEST_SAVE_MAPPING		(8u)
#define HOBOT_SMMU_TEST_RESTORE_MAPPING		(9u)
#define HOBOT_SMMU_TEST_STE_STATUS_CHANGE	(10u)
#define HOBOT_SMMU_TEST_MAP_ION_FD_LOOP			(12u)
#define HOBOT_SMMU_TEST_UNMAP_ION_FD_LOOP		(13u)
#define HOBOT_SMMU_TEST_MAP_ION_HANDLE_LOOP		(14u)
#define HOBOT_SMMU_TEST_UNMAP_ION_HANDLE_LOOP		(15u)
#define HOBOT_SMMU_TEST_MAP_PHY_LOOP			(16u)
#define HOBOT_SMMU_TEST_UNMAP_PHY_LOOP			(17u)
#define HOBOT_SMMU_TEST_RESET_MAPPING_LOOP		(18u)
#define HOBOT_SMMU_TEST_SAVE_MAPPING_LOOP		(19u)
#define HOBOT_SMMU_TEST_RESTORE_MAPPING_LOOP		(20u)
#define HOBOT_SMMU_TEST_STE_STATUS_CHANGE_LOOP		(21u)

//performance test
#define HOBOT_SMMU_PERFORMANCE_TEST			(1u)
#define HOBOT_SMMU_PERFORMANCE_TEST_ALL			(0u)
#define HOBOT_SMMU_MAP_ION_FD_PERFORMANCE_TEST					(1u)
#define HOBOT_SMMU_MAP_ION_HANDLE_PERFORMANCE_TEST				(2u)
#define HOBOT_SMMU_MAP_ION_PHYS_PERFORMANCE_TEST				(3u)
#define HOBOT_SMMU_MAP_ION_FD_IMAGE_SIZE_PERFORMANCE_TEST		(4u)
#define HOBOT_SMMU_MAP_ION_HANDLE_IMAGE_SIZE_PERFORMANCE_TEST	(5u)
#define HOBOT_SMMU_MAP_ION_PHYS_IMAGE_SIZE_PERFORMANCE_TEST		(6u)
#define HOBOT_SMMU_MAP_ION_FD_IMAGE_SIZE_MULTI_THREAD_PERFORMANCE_TEST			(7u)
#define HOBOT_SMMU_MAP_ION_HANDLE_IMAGE_SIZE_MULTI_THREAD_PERFORMANCE_TEST		(8u)
#define HOBOT_SMMU_MAP_ION_PHYS_IMAGE_SIZE_MULTI_THREAD_PERFORMANCE_TEST		(9u)


//stability test
#define STABILITY_TEST_TIME			(60u)
#define HOBOT_SMMU_STABILITY_TEST		(2u)
#define HOBOT_SMMU_STABILITY_TEST_ALL		(0u)
#define HOBOT_SMMU_LONG_TIME_TEST		(1u)

//stress test
#define HOBOT_SMMU_STRESS_TEST			(3u)

//function test
#define HOBOT_SMMU_FUNCTION_TEST		(4u)
#define HOBOT_SMMU_TASK_SEQUENCE_TEST		(1u)
#define HOBOT_SMMU_DMA_MAP_TEST			(2u)

#define HOBOT_SMMU_SENARIO_TEST		(5u)
#define HOBOT_SMMU_SCENARIO_TEST_ALL	(0u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST1	(1u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST2	(2u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST3	(3u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST4	(4u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST5	(5u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST6	(6u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST7	(7u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST8	(8u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST9	(9u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST10	(10u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST11	(11u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST12	(12u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST13	(13u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST14	(14u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST15	(15u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST16	(16u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST17	(17u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST18	(18u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST19	(19u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST20	(20u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST21	(21u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST22	(22u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST23	(23u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST24	(24u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST25	(25u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST26	(26u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST27	(27u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST28	(28u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST29	(29u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST30	(30u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST31	(31u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST32	(32u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST33	(33u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST34	(34u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST35	(35u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST36	(36u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST37	(37u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST38	(38u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST39	(39u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST40	(40u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST41	(41u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST42	(42u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST43	(43u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST44	(44u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST45	(45u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST46	(46u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST47	(47u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST48	(95u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST49	(96u)
#define HOBOT_SMMU_MAP_SCENARIO_TEST50	(97u)

#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST1	(48u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST2	(49u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST3	(50u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST4	(51u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST5	(52u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST6	(53u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST7	(54u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST8	(55u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST9	(56u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST10	(57u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST11	(58u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST12	(59u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST13	(60u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST14	(61u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST15	(62u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST16	(63u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST17	(64u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST18	(65u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST19	(66u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST20	(67u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST21	(68u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST22	(69u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST23	(70u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST24	(71u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST25	(72u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST26	(73u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST27	(74u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST28	(75u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST29	(76u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST30	(77u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST31	(78u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST32	(79u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST33	(80u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST34	(81u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST35	(82u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST36	(83u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST37	(84u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST38	(85u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST39	(86u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST40	(87u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST41	(88u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST42	(89u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST43	(90u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST44	(91u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST45	(92u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST46	(93u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST47	(94u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST48	(98u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST49	(99u)
#define HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST50	(100u)

#define HOBOT_SMMU_BASIC_ADDR_EXTEN_SENCE_TEST			(1u)
#define HOBOT_SMMU_BASIC_ADDR_ISOLATE_SENCE_TEST		(2u)
#define HOBOT_SMMU_BASIC_SHARE_TABLE_SENCE_TEST			(3u)
#define HOBOT_SMMU_BASIC_VM_ADDR_EXTEN_SENCE_TEST		(4u)
#define HOBOT_SMMU_BASIC_VM_ADDR_ISOLATE_SENCE_TEST		(5u)
#define HOBOT_SMMU_BASIC_PAR_ADDR_EXTEN_SENCE_TEST		(6u)
#define HOBOT_SMMU_BASIC_PAR_ADDR_ISOLATE_SENCE_TEST		(7u)

//smmu test device test case
#define HOBOT_SMMU_TEST_DEV_TEST			(6u)
#define HOBOT_SMMU_TEST_DEV_TEST_ALL			(0u)
#define HOBOT_SMMU_TEST_DEV_TEST_FD			(1u)
#define HOBOT_SMMU_TEST_DEV_TEST_HANDLE			(2u)
#define HOBOT_SMMU_TEST_DEV_TEST_PHYS			(3u)
#define HOBOT_SMMU_TEST_DEV_TEST_DEBUGFS		(4u)
#define HOBOT_SMMU_TEST_DEV_OVER_TEST_FD		(5u)
#define HOBOT_SMMU_TEST_DEV_OVER_TEST_HANDLE		(6u)
#define HOBOT_SMMU_TEST_DEV_OVER_TEST_PHYS		(7u)
#define HOBOT_SMMU_TEST_DEV_FIX_TEST_FD			(8u)
#define HOBOT_SMMU_TEST_DEV_FIX_TEST_HANDLE		(9u)
#define HOBOT_SMMU_TEST_DEV_FIX_TEST_PHYS		(10u)
#define HOBOT_SMMU_TEST_DEV_FIX_OVER_TEST_FD		(11u)
#define HOBOT_SMMU_TEST_DEV_FIX_OVER_TEST_HANDLE	(12u)
#define HOBOT_SMMU_TEST_DEV_FIX_OVER_TEST_PHYS		(13u)
#define HOBOT_SMMU_TEST_DEV_INTERLEAVE_TEST_FD		(14u)
#define HOBOT_SMMU_TEST_DEV_INTERLEAVE_TEST_HANDLE	(15u)
#define HOBOT_SMMU_TEST_DEV_INTERLEAVE_TEST_PHYS	(16u)
#define HOBOT_SMMU_TEST_DEV_INTERLEAVE_OVER_TEST_FD	(17u)
#define HOBOT_SMMU_TEST_DEV_INTERLEAVE_OVER_TEST_HANDLE	(18u)
#define HOBOT_SMMU_TEST_DEV_INTERLEAVE_OVER_TEST_PHYS	(19u)
#define HOBOT_SMMU_TEST_DEV_4K_TEST_FD			(20u)
#define HOBOT_SMMU_TEST_DEV_4K_TEST_HANDLE		(21u)
#define HOBOT_SMMU_TEST_DEV_4K_TEST_PHYS		(22u)
#define HOBOT_SMMU_TEST_DEV_4K_OVER_TEST_FD		(23u)
#define HOBOT_SMMU_TEST_DEV_4K_OVER_TEST_HANDLE		(24u)
#define HOBOT_SMMU_TEST_DEV_4K_OVER_TEST_PHYS		(25u)
#define HOBOT_SMMU_TEST_DOUBLE_SG_TEST_FD		(26u)
#define HOBOT_SMMU_TEST_DOUBLE_SG_TEST_HANDLE		(27u)
#define HOBOT_SMMU_TEST_DEV_RESET_MAPPING		(28u)
#define HOBOT_SMMU_TEST_DEV_SAVE_MAPPING		(29u)
#define HOBOT_SMMU_TEST_DEV_RESTORE_MAPPING		(30u)
#define HOBOT_SMMU_TEST_DEV_STE_STATUS_CHANGE	(31u)
#define HOBOT_SMMU_TEST_DEV_TEST_UNMAP_FD		(32u)
#define HOBOT_SMMU_TEST_DEV_TEST_UNMAP_HANDLE	(33u)
#define HOBOT_SMMU_TEST_DEV_TEST_UNMAP_PHYS		(34u)

#define HOBOT_SMMU_MULTI_THREAD_TEST				(7u)
#define HOBOT_SMMU_MULTI_THREAD_TEST_ALL			(0u)
#define HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_FD_TEST		(1u)
#define HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_HANDLE_TEST		(2u)
#define HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_PHYS_TEST		(3u)
#define HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_FD_TEST		(4u)
#define HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_HANDLE_TEST		(5u)
#define HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_PHYS_TEST		(6u)
#define HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_FD_HANDLE_TEST	(7u)
#define HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_FD_PHYS_TEST	(8u)
#define HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_HANDLE_PHYS_TEST	(9u)
#define HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_FD_HANDLE_TEST	(10u)
#define HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_FD_PHYS_TEST	(11u)
#define HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_HANDLE_PHYS_TEST	(12u)

#define HOBOT_SMMU_MODULE_ERROR_TEST				(8u)
#define HOBOT_SMMU_MODULE_ERROR_TEST_ALL			(0u)
#define HOBOT_SMMU_IOVA_OVER_FD_TEST				(1u)
#define HOBOT_SMMU_IOVA_OVER_HANDLE_TEST			(2u)
#define HOBOT_SMMU_IOVA_OVER_PHYS_TEST				(3U)

#define HOBOT_SMMU_TEST_EQUAL(test_data, target_data)	\
	if ((uint64_t)test_data != (uint64_t)target_data) \
	{\
		pr_err("%s(%d)equal test failed, test_data: %llx, traget_data: %llx\n", __func__, __LINE__,\
		(uint64_t)test_data, (uint64_t)target_data);\
		return -EFAULT;\
	}

#define HOBOT_SMMU_TEST_DIFF(test_data, target_data)	\
	if ((uint64_t)test_data == (uint64_t)target_data) \
	{\
		pr_err("%s(%d)diff test failed, test_data: %llx, traget_data: %llx\n", __func__, __LINE__,\
		(uint64_t)test_data, (uint64_t)target_data);\
		return -EFAULT;\
	}

#define HOBOT_SMMU_TEST_CORRECT_PTR(test_ptr)\
	if (IS_ERR_OR_NULL((void *)test_ptr)) \
	{\
		pr_err("%s(%d)correct ptr test failed\n", __func__, __LINE__);\
		return -EFAULT;\
	}

#define HOBOT_SMMU_TEST_ERR_PTR(test_ptr)\
	if (!IS_ERR_OR_NULL((void *)test_ptr)) \
	{\
		pr_err("%s(%d)err ptr test failed\n", __func__, __LINE__);\
		return -EFAULT;\
	}

static int test_open(struct inode* inode, struct file* file)
{
	pr_info("smmu_test_dev opened\n");
	return 0;
}

static int test_release(struct inode* inode, struct file* file)
{
	pr_info("smmu_test_dev closed\n");
	return 0;
}

static ssize_t test_read(struct file* file, char* buffer, size_t length, loff_t* offset)
{
	pr_info("smmu_test_dev read\n");
	return 0;
}

static ssize_t test_write(struct file* file, const char* buffer, size_t length, loff_t* offset)
{
	pr_info("smmu_test_dev write\n");
	return length;
}

static struct file_operations smmu_test_ops = {
	.open = test_open,
	.release = test_release,
	.read = test_read,
	.write = test_write,
};

static bool smmu_dma_filter(struct dma_chan *chan, void *param)
{
	uint32_t dma_idx = *(uint32_t *)param;
	struct dma_device *dma_dev = chan->device;

	if (dma_idx == dma_dev->dev_id) {
		return true;
	}

	return false;
}

static struct dma_chan *smmu_dma_chan_request(void)
{
	struct dma_chan *chan;
	dma_cap_mask_t mask;
	uint32_t dma_idx = 0;
	int32_t i;

	dma_cap_zero(mask);
	dma_cap_set(DMA_MEMCPY, mask);
	for (i = (MAX_DMA_NUM - 1); i >= 0; i--) {
		dma_idx = i;
		chan = dma_request_channel(mask, smmu_dma_filter, &dma_idx);
		if (chan) {
			break;
		}
	}

	if (!chan) {
		pr_err("hobot_ion: dma_request_channel failed\n");
		return NULL;
	}
	return chan;
}

static void smmu_dma_chan_release(struct dma_chan *chan)
{
	dma_release_channel(chan);
}

static void smmu_dma_cb(void *data)
{
	complete(&idev->dma_completion);
}

static int32_t hobot_smmu_dma_transfer(dma_addr_t dst,
		dma_addr_t src, size_t len, struct dma_chan *dma_ch)
{
	struct dma_async_tx_descriptor *tx;
	struct dma_device *dma_dev;
	dma_cookie_t cookie;
	int32_t ret;
	struct dma_tx_state dma_state;
	enum dma_status status;

	if (dst == 0) {
		pr_err("ION DMA transfer dst[0x%llx] error\n", dst);
		return -EFAULT;
	}

	if (src == 0) {
		pr_err("ION DMA transfer src[0x%llx] error\n", src);
		return -EFAULT;
	}

	dma_dev = dma_ch->device;
	reinit_completion(&idev->dma_completion);

	tx = dma_dev->device_prep_dma_memcpy(dma_ch, dst, src, len, 0);
	if (tx == NULL) {
		//mutex_unlock(&idev->dma_lock);
		pr_err("ION DMA transfer device_prep_dma_memcpy failed!!\n");
		return -EIO;
	}

	tx->callback = smmu_dma_cb;
	tx->callback_result = NULL;
	tx->callback_param = NULL;

	cookie = dmaengine_submit(tx);
	ret = dma_submit_error(cookie);
	if (ret) {
		//mutex_unlock(&idev->dma_lock);
		pr_err("SMMU test DMA transfer dma_submit_error %d\n", cookie);
		return -EIO;
	}

	dma_async_issue_pending(dma_ch);
	wait_for_completion(&idev->dma_completion);	//todo:换成timeout

	status  = dmaengine_tx_status(dma_ch, cookie, &dma_state);
	printk("the dma transfer status is %d\n", status);
	if (status == DMA_ERROR) {
		pr_err("smmu test dma transfer failed\n");
		return -EIO;
	}

	return 0;
}

static void hobot_smmu_resource_free(void)
{
	int32_t i = 0;

	if (!res) {
		pr_err("smmu_test: the resoure struct is NULL\n");
		return;
	}
	if (!IS_ERR_OR_NULL(res->client1)) {
		ion_client_destroy(res->client1);
	}
	if (!IS_ERR_OR_NULL(res->client2)) {
		ion_client_destroy(res->client2);
	}

	if (res->va != NULL) {
		kfree(res->va);
		res->va = NULL;
	}

	for (i = 0; i < MAX_SMMU_MAP_INFO_NUM; i++) {
		if (res->map_info[i].iova != 0) {
			if (res->dma_ch == NULL) {
				pr_err("smmu_test: there all some mappings leak but dma_ch = NULL\n");
				res->map_info[i].iova = 0;
				res->map_info[i].size = 0;
				continue;
			}
			(void)ion_iommu_unmap_ion_phys(res->dma_ch->device->dev, res->map_info[i].iova, res->map_info[i].size);
			res->map_info[i].iova = 0;
			res->map_info[i].size = 0;
		}
	}

	if (res->dma_ch) {
		smmu_dma_chan_release(res->dma_ch);
	}

	if (res->fd != 0) {
		close_fd(res->fd);
	}

	if (res->fd2 != 0) {
		close_fd(res->fd2);
	}

	res->client1 = NULL;
	res->client2 = NULL;
	res->dma_ch = NULL;
}

static int32_t hobot_smmu_map_ion_fd_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_ion_fd**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(NULL, NULL, NULL, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(dev, NULL, NULL, fd, iommu_prot), 0);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(NULL, NULL, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(NULL, &dma, NULL, fd, iommu_prot), 0);
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(NULL, NULL, NULL, fd, iommu_prot), 0);

	//test2: iommu prot
	pr_info("\n****TEST CASE:iommu prot*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	iommu_prot = IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	iommu_prot = IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	iommu_prot = (IOMMU_READ | IOMMU_WRITE) | IOMMU_CACHE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test3: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(idev->dev.this_device, &dma, client, fd, iommu_prot), 0);

	//test4: double map
	pr_info("\n****TEST CASE:double map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma2, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);

	//test5: map after unmap
	pr_info("\n****TEST CASE:map after unmap*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test6: map after free
	pr_info("\n****TEST CASE:map after free*********\n");
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_fd_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		ion_iommu_unmap_ion_fd(dev, &dma);
	}

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_unmap_ion_fd_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_unmap_ion_fd**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter test*********\n");
	ion_iommu_unmap_ion_fd(NULL, NULL);
	ion_iommu_unmap_ion_fd(dev, NULL);
	ion_iommu_unmap_ion_fd(NULL, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test2: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(idev->dev.this_device, &dma);

	//test3: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test4: double unmap
	pr_info("\n****TEST CASE:double unmap*********\n");
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test5: unmap after unmap and map
	pr_info("\n****TEST CASE:unmap after unmap and map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test6: unmap after memory free
	pr_info("\n****TEST CASE:unmap after memory free*********\n");
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_unmap_ion_fd_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		ion_iommu_unmap_ion_fd(dev, &dma);
	}

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_handle_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_ion_handle**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(NULL, NULL, NULL, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(dev, NULL, NULL, NULL, iommu_prot), 0);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(NULL, NULL, client, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(NULL, &dma, NULL, NULL, iommu_prot), 0);
	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(NULL, NULL, NULL, handle, iommu_prot), 0);

	//test2: iommu prot
	pr_info("\n****TEST CASE:iommu prot*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	iommu_prot = IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	iommu_prot = IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	iommu_prot = (IOMMU_READ | IOMMU_WRITE) | IOMMU_CACHE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test3: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(idev->dev.this_device, &dma, client, handle, iommu_prot), 0);

	//test4: double map
	pr_info("\n****TEST CASE:double map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);

	//test5: handle and client not correspond
	pr_info("\n****TEST CASE:handle and client not correspond*********\n");
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	res->client2 = client2;
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client2, handle, iommu_prot), 0);
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_free(client2, handle2);
	ion_client_destroy(client2);
	res->client2 = NULL;

	//test6: map after unmap
	//failed due to kasan
	/* pr_info("\n****TEST CASE:map after unmap*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma); */

	//test7: map after free
	pr_info("\n****TEST CASE:map after free*********\n");
	ion_free(client, handle);
	//failed due to kasan
	//HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_handle_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		ion_iommu_unmap_ion_handle(dev, &dma);
	}

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_unmap_ion_handle_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_unmap_ion_handle**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter*********\n");
	ion_iommu_unmap_ion_handle(NULL, NULL);
	ion_iommu_unmap_ion_handle(dev, NULL);
	ion_iommu_unmap_ion_handle(NULL, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test2: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(idev->dev.this_device, &dma);

	//test3: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test4: double unmap
	pr_info("\n****TEST CASE:double unmap*********\n");
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test5: unmap after unmap and map
	pr_info("\n****TEST CASE:unmap after unmap and map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test6: unmap after memory free
	pr_info("\n****TEST CASE:unmap after memory free*********\n");
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_unmap_ion_handle_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		ion_iommu_unmap_ion_handle(dev, &dma);
	}

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_phy_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t iova = 0, iova2 = 0;
	dma_addr_t paddr = 0;
	dma_addr_t offset = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	size_t offset_size = 1024 * 4;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_phy**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, paddr, 0, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(dev, paddr, 0, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(dev, paddr, 0, &iova, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, paddr, 0, &iova, iommu_prot), 0);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, paddr, 0, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, 0, len, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, 0, len, &iova, iommu_prot), 0);

	//test2: iommu prot
	pr_info("\n****TEST CASE:iommu prot*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	iommu_prot = IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	iommu_prot = IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	iommu_prot = (IOMMU_READ | IOMMU_WRITE) | IOMMU_CACHE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test3: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(idev->dev.this_device, paddr, len, &iova, iommu_prot), 0);

	//test4: double map
	pr_info("\n****TEST CASE:double map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova2, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	ion_iommu_unmap_ion_phys(dev, iova2, len);

	//test5: map after unmap
	pr_info("\n****TEST CASE:map after unmap*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test8: map 64K unalign
	pr_info("\n****TEST CASE:map 64K unalign*********\n");
	offset = 0x1000;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr + offset, len - offset_size, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len - offset_size);

	//test9: map 4K unalign
	pr_info("\n****TEST CASE:map 4K unalign*********\n");
	offset = 0x100;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr + offset, len - offset_size, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len - offset_size);

	//test7: map after free
	pr_info("\n****TEST CASE:map after free*********\n");
	ion_free(client, handle);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_phy_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, iova = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
		ion_iommu_unmap_ion_phys(dev, iova, len);
	}

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_unmap_phy_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	dma_addr_t iova = 0;
	dma_addr_t paddr = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_unmap_phy**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter*********\n");
	ion_iommu_unmap_ion_phys(NULL, 0, 0);
	ion_iommu_unmap_ion_phys(dev, 0, 0);
	ion_iommu_unmap_ion_phys(NULL, iova, 0);
	ion_iommu_unmap_ion_phys(NULL, 0, size);
	ion_iommu_unmap_ion_phys(dev, iova, size);

	//test2: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(idev->dev.this_device, iova, len);

	//test3: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test4: double unmap
	pr_info("\n****TEST CASE:double unmap*********\n");
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test5: unmap after unmap and map
	pr_info("\n****TEST CASE:unmap after unmap and map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test6: unmap after memory free
	pr_info("\n****TEST CASE:unmap after memory free*********\n");
	ion_free(client, handle);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_unmap_phy_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, iova = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
		ion_iommu_unmap_ion_phys(dev, iova, len);
	}

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t ion_iommu_reset_mapping_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: ion_iommu_reset_mapping**********\n");
	//test1: invalid paramter
	pr_info("\n****TEST CASE:invalid paramter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_reset_mapping(NULL), 0);

	//test2: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_reset_mapping(dev), 0);

	//test3: no attach smmu device
	pr_info("\n****TEST CASE:no attach smmu device*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_reset_mapping(idev->dev.this_device), 0);
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t ion_iommu_reset_mapping_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, iova = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_reset_mapping(dev), 0);
	}

	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_reset_mapping(dev), 0);
	}

	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_reset_mapping(dev), 0);
	}

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t ion_iommu_save_mapping_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: ion_iommu_save_mapping**********\n");
	//test1: invalid paramter
	pr_info("\n****TEST CASE:invalid paramter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_save_mapping(NULL), 0);

	//test2: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_save_mapping(dev), 0);

	//test3: no attach smmu device
	pr_info("\n****TEST CASE:no attach smmu device*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_save_mapping(idev->dev.this_device), 0);
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t ion_iommu_save_mapping_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, iova = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_save_mapping(dev), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);
		ion_iommu_unmap_ion_phys(dev, iova, len);
	}

	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_save_mapping(dev), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);
		ion_iommu_unmap_ion_handle(dev, &dma);
	}

	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_save_mapping(dev), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);
		ion_iommu_unmap_ion_fd(dev, &dma);
	}

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t ion_iommu_restore_mapping_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: ion_iommu_restore_mapping**********\n");
	//test1: invalid paramter
	pr_info("\n****TEST CASE:invalid paramter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_restore_mapping(NULL), 0);

	//test2: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);

	//test3: no attach smmu device
	pr_info("\n****TEST CASE:no attach smmu device*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_restore_mapping(idev->dev.this_device), 0);
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t ion_iommu_restore_mapping_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, iova = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_save_mapping(dev), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);
		ion_iommu_unmap_ion_phys(dev, iova, len);
	}

	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_save_mapping(dev), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);
		ion_iommu_unmap_ion_handle(dev, &dma);
	}

	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_save_mapping(dev), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);
		ion_iommu_unmap_ion_fd(dev, &dma);
	}

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

#if IS_ENABLED(CONFIG_HOBOT_IOMMU)
static int32_t hobot_smmu_ste_status_change_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_ste_status_change**********\n");
	//test1: invalid paramter
	pr_info("\n****TEST CASE:invalid paramter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)hobot_smmu_ste_status_change(NULL, 0), 0);

	//test2: bypass
	pr_info("\n****TEST CASE:bypass*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);

	//test3: bypass->enable
	pr_info("\n****TEST CASE:bypass->enable*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);

	//test4: enable->enable
	//pr_info("\n****TEST CASE:enable->enable*********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);

	//test5: enable->bypass
	pr_info("\n****TEST CASE:enable->bypass*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);

	//test6: bypass->bypass
	pr_info("\n****TEST CASE:bypass->bypass*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);

	pr_info("\n****TEST CASE:bypass->enable*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);

	//test7: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)hobot_smmu_ste_status_change(idev->dev.this_device, 0), 0);
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_ste_status_change_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = 100, j = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, iova = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);
		ion_iommu_unmap_ion_phys(dev, iova, len);
	}

	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);
		ion_iommu_unmap_ion_handle(dev, &dma);
	}

	for (j = 0; j < loop_num; j++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);
		ion_iommu_unmap_ion_fd(dev, &dma);
	}

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}
#else
static int32_t hobot_smmu_ste_status_change_test(void)
{
	return 0;
}

static int32_t hobot_smmu_ste_status_change_test_loop(void)
{
	return 0;
}

#endif

static int32_t hobot_smmu_all_interface_test(void)
{
	int32_t ret = 0;

	ret = hobot_smmu_map_ion_fd_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_unmap_ion_fd_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_ion_handle_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_unmap_ion_handle_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_phy_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_unmap_phy_test();
	hobot_smmu_resource_free();
	ret = ion_iommu_reset_mapping_test();
	hobot_smmu_resource_free();
	ret = ion_iommu_save_mapping_test();
	hobot_smmu_resource_free();
	ret = ion_iommu_restore_mapping_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_ste_status_change_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_ion_fd_test_loop();
	hobot_smmu_resource_free();
	ret = hobot_smmu_unmap_ion_fd_test_loop();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_ion_handle_test_loop();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_ion_handle_test_loop();
	hobot_smmu_resource_free();
	ret = hobot_smmu_unmap_ion_handle_test_loop();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_phy_test_loop();
	hobot_smmu_resource_free();
	ret = hobot_smmu_unmap_phy_test_loop();
	hobot_smmu_resource_free();
	ret = ion_iommu_reset_mapping_test_loop();
	hobot_smmu_resource_free();
	ret = ion_iommu_save_mapping_test_loop();
	hobot_smmu_resource_free();
	ret = ion_iommu_restore_mapping_test_loop();
	hobot_smmu_resource_free();
	ret = hobot_smmu_ste_status_change_test_loop();
	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_interface_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_SMMU_TEST_INTERFACE_ALL:
			ret = hobot_smmu_all_interface_test();
			break;
		case HOBOT_SMMU_TEST_MAP_ION_FD:
			ret = hobot_smmu_map_ion_fd_test();
			break;
		case HOBOT_SMMU_TEST_UNMAP_ION_FD:
			ret = hobot_smmu_unmap_ion_fd_test();
			break;
		case HOBOT_SMMU_TEST_MAP_ION_HANDLE:
			ret = hobot_smmu_map_ion_handle_test();
			break;
		case HOBOT_SMMU_TEST_UNMAP_ION_HANDLE:
			ret = hobot_smmu_unmap_ion_handle_test();
			break;
		case HOBOT_SMMU_TEST_MAP_PHY:
			ret = hobot_smmu_map_phy_test();
			break;
		case HOBOT_SMMU_TEST_UNMAP_PHY:
			ret = hobot_smmu_unmap_phy_test();
			break;
		case HOBOT_SMMU_TEST_RESET_MAPPING:
			ret = ion_iommu_reset_mapping_test();
			break;
		case HOBOT_SMMU_TEST_SAVE_MAPPING:
			ret = ion_iommu_save_mapping_test();
			break;
		case HOBOT_SMMU_TEST_RESTORE_MAPPING:
			ret = ion_iommu_restore_mapping_test();
			break;
		case HOBOT_SMMU_TEST_STE_STATUS_CHANGE:
			ret = hobot_smmu_ste_status_change_test();
			break;
		case HOBOT_SMMU_TEST_MAP_ION_FD_LOOP:
			ret = hobot_smmu_map_ion_fd_test_loop();
			break;
		case HOBOT_SMMU_TEST_UNMAP_ION_FD_LOOP:
			ret = hobot_smmu_unmap_ion_fd_test_loop();
			break;
		case HOBOT_SMMU_TEST_MAP_ION_HANDLE_LOOP:
			ret = hobot_smmu_map_ion_handle_test_loop();
			break;
		case HOBOT_SMMU_TEST_UNMAP_ION_HANDLE_LOOP:
			ret = hobot_smmu_unmap_ion_handle_test_loop();
			break;
		case HOBOT_SMMU_TEST_MAP_PHY_LOOP:
			ret = hobot_smmu_map_phy_test_loop();
			break;
		case HOBOT_SMMU_TEST_UNMAP_PHY_LOOP:
			ret = hobot_smmu_unmap_phy_test_loop();
			break;
		case HOBOT_SMMU_TEST_RESET_MAPPING_LOOP:
			ret = ion_iommu_reset_mapping_test_loop();
			break;
		case HOBOT_SMMU_TEST_SAVE_MAPPING_LOOP:
			ret = ion_iommu_save_mapping_test_loop();
			break;
		case HOBOT_SMMU_TEST_RESTORE_MAPPING_LOOP:
			ret = ion_iommu_restore_mapping_test_loop();
			break;
		case HOBOT_SMMU_TEST_STE_STATUS_CHANGE_LOOP:
			ret = hobot_smmu_ste_status_change_test_loop();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}

	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_map_ion_fd_performance_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma[PERFOR_LOOP_NUM];
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_fd_performance_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//under 4G
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma[i], client, fd, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_fd performance test result:\n");
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_fd(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_fd performance test result:\n");
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_handle_performance_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma[PERFOR_LOOP_NUM];
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_handle_performance_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//under 4G
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma[i], client, handle, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_handle performance test result:\n");
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_handle(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_handle performance test result:\n");
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_phys_performance_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, iova[PERFOR_LOOP_NUM];
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;

	pr_info("**********TEST CASE: hobot_smmu_map_ion_phys_performance_test**********\n");
	dev = idev->device;
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova[i], iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_phys performance test result:\n");
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_phys(dev, iova[i], len);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_phys performance test result:\n");
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_fd_image_size_performance_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma[PERFOR_LOOP_NUM];
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_fd_image_size_performance_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//3840*2160
	size = 3860 * 2160 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma[i], client, fd, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_fd image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "3840*2160 test size", size);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_fd(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_fd image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "3840*2160 test size", size);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);

	//1920*1080
	size = 1920 * 1080 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma[i], client, fd, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_fd image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "1920*1080 test size", size);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_fd(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_fd image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "1920*1080 test size", size);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_handle_image_size_performance_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma[PERFOR_LOOP_NUM];
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_handle_image_size_performance_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//3840*2160
	size = 3860 * 2160 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma[i], client, handle, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_handle image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "3840*2160 test size", size);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_handle(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_handle image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "3840*2160 test size", size);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ion_free(client, handle);

	//1920*1080
	size = 1920 * 1080 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma[i], client, handle, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_handle image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "1920*1080 test size", size);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_handle(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_handle image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "1920*1080 test size", size);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_phys_image_size_performance_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, iova[PERFOR_LOOP_NUM];
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;

	pr_info("**********TEST CASE: hobot_smmu_map_ion_phys_image_size_performance_test**********\n");
	dev = idev->device;
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;

	//3840*2160
	size = 3860 * 2160 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova[i], iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_phys image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "3840*2160 test size", len);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_phys(dev, iova[i], len);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_phys image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "3840*2160 test size", len);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ion_free(client, handle);

	//1920*1080
	size = 1920 * 1080 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova[i], iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_map_ion_phys image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "1920*1080 test size", len);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ktime_get_ts64(&ts);
	for (i = 0; i < PERFOR_LOOP_NUM; i++) {
		ion_iommu_unmap_ion_phys(dev, iova[i], len);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("The interface ion_iommu_unmap_ion_phys image size performance test result:\n");
	pr_info("%-32s: %-32lx\n", "1920*1080 test size", len);
	pr_info("%-32s: %-32lld\n", "total loop num", (int64_t)PERFOR_LOOP_NUM);
	pr_info("%-32s: %-32lld\n", "total time(ns)", use_time);
	pr_info("%-32s: %-32lld\n", "per time(ns)", use_time / (int64_t)PERFOR_LOOP_NUM);

	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_performance_test_all(void)
{
	int32_t ret = 0;

	ret = hobot_smmu_map_ion_fd_performance_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_map_ion_handle_performance_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_map_ion_phys_performance_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_map_ion_fd_image_size_performance_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_map_ion_handle_image_size_performance_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_map_ion_phys_image_size_performance_test();
	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_dev_fd_performance_thread(void *data)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data *dma;
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;
	uint32_t thread_index = 0;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	thread_index = *((uint32_t *)data);

	dma = kzalloc(sizeof(struct ion_dma_buf_data) * performance_loop_num, GFP_KERNEL);
	if (dma == NULL) {
		pr_err("(thread:%d)smmu test: dma alloc failed\n", thread_index);
		return -ENOMEM;
	}

	pr_info("**********TEST CASE: (thread:%d)hobot_smmu_map_ion_fd_image_size_performance_test**********\n", thread_index);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//3840*2160
	size = 3860 * 2160 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma[i], client, fd, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_map_ion_fd image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "3840*2160 test size", size);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		ion_iommu_unmap_ion_fd(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_unmap_ion_fd image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "3840*2160 test size", size);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);

	//1920*1080
	size = 1920 * 1080 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma[i], client, fd, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_map_ion_fd image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "1920*1080 test size", size);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		ion_iommu_unmap_ion_fd(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_unmap_ion_fd image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "1920*1080 test size", size);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;
	kfree(dma);

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_fd_image_size_multi_thread_performance_test(void)
{
	struct task_struct **smmu_kthread = NULL;
	int32_t i = 0;
	uint32_t *thread_data = NULL;

	smmu_kthread = kzalloc(sizeof(*smmu_kthread) * performance_thread_num, GFP_KERNEL);
	if (smmu_kthread == NULL) {
		pr_err("smmu test: smmu_kthread alloc failed\n");
		return -ENOMEM;
	}

	thread_data = kzalloc(sizeof(*thread_data) * performance_thread_num, GFP_KERNEL);
	if (thread_data == NULL) {
		pr_err("smmu test: thread_data alloc failed\n");
		kfree(smmu_kthread);
		return -ENOMEM;
	}

	pr_info("**********TEST CASE: hobot_smmu_map_ion_fd_image_size_multi_thread_performance_test**********\n");

	for (i = 0; i < performance_thread_num; i++) {
		thread_data[i] = i;
		smmu_kthread[i] = kthread_run(hobot_smmu_dev_fd_performance_thread, (void *)&thread_data[i], "hobot_smmu_dev_fd_performance_thread");
	}

	for (i = 0; i < performance_thread_num; i++) {
		kthread_stop(smmu_kthread[i]);
	}

	kfree(thread_data);
	kfree(smmu_kthread);

	(void)ion_iommu_reset_mapping(idev->device);

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_dev_handle_performance_thread(void *data)
{
	int32_t ret = 0, i = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data *dma;
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;
	uint32_t thread_index = 0;

	dev = idev->device;

	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	thread_index = *((uint32_t *)data);

	dma = kzalloc(sizeof(struct ion_dma_buf_data) * performance_loop_num, GFP_KERNEL);
	if (dma == NULL) {
		pr_err("(thread:%d)smmu test: dma alloc failed\n", thread_index);
		return -ENOMEM;
	}

	pr_info("**********TEST CASE: (thread:%d)hobot_smmu_map_ion_handle_image_size_performance_test**********\n", thread_index);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//3840*2160
	size = 3860 * 2160 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma[i], client, handle, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_map_ion_handle image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "3840*2160 test size", size);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		ion_iommu_unmap_ion_handle(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_unmap_ion_handle image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "3840*2160 test size", size);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ion_free(client, handle);

	//1920*1080
	size = 1920 * 1080 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma[i], client, handle, iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_map_ion_handle image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "1920*1080 test size", size);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		ion_iommu_unmap_ion_handle(dev, &dma[i]);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_unmap_ion_handle image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "1920*1080 test size", size);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;
	kfree(dma);

	pr_info("***************EXIT: (thread:%d)hobot_smmu_dev_handle_performance_thread***************\n", thread_index);

	return ret;
}

static int32_t hobot_smmu_map_ion_handle_image_size_multi_thread_performance_test(void)
{
	struct task_struct **smmu_kthread = NULL;
	int32_t i = 0;
	uint32_t *thread_data = NULL;

	smmu_kthread = kzalloc(sizeof(*smmu_kthread) * performance_thread_num, GFP_KERNEL);
	if (smmu_kthread == NULL) {
		pr_err("smmu test: smmu_kthread alloc failed\n");
		return -ENOMEM;
	}

	thread_data = kzalloc(sizeof(*thread_data) * performance_thread_num, GFP_KERNEL);
	if (thread_data == NULL) {
		pr_err("smmu test: thread_data alloc failed\n");
		kfree(smmu_kthread);
		return -ENOMEM;
	}

	pr_info("**********TEST CASE: hobot_smmu_map_ion_handle_image_size_multi_thread_performance_test**********\n");

	for (i = 0; i < performance_thread_num; i++) {
		thread_data[i] = i;
		smmu_kthread[i] = kthread_run(hobot_smmu_dev_handle_performance_thread, (void *)&thread_data[i], "hobot_smmu_dev_handle_performance_thread");
	}

	for (i = 0; i < performance_thread_num; i++) {
		kthread_stop(smmu_kthread[i]);
	}

	kfree(thread_data);
	kfree(smmu_kthread);

	(void)ion_iommu_reset_mapping(idev->device);

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_dev_phys_performance_thread(void *data)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 4 * 1024, align = 0, len = 0;
	dma_addr_t paddr = 0, *iova;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;
	int64_t use_time;
	uint32_t thread_index = 0;

	thread_index = *((uint32_t *)data);

	iova = kzalloc(sizeof(dma_addr_t) * performance_loop_num, GFP_KERNEL);
	if (iova == NULL) {
		pr_err("(thread:%d)smmu test: iova alloc failed\n", thread_index);
		return -ENOMEM;
	}

	pr_info("**********TEST CASE: (thread:%d)hobot_smmu_map_ion_phys_image_size_performance_test**********\n", thread_index);
	dev = idev->device;
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;

	//3840*2160
	size = 3860 * 2160 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova[i], iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_map_ion_phys image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "3840*2160 test size", len);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		ion_iommu_unmap_ion_phys(dev, iova[i], len);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_unmap_ion_phys image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "3840*2160 test size", len);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ion_free(client, handle);

	//1920*1080
	size = 1920 * 1080 * 3 / 2;
	size = PAGE_ALIGN(size);
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova[i], iommu_prot), 0);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_map_ion_phys image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "1920*1080 test size", len);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ktime_get_ts64(&ts);
	for (i = 0; i < performance_loop_num; i++) {
		ion_iommu_unmap_ion_phys(dev, iova[i], len);
	}
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	use_time = timespec64_to_ns(&t_delta);

	pr_info("(thread:%d)The interface ion_iommu_unmap_ion_phys image size performance test result:\n", thread_index);
	pr_info("(thread:%d)%-32s: %-32lx\n", thread_index, "1920*1080 test size", len);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total loop num", (int64_t)performance_loop_num);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "total time(ns)", use_time);
	pr_info("(thread:%d)%-32s: %-32lld\n", thread_index, "per time(ns)", use_time / (int64_t)performance_loop_num);

	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;
	kfree(iova);

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_phys_image_size_multi_thread_performance_test(void)
{
	struct task_struct **smmu_kthread = NULL;
	int32_t i = 0;
	uint32_t *thread_data = NULL;

	smmu_kthread = kzalloc(sizeof(*smmu_kthread) * performance_thread_num, GFP_KERNEL);
	if (smmu_kthread == NULL) {
		pr_err("smmu test: smmu_kthread alloc failed\n");
		return -ENOMEM;
	}

	thread_data = kzalloc(sizeof(*thread_data) * performance_thread_num, GFP_KERNEL);
	if (thread_data == NULL) {
		pr_err("smmu test: thread_data alloc failed\n");
		kfree(smmu_kthread);
		return -ENOMEM;
	}

	pr_info("**********TEST CASE: hobot_smmu_map_ion_phys_image_size_multi_thread_performance_test**********\n");

	for (i = 0; i < performance_thread_num; i++) {
		thread_data[i] = i;
		smmu_kthread[i] = kthread_run(hobot_smmu_dev_phys_performance_thread, (void *)&thread_data[i], "hobot_smmu_dev_phys_performance_thread");
	}

	for (i = 0; i < performance_thread_num; i++) {
		kthread_stop(smmu_kthread[i]);
	}

	kfree(thread_data);
	kfree(smmu_kthread);

	(void)ion_iommu_reset_mapping(idev->device);

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_performance_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_SMMU_PERFORMANCE_TEST_ALL:
			ret = hobot_smmu_performance_test_all();
			break;
		case HOBOT_SMMU_MAP_ION_FD_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_fd_performance_test();
			break;
		case HOBOT_SMMU_MAP_ION_HANDLE_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_handle_performance_test();
			break;
		case HOBOT_SMMU_MAP_ION_PHYS_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_phys_performance_test();
			break;
		case HOBOT_SMMU_MAP_ION_FD_IMAGE_SIZE_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_fd_image_size_performance_test();
			break;
		case HOBOT_SMMU_MAP_ION_HANDLE_IMAGE_SIZE_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_handle_image_size_performance_test();
			break;
		case HOBOT_SMMU_MAP_ION_PHYS_IMAGE_SIZE_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_phys_image_size_performance_test();
			break;
		case HOBOT_SMMU_MAP_ION_FD_IMAGE_SIZE_MULTI_THREAD_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_fd_image_size_multi_thread_performance_test();
			break;
		case HOBOT_SMMU_MAP_ION_HANDLE_IMAGE_SIZE_MULTI_THREAD_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_handle_image_size_multi_thread_performance_test();
			break;
		case HOBOT_SMMU_MAP_ION_PHYS_IMAGE_SIZE_MULTI_THREAD_PERFORMANCE_TEST:
			ret = hobot_smmu_map_ion_phys_image_size_multi_thread_performance_test();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}
	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_long_time_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct timespec64 ts, te, t_delta;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_long_time_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//under 4G
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	ktime_get_ts64(&ts);
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	while ((uint64_t)t_delta.tv_sec < stabe_test_time) {
		//HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		pr_debug("the IOVA is 0x%llx\n", dma.dma_addr);
		//ion_iommu_unmap_ion_fd(dev, &dma);
		ion_iommu_unmap_ion_handle(dev, &dma);
		ktime_get_ts64(&te);
		t_delta = timespec64_sub(te, ts);
		pr_debug("ion map/unmap fd done, time:%lld s!!\n", (uint64_t)t_delta.tv_sec);
	}
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_stability_test_all(void)
{
	int32_t ret = 0;

	ret = hobot_smmu_long_time_test();
	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_stability_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_SMMU_STABILITY_TEST_ALL:
			ret = hobot_smmu_stability_test_all();
			break;
		case HOBOT_SMMU_LONG_TIME_TEST:
			ret = hobot_smmu_long_time_test();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}
	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_stress_test(uint32_t cmd)
{
	int32_t ret = 0;

	return ret;
}

static int32_t hobot_smmu_task_sequence_test(void)
{
	int32_t ret = 0;

	return ret;
}

//should support dma
static int32_t hobot_smmu_dma_map_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	dma_addr_t iova = 0;
	dma_addr_t paddr = 0;
	size_t size = 64 * 1024, align = 0, len = 0;
	void *va = NULL;
	struct ion_client *client;
	struct ion_handle *handle;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct page *page = NULL;
	struct iommu_domain *hb_domain = NULL;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_dma_map_test**********\n");

	//dma_alloc_coherent
	pr_info("\n****TEST CASE:dma_alloc_coherent*********\n");
	va = dma_alloc_coherent(dev, size, &iova, GFP_KERNEL);
	HOBOT_SMMU_TEST_CORRECT_PTR(va);
	//HOBOT_SMMU_TEST_EQUAL(iommu_iova_to_phys(iommu_get_domain_for_dev(dev), iova), virt_to_phys(va));
	printk("the dma_alloc_coherent va is 0x%px, iova is 0x%llx\n", va, iova);
	memset((uint8_t *)va, 0x55, size / 2);
	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova + size / 2, iova, size / 2, dma_ch), 0);
	HOBOT_SMMU_TEST_EQUAL(memcmp(va, va + size / 2, size / 2), 0);
	dma_free_coherent(dev, size, va, iova);

	//dma_map_single
	pr_info("\n****TEST CASE:dma_map_single*********\n");
	va = (unsigned char *)kzalloc(size, GFP_KERNEL);
	HOBOT_SMMU_TEST_CORRECT_PTR(va);
	res->va = va;
	iova = dma_map_single(dev, va, size, DMA_BIDIRECTIONAL);
	hb_domain = iommu_get_domain_for_dev(dev);
	HOBOT_SMMU_TEST_CORRECT_PTR(hb_domain);
	HOBOT_SMMU_TEST_EQUAL(iommu_iova_to_phys(hb_domain, iova), virt_to_phys(va));
	printk("the dma_alloc_coherent va is 0x%px, iova is 0x%llx\n", va, iova);
	memset((uint8_t *)va, 0x55, size / 2);
	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova + size / 2, iova, size / 2, dma_ch), 0);
	HOBOT_SMMU_TEST_EQUAL(memcmp(va, va + size / 2, size / 2), 0);
	dma_unmap_single(dev, iova, size, DMA_BIDIRECTIONAL);
	kfree(va);
	res->va = NULL;

	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	va = ion_map_kernel(client, handle);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &paddr, &len), 0);

	//dma_map_sg
	pr_info("\n****TEST CASE:dma_map_sg*********\n");
	HOBOT_SMMU_TEST_EQUAL(dma_map_sg(dev, handle->buffer->hb_sg_table->sgl, 1, DMA_BIDIRECTIONAL), 1);
	iova = sg_dma_address(handle->buffer->hb_sg_table->sgl);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	HOBOT_SMMU_TEST_EQUAL(iommu_iova_to_phys(iommu_get_domain_for_dev(dev), iova), paddr);
	printk("the dma_alloc_coherent va is 0x%px, iova is 0x%llx\n", va, iova);
	memset((uint8_t *)va, 0x55, size / 2);
	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova + size / 2, iova, size / 2, dma_ch), 0);
	HOBOT_SMMU_TEST_EQUAL(memcmp(va, va + size / 2, size / 2), 0);
	dma_unmap_sg(dev, handle->buffer->hb_sg_table->sgl, 1, DMA_BIDIRECTIONAL);

	//dma_map_page
	pr_info("\n****TEST CASE:dma_map_page*********\n");
	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_alloc_coherent va is 0x%px, iova is 0x%llx\n", va, iova);
	memset((uint8_t *)va, 0xAA, size / 2);
	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova + size / 2, iova, size / 2, dma_ch), 0);
	HOBOT_SMMU_TEST_EQUAL(memcmp(va, va + size / 2, size / 2), 0);
	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

/* static int32_t hobot_smmu_dma_map_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	dma_addr_t iova = 0;
	dma_addr_t paddr = 0;
	size_t size = 64 * 1024, align = 0, len = 0;
	void *va = NULL;
	struct ion_client *client;
	struct ion_handle *handle;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct page *page = NULL;

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_dma_map_test**********\n");

	//dma_alloc_coherent
	va = dma_alloc_coherent(dev, size, &iova, GFP_KERNEL);
	HOBOT_SMMU_TEST_CORRECT_PTR(va);
	printk("the dma_alloc_coherent va is 0x%px, iova is 0x%llx\n", va, iova);
	//HOBOT_SMMU_TEST_EQUAL(iommu_iova_to_phys(iommu_get_domain_for_dev(dev), iova), virt_to_phys(va));
	dma_free_coherent(dev, size, va, iova);

	//dma_map_single
	va = (unsigned char *)kzalloc(size, GFP_KERNEL);
	HOBOT_SMMU_TEST_CORRECT_PTR(va);
	iova = dma_map_single(dev, va, size, DMA_BIDIRECTIONAL);
	printk("the kzalloc va is 0x%px, iova is 0x%llx\n", va, iova);
	HOBOT_SMMU_TEST_EQUAL(iommu_iova_to_phys(iommu_get_domain_for_dev(dev), iova), virt_to_phys(va));
	dma_unmap_single(dev, iova, size, DMA_BIDIRECTIONAL);

	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	va = ion_map_kernel(client, handle);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &paddr, &len), 0);

	//dma_map_sg
	HOBOT_SMMU_TEST_EQUAL(dma_map_sg(dev, handle->buffer->hb_sg_table->sgl, 1, DMA_BIDIRECTIONAL), 1);
	iova = sg_dma_address(handle->buffer->hb_sg_table->sgl);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_sg va is 0x%px, iova is 0x%llx\n", va, iova);
	HOBOT_SMMU_TEST_EQUAL(iommu_iova_to_phys(iommu_get_domain_for_dev(dev), iova), paddr);
	dma_unmap_sg(dev, handle->buffer->hb_sg_table->sgl, 1, DMA_BIDIRECTIONAL);

	//dma_map_page
	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_alloc_coherent va is 0x%px, iova is 0x%llx\n", va, iova);
	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
} */

static int32_t hobot_smmu_function_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_SMMU_TASK_SEQUENCE_TEST:
			ret = hobot_smmu_task_sequence_test();
			break;
		case HOBOT_SMMU_DMA_MAP_TEST:
			ret = hobot_smmu_dma_map_test();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}
	hobot_smmu_resource_free();

	return ret;
}

/**********************************************************************************************************************
****************************************************在4G空间内的heap****************************************************
**********************************************************************************************************************/
//申请内存前，直接使用随意一物理地址（ion heap内）进行dma copy
static int32_t hobot_smmu_map_scenario_test1(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	dma_addr_t dst = 0, src = 0;
	size_t size = 1024 * 64;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test1**********\n");
	dst = 0x80000000;
	src = 0x81000000;
	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存前，直接使用随意一物理地址（ion heap内）进行映射后，仍然用物理地址进行访问
static int32_t hobot_smmu_map_scenario_test2(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	size_t size = 1024 * 64;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test2**********\n");
	dst = 0x80000000;
	src = 0x81000000;

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, dst, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存前，直接使用随意一物理地址（ion heap内）进行映射后，用虚拟地址进行访问
static int32_t hobot_smmu_map_scenario_test3(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	size_t size = 1024 * 64;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test3**********\n");
	dst = 0x80000000;
	src = 0x81000000;

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, dst, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存前，解映射后，用物理地址进行访问
static int32_t hobot_smmu_map_scenario_test4(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	size_t size = 1024 * 64;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test4**********\n");
	dst = 0x80000000;
	src = 0x81000000;

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, dst, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存前，解映射后，用虚拟地址访问
static int32_t hobot_smmu_map_scenario_test5(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	size_t size = 1024 * 64;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test5**********\n");
	dst = 0x80000000;
	src = 0x81000000;

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, dst, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

/****************************************ion_iommu_map_ion_handle******************************************************/
//申请内存后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test6(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test6**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test7(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test7**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test8(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test8**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test9(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test9**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test10(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test10**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test11(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, }, dma3 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test11**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma3, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma3);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址1进行dma copy
static int32_t hobot_smmu_map_scenario_test12(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test12**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址2进行dma copy
static int32_t hobot_smmu_map_scenario_test13(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test13**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test14(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test14**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test15(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test15**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test16(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test16**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	//ion_iommu_unmap_ion_handle(dev, &dma);
	//ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test17(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test17**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	//failed due to kasan
	//ion_iommu_unmap_ion_handle(dev, &dma);
	//ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test18(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test18**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test19(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t dts_iova = 0, src_iova = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test19**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	dts_iova = dma.dma_addr;
	src_iova = dma2.dma_addr;
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dts_iova, src_iova, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

/****************************************ion_iommu_map_ion_fd******************************************************/
//申请内存后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test20(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test20**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test21(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test21**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test22(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test22**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test23(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test23**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test24(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t dts_iova, src_iova;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test24**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	dts_iova = dma.dma_addr;
	src_iova = dma2.dma_addr;
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dts_iova, src_iova, size, dma_ch), 0);

	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test25(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, }, dma3 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test25**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma3, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma3);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址1进行dma copy
static int32_t hobot_smmu_map_scenario_test26(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test26**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址2进行dma copy
static int32_t hobot_smmu_map_scenario_test27(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test27**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test28(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test28**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test29(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test29**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test30(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test30**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test31(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test31**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test32(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test32**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test33(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t dst_iova = 0, src_iova = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test33**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	dst_iova = dma.dma_addr;
	src_iova = dma2.dma_addr;
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst_iova, src_iova, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

/****************************************ion_iommu_map_ion_phys*****************************************************/
//申请内存后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test34(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test34**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	//iommu_prot = IOMMU_WRITE | IOMMU_READ;
	//HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	//HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test35(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test35**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test36(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test36**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test37(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test37**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test38(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test38**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test39(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0, iova1 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test39**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova1, iommu_prot), 0);
	res->map_info[1].iova = iova1;
	res->map_info[1].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[2].iova = iova2;
	res->map_info[2].size = size;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova1, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[2].iova = 0;
	res->map_info[2].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址1进行dma copy
static int32_t hobot_smmu_map_scenario_test40(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0, iova1 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test40**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova1, iommu_prot), 0);
	res->map_info[1].iova = iova1;
	res->map_info[1].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[2].iova = iova2;
	res->map_info[2].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova1, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[2].iova = 0;
	res->map_info[2].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址2进行dma copy
static int32_t hobot_smmu_map_scenario_test41(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0, iova1 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test41**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova1, iommu_prot), 0);
	res->map_info[1].iova = iova1;
	res->map_info[1].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[2].iova = iova2;
	res->map_info[2].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova1, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova1, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[2].iova = 0;
	res->map_info[2].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test42(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test42**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test43(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test43**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test44(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test44**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test45(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test45**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_scenario_test46(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test46**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_scenario_test47(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test47**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请一块大内存，第一次映射整块，第二次映射其中一段；（64K对齐）
static int32_t hobot_smmu_map_scenario_test48(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test48**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	offset = 64 * 1024;
	offset_size = 64 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请一块大内存，第一次映射整块，第二次映射其中一段；（4K对齐）
static int32_t hobot_smmu_map_scenario_test49(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test49**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	offset = 4 * 1024;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请一块大内存，第一次映射整块，第二次映射其中一段；（非4K对齐）
static int32_t hobot_smmu_map_scenario_test50(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_scenario_test50**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	offset = 256;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

/**********************************************************************************************************************
****************************************************超过4G空间的heap****************************************************
**********************************************************************************************************************/
//申请内存前，直接使用随意一物理地址（ion heap内）进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test1(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	dma_addr_t dst = 0, src = 0;
	size_t size = 1024 * 64;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test1**********\n");
	dst = 0x80000000;
	src = 0x81000000;
	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存前，直接使用随意一物理地址（ion heap内）进行映射后，仍然用物理地址进行访问
static int32_t hobot_smmu_map_extend_scenario_test2(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	size_t size = 1024 * 64;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test2**********\n");
	dst = 0x80000000;
	src = 0x81000000;

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, dst, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存前，直接使用随意一物理地址（ion heap内）进行映射后，用虚拟地址进行访问
static int32_t hobot_smmu_map_extend_scenario_test3(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	size_t size = 1024 * 64;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test3**********\n");
	dst = 0x80000000;
	src = 0x81000000;

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, dst, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存前，解映射后，用物理地址进行访问
static int32_t hobot_smmu_map_extend_scenario_test4(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	size_t size = 1024 * 64;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test4**********\n");
	dst = 0x80000000;
	src = 0x81000000;

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, dst, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存前，解映射后，用虚拟地址访问
static int32_t hobot_smmu_map_extend_scenario_test5(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	int32_t iommu_prot = 0;
	size_t size = 1024 * 64;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test5**********\n");
	dst = 0x80000000;
	src = 0x81000000;

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, dst, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

/****************************************ion_iommu_map_ion_handle******************************************************/
//申请内存后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test6(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test6**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test7(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test7**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test8(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test8**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test9(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test9**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test10(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t dst_iova = 0, src_iova = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test10**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	dst_iova = dma.dma_addr;
	src_iova = dma2.dma_addr;
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst_iova, src_iova, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test11(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, }, dma3 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test11**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma3, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma3);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址1进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test12(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test12**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址2进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test13(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test13**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test14(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test14**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test15(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test15**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test16(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test16**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	//failed due to kasan
	//ion_iommu_unmap_ion_handle(dev, &dma);
	//ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test17(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test17**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test18(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test18**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test19(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t dst_iova = 0, src_iova = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test19**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client2, handle2, iommu_prot), 0);
	dst_iova = dma.dma_addr;
	src_iova = dma2.dma_addr;
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst_iova, src_iova, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

/****************************************ion_iommu_map_ion_fd******************************************************/
//申请内存后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test20(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test20**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test21(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test21**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test22(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test22**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test23(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test23**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test24(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t dst_iova = 0, src_iova = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test24**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	dst_iova = dma.dma_addr;
	src_iova = dma2.dma_addr;
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst_iova, src_iova, size, dma_ch), 0);

	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test25(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, }, dma3 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test25**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma3, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma3);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址1进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test26(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test26**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址2进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test27(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test27**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test28(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test28**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test29(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test29**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dma.dma_addr, dma2.dma_addr, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test30(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test30**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test31(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t dst_iova = 0, src_iova = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test31**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	dst_iova = dma.dma_addr;
	src_iova = dma2.dma_addr;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(dst_iova, src_iova, size, dma_ch), 0);

	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test32(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test32**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test33(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t dst_iova = 0, src_iova = 0;
	int32_t fd = 0, fd2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test33**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	fd2 = ion_share_dma_buf_fd(client2, handle2);
	res->fd2 = fd2;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_fd(dev, &dma2, client2, fd2, iommu_prot), 0);
	dst_iova = dma.dma_addr;
	src_iova = dma2.dma_addr;
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);
	close_fd(fd);
	res->fd = 0;
	close_fd(fd2);
	res->fd2 = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst_iova, src_iova, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

/****************************************ion_iommu_map_ion_phys*****************************************************/
//申请内存后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test34(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	dma_addr_t dst = 0, src = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test34**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	//iommu_prot = IOMMU_WRITE | IOMMU_READ;
	//HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	//HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test35(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test35**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test36(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test36**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test37(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test37**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test38(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test38**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test39(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0, iova1 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test39**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova1, iommu_prot), 0);
	res->map_info[1].iova = iova1;
	res->map_info[1].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[2].iova = iova2;
	res->map_info[2].size = size;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova1, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[2].iova = 0;
	res->map_info[2].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址1进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test40(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0, iova1 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test40**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova1, iommu_prot), 0);
	res->map_info[1].iova = iova1;
	res->map_info[1].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[2].iova = iova2;
	res->map_info[2].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova1, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[2].iova = 0;
	res->map_info[2].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，同一物理地址重复映射后，用虚拟地址2进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test41(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0, iova1 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test41**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova1, iommu_prot), 0);
	res->map_info[1].iova = iova1;
	res->map_info[1].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[2].iova = iova2;
	res->map_info[2].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova1, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova1, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[2].iova = 0;
	res->map_info[2].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test42(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test42**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请内存后，解映射之后重新进行映射，用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test43(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test43**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test44(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test44**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射前，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test45(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test45**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_EQUAL(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，直接使用物理地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test46(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test46**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(dst, src, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//释放内存后，解映射后，使用虚拟地址进行dma copy
static int32_t hobot_smmu_map_extend_scenario_test47(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, len2 = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t dst = 0, src = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test47**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;
	client2 = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client2 = client2;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle2);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client2, handle2->id, &dst, &len2), 0);

	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	res->map_info[0].iova = iova;
	res->map_info[0].size = size;
	HOBOT_SMMU_TEST_EQUAL((int32_t)ion_iommu_map_ion_phys(dev, dst, size, &iova2, iommu_prot), 0);
	res->map_info[1].iova = iova2;
	res->map_info[1].size = size;
	ion_iommu_unmap_ion_phys(dev, iova, size);
	res->map_info[0].iova = 0;
	res->map_info[0].size = 0;
	ion_iommu_unmap_ion_phys(dev, iova2, size);
	res->map_info[1].iova = 0;
	res->map_info[1].size = 0;
	ion_free(client2, handle2);
	ion_free(client, handle);

	HOBOT_SMMU_TEST_DIFF(hobot_smmu_dma_transfer(iova, iova2, size, dma_ch), 0);

	ion_client_destroy(client2);
	res->client2 = NULL;
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请一块大内存，第一次映射整块，第二次映射其中一段；（64K对齐）
static int32_t hobot_smmu_map_extend_scenario_test48(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test48**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	offset = 64 * 1024;
	offset_size = 64 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请一块大内存，第一次映射整块，第二次映射其中一段；（4K对齐）
static int32_t hobot_smmu_map_extend_scenario_test49(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test49**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	offset = 4 * 1024;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

//申请一块大内存，第一次映射整块，第二次映射其中一段；（非4K对齐）
static int32_t hobot_smmu_map_extend_scenario_test50(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct dma_chan *dma_ch;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;
	dev = dma_ch->device->dev;

	pr_info("**********TEST CASE: hobot_smmu_map_extend_scenario_test50**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_WRITE | IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	offset = 256;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_scenario_test_all(void)
{
	int32_t ret = 0;

	ret = hobot_smmu_map_scenario_test1();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test2();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test3();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test4();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test5();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test6();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test7();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test8();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test9();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test10();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test11();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test12();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test13();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test14();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test15();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test16();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test17();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test18();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test19();
	hobot_smmu_resource_free();
	ret = hobot_smmu_map_scenario_test20();
	hobot_smmu_resource_free();


	return ret;
}

static int32_t hobot_smmu_scenario_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_SMMU_SCENARIO_TEST_ALL:
			ret = hobot_smmu_scenario_test_all();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST1:
			ret = hobot_smmu_map_scenario_test1();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST2:
			ret = hobot_smmu_map_scenario_test2();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST3:
			ret = hobot_smmu_map_scenario_test3();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST4:
			ret = hobot_smmu_map_scenario_test4();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST5:
			ret = hobot_smmu_map_scenario_test5();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST6:
			ret = hobot_smmu_map_scenario_test6();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST7:
			ret = hobot_smmu_map_scenario_test7();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST8:
			ret = hobot_smmu_map_scenario_test8();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST9:
			ret = hobot_smmu_map_scenario_test9();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST10:
			ret = hobot_smmu_map_scenario_test10();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST11:
			ret = hobot_smmu_map_scenario_test11();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST12:
			ret = hobot_smmu_map_scenario_test12();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST13:
			ret = hobot_smmu_map_scenario_test13();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST14:
			ret = hobot_smmu_map_scenario_test14();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST15:
			ret = hobot_smmu_map_scenario_test15();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST16:
			ret = hobot_smmu_map_scenario_test16();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST17:
			ret = hobot_smmu_map_scenario_test17();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST18:
			ret = hobot_smmu_map_scenario_test18();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST19:
			ret = hobot_smmu_map_scenario_test19();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST20:
			ret = hobot_smmu_map_scenario_test20();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST21:
			ret = hobot_smmu_map_scenario_test21();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST22:
			ret = hobot_smmu_map_scenario_test22();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST23:
			ret = hobot_smmu_map_scenario_test23();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST24:
			ret = hobot_smmu_map_scenario_test24();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST25:
			ret = hobot_smmu_map_scenario_test25();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST26:
			ret = hobot_smmu_map_scenario_test26();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST27:
			ret = hobot_smmu_map_scenario_test27();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST28:
			ret = hobot_smmu_map_scenario_test28();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST29:
			ret = hobot_smmu_map_scenario_test29();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST30:
			ret = hobot_smmu_map_scenario_test30();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST31:
			ret = hobot_smmu_map_scenario_test31();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST32:
			ret = hobot_smmu_map_scenario_test32();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST33:
			ret = hobot_smmu_map_scenario_test33();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST34:
			ret = hobot_smmu_map_scenario_test34();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST35:
			ret = hobot_smmu_map_scenario_test35();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST36:
			ret = hobot_smmu_map_scenario_test36();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST37:
			ret = hobot_smmu_map_scenario_test37();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST38:
			ret = hobot_smmu_map_scenario_test38();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST39:
			ret = hobot_smmu_map_scenario_test39();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST40:
			ret = hobot_smmu_map_scenario_test40();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST41:
			ret = hobot_smmu_map_scenario_test41();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST42:
			ret = hobot_smmu_map_scenario_test42();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST43:
			ret = hobot_smmu_map_scenario_test43();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST44:
			ret = hobot_smmu_map_scenario_test44();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST45:
			ret = hobot_smmu_map_scenario_test45();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST46:
			ret = hobot_smmu_map_scenario_test46();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST47:
			ret = hobot_smmu_map_scenario_test47();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST48:
			ret = hobot_smmu_map_scenario_test48();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST49:
			ret = hobot_smmu_map_scenario_test49();
			break;
		case HOBOT_SMMU_MAP_SCENARIO_TEST50:
			ret = hobot_smmu_map_scenario_test50();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST1:
			ret = hobot_smmu_map_extend_scenario_test1();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST2:
			ret = hobot_smmu_map_extend_scenario_test2();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST3:
			ret = hobot_smmu_map_extend_scenario_test3();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST4:
			ret = hobot_smmu_map_extend_scenario_test4();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST5:
			ret = hobot_smmu_map_extend_scenario_test5();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST6:
			ret = hobot_smmu_map_extend_scenario_test6();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST7:
			ret = hobot_smmu_map_extend_scenario_test7();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST8:
			ret = hobot_smmu_map_extend_scenario_test8();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST9:
			ret = hobot_smmu_map_extend_scenario_test9();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST10:
			ret = hobot_smmu_map_extend_scenario_test10();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST11:
			ret = hobot_smmu_map_extend_scenario_test11();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST12:
			ret = hobot_smmu_map_extend_scenario_test12();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST13:
			ret = hobot_smmu_map_extend_scenario_test13();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST14:
			ret = hobot_smmu_map_extend_scenario_test14();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST15:
			ret = hobot_smmu_map_extend_scenario_test15();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST16:
			ret = hobot_smmu_map_extend_scenario_test16();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST17:
			ret = hobot_smmu_map_extend_scenario_test17();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST18:
			ret = hobot_smmu_map_extend_scenario_test18();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST19:
			ret = hobot_smmu_map_extend_scenario_test19();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST20:
			ret = hobot_smmu_map_extend_scenario_test20();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST21:
			ret = hobot_smmu_map_extend_scenario_test21();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST22:
			ret = hobot_smmu_map_extend_scenario_test22();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST23:
			ret = hobot_smmu_map_extend_scenario_test23();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST24:
			ret = hobot_smmu_map_extend_scenario_test24();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST25:
			ret = hobot_smmu_map_extend_scenario_test25();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST26:
			ret = hobot_smmu_map_extend_scenario_test26();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST27:
			ret = hobot_smmu_map_extend_scenario_test27();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST28:
			ret = hobot_smmu_map_extend_scenario_test28();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST29:
			ret = hobot_smmu_map_extend_scenario_test29();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST30:
			ret = hobot_smmu_map_extend_scenario_test30();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST31:
			ret = hobot_smmu_map_extend_scenario_test31();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST32:
			ret = hobot_smmu_map_extend_scenario_test32();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST33:
			ret = hobot_smmu_map_extend_scenario_test33();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST34:
			ret = hobot_smmu_map_extend_scenario_test34();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST35:
			ret = hobot_smmu_map_extend_scenario_test35();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST36:
			ret = hobot_smmu_map_extend_scenario_test36();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST37:
			ret = hobot_smmu_map_extend_scenario_test37();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST38:
			ret = hobot_smmu_map_extend_scenario_test38();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST39:
			ret = hobot_smmu_map_extend_scenario_test39();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST40:
			ret = hobot_smmu_map_extend_scenario_test40();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST41:
			ret = hobot_smmu_map_extend_scenario_test41();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST42:
			ret = hobot_smmu_map_extend_scenario_test42();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST43:
			ret = hobot_smmu_map_extend_scenario_test43();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST44:
			ret = hobot_smmu_map_extend_scenario_test44();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST45:
			ret = hobot_smmu_map_extend_scenario_test45();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST46:
			ret = hobot_smmu_map_extend_scenario_test46();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST47:
			ret = hobot_smmu_map_extend_scenario_test47();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST48:
			ret = hobot_smmu_map_extend_scenario_test48();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST49:
			ret = hobot_smmu_map_extend_scenario_test49();
			break;
		case HOBOT_SMMU_MAP_EXTEND_SCENARIO_TEST50:
			ret = hobot_smmu_map_extend_scenario_test50();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}

	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_map_ion_fd_test_dev_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_fd_test_dev_test**********\n");
	//test1: invalid parameter
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(NULL, NULL, NULL, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(dev, NULL, NULL, fd, iommu_prot), 0);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(NULL, NULL, client, fd, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(NULL, &dma, NULL, fd, iommu_prot), 0);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(NULL, NULL, NULL, fd, iommu_prot), 0);

	printk("\nready to test iommu port\n");
	//test2: iommu prot
	//HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	iommu_prot = IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);
	iommu_prot = IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);
	iommu_prot = (IOMMU_READ | IOMMU_WRITE) | IOMMU_CACHE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test3: no attach smmu dev
	printk("\nready to test no attach smmu dev\n");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(idev->dev.this_device, &dma, client, fd, iommu_prot), 0);

	//test4: double map
	printk("\nready to test double map\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma2, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma2.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma2);

	//test5: map after unmap
	printk("\nready to test map after unmap\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test6: map after free
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_fd_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_fd_test_over**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//under 4G
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);

	//above 4G
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_hanlde_test_dev_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_hanlde_test_dev_test**********\n");
	//test1: invalid parameter
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(NULL, NULL, NULL, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(dev, NULL, NULL, NULL, iommu_prot), 0);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(NULL, NULL, client, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(NULL, &dma, NULL, NULL, iommu_prot), 0);
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(NULL, NULL, NULL, handle, iommu_prot), 0);

	//test2: iommu prot
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	iommu_prot = IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);
	iommu_prot = IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);
	iommu_prot = (IOMMU_READ | IOMMU_WRITE) | IOMMU_CACHE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test3: no attach smmu dev
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(idev->dev.this_device, &dma, client, handle, iommu_prot), 0);

	//test4: double map
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma2.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma2);

	//test6: map after unmap
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test7: map after free
	ion_free(client, handle);
	//HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0); //failed due to kasan 
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_handle_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_handle_test_over**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//under 4G
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_free(client, handle);

	//above 4G
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_free(client, handle);

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_phys_test_dev_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t iova = 0, iova2 = 0;
	dma_addr_t paddr = 0;
	dma_addr_t offset = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	size_t size_offset = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_phys_test_dev_test**********\n");
	//test1: invalid parameter
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, paddr, 0, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(dev, paddr, 0, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(dev, paddr, size, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(dev, paddr, size, &iova, iommu_prot), 0);
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, paddr, 0, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, 0, len, NULL, iommu_prot), 0);
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(NULL, 0, len, &iova, iommu_prot), 0);

	//test2: iommu prot
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	iommu_prot = IOMMU_READ;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	iommu_prot = IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	iommu_prot = (IOMMU_READ | IOMMU_WRITE) | IOMMU_CACHE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test3: no attach smmu dev
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(idev->dev.this_device, paddr, len, &iova, iommu_prot), 0);

	//test4: double map
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova2, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	ion_iommu_unmap_ion_phys(dev, iova2, len);

	//test5: map after unmap
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test8: map 64K unalign
	offset = 0x1000;
	size_offset = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr + offset, len - size_offset, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len - size_offset);

	//test9: map 4K unalign
	offset = 0x100;
	size_offset = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr + offset, len - size_offset, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len - size_offset);

	//test7: map after free
	ion_free(client, handle);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_map_ion_phys_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t iova = 0;
	dma_addr_t paddr = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_map_ion_phys_test_over**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	//under 4G
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	printk("the paddr 0x%llx\n", paddr);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//above 4G
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	printk("the paddr 0x%llx\n", paddr);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", iova);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_iovmm_debugfs_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, }, dma2 = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_iovmm_debugfs_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	handle = ion_alloc(client, size, align, 0, flags);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma.dma_addr);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma2, client, handle, iommu_prot), 0);
	printk("the IOVA is 0x%llx\n", dma2.dma_addr);

	ion_free(client, handle);
	ion_client_destroy(client);

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_fix_map_ion_fd_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_fix_map_ion_fd_test**********\n");
	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);

	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova);

	HOBOT_SMMU_TEST_DIFF(iova, dma.dma_addr);

	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_fd(dev, &dma);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_fix_map_ion_handle_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_fix_map_ion_handle_test**********\n");
	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);

	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova);

	HOBOT_SMMU_TEST_DIFF(iova, dma.dma_addr);

	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_fix_map_ion_phys_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t iova = 0, iova2 = 0;
	dma_addr_t paddr = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_fix_map_ion_phys_test**********\n");
	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova2 = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova2, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova2);

	HOBOT_SMMU_TEST_DIFF(iova2, iova);

	dma_unmap_page(dev, iova2, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_fix_map_ion_fd_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_fix_map_ion_fd_test_over**********\n");
	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);

	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova);

	HOBOT_SMMU_TEST_DIFF(iova, dma.dma_addr);

	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_fd(dev, &dma);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_fix_map_ion_handle_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_fix_map_ion_handle_test_over**********\n");
	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);

	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova);

	HOBOT_SMMU_TEST_DIFF(iova, dma.dma_addr);

	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_fix_map_ion_phys_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t iova = 0, iova2 = 0;
	dma_addr_t paddr = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_fix_map_ion_phys_test_over**********\n");
	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova2 = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova2, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova2);

	HOBOT_SMMU_TEST_DIFF(iova2, iova);

	dma_unmap_page(dev, iova2, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_interleave_map_ion_fd_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, };
	int32_t iommu_prot = 0;
	int32_t fd = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_interleave_map_ion_fd_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	printk("test for align 64K\n");
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 64 * 1024;
	offset_size = 64 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for align 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 4 * 1024;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for unalign 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 256;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_interleave_map_ion_handle_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_interleave_map_ion_handle_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	printk("test for align 64K\n");
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 64 * 1024;
	offset_size = 64 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for align 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 4 * 1024;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for unalign 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 256;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_interleave_map_ion_phys_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_interleave_map_ion_phys_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	printk("test for align 64K\n");
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	offset = 64 * 1024;
	offset_size = 64 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for align 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	offset = 4 * 1024;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for unalign 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	offset = 256;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_interleave_map_ion_fd_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, };
	int32_t iommu_prot = 0;
	int32_t fd = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_interleave_map_ion_fd_test_over**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	printk("test for align 64K\n");
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 64 * 1024;
	offset_size = 64 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for align 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 4 * 1024;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for unalign 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 256;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_interleave_map_ion_handle_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	struct ion_dma_buf_data dma = {NULL, };
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_interleave_map_ion_handle_test_over**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	printk("test for align 64K\n");
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 64 * 1024;
	offset_size = 64 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for align 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 4 * 1024;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for unalign 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	offset = 256;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_interleave_map_ion_phys_test_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 1024 * 64 * 2, align = 0;
	size_t len = 0, offset_size = 0;
	uint32_t flags = 0;
	int32_t iommu_prot = 0;
	dma_addr_t src = 0, offset = 0;
	dma_addr_t iova = 0, iova2 = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_interleave_map_ion_phys_test_over**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	HOBOT_SMMU_TEST_CORRECT_PTR(client);
	res->client1 = client;

	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	HOBOT_SMMU_TEST_CORRECT_PTR(handle);

	printk("test for align 64K\n");
	HOBOT_SMMU_TEST_EQUAL(ion_phys(client, handle->id, &src, &len), 0);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	offset = 64 * 1024;
	offset_size = 64 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for align 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	offset = 4 * 1024;
	offset_size = 4 * 1024;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	printk("test for unalign 4K\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src, size, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	offset = 256;
	offset_size = 256;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, src + offset,
								size + offset_size, &iova2, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova2);
	ion_iommu_unmap_ion_phys(dev, iova, size);
	ion_iommu_unmap_ion_phys(dev, iova2, size + offset_size);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_4k_test_fd(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_4k_test_fd**********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)PAGE_SIZE, (uint64_t)PG_SIZE_4K);

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);

	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova);

	HOBOT_SMMU_TEST_DIFF(iova, dma.dma_addr);

	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_fd(dev, &dma);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_4k_test_handle(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_4k_test_handle**********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)PAGE_SIZE, (uint64_t)PG_SIZE_4K);

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);

	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova);

	HOBOT_SMMU_TEST_DIFF(iova, dma.dma_addr);

	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_4k_test_phys(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t iova = 0, iova2 = 0;
	dma_addr_t paddr = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_4k_test_phys**********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)PAGE_SIZE, (uint64_t)PG_SIZE_4K);

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova2 = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova2, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova2);

	HOBOT_SMMU_TEST_DIFF(iova2, iova);

	dma_unmap_page(dev, iova2, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_4k_test_fd_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_4k_test_fd_over**********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)PAGE_SIZE, (uint64_t)PG_SIZE_4K);

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);

	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova);

	HOBOT_SMMU_TEST_DIFF(iova, dma.dma_addr);

	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_fd(dev, &dma);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_4k_test_handle_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_4k_test_handle_over**********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)PAGE_SIZE, (uint64_t)PG_SIZE_4K);

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);

	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova);

	HOBOT_SMMU_TEST_DIFF(iova, dma.dma_addr);

	dma_unmap_page(dev, iova, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_4k_test_phys_over(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t iova = 0, iova2 = 0;
	dma_addr_t paddr = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct page *page = NULL;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_4k_test_phys_over**********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)PAGE_SIZE, (uint64_t)PG_SIZE_4K);

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", iova);
	page = sg_page(handle->buffer->hb_sg_table->sgl);
	iova2 = dma_map_page(dev, page, 0, handle->buffer->size, DMA_BIDIRECTIONAL);
	HOBOT_SMMU_TEST_DIFF(iova2, 0);
	printk("the dma_map_page iova is 0x%llx\n", iova2);

	HOBOT_SMMU_TEST_DIFF(iova2, iova);

	dma_unmap_page(dev, iova2, handle->buffer->size, DMA_BIDIRECTIONAL);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_double_sg_map_ion_fd_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_double_sg_map_ion_fd_test**********\n");
	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CUSTOM_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_fd(dev, &dma);
	HOBOT_SMMU_TEST_EQUAL(dma_map_sg(dev, handle->buffer->hb_sg_table->sgl, 1, DMA_BIDIRECTIONAL), 1);
	iova = sg_dma_address(handle->buffer->hb_sg_table->sgl);
	printk("the dma map sg IOVA 0x%llx\n", iova);
	dma_unmap_sg(dev, handle->buffer->hb_sg_table->sgl, 1, DMA_BIDIRECTIONAL);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_double_sg_map_ion_handle_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	dma_addr_t iova = 0;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_double_sg_map_ion_handle_test**********\n");
	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CUSTOM_MASK, flags);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
	printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	ion_iommu_unmap_ion_handle(dev, &dma);

	HOBOT_SMMU_TEST_EQUAL(dma_map_sg(dev, handle->buffer->hb_sg_table->sgl, 1, DMA_BIDIRECTIONAL), 1);
	iova = sg_dma_address(handle->buffer->hb_sg_table->sgl);
	printk("the dma map sg IOVA 0x%llx\n", iova);
	dma_unmap_sg(dev, handle->buffer->hb_sg_table->sgl, 1, DMA_BIDIRECTIONAL);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_test_dev_reset_mapping_test(void)
{
	int32_t ret = 0;
	struct device *dev;

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_test_dev_reset_mapping_test**********\n");
	//test1: invalid paramter
	pr_info("\n****TEST CASE:invalid paramter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_reset_mapping(NULL), 0);

	//test2: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_reset_mapping(dev), 0);

	//test3: no attach smmu device
	pr_info("\n****TEST CASE:no attach smmu device*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_reset_mapping(idev->dev.this_device), 0);

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_test_dev_save_mapping_test(void)
{
	int32_t ret = 0;
	struct device *dev;

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_test_dev_save_mapping_test**********\n");
	//test1: invalid paramter
	pr_info("\n****TEST CASE:invalid paramter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_save_mapping(NULL), 0);

	//test2: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_save_mapping(dev), 0);

	//test3: no attach smmu device
	pr_info("\n****TEST CASE:no attach smmu device*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_save_mapping(idev->dev.this_device), 0);

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_test_dev_restore_mapping_test(void)
{
	int32_t ret = 0;
	struct device *dev;

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_test_dev_restore_mapping_test**********\n");
	//test1: invalid paramter
	pr_info("\n****TEST CASE:invalid paramter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_restore_mapping(NULL), 0);

	//test2: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_restore_mapping(dev), 0);

	//test3: no attach smmu device
	pr_info("\n****TEST CASE:no attach smmu device*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_restore_mapping(idev->dev.this_device), 0);

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_test_dev_ste_status_change_test(void)
{
	int32_t ret = 0;
	struct device *dev;

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_test_dev_ste_status_change_test**********\n");
	//test1: invalid paramter
	pr_info("\n****TEST CASE:invalid paramter*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)hobot_smmu_ste_status_change(NULL, 0), 0);

	//test2: bypass
	pr_info("\n****TEST CASE:bypass*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);

	//test3: bypass->enable
	pr_info("\n****TEST CASE:bypass->enable*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);

	//test4: enable->enable
	//pr_info("\n****TEST CASE:enable->enable*********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);

	//test5: enable->bypass
	pr_info("\n****TEST CASE:enable->bypass*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);

	//test6: bypass->bypass
	pr_info("\n****TEST CASE:bypass->bypass*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 0), 0);

	pr_info("\n****TEST CASE:bypass->enable*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)hobot_smmu_ste_status_change(dev, 1), 0);

	//test7: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	HOBOT_SMMU_TEST_DIFF((uint64_t)hobot_smmu_ste_status_change(idev->dev.this_device, 0), 0);
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_test_dev_unmap_fd(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_unmap_ion_fd**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter test*********\n");
	ion_iommu_unmap_ion_fd(NULL, NULL);
	ion_iommu_unmap_ion_fd(dev, NULL);
	ion_iommu_unmap_ion_fd(NULL, &dma);
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test2: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(idev->dev.this_device, &dma);

	//test3: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test4: double unmap
	pr_info("\n****TEST CASE:double unmap*********\n");
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test5: unmap after unmap and map
	pr_info("\n****TEST CASE:unmap after unmap and map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_fd(dev, &dma);

	//test6: unmap after memory free
	pr_info("\n****TEST CASE:unmap after memory free*********\n");
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_iommu_unmap_ion_fd(dev, &dma);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_test_dev_unmap_handle(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_unmap_ion_handle**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter*********\n");
	ion_iommu_unmap_ion_handle(NULL, NULL);
	ion_iommu_unmap_ion_handle(dev, NULL);
	ion_iommu_unmap_ion_handle(NULL, &dma);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test2: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(idev->dev.this_device, &dma);

	//test3: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test4: double unmap
	pr_info("\n****TEST CASE:double unmap*********\n");
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test5: unmap after unmap and map
	pr_info("\n****TEST CASE:unmap after unmap and map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
	ion_iommu_unmap_ion_handle(dev, &dma);

	//test6: unmap after memory free
	pr_info("\n****TEST CASE:unmap after memory free*********\n");
	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_iommu_unmap_ion_handle(dev, &dma);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_test_dev_unmap_phys(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	dma_addr_t iova = 0;
	dma_addr_t paddr = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;

	pr_info("**********TEST CASE: hobot_smmu_unmap_phy**********\n");
	//test1: invalid parameter
	pr_info("\n****TEST CASE:invalid parameter*********\n");
	ion_iommu_unmap_ion_phys(NULL, 0, 0);
	ion_iommu_unmap_ion_phys(dev, 0, 0);
	ion_iommu_unmap_ion_phys(NULL, iova, 0);
	ion_iommu_unmap_ion_phys(NULL, 0, size);
	ion_iommu_unmap_ion_phys(dev, iova, size);

	//test2: no attach smmu dev
	pr_info("\n****TEST CASE:no attach smmu dev*********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(idev->dev.this_device, iova, len);

	//test3: normal sence
	pr_info("\n****TEST CASE:normal sence*********\n");
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test4: double unmap
	pr_info("\n****TEST CASE:double unmap*********\n");
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test5: unmap after unmap and map
	pr_info("\n****TEST CASE:unmap after unmap and map*********\n");
	HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
	ion_iommu_unmap_ion_phys(dev, iova, len);

	//test6: unmap after memory free
	pr_info("\n****TEST CASE:unmap after memory free*********\n");
	ion_free(client, handle);
	ion_iommu_unmap_ion_phys(dev, iova, len);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_smmu_test_dev_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_SMMU_TEST_DEV_TEST_FD:
			ret = hobot_smmu_map_ion_fd_test_dev_test();
			break;
		case HOBOT_SMMU_TEST_DEV_TEST_HANDLE:
			ret = hobot_smmu_map_ion_hanlde_test_dev_test();
			break;
		case HOBOT_SMMU_TEST_DEV_TEST_PHYS:
			ret = hobot_smmu_map_phys_test_dev_test();
			break;
		case HOBOT_SMMU_TEST_DEV_TEST_DEBUGFS:
			ret = hobot_smmu_iovmm_debugfs_test();
			break;
		case HOBOT_SMMU_TEST_DEV_OVER_TEST_FD:
			ret = hobot_smmu_map_ion_fd_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_OVER_TEST_HANDLE:
			ret = hobot_smmu_map_ion_handle_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_OVER_TEST_PHYS:
			ret = hobot_smmu_map_ion_phys_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_FIX_TEST_FD:
			ret = hobot_smmu_fix_map_ion_fd_test();
			break;
		case HOBOT_SMMU_TEST_DEV_FIX_TEST_HANDLE:
			ret = hobot_smmu_fix_map_ion_handle_test();
			break;
		case HOBOT_SMMU_TEST_DEV_FIX_TEST_PHYS:
			ret = hobot_smmu_fix_map_ion_phys_test();
			break;
		case HOBOT_SMMU_TEST_DEV_FIX_OVER_TEST_FD:
			ret = hobot_smmu_fix_map_ion_fd_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_FIX_OVER_TEST_HANDLE:
			ret = hobot_smmu_fix_map_ion_handle_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_FIX_OVER_TEST_PHYS:
			ret = hobot_smmu_fix_map_ion_phys_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_INTERLEAVE_TEST_FD:
			ret = hobot_smmu_interleave_map_ion_fd_test();
			break;
		case HOBOT_SMMU_TEST_DEV_INTERLEAVE_TEST_HANDLE:
			ret = hobot_smmu_interleave_map_ion_handle_test();
			break;
		case HOBOT_SMMU_TEST_DEV_INTERLEAVE_TEST_PHYS:
			ret = hobot_smmu_interleave_map_ion_phys_test();
			break;
		case HOBOT_SMMU_TEST_DEV_INTERLEAVE_OVER_TEST_FD:
			ret = hobot_smmu_interleave_map_ion_fd_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_INTERLEAVE_OVER_TEST_HANDLE:
			ret = hobot_smmu_interleave_map_ion_handle_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_INTERLEAVE_OVER_TEST_PHYS:
			ret = hobot_smmu_interleave_map_ion_phys_test_over();
			break;
		case HOBOT_SMMU_TEST_DEV_4K_TEST_FD:
			ret = hobot_smmu_4k_test_fd();
			break;
		case HOBOT_SMMU_TEST_DEV_4K_TEST_HANDLE:
			ret = hobot_smmu_4k_test_handle();
			break;
		case HOBOT_SMMU_TEST_DEV_4K_TEST_PHYS:
			ret = hobot_smmu_4k_test_phys();
			break;
		case HOBOT_SMMU_TEST_DEV_4K_OVER_TEST_FD:
			ret = hobot_smmu_4k_test_fd_over();
			break;
		case HOBOT_SMMU_TEST_DEV_4K_OVER_TEST_HANDLE:
			ret = hobot_smmu_4k_test_handle_over();
			break;
		case HOBOT_SMMU_TEST_DEV_4K_OVER_TEST_PHYS:
			ret = hobot_smmu_4k_test_phys_over();
			break;
		case HOBOT_SMMU_TEST_DOUBLE_SG_TEST_FD:
			ret = hobot_smmu_double_sg_map_ion_fd_test();
			break;
		case HOBOT_SMMU_TEST_DOUBLE_SG_TEST_HANDLE:
			ret = hobot_smmu_double_sg_map_ion_handle_test();
			break;
		case HOBOT_SMMU_TEST_DEV_RESET_MAPPING:
			ret = hobot_smmu_test_dev_reset_mapping_test();
			break;
		case HOBOT_SMMU_TEST_DEV_SAVE_MAPPING:
			ret = hobot_smmu_test_dev_save_mapping_test();
			break;
		case HOBOT_SMMU_TEST_DEV_RESTORE_MAPPING:
			ret = hobot_smmu_test_dev_restore_mapping_test();
			break;
		case HOBOT_SMMU_TEST_DEV_STE_STATUS_CHANGE:
			ret = hobot_smmu_test_dev_ste_status_change_test();
			break;
		case HOBOT_SMMU_TEST_DEV_TEST_UNMAP_FD:
			ret = hobot_smmu_test_dev_unmap_fd();
			break;
		case HOBOT_SMMU_TEST_DEV_TEST_UNMAP_HANDLE:
			ret = hobot_smmu_test_dev_unmap_handle();
			break;
		case HOBOT_SMMU_TEST_DEV_TEST_UNMAP_PHYS:
			ret = hobot_smmu_test_dev_unmap_phys();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}

	hobot_smmu_resource_free();

	return ret;
}

/**********************************************************************************************************************
********************************************SMMU MULTI THREAD TEST*****************************************************
***********************************************************************************************************************/

static int32_t hobot_smmu_dev_fd_thread(void *data)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;

	pr_info("**********IN : hobot_smmu_dev_fd_thread**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client2 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd2 = fd;

	idev->thread_start = 1;
	wake_up_interruptible(&idev->thread_wait_q);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	while(!kthread_should_stop()) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		printk("%s: the IOVA is 0x%llx\n", __func__, dma.dma_addr);
		ion_iommu_unmap_ion_fd(dev, &dma);
	}

	close_fd(fd);
	res->fd2 = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client2 = NULL;

	pr_info("***************EXIT: hobot_smmu_dev_fd_thread***************\n");

	return ret;
}

static int32_t hobot_smmu_dmadev_fd_thread(void *data)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = (struct device *)data;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;

	pr_info("**********IN : hobot_smmu_dmadev_fd_thread**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client2 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd2 = fd;

	idev->thread_start = 1;
	wake_up_interruptible(&idev->thread_wait_q);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	while(!kthread_should_stop()) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
		printk("%s: the IOVA is 0x%llx\n", __func__, dma.dma_addr);
		ion_iommu_unmap_ion_fd(dev, &dma);
	}

	close_fd(fd);
	res->fd2 = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client2 = NULL;

	pr_info("***************EXIT: hobot_smmu_dmadev_fd_thread***************\n");

	return ret;
}

static int32_t hobot_smmu_dev_handle_thread(void *data)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;

	pr_info("**********IN : hobot_smmu_dev_handle_thread**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client2 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	idev->thread_start = 1;
	wake_up_interruptible(&idev->thread_wait_q);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	while(!kthread_should_stop()) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		printk("%s: the IOVA is 0x%llx\n", __func__, dma.dma_addr);
		ion_iommu_unmap_ion_handle(dev, &dma);
	}

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client2 = NULL;

	pr_info("***************EXIT: hobot_smmu_dev_handle_thread***************\n");

	return ret;
}

static int32_t hobot_smmu_dmadev_handle_thread(void *data)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = (struct device *)data;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;

	pr_info("**********IN : hobot_smmu_dmadev_handle_thread**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client2 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	idev->thread_start = 1;
	wake_up_interruptible(&idev->thread_wait_q);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	while(!kthread_should_stop()) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
		printk("%s: the IOVA is 0x%llx\n", __func__, dma.dma_addr);
		ion_iommu_unmap_ion_handle(dev, &dma);
	}

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client2 = NULL;

	pr_info("***************EXIT: hobot_smmu_dmadev_handle_thread***************\n");

	return ret;
}

static int32_t hobot_smmu_dev_phys_thread(void *data)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t paddr = 0, iova = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;

	pr_info("**********IN : hobot_smmu_dev_phys_thread**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client2 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	idev->thread_start = 1;
	wake_up_interruptible(&idev->thread_wait_q);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	while(!kthread_should_stop()) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
		printk("%s: the IOVA is 0x%llx\n", __func__, iova);
		ion_iommu_unmap_ion_phys(dev, iova, len);
	}

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client2 = NULL;

	pr_info("***************EXIT: hobot_smmu_dev_handle_thread***************\n");

	return ret;
}

static int32_t hobot_smmu_dmadev_phys_thread(void *data)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t paddr = 0, iova = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = (struct device *)data;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;

	pr_info("**********IN : hobot_smmu_dmadev_phys_thread**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client2 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	idev->thread_start = 1;
	wake_up_interruptible(&idev->thread_wait_q);
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	while(!kthread_should_stop()) {
		HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
		printk("%s: the IOVA is 0x%llx\n", __func__, iova);
		ion_iommu_unmap_ion_phys(dev, iova, len);
	}

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client2 = NULL;

	pr_info("***************EXIT: hobot_smmu_dmadev_handle_thread***************\n");

	return ret;
}

static int32_t hobot_smmu_multi_thread_samedev_map_fd_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_samedev_map_fd_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	smmu_kthread = kthread_run(hobot_smmu_dev_fd_thread, (void *)NULL, "hobot_smmu_dev_fd_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
			printk("the IOVA is 0x%llx\n", dma.dma_addr);
			ion_iommu_unmap_ion_fd(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_samedev_map_handle_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_samedev_map_handle_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	smmu_kthread = kthread_run(hobot_smmu_dev_handle_thread, (void *)NULL, "hobot_smmu_dev_handle_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
			printk("%s: the IOVA is 0x%llx\n", __func__, dma.dma_addr);
			ion_iommu_unmap_ion_handle(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_samedev_map_phys_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t paddr = 0, iova = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_samedev_map_phys_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	smmu_kthread = kthread_run(hobot_smmu_dev_phys_thread, (void *)NULL, "hobot_smmu_dev_phys_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
			printk("%s: the IOVA is 0x%llx\n", __func__, iova);
			ion_iommu_unmap_ion_phys(dev, iova, len);
		}
	}

	kthread_stop(smmu_kthread);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_diffdev_map_fd_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_diffdev_map_fd_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	smmu_kthread = kthread_run(hobot_smmu_dmadev_fd_thread, (void *)dma_ch->device->dev, "hobot_smmu_dmadev_fd_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
			printk("the IOVA is 0x%llx\n", dma.dma_addr);
			ion_iommu_unmap_ion_fd(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_diffdev_map_handle_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_diffdev_map_handle_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	smmu_kthread = kthread_run(hobot_smmu_dmadev_handle_thread, (void *)dma_ch->device->dev, "hobot_smmu_dmadev_handle_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
			printk("%s: the IOVA is 0x%llx\n", __func__, dma.dma_addr);
			ion_iommu_unmap_ion_handle(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_diffdev_map_phys_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t paddr = 0, iova = 0;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_diffdev_map_phys_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	smmu_kthread = kthread_run(hobot_smmu_dmadev_phys_thread, (void *)dma_ch->device->dev, "hobot_smmu_dmadev_phys_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);
			printk("%s: the IOVA is 0x%llx\n", __func__, iova);
			ion_iommu_unmap_ion_phys(dev, iova, len);
		}
	}

	kthread_stop(smmu_kthread);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_samedev_map_fd_handle_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_samedev_map_fd_handle_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	smmu_kthread = kthread_run(hobot_smmu_dev_handle_thread, (void *)NULL, "hobot_smmu_dev_handle_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
			printk("the IOVA is 0x%llx\n", dma.dma_addr);
			ion_iommu_unmap_ion_fd(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_samedev_map_fd_phys_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_samedev_map_fd_phys_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	smmu_kthread = kthread_run(hobot_smmu_dev_phys_thread, (void *)NULL, "hobot_smmu_dev_phys_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
			printk("the IOVA is 0x%llx\n", dma.dma_addr);
			ion_iommu_unmap_ion_fd(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_samedev_map_handle_phys_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_samedev_map_handle_phys_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	smmu_kthread = kthread_run(hobot_smmu_dev_phys_thread, (void *)NULL, "hobot_smmu_dev_phys_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
			printk("%s: the IOVA is 0x%llx\n", __func__, dma.dma_addr);
			ion_iommu_unmap_ion_handle(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_diffdev_map_fd_handle_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_diffdev_map_fd_handle_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	smmu_kthread = kthread_run(hobot_smmu_dmadev_handle_thread, (void *)dma_ch->device->dev, "hobot_smmu_dmadev_handle_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
			printk("the IOVA is 0x%llx\n", dma.dma_addr);
			ion_iommu_unmap_ion_fd(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multti_thread_diffdev_map_fd_phys_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multti_thread_diffdev_map_fd_phys_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	smmu_kthread = kthread_run(hobot_smmu_dmadev_phys_thread, (void *)dma_ch->device->dev, "hobot_smmu_dmadev_phys_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);
			printk("the IOVA is 0x%llx\n", dma.dma_addr);
			ion_iommu_unmap_ion_fd(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_diffdev_map_handle_phys_test(void)
{
	int32_t ret = 0, i;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 4 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	struct task_struct *smmu_kthread;
	struct dma_chan *dma_ch;

	dma_ch = smmu_dma_chan_request();
	if (!dma_ch) {
		pr_err("smmu test request cma channel failed\n");
		return -ENODEV;
	}
	res->dma_ch = dma_ch;

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_multi_thread_diffdev_map_handle_phys_test**********\n");
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);

	smmu_kthread = kthread_run(hobot_smmu_dmadev_phys_thread, (void *)dma_ch->device->dev, "hobot_smmu_dmadev_phys_thread");
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	ret = wait_event_interruptible_timeout(idev->thread_wait_q, idev->thread_start == 1,
						msecs_to_jiffies((int32_t)WQTIMEOUT));
	if (ret == 0) {
		pr_info("%s:%d, timeout\n", __func__, __LINE__);
		return -ETIMEDOUT;
	} else if (ret < 0) {
		pr_err("%s:%d, wait failed %d\n", __func__, __LINE__, ret);
		return ret;
	} else {
		for (i = 0; i < performance_loop_num; i++) {
			HOBOT_SMMU_TEST_EQUAL((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);
			printk("%s: the IOVA is 0x%llx\n", __func__, dma.dma_addr);
			ion_iommu_unmap_ion_handle(dev, &dma);
		}
	}

	kthread_stop(smmu_kthread);

	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	smmu_dma_chan_release(dma_ch);
	res->dma_ch = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_multi_thread_test_all(void)
{
	int32_t ret = 0;

	ret = hobot_smmu_multi_thread_samedev_map_fd_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_samedev_map_handle_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_samedev_map_phys_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_diffdev_map_fd_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_diffdev_map_handle_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_diffdev_map_phys_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_samedev_map_fd_handle_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_samedev_map_fd_phys_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_samedev_map_handle_phys_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_diffdev_map_fd_handle_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multti_thread_diffdev_map_fd_phys_test();
	hobot_smmu_resource_free();

	ret = hobot_smmu_multi_thread_diffdev_map_handle_phys_test();
	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_multi_thread_test(int32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_SMMU_MULTI_THREAD_TEST_ALL:
			ret = hobot_smmu_multi_thread_test_all();
			break;
		case HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_FD_TEST:
			ret = hobot_smmu_multi_thread_samedev_map_fd_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_HANDLE_TEST:
			ret = hobot_smmu_multi_thread_samedev_map_handle_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_PHYS_TEST:
			ret = hobot_smmu_multi_thread_samedev_map_phys_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_FD_TEST:
			ret = hobot_smmu_multi_thread_diffdev_map_fd_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_HANDLE_TEST:
			ret = hobot_smmu_multi_thread_diffdev_map_handle_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_PHYS_TEST:
			ret = hobot_smmu_multi_thread_diffdev_map_phys_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_FD_HANDLE_TEST:
			ret = hobot_smmu_multi_thread_samedev_map_fd_handle_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_FD_PHYS_TEST:
			ret = hobot_smmu_multi_thread_samedev_map_fd_phys_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_SAMEDEV_MAP_HANDLE_PHYS_TEST:
			ret = hobot_smmu_multi_thread_samedev_map_handle_phys_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_FD_HANDLE_TEST:
			ret = hobot_smmu_multi_thread_diffdev_map_fd_handle_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_FD_PHYS_TEST:
			ret = hobot_smmu_multti_thread_diffdev_map_fd_phys_test();
			break;
		case HOBOT_SMMU_MULTI_THREAD_DIFFDEV_MAP_HANDLE_PHYS_TEST:
			ret = hobot_smmu_multi_thread_diffdev_map_handle_phys_test();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}

	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_iova_over_fd_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 64 * 1024 * 1024, align = 0;
	uint32_t flags = 0;
	int32_t fd = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_iova_over_fd_test**********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)PAGE_SIZE, (uint64_t)PG_SIZE_4K);

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	res->fd = fd;

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	while (ret == 0) {
		ret = ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot);
		printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	}
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_fd(dev, &dma, client, fd, iommu_prot), 0);

	close_fd(fd);
	res->fd = 0;
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_iova_over_handle_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_dma_buf_data dma = {NULL, };
	size_t size = 64 * 1024 * 1024, align = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_iova_over_handle_test**********\n");

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);

	iommu_prot = IOMMU_READ | IOMMU_WRITE;

	while (ret == 0) {
		ret = ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot);
		printk("the ion map IOVA is 0x%llx\n", dma.dma_addr);
	}
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_handle(dev, &dma, client, handle, iommu_prot), 0);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_iova_over_phys_test(void)
{
	int32_t ret = 0;
	struct device *dev;
	int32_t iommu_prot = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	dma_addr_t iova = 0;
	dma_addr_t paddr = 0;
	size_t size = 64 * 1024 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	dev = idev->device;
	flags = (((2u) << 12 | (1u) << 6 | (1u)) << 16) | flags;
	printk("the flags is 0x%x\n", flags);

	pr_info("**********TEST CASE: hobot_smmu_iova_over_phys_test**********\n");
	//HOBOT_SMMU_TEST_EQUAL((uint64_t)PAGE_SIZE, (uint64_t)PG_SIZE_4K);

	//test1: invalid parameter
	client = ion_client_create(hb_ion_dev, "smmu_test");
	res->client1 = client;
	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	(void)ion_phys(client, handle->id, &paddr, &len);

	//test2: iommu prot
	iommu_prot = IOMMU_READ | IOMMU_WRITE;
	while (ret == 0) {
		ret = ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot);
		printk("the ion map IOVA is 0x%llx\n", iova);
	}
	HOBOT_SMMU_TEST_DIFF((uint64_t)ion_iommu_map_ion_phys(dev, paddr, len, &iova, iommu_prot), 0);

	//test7: map after free
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return 0;
}

static int32_t hobot_smmu_module_error_test_all(void)
{
	int32_t ret = 0;

	ret = hobot_smmu_iova_over_fd_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_iova_over_handle_test();
	hobot_smmu_resource_free();
	ret = hobot_smmu_iova_over_phys_test();
	hobot_smmu_resource_free();

	return ret;
}

static int32_t hobot_smmu_module_error_test(int32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_SMMU_MODULE_ERROR_TEST_ALL:
			ret = hobot_smmu_module_error_test_all();
			break;
		case HOBOT_SMMU_IOVA_OVER_FD_TEST:
			ret = hobot_smmu_iova_over_fd_test();
			break;
		case HOBOT_SMMU_IOVA_OVER_HANDLE_TEST:
			ret = hobot_smmu_iova_over_handle_test();
			break;
		case HOBOT_SMMU_IOVA_OVER_PHYS_TEST:
			ret = hobot_smmu_iova_over_phys_test();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}

	hobot_smmu_resource_free();

	return ret;
}

static ssize_t read_test(struct file *f, char __user *user_buf, size_t count, loff_t *ppos)
{
	char buf[] = {"THIS_IS_SMMU_TEST_DEBUGFS"};
	ssize_t ret = 0;

	ret = simple_read_from_buffer(user_buf, count, ppos, buf, sizeof(buf));

	return ret;
}

static ssize_t smmu_test(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	struct smmu_test_device *smmu_dev = (struct smmu_test_device *)container_of(file->private_data,
						struct smmu_test_device, dev);
	//struct device *dev = smmu_dev->dev.this_device;
	struct device *dev = smmu_dev->device;
	char buf[CMD_LEN] = {0};
	int32_t opt = 0, cmd = 0;
	uint64_t time = 0;
	uint32_t thread_num = 0;
	uint32_t loop_num = 0;
	int32_t ret = 0;

	pr_info("do smmu test\n");

	if ((smmu_dev == NULL) || (dev == NULL)) {
		pr_err("Null val, smmu_test arg or dev!!\n");
		return -EINVAL;
	}
	if (count > CMD_LEN) {
		dev_err(dev, "Write data too large, max 32 bytes\n");
		return -ENOMEM;
	}
	if (*ppos != 0) {
		return 0;
	}

	if (copy_from_user(buf, user_buf, count)) {
		dev_err(dev, "Failed to copy data from User\n");
		return -EFAULT;
	}

	/* parse str */
	ret = sscanf(buf, "%x %x %lld %d %d", &opt, &cmd, &time, &thread_num, &loop_num);
	if (!ret) {
		dev_err(dev, "%s parse user buf fail\n", __func__);
		return -EINVAL;
	}

	stabe_test_time = time;
	printk("the stabe test time is %lld\n", stabe_test_time);

	if (thread_num > 0) {
		performance_thread_num = thread_num;
	} else {
		performance_thread_num = 1;
	}

	if (loop_num > 0) {
		performance_loop_num = loop_num;
	} else {
		performance_loop_num = PERFOR_LOOP_NUM;
	}
	printk("the performance test thread num: %d, loop num: %d\n",
			performance_thread_num, performance_loop_num);

	switch(opt) {
		case HOBOT_SMMU_INTERFACE_TEST:
			ret = hobot_smmu_interface_test(cmd);
			break;
		case HOBOT_SMMU_PERFORMANCE_TEST:
			ret = hobot_smmu_performance_test(cmd);
			break;
		case HOBOT_SMMU_STABILITY_TEST:
			ret = hobot_smmu_stability_test(cmd);
			stabe_test_time = 60 * 60 *24;
			break;
		case HOBOT_SMMU_STRESS_TEST:
			ret = hobot_smmu_stress_test(cmd);
			break;
		case HOBOT_SMMU_FUNCTION_TEST:
			ret = hobot_smmu_function_test(cmd);
			break;
		case HOBOT_SMMU_SENARIO_TEST:
			ret = hobot_smmu_scenario_test(cmd);
			break;
		case HOBOT_SMMU_TEST_DEV_TEST:
			ret = hobot_smmu_test_dev_test(cmd);
			break;
		case HOBOT_SMMU_MULTI_THREAD_TEST:
			ret = hobot_smmu_multi_thread_test(cmd);
			break;
		case HOBOT_SMMU_MODULE_ERROR_TEST:
			ret = hobot_smmu_module_error_test(cmd);
			break;
		default:
			dev_err(dev, "cmd %d not support!!\n", opt);
			break;
	}

	if (ret) {
		dev_err(dev, "smmu_test err, ret = %d\n", ret);
	}

	return count;
}

static const struct file_operations smmu_debugfs_ops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = read_test,
	.write = smmu_test,
	.llseek = default_llseek,
};

/* static int __init hobot_smmu_test_init(void)
{
	struct smmu_test_device *smmu_dev = NULL;
	struct dentry *debug_file;
	int32_t ret = 0;

	pr_info("smmu test: hobot smmu test_driver: initializing\n");

	//init a smmu test device
	smmu_dev = kzalloc(sizeof(*smmu_dev), GFP_KERNEL);
	if (!smmu_dev) {
		pr_err("smmu test: hobot smmu test device alloc failed\n");
		return -ENOMEM;
	}

	smmu_dev->dev.minor = MISC_DYNAMIC_MINOR;
	smmu_dev->dev.name = "smmu_test";
	smmu_dev->dev.fops = &smmu_test_ops;
	smmu_dev->dev.parent = NULL;
	ret = misc_register(&smmu_dev->dev);
	if (ret) {
		pr_err("smmu test: failed to register misc device.\n");
		kfree(smmu_dev);
		return ret;
	}

	//init a debugfs for test
	smmu_dev->debug_root = debugfs_create_dir("smmu_test", NULL);
	if (!smmu_dev->debug_root) {
		pr_err("smmu test: failed to create debugfs root directory.\n");
		goto debugfs_done;
	}

	debug_file = debugfs_create_file("smmu-test-0", 0664,
					smmu_dev->debug_root, smmu_dev,
					&smmu_debugfs_ops);
	if (!debug_file) {
		char buf[256], *path;

		path = dentry_path_raw(smmu_dev->debug_root, buf, 256);
		pr_err("smmu test: Failed to create heap debugfs at %s all_heap_info\n", path);
		debugfs_remove_recursive(idev->debug_root);
	}

	res = kzalloc(sizeof(struct smmu_test_resource), GFP_KERNEL);
	if (!res) {
		pr_err("ion_test: failed to alloc resource\n");
		debugfs_remove_recursive(idev->debug_root);
	}

debugfs_done:

	idev = smmu_dev;
	pr_info("smmu test: test_driver: initialized\n");
	return 0;
} */

/* static void __exit hobot_smmu_test_exit(void)
{
	kfree(res);
	res = NULL;
	misc_deregister(&idev->dev);
	debugfs_remove_recursive(idev->debug_root);
	kfree(idev);
	pr_info("test_driver: exiting\n");
} */

static int hobot_smmu_test_probe(struct platform_device *pdev)
{
	struct smmu_test_device *smmu_dev = NULL;
	struct dentry *debug_file;
	int32_t ret = 0;

	pr_info("smmu test: hobot smmu test_driver: initializing\n");

	//init a smmu test device
	smmu_dev = kzalloc(sizeof(*smmu_dev), GFP_KERNEL);
	if (!smmu_dev) {
		pr_err("smmu test: hobot smmu test device alloc failed\n");
		return -ENOMEM;
	}

	smmu_dev->device = &pdev->dev;
	init_completion(&smmu_dev->dma_completion);

	smmu_dev->dev.minor = MISC_DYNAMIC_MINOR;
	smmu_dev->dev.name = "smmu_test_misc";
	smmu_dev->dev.fops = &smmu_test_ops;
	smmu_dev->dev.parent = NULL;
	ret = misc_register(&smmu_dev->dev);
	if (ret) {
		pr_err("smmu test: failed to register misc device.\n");
		kfree(smmu_dev);
		return ret;
	}

	//init a debugfs for test
	smmu_dev->debug_root = debugfs_create_dir("smmu_test", NULL);
	if (!smmu_dev->debug_root) {
		pr_err("smmu test: failed to create debugfs root directory.\n");
		goto debugfs_done;
	}

	debug_file = debugfs_create_file("smmu-test-0", 0664,
					smmu_dev->debug_root, smmu_dev,
					&smmu_debugfs_ops);
	if (!debug_file) {
		char buf[256], *path;

		path = dentry_path_raw(smmu_dev->debug_root, buf, 256);
		pr_err("smmu test: Failed to create heap debugfs at %s all_heap_info\n", path);
		debugfs_remove_recursive(idev->debug_root);
	}

	res = kzalloc(sizeof(struct smmu_test_resource), GFP_KERNEL);
	if (!res) {
		pr_err("ion_test: failed to alloc resource\n");
		debugfs_remove_recursive(idev->debug_root);
	}

debugfs_done:

	init_waitqueue_head(&smmu_dev->thread_wait_q);
	idev = smmu_dev;
	stabe_test_time = 60 * 60 *24;
	pr_info("smmu test: test_driver: initialized\n");
	return 0;
}

static int hobot_smmu_test_remove(struct platform_device *pdev)
{
	kfree(res);
	res = NULL;
	misc_deregister(&idev->dev);
	//iommu_release_device(idev->device);
	debugfs_remove_recursive(idev->debug_root);
	kfree(idev);
	pr_info("test_driver: exiting\n");

	return 0;
}

static struct of_device_id hobot_smmu_test_of_match[] = {
    { .compatible = "hobot,hobot-smmu-test" },
    {},
};
MODULE_DEVICE_TABLE(of, hobot_smmu_test_of_match);

static struct platform_driver hobot_smmu_test_driver = {
    .driver = {
        .name = "hobot-smmu-test",
        .of_match_table = hobot_smmu_test_of_match,
    },
    .probe = hobot_smmu_test_probe,
    .remove = hobot_smmu_test_remove,
};

module_platform_driver(hobot_smmu_test_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("jiahui.zhang");
MODULE_DESCRIPTION("hobot smmu test driver");
MODULE_VERSION("1.0");