#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
//#include <err.h>
#include <debugfs.h>
#include <sys/resource.h>

#include "osal.h"
#include "ion_client_log.h"
#include "libhb_smmu.h"
#include "ion_client.h"

#define DEV_NAME_LEN		32
struct hobot_smmu_data {
	uint32_t reg_base;
	int32_t sid;
	char smmu_name[DEV_NAME_LEN];
	char dev_name[DEV_NAME_LEN];
};

struct hobot_smmu_ctx {
	int32_t fd;
};

static struct hobot_smmu_ctx *g_smmu_ctx = NULL;
static pthread_mutex_t g_mem_mgr_mutex = PTHREAD_MUTEX_INITIALIZER;

//todo read from config file
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct hobot_smmu_data g_smmu_data[] = {
	/*camsys*/
	{.reg_base = 0x37430000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "cim0"},
	{.reg_base = 0x37440000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "isp"},
	{.reg_base = 0x37470000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "pym0"},
	{.reg_base = 0x37660000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "ynr1"},
	{.reg_base = 0x37630000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "cim1"},
	{.reg_base = 0x37640000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "isp_hw1"},
	{.reg_base = 0x37670000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "pym1"},
	{.reg_base = 0x37C30000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "cim4"},
	{.reg_base = 0x37C90000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "pym4"},
	{.reg_base = 0x37C50000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "videostitch"},
	{.reg_base = 0x37C80000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "gdc0"},
	{.reg_base = 0X37E70000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "display_subsystem"},
	{.reg_base = 0X37E80000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "display_subsystem"},
	/*bpusys*/
	{.reg_base = 0x28100000, .sid = -1, .smmu_name = "/dev/bpu_smmu", .dev_name = "bpu_hp0"},
	{.reg_base = 0x28108000, .sid = -1, .smmu_name = "/dev/bpu_smmu", .dev_name = "bpu0"},
	/*media bottom*/
	{.reg_base = 0x36020000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "vpu"},
	{.reg_base = 0x36030000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "jpu"},
	{.reg_base = 0x35010000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "vdsp0"},
	{.reg_base = 0x2A2E1000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "dmac0"},
	{.reg_base = 0x2A2F1000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "dmac1"},
};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
static struct hobot_smmu_data g_smmu_data[] = {
	/*camsys*/
	{.reg_base = 0x37430000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "cim0"},
	{.reg_base = 0x37440000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "isp"},
	{.reg_base = 0x37470000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "pym0"},
	{.reg_base = 0x37660000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "ynr1"},
	{.reg_base = 0x37630000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "cim1"},
	{.reg_base = 0x37640000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "isp_hw1"},
	{.reg_base = 0x37670000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "pym1"},
	{.reg_base = 0x37C30000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "cim4"},
	{.reg_base = 0x37C90000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "pym4"},
	{.reg_base = 0x37C50000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "videostitch"},
	{.reg_base = 0x37C80000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "gdc0"},
	{.reg_base = 0X37E70000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "display_subsystem"},
	{.reg_base = 0X37E80000, .sid = -1, .smmu_name = "/dev/cam_smmu", .dev_name = "display_subsystem"},
	/*media bottom*/
	{.reg_base = 0x36020000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "vpu"},
	{.reg_base = 0x36030000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "jpu"},
	{.reg_base = 0x22230000, .sid = -1, .smmu_name = "/dev/litemmu_vdsp_core", .dev_name = "vdsp0"},
	{.reg_base = 0x2A2E1000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "dmac0"},
	{.reg_base = 0x2A2F1000, .sid = -1, .smmu_name = "/dev/media_bottom_smmu", .dev_name = "dmac1"},
};
#endif

static int32_t smmu_attach_dev(int32_t fd, uint32_t reg_base, int32_t *sid)
{
	int32_t ret;

	struct smmu_attach_dev_data data = {
		.reg_base = reg_base,
	};

	MEMLOG(TRACE, "<%s:%d> ready to attach dev:0x%x!\n",
				__FUNCTION__, __LINE__, reg_base);

	ret = ioctl(fd, HOBOT_SMMU_DEV_ATTACH, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = -errno;
		MEMLOG(ERR, "<%s:%d> Fail to do HOBOT_SMMU_DEV_ATTACH(ret=%s)!\n",
			__FUNCTION__, __LINE__, strerror(errno));
	}
	*sid = data.sid;

	return ret;
}

static int32_t smmu_detach_dev(int32_t fd, int32_t sid)
{
	int32_t ret;

	struct smmu_detach_dev_data data = {
		.sid = sid,
	};

	ret = ioctl(fd, HOBOT_SMMU_DEV_DETACH, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = -errno;
		MEMLOG(ERR, "<%s:%d> Fail to do HOBOT_SMMU_DEV_DETACH, ret=%d(%s)!\n",
			__FUNCTION__, __LINE__, ret, strerror(errno));
	}

	return ret;
}

static int32_t smmu_map_pages(int32_t fd, int32_t sid, dma_addr_t phys_addr,
		uint64_t vaddr, size_t size, int32_t port)
{
	int32_t ret;

	struct smmu_map_pages_data data = {
		.sid = sid,
		.phys_addr = phys_addr,
		.vaddr = vaddr,
		.size = size,
		.port = port,
	};

	ret = ioctl(fd, HOBOT_SMMU_MAP_PAGES, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = -errno;
		MEMLOG(ERR, "<%s:%d> Fail to do HOBOT_SMMU_MAP_PAGES, ret=%d(%s)!\n",
			__FUNCTION__, __LINE__, ret, strerror(errno));
	}

	return ret;
}

static int32_t smmu_unmap_pages(int32_t fd, int32_t sid, uint64_t vaddr, size_t size)
{
	int32_t ret;

	struct smmu_unmap_pages_data data = {
		.sid = sid,
		.vaddr = vaddr,
		.size = size,
	};

	ret = ioctl(fd, HOBOT_SMMU_UNMAP_PAGES, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = -errno;
		MEMLOG(ERR, "<%s:%d> Fail to do HOBOT_SMMU_UNMAP_PAGES, ret=%d(%s)!\n",
			__FUNCTION__, __LINE__, ret, strerror(errno));
	}

	return ret;
}

static int32_t smmu_vaddr_to_pa(int32_t fd, int32_t sid, uint64_t vaddr, size_t size,
		dma_addr_t *phys_addr)
{
	int32_t ret;

	struct smmu_va_to_pa data = {
		.sid = sid,
		.vaddr = vaddr,
		.size = size,
	};

	ret = ioctl(fd, HOBOT_SMMU_IOVA_TO_PA, (void *)&data);/* PRQA S 4513 */
	if (ret < 0) {
		ret = -errno;
		MEMLOG(ERR, "<%s:%d> Fail to do HOBOT_SMMU_IOVA_TO_PA, ret=%d(%s)!\n",
			__FUNCTION__, __LINE__, ret, strerror(errno));
	}
	*phys_addr = data.phys_addr;

	return ret;
}

static int32_t hobot_smmu_open(uint32_t reg_base)
{
	int32_t fd = -1, i = 0;
	size_t array_size = 0;
	const char *smmu_dev_name = NULL;

	array_size = sizeof(g_smmu_data) / sizeof(g_smmu_data[0]);
	for (i = 0; (size_t)i < array_size; i++) {
		if (reg_base == g_smmu_data[i].reg_base) {
			smmu_dev_name = g_smmu_data[i].smmu_name;
			break;
		}
	}

	if (smmu_dev_name == NULL) {
		MEMLOG(ERR, "<%s:%d> Fail to find smmu device by reg base:0x%x!\n",
			__FUNCTION__, __LINE__, reg_base);
		return -EINVAL;
	}

	fd = open(smmu_dev_name, O_RDWR);
	if (fd < 0) {
		MEMLOG(ERR, "<%s:%d> Fail to open smmu device:%s (ret=%d)!\n",
			__FUNCTION__, __LINE__, smmu_dev_name, fd);
	}

	MEMLOG(TRACE, "<%s:%d> Success to open smmu device:%s (fd=%d)!\n",
				__FUNCTION__, __LINE__, smmu_dev_name, fd);

	return fd;
}

static void hobot_smmu_close(void)
{
	close(g_smmu_ctx->fd);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_smmu_attach_dev(uint32_t reg_base, int32_t *sid)
{
	int32_t ret = 0, fd = -1;

	MEMLOG(TRACE, "<%s:%d> ready to attach dev:0x%x!\n",
				__FUNCTION__, __LINE__, reg_base);

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if (g_smmu_ctx == NULL) {
		MEMLOG(ERR, "<%s:%d> smmu is not init!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}
	if (g_smmu_ctx->fd < 0) {
		fd = hobot_smmu_open(reg_base);
		if (fd < 0) {
			MEMLOG(ERR, "<%s:%d> Fail to open smmu device(ret=%d)!\n",
				__FUNCTION__, __LINE__, fd);
			(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

			return fd;
		}
		g_smmu_ctx->fd = fd;
	}
	ret = smmu_attach_dev(g_smmu_ctx->fd, reg_base, sid);
	if (ret != 0) {
		MEMLOG(ERR, "<%s:%d> Fail to attach dev (ret=%d)!\n",
			__FUNCTION__, __LINE__, ret);
	}
	MEMLOG(TRACE, "<%s:%d> attach dev:0x%xx done!\n",
				__FUNCTION__, __LINE__, reg_base);

	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_smmu_detach_dev(int32_t sid)
{
	int32_t ret = 0;

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if (g_smmu_ctx == NULL) {
		MEMLOG(ERR, "<%s:%d> smmu is not init!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}
	if (g_smmu_ctx->fd < 0) {
		MEMLOG(ERR, "<%s:%d> smmu device is not opened!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}

	ret = smmu_detach_dev(g_smmu_ctx->fd, sid);
	if (ret != 0) {
		MEMLOG(ERR, "<%s:%d> Fail to detach dev (ret=%d)!\n",
			__FUNCTION__, __LINE__, ret);
	}
	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	return ret;
}

int32_t hobot_smmu_map_pages(int32_t sid, uint64_t phys_addr,
		uint64_t vaddr, size_t size, int32_t port)
{
	int32_t ret = 0;

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if (g_smmu_ctx == NULL) {
		MEMLOG(ERR, "<%s:%d> smmu is not init!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}
	if (g_smmu_ctx->fd < 0) {
		MEMLOG(ERR, "<%s:%d> smmu device is not opened!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}

	ret = smmu_map_pages(g_smmu_ctx->fd, sid, phys_addr, vaddr, size, port);
	if (ret != 0) {
		MEMLOG(ERR, "<%s:%d> Fail to map pages (ret=%d)!\n",
			__FUNCTION__, __LINE__, ret);
	}
	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	return ret;
}

int32_t hobot_smmu_unmap_pages(int32_t sid, uint64_t vaddr, size_t size)
{
	int32_t ret = 0;

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if (g_smmu_ctx == NULL) {
		MEMLOG(ERR, "<%s:%d> smmu is not init!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}
	if (g_smmu_ctx->fd < 0) {
		MEMLOG(ERR, "<%s:%d> smmu device is not opened!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}

	ret = smmu_unmap_pages(g_smmu_ctx->fd, sid, vaddr, size);
	if (ret != 0) {
		MEMLOG(ERR, "<%s:%d> Fail to unmap pages (ret=%d)!\n",
			__FUNCTION__, __LINE__, ret);
	}
	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_smmu_vaddr_to_pa(int32_t sid, uint64_t vaddr, size_t size,
		dma_addr_t *phys_addr)
{
	int32_t ret = 0;

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if (g_smmu_ctx == NULL) {
		MEMLOG(ERR, "<%s:%d> smmu is not init!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}
	if (g_smmu_ctx->fd < 0) {
		MEMLOG(ERR, "<%s:%d> smmu device is not opened!\n",
				__FUNCTION__, __LINE__);
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return -EINVAL;
	}

	ret = smmu_vaddr_to_pa(g_smmu_ctx->fd, sid, vaddr, size, phys_addr);
	if (ret != 0) {
		MEMLOG(ERR, "<%s:%d> Fail to get va by pa (ret=%d)!\n",
			__FUNCTION__, __LINE__, ret);
	}
	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	return ret;
}

struct device_node* hobot_smmu_get_device_by_base(uint32_t reg_base)
{
	int32_t i = 0;
	const char *device_name = NULL;
	size_t array_size = 0;
	struct device_node *dev_node, *rnode;

	array_size = sizeof(g_smmu_data) / sizeof(g_smmu_data[0]);
	for (i = 0; (size_t)i < array_size; i++) {
		if (reg_base == g_smmu_data[i].reg_base) {
			device_name = g_smmu_data[i].dev_name;
			break;
		}
	}

	if (device_name == NULL) {
		MEMLOG(ERR, "<%s:%d> Fail to find smmu device by reg base:0x%x!\n",
			__FUNCTION__, __LINE__, reg_base);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-EINVAL);
	}

	rnode = of_find_node_by_path("/");
	if (rnode == NULL) {
		MEMLOG(ERR, "<%s:%d> Fail to find root node!\n",
			__FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-EINVAL);
	}

	dev_node = of_find_node_by_name(rnode, device_name);
	if (dev_node == NULL) {
		MEMLOG(ERR, "<%s:%d> Fail to find node:%s!\n",
			__FUNCTION__, __LINE__, device_name);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-EINVAL);
	}

	return dev_node;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_smmu_init(void)
{
	int32_t ret = 0;

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	g_smmu_ctx = (struct hobot_smmu_ctx *)osal_malloc(sizeof(struct hobot_smmu_ctx));
	if (g_smmu_ctx == NULL) {
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		MEMLOG(ERR, "%s(%d) failed to alloc hobot smmu ctx memory\n", __FUNCTION__, __LINE__);
		return -ENOMEM;
	}
	g_smmu_ctx->fd = -1;

	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	return ret;
}

void hobot_smmu_deinit(void)
{
	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if (g_smmu_ctx->fd > 0) {
		hobot_smmu_close();
	}
	if (g_smmu_ctx != NULL) {
		osal_free(g_smmu_ctx);
	}
	g_smmu_ctx = NULL;
	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
}
