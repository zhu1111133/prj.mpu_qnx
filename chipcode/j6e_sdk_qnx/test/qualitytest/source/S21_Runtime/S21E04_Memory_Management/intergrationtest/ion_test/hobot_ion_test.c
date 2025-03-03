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
#include <linux/fdtable.h>
#include <uapi/asm-generic/mman-common.h>
#include <linux/export.h>
#include <linux/syscalls.h>
#include <linux/delay.h>

#include "ion.h"
#include "uapi/ion.h"

struct ion_test_device {
	struct miscdevice dev;	/**< the actual misc device */
	struct dentry *debug_root;
};

struct ion_test_resource {
	struct ion_client *client1;
	struct ion_client *client2;
	int32_t fd;
	int32_t fd2;
	struct ion_heap_range *heap_range;
};

#define CMD_LEN 32

#define HOBOT_ION_TEST_NUM	32

static struct ion_test_device *idev = NULL;
//extern struct ion_device *hb_ion_dev;
static struct ion_test_resource *res;

uint64_t stabe_test_time;

#define HOBOT_ION_TEST_LOOP_NUM			(1000)

//interface test
#define HOBOT_ION_INTERFACE_TEST		(0u)

#define HOBOT_ION_TEST_INTERFACE_ALL					(0u)
#define HOBOT_ION_TEST_CLIENT_CREATE					(1u)
#define HOBOT_ION_TEST_CLIENT_DESTROY					(2u)
#define HOBOT_ION_TEST_MEM_ALLOC					(3u)
#define HOBOT_ION_TEST_MEM_FREE						(4u)
#define HOBOT_ION_TEST_GET_PHY						(5u)
#define HOBOT_ION_TEST_MEM_KMAP						(6u)
#define HOBOT_ION_TEST_MEM_KUNMAP					(7u)
#define HOBOT_ION_TEST_IMPORT_BUFFER					(8u)
#define HOBOT_ION_TEST_CHECK_HEAP					(9u)
#define HOBOT_ION_TEST_ION_FLAG_TRANSFER				(10u)
#define HOBOT_ION_TEST_CLIENT_CREATE_LOOP				(11u)
#define HOBOT_ION_TEST_CLIENT_DESTROY_LOOP				(12u)
#define HOBOT_ION_TEST_MEM_ALLOC_LOOP					(13u)
#define HOBOT_ION_TEST_MEM_FREE_LOOP					(14u)
#define HOBOT_ION_TEST_GET_PHY_LOOP					(15u)
#define HOBOT_ION_TEST_MEM_KMAP_LOOP					(16u)
#define HOBOT_ION_TEST_MEM_KUNMAP_LOOP					(17u)
#define HOBOT_ION_TEST_IMPORT_BUFFER_LOOP				(18u)
#define HOBOT_ION_TEST_CHECK_HEAP_LOOP					(19u)
#define HOBOT_ION_TEST_ION_FLAG_TRANSFER_LOOP				(20u)
#define HOBOT_ION_TEST_HBMEM_FLAG_TRANSFER				(21u)
#define HOBOT_ION_TEST_HBMEM_FLAG_TRANSFER_LOOP				(22u)
#define HOBOT_ION_TEST_IMPORT_BUFFER_WITH_SHAREID			(23u)
#define HOBOT_ION_TEST_IMPORT_BUFFER_WITH_SHAREID_LOOP			(24u)
#define HOBOT_ION_TEST_GET_ALL_HEAP_RANGE					(25u)
#define HOBOT_ION_TEST_GET_ALL_HEAP_RANGE_LOOP				(26u)


//performance test
#define HOBOT_ION_PERFORMANCE_TEST		(1u)

//stability test
#define STABILITY_TEST_TIME			(60UL * 60UL * 1000000000UL)
#define HOBOT_ION_STABILITY_TEST		(2u)
#define HOBOT_ION_STABILITY_TEST_ALL		(0u)
#define HOBOT_ION_LONG_TIME_TEST		(1u)

//stress test
#define HOBOT_ION_STRESS_TEST			(3u)

//function test
#define HOBOT_ION_FUNCTION_TEST			(4u)
#define HOBOT_ION_TASK_SEQUENCE_TEST		(1u)

#define HOBOT_ION_RANGE_TEST			(5u)

#define ION_MODULE_TYPE_BPU        0x1		/**< the module type of BPU */

#define ION_MEM_TYPE_BIT_SHIFT     16		/**< the shift bit of the ion memory type.*/
#define ION_MEM_TYPE_MASK          0xFFF	/**< the ion memory type mask.*/

#define ION_MODULE_TYPE_INTERNAL   0x0		/**< the internal module type.*/
#define ION_MODULE_TYPE_BIT_SHIFT  28	/**< the shift bits of ion module type.*/

/**
 * @enum ion_mem_type
 * @brief Define the ion memory type.
 * @NO{S21E04C01U}
 */
enum ion_mem_type {
	ION_MEM_TYPE_PYRAMID = 0x7,		/**< pryamid ion memory type.*/
	ION_MEM_TYPE_ISP = 0xB,			/**< isp ion memory type.*/
	ION_MEM_TYPE_GDC_OUT,			/**< gdc out ion memory type.*/
	ION_MEM_TYPE_DISPLAY,			/**< display ion memory type.*/
	ION_MEM_TYPE_GDC,				/**< gdc ion memory type.*/
	ION_MEM_TYPE_BPU = 0x11,		/**< bpu ion memory type.*/
	ION_MEM_TYPE_VIDEO_CODEC = 0x13,/**< video codec ion memory type.*/
	ION_MEM_TYPE_CIM = 0x19,		/**< cim ion memory type.*/
	ION_MEM_TYPE_STITCH = 0x1C,		/**< sticth ion memory type.*/
	ION_MEM_TYPE_OPTICAL_FLOW,		/**< optical flow ion memory type.*/
	ION_MEM_TYPE_JPEG_CODEC,		/**< jpeg codec ion memory type.*/
	ION_MEM_TYPE_VDSP,				/**< vdsp ion memory type.*/
	ION_MEM_TYPE_IPC,				/**< ipc ion memory type.*/
	ION_MEM_TYPE_PCIE,				/**< pcie ion memory type.*/
	ION_MEM_TYPE_YNR,				/**< ynr ion memory type.*/
	ION_MEM_TYPE_OTHER,				/**< other ion memory type.*/
};

static int test_open(struct inode* inode, struct file* file)
{
	pr_info("ion_test_dev opened\n");
	return 0;
}

static int test_release(struct inode* inode, struct file* file)
{
	pr_info("ion_test_dev closed\n");
	return 0;
}

static ssize_t test_read(struct file* file, char* buffer, size_t length, loff_t* offset)
{
	pr_info("ion_test_dev read\n");
	return 0;
}

static ssize_t test_write(struct file* file, const char* buffer, size_t length, loff_t* offset)
{
	pr_info("ion_test_dev write\n");
	return length;
}

static struct file_operations ion_test_ops = {
	.open = test_open,
	.release = test_release,
	.read = test_read,
	.write = test_write,
};

static void hobot_ion_resource_free(void)
{
	if (!res) {
		pr_err("ion_test: the resoure struct is NULL\n");
		return;
	}
	if (!IS_ERR_OR_NULL(res->client1)) {
		ion_client_destroy(res->client1);
		res->client1 = NULL;
	}
	if (!IS_ERR_OR_NULL(res->client2)) {
		ion_client_destroy(res->client2);
		res->client2 = NULL;
	}
	if (res->fd != 0) {
		close_fd(res->fd);
	}

	if (res->fd2 != 0) {
		close_fd(res->fd2);
	}

	if (res->heap_range != NULL) {
		kfree(res->heap_range);
	}

	res->client1 = NULL;
	res->client2 = NULL;
	res->heap_range = NULL;
	res->fd = 0;
	res->fd2 = 0;
}

#define HOBOT_ION_TEST_EQUAL(test_data, target_data)	\
	if ((uint64_t)test_data != (uint64_t)target_data) \
	{\
		pr_info("%s(%d)equal test failed, test_data: %llx, traget_data: %llx\n", __func__, __LINE__,\
		(uint64_t)test_data, (uint64_t)target_data);\
		return -EFAULT;\
	}

#define HOBOT_ION_TEST_DIFF(test_data, target_data)	\
	if ((uint64_t)test_data == (uint64_t)target_data) \
	{\
		pr_info("%s(%d)diff test failed, test_data: %llx, traget_data: %llx\n", __func__, __LINE__,\
		(uint64_t)test_data, (uint64_t)target_data);\
		return -EFAULT;\
	}

#define HOBOT_ION_TEST_CORRECT_PTR(test_ptr)\
	if (IS_ERR_OR_NULL((void *)test_ptr)) \
	{\
		pr_info("%s(%d)correct ptr test failed\n", __func__, __LINE__);\
		return -EFAULT;\
	}

#define HOBOT_ION_TEST_ERR_PTR(test_ptr)\
	if (!IS_ERR_OR_NULL((void *)test_ptr)) \
	{\
		pr_info("%s(%d)err ptr test failed\n", __func__, __LINE__);\
		return -EFAULT;\
	}

static int32_t hobot_ion_client_create_test(void)
{
	int32_t ret = 0;
	struct ion_client *client = NULL, *client2 = NULL;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_client_create_test**********\n");

	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalidate parameter
	HOBOT_ION_TEST_ERR_PTR((void *)ion_client_create(NULL, NULL));
	HOBOT_ION_TEST_ERR_PTR((void *)ion_client_create(hb_ion_dev, NULL));
	HOBOT_ION_TEST_ERR_PTR((void *)ion_client_create(NULL, "vion"));

	//test2: normal process
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);

	//test3: double create
	client2 = ion_client_create(hb_ion_dev, "vion");
	res->client2 = client2;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client2);
	ion_client_destroy(client);
	ion_client_destroy(client2);
	client = NULL;
	client2 = NULL;
	res->client1 = client;
	res->client2 = client2;

	//test4
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_client_create_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_client_create_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	for (j = 0; j < loop_num; j++) {
		client = ion_client_create(hb_ion_dev, "vion");
		res->client1 = client;
		HOBOT_ION_TEST_CORRECT_PTR((void *)client);
		ion_client_destroy(client);
		res->client1 = NULL;
		//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	}
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_client_destroy_test(void)
{
	int32_t ret = 0;
	struct ion_client *client;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_client_destroy_test**********\n");

	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	ion_client_destroy(NULL);

	//test2: create process
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	ion_client_destroy(client);
	client = NULL;
	res->client1 = NULL;

	//test3: restart test
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	ion_client_destroy(client);
	client = NULL;
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_client_destroy_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_client_destroy_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	for (j = 0; j < loop_num; j++) {
		client = ion_client_create(hb_ion_dev, "vion");
		res->client1 = client;
		HOBOT_ION_TEST_CORRECT_PTR((void *)client);
		ion_client_destroy(client);
		res->client1 = NULL;
		//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	}
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_mem_alloc_test(void)
{
	int32_t ret = 0;
	struct ion_handle *handle1;
	int32_t i;
	struct ion_client *client;
	size_t size = 0, align = 0, len = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT), data_type = 0;
	phys_addr_t paddr;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_alloc_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	HOBOT_ION_TEST_ERR_PTR((void *)ion_alloc(NULL, size, align, 0, flags));
	client  = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_ERR_PTR((void *)ion_alloc(client, size, align, 0, flags));

	//test2: size test
	size = 64 * 1024;	//64K
	handle1 = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	size = 64 * 1024 + 1;
	handle1 = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_DIFF(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	size = 64 * 1024 - 1;
	handle1 = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_DIFF(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	size = 128 * 1024;
	handle1 = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	/* size = 5 * 1024 * 1024;//J5 L2SRAM heap size
	flags = 0x20 << 16;
	handle1 = ion_alloc(client, size, align, ION_HEAP_TYPE_CUSTOM_MASK, flags);
	HOBOT_ION_TEST_ERR_PTR((void *)handle1); */
	//msleep(100000);

	//test3: heap id mask
	size = 64 * 1024;

	handle1 = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	handle1 = ion_alloc(client, size, align, ION_HEAP_TYPE_DMA_MASK, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	handle1 = ion_alloc(client, size, align, ION_HEAP_TYPE_CUSTOM_MASK, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	handle1 = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	handle1 = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	//test4: flags test
	for (i = 0; i < HOBOT_ION_TEST_NUM; i++) {
		flags = data_type << 16;
		handle1 = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
		ret = ion_phys(client, handle1->id, &paddr, &len);
		HOBOT_ION_TEST_DIFF(paddr, 0);
		HOBOT_ION_TEST_EQUAL(len, size);
		ion_free(client, handle1);
	}

	flags = ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC;
	handle1 = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);

	flags = ION_FLAG_INITIALIZED;
	handle1 = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);

	flags = ION_FLAG_UNINITIALIZED;
	handle1 = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);

	//test5: client destory test
	ion_client_destroy(client);
	res->client1 = NULL;
	//flags = 0;
	//HOBOT_ION_TEST_ERR_PTR(ion_alloc(client, size, align, 0, flags));

	//test6: client recreate
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	handle1 = ion_alloc(client, size, align, ION_HEAP_TYPE_DMA_MASK, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	handle1 = ion_alloc(client, size, align, ION_HEAP_TYPE_CUSTOM_MASK, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	handle1 = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	handle1 = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
	ret = ion_phys(client, handle1->id, &paddr, &len);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle1);
	handle1 = NULL;

	for (i = 0; i < HOBOT_ION_TEST_NUM; i++) {
		flags = data_type << 16;
		handle1 = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
		ret = ion_phys(client, handle1->id, &paddr, &len);
		HOBOT_ION_TEST_DIFF(paddr, 0);
		HOBOT_ION_TEST_EQUAL(len, size);
		ion_free(client, handle1);
	}

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_mem_alloc_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_handle *handle1;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_alloc_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	for (j = 0; j < loop_num; j++) {
		handle1 = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
		ion_free(client, handle1);
		//HOBOT_ION_TEST_ERR_PTR((void *)handle1);
	}
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_mem_free_test(void)
{
	int32_t ret = 0;
	struct ion_client *client1, *client2;
	struct ion_handle *handle1, *handle2;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_free_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	ion_free(NULL, NULL);
	client1 = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client1;
	ion_free(client1, NULL);
	client2 = ion_client_create(hb_ion_dev, "vion");
	res->client2 = client2;
	handle1 = ion_alloc(client1, size, align, 0, flags);
	handle2 = ion_alloc(client2, size, align, 0, flags);
	//ion_free(client1, handle2);

	//test2: create process
	ion_free(client1, handle1);
	ion_free(client2, handle2);

	//test3: double free
	//ion_free(client1, handle1);

	//test4: free after client destory
	ion_client_destroy(client1);
	ion_client_destroy(client2);
	res->client1 = NULL;
	res->client2 = NULL;
	//ion_free(client1, handle1);

	//test5:client recreate
	client1 = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client1;
	handle1 = ion_alloc(client1, size, align, 0, flags);
	ion_free(client1, handle1);
	ion_client_destroy(client1);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_mem_free_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_handle *handle1;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_free_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	for (j = 0; j < loop_num; j++) {
		handle1 = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
		ion_free(client, handle1);
		//HOBOT_ION_TEST_ERR_PTR((void *)handle1);
	}
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_get_phy_test(void)
{
	int32_t ret = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 64 * 1024, align = 0, len = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	int32_t handle_id = 0;
	phys_addr_t paddr;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_get_phy_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	HOBOT_ION_TEST_DIFF(ion_phys(NULL, 0, NULL, NULL), 0);
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_DIFF(ion_phys(client, 0, NULL, NULL), 0);
	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_DIFF(ion_phys(client, handle->id, NULL, NULL), 0);
	HOBOT_ION_TEST_DIFF(ion_phys(client, handle->id, &paddr, NULL), 0);
	HOBOT_ION_TEST_DIFF(ion_phys(client, handle->id, NULL, &len), 0);
	HOBOT_ION_TEST_DIFF(ion_phys(client, 0, &paddr, &len), 0);
	HOBOT_ION_TEST_DIFF(ion_phys(NULL, handle->id, &paddr, &len), 0);

	//test2: client and handle not correspond
	/* client2 = ion_client_create(hb_ion_dev, "vion");
	res->client2 = client2;
	handle2 = ion_alloc(client2, size, align, 0, flags);
	pr_info("handle1 id %d, handle2 id %d\n", handle->id, handle2->id);
	HOBOT_ION_TEST_DIFF(ion_phys(client2, handle->id, &paddr, &len), 0);//todo
	ion_free(client2, handle2);
	ion_client_destroy(client2);
	res->client2 = NULL; */

	//test2: create process
	HOBOT_ION_TEST_EQUAL(ion_phys(client, handle->id, &paddr, &len), 0);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);

	//test3: test after free
	handle_id = handle->id;
	ion_free(client, handle);
	HOBOT_ION_TEST_DIFF(ion_phys(client, handle_id, &paddr, &len), 0);

	//test4: test after destroy
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_DIFF(ion_phys(NULL, handle_id, &paddr, &len), 0);

	//test5: client recreate test
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_EQUAL(ion_phys(client, handle->id, &paddr, &len), 0);
	HOBOT_ION_TEST_DIFF(paddr, 0);
	HOBOT_ION_TEST_EQUAL(len, size);
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_get_phy_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	size_t size = 64 * 1024, align = 0, len = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_handle *handle;
	phys_addr_t paddr;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_get_phy_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	for (j = 0; j < loop_num; j++) {
		handle = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle);
		HOBOT_ION_TEST_EQUAL(ion_phys(client, handle->id, &paddr, &len), 0);
		HOBOT_ION_TEST_DIFF(paddr, 0);
		HOBOT_ION_TEST_EQUAL(len, size);
		ion_free(client, handle);
		//HOBOT_ION_TEST_ERR_PTR((void *)handle);
	}
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_mem_kmap_test(void)
{
	int32_t ret = 0;
	struct ion_client *client, *client2;
	struct ion_handle *handle, *handle2;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	void *vaddr1, *vaddr2;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_kmap_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	HOBOT_ION_TEST_ERR_PTR(ion_map_kernel(NULL, NULL));
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_ERR_PTR(ion_map_kernel(client, NULL));
	handle = ion_alloc(client, size, align, 0, flags);
	HOBOT_ION_TEST_ERR_PTR(ion_map_kernel(NULL, handle));

	//test2: client and handle not correspond
	client2 = ion_client_create(hb_ion_dev, "vion");
	res->client2 = client2;
	handle2 = ion_alloc(client2, size, align, 0, flags);
	HOBOT_ION_TEST_ERR_PTR(ion_map_kernel(client, handle2));
	ion_free(client2, handle2);
	ion_client_destroy(client2);
	res->client2 = NULL;

	//test2: correct process
	vaddr1 = ion_map_kernel(client, handle);
	HOBOT_ION_TEST_CORRECT_PTR(vaddr1);

	//test3: double map test
	vaddr2 = ion_map_kernel(client, handle);
	HOBOT_ION_TEST_CORRECT_PTR(vaddr2);
	HOBOT_ION_TEST_EQUAL((uint64_t)vaddr1, (uint64_t)vaddr2);
	ion_unmap_kernel(client, handle);
	ion_unmap_kernel(client, handle);

	//test4: test after free
	ion_free(client, handle);
	//HOBOT_ION_TEST_ERR_PTR(ion_map_kernel(client, handle));	//due to kasan

	//test5: test after destroy client
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(ion_map_kernel(client, handle));	//fail due to kasan

	//test6: client recreate test
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	vaddr1 = ion_map_kernel(client, handle);
	HOBOT_ION_TEST_CORRECT_PTR(vaddr1);
	ion_unmap_kernel(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_mem_kmap_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_handle *handle;
	void *vaddr;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_kmap_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	for (j = 0; j < loop_num; j++) {
		handle = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle);
		vaddr = ion_map_kernel(client, handle);
		HOBOT_ION_TEST_CORRECT_PTR(vaddr);
		HOBOT_ION_TEST_DIFF((uint64_t)vaddr, 0);
		ion_unmap_kernel(client, handle);
		ion_free(client, handle);
		//HOBOT_ION_TEST_ERR_PTR((void *)handle);
	}
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_mem_kunmap_test(void)
{
	int32_t ret = 0;
	struct ion_client *client1, *client2;
	struct ion_handle *handle1, *handle2;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	void *vaddr1, *vaddr2;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_kunmap_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid paramter
	ion_unmap_kernel(NULL, NULL);
	client1 = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client1;
	ion_unmap_kernel(client1, NULL);
	handle1 = ion_alloc(client1, size, align, 0, flags);
	ion_unmap_kernel(NULL, handle1);

	//test2: unmap before map test
	//ion_unmap_kernel(client1, handle1);

	//test3: client and handle not correspond
	client2 = ion_client_create(hb_ion_dev, "vion");
	res->client2 = client2;
	handle2 = ion_alloc(client2, size, align, 0, flags);
	vaddr1 = ion_map_kernel(client1, handle1);
	vaddr2 = ion_map_kernel(client2, handle2);
	ion_unmap_kernel(client1, handle2);

	//test4: correct process
	ion_unmap_kernel(client1, handle1);

	//test5: double unmap test
	//ion_unmap_kernel(client1, handle1);

	//test6: test after free
	ion_free(client1, handle1);
	ion_free(client2, handle2);
	//ion_unmap_kernel(client1, handle1);

	//test7: test after deatroy
	ion_client_destroy(client1);
	ion_client_destroy(client2);
	res->client1 = NULL;
	res->client2 = NULL;
	//ion_unmap_kernel(client1, handle1);

	//test8: client recreate test
	client1 = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client1;
	handle1 = ion_alloc(client1, size, align, 0, flags);
	vaddr1 = ion_map_kernel(client1, handle1);
	ion_unmap_kernel(client1, handle1);
	ion_free(client1, handle1);
	ion_client_destroy(client1);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_mem_kunmap_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_handle *handle;
	void *vaddr;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_kunmap_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	for (j = 0; j < loop_num; j++) {
		handle = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle);
		vaddr = ion_map_kernel(client, handle);
		HOBOT_ION_TEST_CORRECT_PTR(vaddr);
		HOBOT_ION_TEST_DIFF((uint64_t)vaddr, 0);
		ion_unmap_kernel(client, handle);
		ion_free(client, handle);
		//HOBOT_ION_TEST_ERR_PTR((void *)handle);
	}
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_import_buffer_test(void)
{
	int32_t ret = 0;
	struct ion_client *client;
	struct ion_handle *handle, *handle_import1, *handle_import2;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	int32_t fd;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_import_buffer_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf(NULL, -1));
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf(client, -1));

	//test2: correct process
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	handle_import1 = ion_import_dma_buf(client, fd);
	HOBOT_ION_TEST_CORRECT_PTR(handle_import1);

	//test3: double import
	handle_import2 = ion_import_dma_buf(client, fd);
	HOBOT_ION_TEST_CORRECT_PTR(handle_import2);
	HOBOT_ION_TEST_EQUAL((uint64_t)handle_import1, (uint64_t)handle_import2);

	ion_free(client, handle_import2);
	ion_free(client, handle_import1);
	close_fd(fd);
	ion_free(client, handle);

	//test4: import after free test
	HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf(client, fd));

	//test5: import after client destroy
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf(client, fd));

	//test6: client recreate test
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	fd = ion_share_dma_buf_fd(client, handle);
	handle_import1 = ion_import_dma_buf(client, fd);
	HOBOT_ION_TEST_CORRECT_PTR(handle_import1);
	ion_free(client, handle_import1);
	close_fd(fd);
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_import_buffer_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_handle *handle, *handle_import1;
	int32_t fd;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_import_buffer_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	for (j = 0; j < loop_num; j++) {
		handle = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle);
		fd = ion_share_dma_buf_fd(client, handle);
		handle_import1 = ion_import_dma_buf(client, fd);
		HOBOT_ION_TEST_CORRECT_PTR(handle_import1);
		ion_free(client, handle_import1);
		close_fd(fd);
		ion_free(client, handle);
		//HOBOT_ION_TEST_ERR_PTR((void *)handle);
	}
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_check_heap_test(void)
{
	int32_t ret = 0;
	struct ion_client *client;
	struct ion_handle *handle;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	phys_addr_t paddr;
	//size_t size1 = 5 * 1024 * 1024;	//5M
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_check_heap_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	HOBOT_ION_TEST_DIFF(ion_check_in_heap_carveout(0, 0), 0);
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	ret = ion_phys(client, handle->id, &paddr, &size);
	//HOBOT_ION_TEST_DIFF(ion_check_in_heap_carveout(paddr - 1, 0), 0);
	HOBOT_ION_TEST_DIFF(ion_check_in_heap_carveout(0, size), 0);

	//test2: correct process
	HOBOT_ION_TEST_EQUAL(ion_check_in_heap_carveout(paddr, size), 0);
	ion_free(client, handle);

	//test3: for all heap
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_DMA_MASK, flags);
	ret = ion_phys(client, handle->id, &paddr, &size);
	HOBOT_ION_TEST_EQUAL(ion_check_in_heap_carveout(paddr, size), 0);
	ion_free(client, handle);

	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CUSTOM_MASK, flags);
	ret = ion_phys(client, handle->id, &paddr, &size);
	HOBOT_ION_TEST_EQUAL(ion_check_in_heap_carveout(paddr, size), 0);
	ion_free(client, handle);

	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);
	ret = ion_phys(client, handle->id, &paddr, &size);
	HOBOT_ION_TEST_EQUAL(ion_check_in_heap_carveout(paddr, size), 0);
	ion_free(client, handle);

	handle = ion_alloc(client, size, align, ION_HEAP_CARVEOUT_MASK, flags);
	ret = ion_phys(client, handle->id, &paddr, &size);
	HOBOT_ION_TEST_EQUAL(ion_check_in_heap_carveout(paddr, size), 0);
	ion_free(client, handle);

	//test4: over size test
	/* handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CUSTOM_MASK, flags);
	ret = ion_phys(client, handle->id, &paddr, &size);
	HOBOT_ION_TEST_DIFF(ion_check_in_heap_carveout(paddr, size1), 0);
	ion_free(client, handle); */

	ion_client_destroy(client);
	res->client1 = NULL;

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_check_heap_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_handle *handle;
	phys_addr_t paddr;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_check_heap_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	for (j = 0; j < loop_num; j++) {
		handle = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle);
		HOBOT_ION_TEST_EQUAL(ion_phys(client, handle->id, &paddr, &size), 0);
		HOBOT_ION_TEST_EQUAL(ion_check_in_heap_carveout(paddr, size), 0);
		ion_free(client, handle);
		//HOBOT_ION_TEST_ERR_PTR((void *)handle);
	}
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_flag_transfer_test(void)
{
	int32_t ret = 0;
	int64_t flags, pool_flag = 0, prot = 0;
	uint32_t ion_flag = 0;
	int64_t tar_flags = 0;

	pr_info("**********TEST CASE: hobot_ion_flag_transfer_test**********\n");

	//test1: ion_flag test
	ion_flag = ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_CACHED);

	ion_flag = 0;
	ion_flag = ION_FLAG_INITIALIZED;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_MAP_INITIALIZED);

	ion_flag = 0;
	ion_flag = ION_FLAG_UNINITIALIZED;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_MAP_UNINITIALIZED);

	ion_flag = (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC) | ION_FLAG_INITIALIZED;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, (HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED));

	ion_flag = 0;
	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_CIM << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_CIM);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_PYRAMID << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_PYRAMID);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_GDC_OUT << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_GDC_OUT);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_GDC << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_GDC);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_STITCH << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_STITCH);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_OPTICAL_FLOW << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_OPTICAL_FLOW);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_BPU << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_BPU);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_ISP << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_ISP);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_DISPLAY << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_DISPLAY);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_VIDEO_CODEC << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_VIDEO_CODEC);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_JPEG_CODEC << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_JPEG_CODEC);

	ion_flag &= (~(ION_MEM_TYPE_MASK << ION_MEM_TYPE_BIT_SHIFT));
	ion_flag |= (ION_MEM_TYPE_VDSP << ION_MEM_TYPE_BIT_SHIFT);
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, HB_MEM_USAGE_HW_VDSP);

	//test2: heap_id_mask test
	ion_flag = (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC) | ION_FLAG_INITIALIZED;

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_PRIV_HEAP_DMA;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
	flags = ion_flag_to_hbmem_flag(ion_flag, ION_HEAP_CARVEOUT_MASK, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_PRIV_HEAP_DMA;
	flags = ion_flag_to_hbmem_flag(ion_flag, ION_HEAP_TYPE_DMA_MASK, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_PRIV_HEAP_SRAM;
	flags = ion_flag_to_hbmem_flag(ion_flag, ION_HEAP_TYPE_CUSTOM_MASK, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
	flags = ion_flag_to_hbmem_flag(ion_flag, ION_HEAP_TYPE_CMA_RESERVED_MASK, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
	flags = ion_flag_to_hbmem_flag(ion_flag, ION_HEAP_TYPE_SRAM_LIMIT_MASK, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
	flags = ion_flag_to_hbmem_flag(ion_flag, ION_HEAP_TYPE_INLINE_ECC_MASK, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	//test3: pool_flag test
	pool_flag = 1;
	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_MEM_POOL;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	pool_flag = 0;
	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	//test4: prot test
	ion_flag = (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC) | ION_FLAG_INITIALIZED;

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_CPU_READ_NEVER;
	prot = PROT_NONE;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_CPU_READ_OFTEN;
	prot = PROT_READ;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= HB_MEM_USAGE_CPU_WRITE_OFTEN;
	prot = PROT_WRITE;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
	tar_flags |= (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN);
	prot = PROT_READ | PROT_WRITE;
	flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, prot);
	HOBOT_ION_TEST_EQUAL(flags, tar_flags);

	pr_info("***************TEST PASSED***************\n");

	return ret;
} 

static int32_t hobot_hbmem_flag_transfer_test(void)
{
	int32_t ret = 0;
	int64_t flags;
	uint32_t tar_ion_flag = 0;
	uint32_t ion_flag = 0;
	int32_t port = 0;
	uint32_t heap_id_mask = 0;

	pr_info("**********TEST CASE: hobot_hbmem_flag_transfer_test**********\n");

	tar_ion_flag |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);

	//read/write flag
	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, PROT_NONE);
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, PROT_READ);
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = HB_MEM_USAGE_CPU_WRITE_NEVER;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, PROT_NONE);
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, PROT_WRITE);
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	//heap id
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_PRIV_HEAP_DMA;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_CARVEOUT_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_CUSTOM_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);
	
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_CMA_RESERVED_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_SRAM_LIMIT_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_INLINE_ECC_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	//hw flag
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_CIM;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_CIM << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_PYRAMID;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_PYRAMID << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_GDC;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_GDC << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_STITCH;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_STITCH << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);
	
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_OPTICAL_FLOW;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_OPTICAL_FLOW << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);
	
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_BPU;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_BPU << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_BPU << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_ISP;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_ISP << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_DISPLAY;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_DISPLAY << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_VIDEO_CODEC;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_VIDEO_CODEC << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_JPEG_CODEC;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_JPEG_CODEC << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_VDSP;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_VDSP << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_HW_GDC_OUT;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_GDC_OUT << ION_MEM_TYPE_BIT_SHIFT);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	//initialized flag
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	tar_ion_flag |= ION_FLAG_INITIALIZED;
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_MAP_INITIALIZED;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	tar_ion_flag |= ION_FLAG_UNINITIALIZED;
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_MAP_UNINITIALIZED;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	tar_ion_flag |= ION_FLAG_INITIALIZED;
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) |
		(HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_MAP_UNINITIALIZED);
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	//cache flag
	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN);
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	tar_ion_flag |= (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC);
	flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_CACHED;
	ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &port);
	HOBOT_ION_TEST_EQUAL(port, (PROT_READ | PROT_WRITE));
	HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
	HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_hbmem_flag_transfer_test_loop(void)
{
	int32_t ret = 0;
	int64_t flags, tar_flags = 0;
	uint32_t tar_ion_flag = 0;
	uint32_t ion_flag = 0;
	int64_t in_port = 0, pool_flag = 0;
	int32_t out_port = 0;
	uint32_t heap_id_mask = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;

	pr_info("**********TEST CASE: hobot_hbmem_flag_transfer_test_loop**********\n");
	for (j = 0; j < loop_num; j++) {
		tar_ion_flag = (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC) | ION_FLAG_INITIALIZED;
		in_port = PROT_READ | PROT_WRITE;
		flags = ion_flag_to_hbmem_flag(tar_ion_flag, 0, pool_flag, in_port);
		tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
		tar_flags |= (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN);
		HOBOT_ION_TEST_EQUAL(flags, tar_flags);

		tar_ion_flag |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
		ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &out_port);
		HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
		HOBOT_ION_TEST_EQUAL(out_port, in_port);
		HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);
	}
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_flag_transfer_test_loop(void)
{
	int32_t ret = 0;
	int64_t flags, tar_flags = 0;
	uint32_t tar_ion_flag = 0;
	uint32_t ion_flag = 0;
	int64_t pool_flag = 0;
	int32_t out_port = 0;
	uint32_t heap_id_mask = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;

	pr_info("**********TEST CASE: hobot_ion_flag_transfer_test_loop**********\n");
	for (j = 0; j < loop_num; j++) {
		flags = (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN) | HB_MEM_USAGE_CACHED;
		flags |= HB_MEM_USAGE_MAP_INITIALIZED;
		tar_ion_flag = ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
		tar_ion_flag |= (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC);
		tar_ion_flag |= ION_FLAG_INITIALIZED;
		ion_flag = hbmem_flag_to_ion_flag(flags, &heap_id_mask, &out_port);
		HOBOT_ION_TEST_EQUAL(heap_id_mask, ION_HEAP_TYPE_DMA_MASK);
		HOBOT_ION_TEST_EQUAL(out_port, (PROT_READ | PROT_WRITE));
		HOBOT_ION_TEST_EQUAL(ion_flag, tar_ion_flag);

		flags = ion_flag_to_hbmem_flag(ion_flag, 0, pool_flag, out_port);
		tar_flags = HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
		tar_flags |= (HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN);
		HOBOT_ION_TEST_EQUAL(flags, tar_flags);
	}
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_import_buffer_with_shareid_test(void)
{
	int32_t ret = 0;
	struct ion_client *client;
	struct ion_handle *handle, *handle_import1, *handle_import2;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	int32_t share_id;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_import_buffer_with_shareid_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf_with_shareid(NULL, -1));
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf_with_shareid(client, -1));
	HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf_with_shareid(client, 0));

	//test2: correct process
	handle = ion_alloc(client, size, align, 0, flags);
	share_id = handle->share_id;
	handle_import1 = ion_import_dma_buf_with_shareid(client, share_id);
	HOBOT_ION_TEST_CORRECT_PTR(handle_import1);

	//test3: double import
	handle_import2 = ion_import_dma_buf_with_shareid(client, share_id);
	HOBOT_ION_TEST_CORRECT_PTR(handle_import2);
	HOBOT_ION_TEST_EQUAL((uint64_t)handle_import1, (uint64_t)handle_import2);

	ion_free(client, handle_import2);
	ion_free(client, handle_import1);
	ion_free(client, handle);

	//test4: import after free test
	HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf_with_shareid(client, share_id));

	//test5: import after client destroy
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(ion_import_dma_buf_with_shareid(client, share_id)); //dur to kasan

	//test6: client recreate test
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	handle = ion_alloc(client, size, align, 0, flags);
	share_id = handle->share_id;
	handle_import1 = ion_import_dma_buf_with_shareid(client, share_id);
	HOBOT_ION_TEST_CORRECT_PTR(handle_import1);
	ion_free(client, handle_import1);
	ion_free(client, handle);
	ion_client_destroy(client);
	res->client1 = NULL;
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_import_buffer_with_shareid_test_loop(void)
{
	int32_t ret = 0;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM, j = 0;
	struct ion_client *client = NULL;
	size_t size = 64 * 1024, align = 0;
	uint32_t flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
	struct ion_handle *handle, *handle_import1;
	int32_t share_id;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_import_buffer_with_shareid_test_loop**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	client = ion_client_create(hb_ion_dev, "vion");
	res->client1 = client;
	HOBOT_ION_TEST_CORRECT_PTR((void *)client);
	for (j = 0; j < loop_num; j++) {
		handle = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle);
		share_id = handle->share_id;
		handle_import1 = ion_import_dma_buf_with_shareid(client, share_id);
		HOBOT_ION_TEST_CORRECT_PTR(handle_import1);
		ion_free(client, handle_import1);
		ion_free(client, handle);
		//HOBOT_ION_TEST_ERR_PTR((void *)handle);
	}
	ion_client_destroy(client);
	res->client1 = NULL;
	//HOBOT_ION_TEST_ERR_PTR(((void *)client));
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_test_get_all_heap_range(void)
{
	int32_t ret = 0, num = ION_HEAP_TYPE_MAX, i, j;
	phys_addr_t base, target_base;
	size_t size, target_size;

	pr_info("**********TEST CASE: hobot_ion_test_get_all_heap_range**********\n");
	res->heap_range = kzalloc(sizeof(struct ion_heap_range) * num, GFP_KERNEL);
	HOBOT_ION_TEST_CORRECT_PTR((void *)res->heap_range);

	HOBOT_ION_TEST_DIFF(ion_get_all_heaps_range(NULL, num), 0);

	HOBOT_ION_TEST_DIFF(ion_get_all_heaps_range(res->heap_range, 4), 0);

	HOBOT_ION_TEST_EQUAL(ion_get_all_heaps_range(res->heap_range, num), 0);

	for (i = 0; i < num; i++) {
		base = res->heap_range[i].base;
		size = res->heap_range[i].size;
		pr_info("base: 0x%llx, size:0x%lx\n", base, size);
		if ((base == 0ULL) || (size == 0ULL))
			continue;
		for (j = i + 1; j < num; j++) {
			target_base = res->heap_range[j].base;
			target_size = res->heap_range[j].size;
			if ((target_base == 0ULL) || (target_size == 0ULL))
				continue;

			if (((target_base >= base) + size) || ((target_base + target_size) <= (base)))
				continue;
			else {
				pr_err("invalud heap range, base:0x%llx, size:0x%lx; target_base: 0x%llx, target_size:0x%lx\n",
						base, size, target_base, target_size);
				return -EINVAL;
			}
		}
	}
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_test_get_all_heap_range_loop(void)
{
	int32_t ret = 0, num = ION_HEAP_TYPE_MAX, i, j, k;
	phys_addr_t base, target_base;
	size_t size, target_size;
	int32_t loop_num = HOBOT_ION_TEST_LOOP_NUM;

	pr_info("**********TEST CASE: hobot_ion_test_get_all_heap_range_loop**********\n");
	res->heap_range = kzalloc(sizeof(struct ion_heap_range) * num, GFP_KERNEL);
	HOBOT_ION_TEST_CORRECT_PTR((void *)res->heap_range);

	HOBOT_ION_TEST_EQUAL(ion_get_all_heaps_range(res->heap_range, num), 0);
	for (k = 0; k < loop_num; k++) {
		for (i = 0; i < num; i++) {
			base = res->heap_range[i].base;
			size = res->heap_range[i].size;
			if ((base == 0ULL) || (size == 0ULL))
				continue;
			for (j = i + 1; j < num; j++) {
				target_base = res->heap_range[j].base;
				target_size = res->heap_range[j].size;
				if ((target_base == 0ULL) || (target_size == 0ULL))
					continue;

				if (((target_base >= base) + size) || ((target_base + target_size) <= (base)))
					continue;
				else {
					pr_err("invalud heap range, base:0x%llx, size:0x%lx; target_base: 0x%llx, target_size:0x%lx\n",
						base, size, target_base, target_size);
					return -EINVAL;
				}
			}
		}
	}
	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_interface_all_test(void)
{
	int32_t ret = 0;

	ret = hobot_ion_client_create_test();
	hobot_ion_resource_free();
	ret = hobot_ion_client_destroy_test();
	hobot_ion_resource_free();
	ret = hobot_ion_mem_alloc_test();
	hobot_ion_resource_free();
	ret = hobot_ion_mem_free_test();
	hobot_ion_resource_free();
	ret = hobot_ion_get_phy_test();
	hobot_ion_resource_free();
	ret = hobot_ion_mem_kmap_test();
	hobot_ion_resource_free();
	ret = hobot_ion_mem_kunmap_test();
	hobot_ion_resource_free();
	ret = hobot_ion_import_buffer_test();
	hobot_ion_resource_free();
	ret = hobot_ion_check_heap_test();
	hobot_ion_resource_free();
	ret = hobot_ion_flag_transfer_test();
	hobot_ion_resource_free();
	ret = hobot_ion_client_create_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_client_destroy_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_mem_alloc_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_mem_free_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_get_phy_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_mem_kmap_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_mem_kunmap_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_import_buffer_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_check_heap_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_flag_transfer_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_import_buffer_with_shareid_test();
	hobot_ion_resource_free();
	ret = hobot_ion_import_buffer_with_shareid_test_loop();
	hobot_ion_resource_free();
	ret = hobot_ion_test_get_all_heap_range();
	hobot_ion_resource_free();
	ret = hobot_ion_test_get_all_heap_range_loop();
	hobot_ion_resource_free();

	return ret;
}

static int32_t hobot_ion_interface_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_ION_TEST_INTERFACE_ALL:
			ret = hobot_ion_interface_all_test();
			break;
		case HOBOT_ION_TEST_CLIENT_CREATE:
		//support create client test
			ret = hobot_ion_client_create_test();
			break;
		case HOBOT_ION_TEST_CLIENT_DESTROY:
		//support destroy client test
			ret = hobot_ion_client_destroy_test();
			break;
		case HOBOT_ION_TEST_MEM_ALLOC:
		//supoort alloc memory
			ret = hobot_ion_mem_alloc_test();
			break;
		case HOBOT_ION_TEST_MEM_FREE:
		//support free memory
			ret = hobot_ion_mem_free_test();
			break;
		case HOBOT_ION_TEST_GET_PHY:
		//supoort get physical address
			ret = hobot_ion_get_phy_test();
			break;
		case HOBOT_ION_TEST_MEM_KMAP:
		//support kernel map the memory
			ret = hobot_ion_mem_kmap_test();
			break;
		case HOBOT_ION_TEST_MEM_KUNMAP:
		//support kernel unmap the memory
			ret = hobot_ion_mem_kunmap_test();
			break;
		case HOBOT_ION_TEST_IMPORT_BUFFER:
			ret = hobot_ion_import_buffer_test();
			break;
		case HOBOT_ION_TEST_CHECK_HEAP:
			ret = hobot_ion_check_heap_test();
			break;
		case HOBOT_ION_TEST_ION_FLAG_TRANSFER:
			ret = hobot_ion_flag_transfer_test();
			break;
		case HOBOT_ION_TEST_HBMEM_FLAG_TRANSFER:
			ret = hobot_hbmem_flag_transfer_test();
			break;
		case HOBOT_ION_TEST_CLIENT_CREATE_LOOP:
		//support create client test
			ret = hobot_ion_client_create_test_loop();
			break;
		case HOBOT_ION_TEST_CLIENT_DESTROY_LOOP:
		//support destroy client test
			ret = hobot_ion_client_destroy_test_loop();
			break;
		case HOBOT_ION_TEST_MEM_ALLOC_LOOP:
		//supoort alloc memory
			ret = hobot_ion_mem_alloc_test_loop();
			break;
		case HOBOT_ION_TEST_MEM_FREE_LOOP:
		//support free memory
			ret = hobot_ion_mem_free_test_loop();
			break;
		case HOBOT_ION_TEST_GET_PHY_LOOP:
		//supoort get physical address
			ret = hobot_ion_get_phy_test_loop();
			break;
		case HOBOT_ION_TEST_MEM_KMAP_LOOP:
		//support kernel map the memory
			ret = hobot_ion_mem_kmap_test_loop();
			break;
		case HOBOT_ION_TEST_MEM_KUNMAP_LOOP:
		//support kernel unmap the memory
			ret = hobot_ion_mem_kunmap_test_loop();
			break;
		case HOBOT_ION_TEST_IMPORT_BUFFER_LOOP:
			ret = hobot_ion_import_buffer_test_loop();
			break;
		case HOBOT_ION_TEST_CHECK_HEAP_LOOP:
			ret = hobot_ion_check_heap_test_loop();
			break;
		case HOBOT_ION_TEST_ION_FLAG_TRANSFER_LOOP:
			ret = hobot_ion_flag_transfer_test_loop();
			break;
		case HOBOT_ION_TEST_HBMEM_FLAG_TRANSFER_LOOP:
			ret = hobot_hbmem_flag_transfer_test_loop();
			break;
		case HOBOT_ION_TEST_IMPORT_BUFFER_WITH_SHAREID:
			ret = hobot_ion_import_buffer_with_shareid_test();
			break;
		case HOBOT_ION_TEST_IMPORT_BUFFER_WITH_SHAREID_LOOP:
			ret = hobot_ion_import_buffer_with_shareid_test_loop();
			break;
		case HOBOT_ION_TEST_GET_ALL_HEAP_RANGE:
			ret = hobot_ion_test_get_all_heap_range();
			break;
		case HOBOT_ION_TEST_GET_ALL_HEAP_RANGE_LOOP:
			ret = hobot_ion_test_get_all_heap_range_loop();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}

	hobot_ion_resource_free();

	return ret;
}

static int32_t hobot_ion_performance_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		/* case HOBOT_ION_ALLOC_PERFORMANCE_TEST:

			break; */
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}
	hobot_ion_resource_free();

	return ret;
}

static int32_t hobot_ion_long_time_test(void)
{
	int32_t ret = 0;
	struct ion_handle *handle1;
	struct ion_client *client;
	size_t size = 0, align = 0, len = 0;
	uint32_t flags = 0;
	phys_addr_t paddr;
	struct timespec64 ts, te, t_delta;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	pr_info("**********TEST CASE: hobot_ion_mem_alloc_test**********\n");
	res->client1 = NULL;
	res->client2 = NULL;
	//test1: invalid parameter
	client  = ion_client_create(hb_ion_dev, "vion");

	size = 64 * 1024;	//4K
	ktime_get_ts64(&ts);
	ktime_get_ts64(&te);
	t_delta = timespec64_sub(te, ts);
	while ((uint64_t)t_delta.tv_sec < stabe_test_time) {
		handle1 = ion_alloc(client, size, align, 0, flags);
		HOBOT_ION_TEST_CORRECT_PTR((void *)handle1);
		ret = ion_phys(client, handle1->id, &paddr, &len);
		HOBOT_ION_TEST_DIFF(paddr, 0);
		HOBOT_ION_TEST_EQUAL(len, size);
		ion_free(client, handle1);
		ktime_get_ts64(&te);
		t_delta = timespec64_sub(te, ts);
		pr_debug("ion alloc/free done, time:%lld ns!!\n", timespec64_to_ns(&t_delta));
	}

	pr_info("***************TEST PASSED***************\n");

	return ret;
}

static int32_t hobot_ion_stability_test_all(void)
{
	int32_t ret = 0;

	ret = hobot_ion_long_time_test();
	hobot_ion_resource_free();

	return ret;
}

static int32_t hobot_ion_stability_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_ION_STABILITY_TEST_ALL:
			ret = hobot_ion_stability_test_all();
			break;
		case HOBOT_ION_LONG_TIME_TEST:
			ret = hobot_ion_long_time_test();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}
	hobot_ion_resource_free();

	return ret;
}

static int32_t hobot_ion_stress_test(uint32_t cmd)
{
	int32_t ret = 0;

	return ret;
}

static int32_t hobot_ion_task_sequence_test(void)
{
	int32_t ret = 0;
	struct ion_client *client;
	struct ion_handle *handle, *out_handle;
	size_t size = 4 * 1024, align = 0, len = 0;
	uint32_t flags = 0;
	int32_t fd;
	phys_addr_t paddr;
	void *vaddr;
	int64_t prot = 0;
	uint32_t ion_flag = 0;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();

	flags = (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC) | ION_FLAG_INITIALIZED;

	//1. create client
	client = ion_client_create(hb_ion_dev, "ion_test");

	//2. buffer alloc
	handle = ion_alloc(client, size, align, ION_HEAP_TYPE_CMA_RESERVED_MASK, flags);

	//3.physical address get
	ret = ion_phys(client, handle->id, &paddr, &len);

	//4. paddr check
	ret = ion_check_in_heap_carveout(paddr, len);

	//5. map kernel virtual address
	vaddr = ion_map_kernel(client, handle);

	//6. unmap kernel virtual addrss
	ion_unmap_kernel(client, handle);

	//7. import buffer from userspace
	fd = ion_share_dma_buf_fd(client, handle);
	out_handle= ion_import_dma_buf(client, fd);

	//8. transfer flag
	prot = PROT_READ | PROT_WRITE;
	ion_flag = (ION_FLAG_CACHED | ION_FLAG_CACHED_NEEDS_SYNC) | ION_FLAG_INITIALIZED;
	//flag = ion_flag_to_hbmem_flag(ion_flag, ION_HEAP_TYPE_CMA_RESERVED_MASK, pool_flag, prot);

	//9. free buffer
	ion_free(client, handle);

	//10. free import buffer
	ion_free(client, out_handle);

	//11. destroy client
	ion_client_destroy(client);

	return ret;
}

static int32_t hobot_ion_range_test(uint32_t cmd)
{
	int32_t ret = 0;

	return ret;
}

static int32_t hobot_ion_function_test(uint32_t cmd)
{
	int32_t ret = 0;

	switch(cmd) {
		case HOBOT_ION_TASK_SEQUENCE_TEST:
			ret = hobot_ion_task_sequence_test();
			break;
		default:
			pr_err("cmd %d not support!!\n", cmd);
			break;
	}
	hobot_ion_resource_free();

	return ret;
}

static ssize_t read_test(struct file *f, char __user *user_buf, size_t count, loff_t *ppos)
{
	char buf[] = {"THIS_IS_ION_TEST_DEBUGFS"};
	ssize_t ret = 0;

	ret = simple_read_from_buffer(user_buf, count, ppos, buf, sizeof(buf));

	return ret;
}

static ssize_t ion_test(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	struct ion_test_device *ion_dev = (struct ion_test_device *)container_of(file->private_data,
						struct ion_test_device, dev);
	struct device *dev;
	char buf[CMD_LEN] = {0};
	int32_t opt = 0, cmd = 0;
	int32_t ret = 0;
	uint64_t time = 0;

	pr_info("do ion test\n");

	if (ion_dev == NULL) {
		pr_err("Null val, ion_test arg!!\n");
		return -EINVAL;
	}

	dev = ion_dev->dev.this_device;
	if (dev == NULL) {
		pr_err("Null val, ion_testdev!!\n");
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
	ret = sscanf(buf, "%x %x %lld", &opt, &cmd, &time);
	if (!ret) {
		dev_err(dev, "%s parse user buf fail\n", __func__);
		return -EINVAL;
	}

	stabe_test_time = time;
	printk("the stabe test time is %lld\n", stabe_test_time);

	switch(opt) {
		case HOBOT_ION_INTERFACE_TEST:
			ret = hobot_ion_interface_test(cmd);
			break;
		case HOBOT_ION_PERFORMANCE_TEST:
			ret = hobot_ion_performance_test(cmd);
			break;
		case HOBOT_ION_STABILITY_TEST:
			ret = hobot_ion_stability_test(cmd);
			stabe_test_time = 60 * 60 *24;
			break;
		case HOBOT_ION_STRESS_TEST:
			ret = hobot_ion_stress_test(cmd);
			break;
		case HOBOT_ION_RANGE_TEST:
			ret = hobot_ion_range_test(cmd);
			break;
		case HOBOT_ION_FUNCTION_TEST:
			ret = hobot_ion_function_test(cmd);
			break;
		default:
			dev_err(dev, "cmd %s not support!!\n", buf);
			break;
	}

	if (ret) {
		dev_err(dev, "ion_test err, ret = %d\n", ret);
	}

	return count;
}

static const struct file_operations ion_debugfs_ops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = read_test,
	.write = ion_test,
	.llseek = default_llseek,
};

static int __init hobot_ion_test_init(void)
{
	struct ion_test_device *ion_dev = NULL;
	struct dentry *debug_file;
	int32_t ret = 0;

	pr_info("ion test: hobot ion test_driver: initializing\n");

	//init a ion test device
	ion_dev = kzalloc(sizeof(*ion_dev), GFP_KERNEL);
	if (!ion_dev) {
		pr_err("ion test: hobot ion test device alloc failed\n");
		return -ENOMEM;
	}

	ion_dev->dev.minor = MISC_DYNAMIC_MINOR;
	ion_dev->dev.name = "ion_test";
	ion_dev->dev.fops = &ion_test_ops;
	ion_dev->dev.parent = NULL;
	ret = misc_register(&ion_dev->dev);
	if (ret) {
		pr_err("ion test: failed to register misc device.\n");
		kfree(ion_dev);
		return ret;
	}

	//init a debugfs for test
	ion_dev->debug_root = debugfs_create_dir("ion_test", NULL);
	if (!ion_dev->debug_root) {
		pr_err("ion test: failed to create debugfs root directory.\n");
		kfree(ion_dev);
		return -ENODEV;
	}

	debug_file = debugfs_create_file("ion-test-0", 0664,
					ion_dev->debug_root, ion_dev,
					&ion_debugfs_ops);
	if (!debug_file) {
		char buf[256], *path;

		path = dentry_path_raw(ion_dev->debug_root, buf, 256);
		pr_err("ion test: Failed to create heap debugfs at %s all_heap_info\n", path);
		debugfs_remove_recursive(ion_dev->debug_root);
		kfree(ion_dev);
		return -ENODEV;
	}

	res = kzalloc(sizeof(struct ion_test_resource), GFP_KERNEL);
	if (!res) {
		pr_err("ion_test: failed to alloc resource\n");
		debugfs_remove_recursive(ion_dev->debug_root);
		kfree(ion_dev);
		return -ENOMEM;
	}
	res->client1 = NULL;
	res->client2 = NULL;
	res->heap_range = NULL;

	idev = ion_dev;
	pr_info("ion test: test_driver: initialized\n");
	return 0;
}

static void __exit hobot_ion_test_exit(void)
{
	kfree(res);
	res = NULL;
	misc_deregister(&idev->dev);
	debugfs_remove_recursive(idev->debug_root);
	kfree(idev);
	idev = NULL;
	pr_info("test_driver: exiting\n");
}

module_init(hobot_ion_test_init);
module_exit(hobot_ion_test_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("jiahui.zhang");
MODULE_DESCRIPTION("hobot ion test driver");
MODULE_VERSION("1.0");