/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifdef	_KERNEL_
#include <linux/delay.h>
#endif
#include <fcntl.h>		/* fcntl */
#include <pthread.h>
#include <sys/mman.h>		/* mmap */
#include <sys/ioctl.h>		/* fopen/fread */
#include <sys/types.h>
#ifdef __linux__
#include <sys/errno.h>        /* fopen/fread */
#else
#include <errno.h>
#endif
#include "../vdi.h"
#include "../vdi_osal.h"
#include "common/common_regdefine.h"
#include "wave/wave5_regdefine.h"
#include "main_helper.h"
#include "misc/debug.h"
#include "vpuapifunc.h"
#include "hb_mem_mgr.h"
#include "hbmem.h"
#include "hb_media_error.h"

#define FILE_TAG "[VDI]"

#ifdef USE_MUTEX_IN_KERNEL_SPACE
#elif defined(USE_SHARE_SEM_BT_KERNEL_AND_USER)
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef void * MUTEX_HANDLE;
#else
typedef pthread_mutex_t MUTEX_HANDLE;
#endif

#define SUPPORT_INTERRUPT
// if we can know the sram address in SOC directly for vdi layer.
// it is possible to set in vdi layer without allocation from driver
#define VDI_SRAM_BASE_ADDR			(0x00000000U)
#define VDI_WAVE410_SRAM_SIZE		(0x25000)     // 8Kx8K MAIN10 MAX size
#define VDI_WAVE420_SRAM_SIZE		(0x2E000)     // 8Kx8X MAIN10 MAX size
#define VDI_WAVE420L_SRAM_SIZE		(0x2E000)     // 8Kx8X MAIN10 MAX size
#define VDI_SYSTEM_ENDIAN					VDI_LITTLE_ENDIAN
#define VDI_128BIT_BUS_SYSTEM_ENDIAN		VDI_128BIT_LITTLE_ENDIAN

#define VPU_BIT_REG_SIZE					(0x4000*MAX_NUM_VPU_CORE)

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
#define VPU_CORE_BASE_OFFSET (0x4000U)
#endif

#define WAVE420_REG_NUM (64)
#define WAVE420_REG_OFFSET (0x100U)

typedef struct vpudrv_buffer_pool_t
{
	hb_vpu_drv_buffer_t vdb;
	Int32 inuse;
} vpudrv_buffer_pool_t;

typedef struct {
	Int32 core_idx;
	Uint32 product_code;
	Int32 vpu_fd;
#ifdef __QNX__
	Int32 shm_fd_instance_pool;
	Int32 shm_fd_firmware_code;
#endif
	hb_vpu_instance_pool_t *pvip;
	Int32 task_num;
	Int32 clock_state;
	hb_vpu_drv_buffer_t vdb_register;
	vpu_buffer_t vpu_common_memory;
	vpudrv_buffer_pool_t vpu_buffer_pool[MAX_VPU_BUFFER_POOL];
	Int32 vpu_buffer_pool_count;

#ifdef USE_MUTEX_IN_KERNEL_SPACE
#else
	void* vpu_mutex;
	void* vpu_disp_mutex;
	void* vmem_mutex;
	void* rev1_mutex;
#endif // USE_MUTEX_IN_KERNEL_SPACE
	Int32 ion_fd;
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	Int32 cmd_type;
#endif
	BOOL version_flag;
} vdi_info_t;

/**
 * Purpose: unique vdi information
 * Value: NA
 * Range: vdi.c
 * Attention: NA
 */
static vdi_info_t s_vdi_info[MAX_NUM_VPU_CORE] = {
	{.vpu_fd = -1, .ion_fd = -1},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	{.vpu_fd = -1, .ion_fd = -1},
	{.vpu_fd = -1, .ion_fd = -1},
#endif
};
/**
 * Purpose: lock for vdi information
 * Value: NA
 * Range: vdi.c
 * Attention: NA
 */
static pthread_mutex_t s_vdi_mutex[MAX_NUM_VPU_CORE] = {
	PTHREAD_MUTEX_INITIALIZER,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	PTHREAD_MUTEX_INITIALIZER,
	PTHREAD_MUTEX_INITIALIZER,
#endif
};

static Int32 swap_endian(Int32 core_idx, unsigned char *data, Int32 len, Int32 endian);

static inline vdi_info_t *vdi_get_vdi(Int32 core_idx)
{
	vdi_info_t * vdi;

	if (core_idx >= MAX_NUM_VPU_CORE) {
		VLOG(ERR, "%s <%s:%d> Invalid core index(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, core_idx);
		return NULL;
	}

	vdi = &s_vdi_info[core_idx];

	if (vdi->vpu_fd < 0) {
		VLOG(ERR, "%s <%s:%d> Invalid vpu fd(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi->vpu_fd);
		return NULL;
	}

	return vdi;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_version_check(Int32 core_idx, Uint32 major, Uint32 minor)
{
	vdi_info_t *vdi;
	Int32 ret = 0;
	hb_vpu_version_info_data_t verion_data = {0 ,};

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_GET_VERSION_INFO, &verion_data, sizeof(verion_data));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to get vpu version info([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	if ((verion_data.major != major) || (verion_data.minor < minor)) {
		VLOG(ERR, "%s <%s:%d> check vpu version failed, lib magor:%d, lib minor:%d, driver major:%d, driver minor:%d!\n",
			FILE_TAG, __FUNCTION__, __LINE__, major, minor, verion_data.major, verion_data.minor);
		return -1;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_probe(Int32 core_idx)
{
	Int32 ret;

	ret = vdi_init(core_idx);
	if (ret == 0) {
		ret = vdi_release(core_idx);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 vdi_init(Int32 core_idx)
{
	vdi_info_t *vdi;
	Int32 i;
	Uint32 major, minor;
	char dev_name[MAX_FILE_PATH];
#ifdef CONFIG_HOBOT_CODEC_PAC
	char *pac_bus_id;
#endif

	if (core_idx >= MAX_NUM_VPU_CORE) {
		VLOG(ERR, "%s <%s:%d> Invalid core index(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, core_idx);
		return -1;
	}

	pthread_mutex_lock(&s_vdi_mutex[core_idx]);
	vdi = &s_vdi_info[core_idx];

	if (vdi->vpu_fd >= 0) {
		vdi->task_num++;
		VLOG(INFO, "%s[core%02d] <%s:%d> Vdi has been initialized (task number = %d).vdi->vpu_fd=%d\n",
			FILE_TAG, core_idx, __FUNCTION__, __LINE__, vdi->task_num, vdi->vpu_fd);	
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		return 0;
	}
	/* setting loglevel for this progress. */
	SettingLogLevel();

#ifdef CONFIG_HOBOT_CODEC_PAC
	pac_bus_id = osal_getenv(ENV_CODEC_PAC_BUS_ID);
	(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s%s", VPU_DEV_NAME, pac_bus_id);
#else
	(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s", VPU_DEV_NAME);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (core_idx > 0) {
		(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s%d", VPU_DEV_NAME, core_idx);
	}
#endif
#endif
	// if this API supports VPU parallel processing using multi VPU.
	// the driver should be made to open multiple times.
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	vdi->vpu_fd = open(dev_name, O_RDWR|O_CLOEXEC);
	if (vdi->vpu_fd < 0 ) {
		VLOG(ERR, "%s Fail to open vpu driver([error=%s]).vdi->vpu_fd=%d\n",
			FILE_TAG, strerror(errno),vdi->vpu_fd);
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		return -1;
	}

	major = USER_API_VERSION_MAJOR;
	minor = USER_API_VERSION_MINOR;
	if (vdi->version_flag == FALSE) {
		if (vdi_version_check(core_idx, major, minor) < 0) {
			VLOG(ERR, "%s VPU check version failed\n", FILE_TAG);
			return -1;
		}
		vdi->version_flag = TRUE;
	}

	osal_memset(vdi->vpu_buffer_pool, 0x00, sizeof(vpudrv_buffer_pool_t) * (uint32_t)MAX_VPU_BUFFER_POOL);

	if (vdi_get_instance_pool(core_idx) == NULL) {
		VLOG(ERR, "%s[core%02d] Fail to create shared info for saving context.\n", FILE_TAG, core_idx);
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		(void)vdi_release(core_idx);
		return -1;
	}

	if (vdi->pvip->instance_pool_inited == 0) {
		Int32* pCodecInst;
#ifdef USE_MUTEX_IN_KERNEL_SPACE
#elif defined(USE_SHARE_SEM_BT_KERNEL_AND_USER)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(long*)vdi->vpu_mutex = 0;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(long*)vdi->vpu_disp_mutex = 0;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(long*)vdi->vmem_mutex = 0;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(long*)vdi->rev1_mutex = 0;
#else
		pthread_mutexattr_t mutexattr;
		pthread_mutexattr_init(&mutexattr);
		pthread_mutexattr_setpshared(&mutexattr, PTHREAD_PROCESS_SHARED);
#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
#else
		/* If a process or a thread is terminated abnormally,
		* pthread_mutexattr_setrobust_np(attr, PTHREAD_MUTEX_ROBUST_NP) makes
		* next onwer call pthread_mutex_lock() without deadlock.
		*/
		pthread_mutexattr_setrobust_np(&mutexattr, PTHREAD_MUTEX_ROBUST_NP);
#endif
		pthread_mutex_init((MUTEX_HANDLE *)vdi->vpu_mutex, &mutexattr);
		pthread_mutex_init((MUTEX_HANDLE *)vdi->vpu_disp_mutex, &mutexattr);
		pthread_mutex_init((MUTEX_HANDLE *)vdi->vmem_mutex, &mutexattr);
#endif // USE_MUTEX_IN_KERNEL_SPACE
		for (i = 0; i < (int32_t)MAX_NUM_VPU_INSTANCE; i++) {
			pCodecInst = (Int32 *)vdi->pvip->codec_inst_pool[i];
			pCodecInst[1] = i;	// indicate inst_idx of CodecInst
			pCodecInst[0] = 0;	// indicate inUse of CodecInst
		}
		vdi->pvip->instance_pool_inited = 1;
	}
#ifdef USE_VMALLOC_FOR_INSTANCE_POOL_MEMORY
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_GET_REGISTER_INFO, &vdi->vdb_register, sizeof(vdi->vdb_register)) < 0) {
		VLOG(ERR, "%s Fail to get host interface register([error=%s]).\n",
			FILE_TAG, strerror(errno));
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		(void)vdi_release(core_idx);
		return -1;
	}
#endif

#ifdef __linux__
#ifdef USE_VMALLOC_FOR_INSTANCE_POOL_MEMORY
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	vdi->vdb_register.virt_addr = (uint64_t)mmap(NULL, vdi->vdb_register.size,
		PROT_READ | PROT_WRITE, MAP_SHARED, vdi->vpu_fd, (__off_t)vdi->vdb_register.phys_addr);
#else
	vdi->vdb_register.size = VPU_BIT_REG_SIZE;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	vdi->vdb_register.virt_addr = (uint64_t)mmap(NULL, vdi->vdb_register.size,
		PROT_READ | PROT_WRITE, MAP_SHARED, vdi->vpu_fd, 0);
#endif
#else	/* qnx */
	vdi->vdb_register.virt_addr = vdi_mmap_register_addr(vdi->vdb_register.phys_addr, vdi->vdb_register.size);
#endif	/* end of __linux__ */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if ((void *)vdi->vdb_register.virt_addr == MAP_FAILED) {
		VLOG(ERR, "%s Fail to map vpu registers([error=%s]).\n", FILE_TAG, strerror(errno));
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		(void)vdi_release(core_idx);
		return -1;
	}
	VLOG(INFO, "%s[core%02d] Map vdb_register virtaddr=0x%llx, size=%u.\n",
		FILE_TAG, core_idx, vdi->vdb_register.virt_addr,
		vdi->vdb_register.size);

	if (vdi_lock(core_idx) < 0) {
		VLOG(ERR, "%s <%s:%d> Fail to handle lock function.\n", FILE_TAG, __FUNCTION__, __LINE__);
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		(void)vdi_release(core_idx);
		return -1;
	}

#ifdef USE_ION
	if (hb_mem_module_open() != 0) {
		VLOG(ERR, "%s Fail to open ion device.\n", FILE_TAG);
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		vdi_unlock(core_idx);
		(void)vdi_release(core_idx);
		return -1;
	}
	vdi->ion_fd = 1;
#endif

	(void)vdi_set_clock_gate(core_idx, 1);

	vdi->product_code = vdi_read_register(core_idx, VPU_PRODUCT_CODE_REGISTER);

	if (vdi->product_code == (uint32_t)WAVE420_CODE) {
		if (vdi_read_register(core_idx, W4_VCPU_CUR_PC) == 0U) { // if BIT processor is not running.
			for (i = 0; i < WAVE420_REG_NUM; i++) {
				vdi_write_register(core_idx, ((uint32_t)i * 4U) + WAVE420_REG_OFFSET, 0x0U);
			}
		}
	}

	if (vdi_allocate_common_memory(core_idx) < 0) {
		VLOG(ERR, "%s Fail to get vpu common buffer from driver.\n", FILE_TAG);
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		vdi_unlock(core_idx);
		(void)vdi_release(core_idx);
		return -1;
	}

	vdi->core_idx = core_idx;
	vdi->task_num++;
	(void)vdi_set_clock_gate(core_idx, 0);
	vdi_unlock(core_idx);

	VLOG(INFO, "%s[core%02d] Success to init driver.\n", FILE_TAG, core_idx);
	pthread_mutex_unlock(&s_vdi_mutex[core_idx]);

	return 0;
}

Int32 vdi_set_bit_firmware_to_pm(Int32 core_idx, const unsigned short *code)
{
	Int32 i;
	hb_vpu_drv_firmware_t bit_firmware_info;
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if ((vdi == NULL) || (code == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p) or code(%p).\n",
			FILE_TAG, __FUNCTION__, __LINE__, vdi, code);
		return -1;
	}
	memset(&bit_firmware_info, 0x00, sizeof(bit_firmware_info));
	bit_firmware_info.size = (uint32_t)sizeof(hb_vpu_drv_firmware_t);
#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	bit_firmware_info.core_idx = (uint32_t)core_idx;
	bit_firmware_info.reg_base_offset = ((uint64_t)core_idx * VPU_CORE_BASE_OFFSET);
#else
	bit_firmware_info.core_idx = 0;
	bit_firmware_info.reg_base_offset = 0;
#endif
	for (i = 0; i < 512; i++) {
		bit_firmware_info.bit_code[i] = code[i];
	}

	if (write(vdi->vpu_fd, &bit_firmware_info, bit_firmware_info.size) < 0) {
		VLOG(ERR, "%s Fail to vdi_set_bit_firmware core=%d([error=%s]).\n",
			FILE_TAG, bit_firmware_info.core_idx, strerror(errno));
		return -1;
	}

	return 0;
}

//#if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_get_task_num(Int32 core_idx)
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	return vdi->task_num;
}
//#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 vdi_release(Int32 core_idx)
{
	Int32 i;
	hb_vpu_drv_buffer_t vdb;
	vdi_info_t *vdi;

	pthread_mutex_lock(&s_vdi_mutex[core_idx]);
	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		return -1;
	}

	if (vdi_lock(core_idx) < 0) {
		VLOG(ERR, "%s <%s:%d> Fail to handle lock function.\n", FILE_TAG, __FUNCTION__, __LINE__);
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		return -1;
	}

	// means that the opened instance remains
	if (vdi->task_num > 1) {
		vdi->task_num--;
		VLOG(INFO, "%s[core%02d] Vdi is still working (task number = %d).\n", FILE_TAG, core_idx, vdi->task_num);
		vdi_unlock(core_idx);
		pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
		return 0;
	}
#if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
	destory_sw_uart_thread(core_idx);
#endif

	if (vdi->vdb_register.virt_addr) {
#ifdef __linux__
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		(void)munmap((void *)vdi->vdb_register.virt_addr, vdi->vdb_register.size);
#else	/* qnx */
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		(void)vdi_munmap_register_addr(vdi->vdb_register.virt_addr, vdi->vdb_register.size);
#endif	/* end of __linux__ */
	}
	osal_memset(&vdi->vdb_register, 0x00, sizeof(hb_vpu_drv_buffer_t));
	
	vdb.size = 0;
	// get common memory information to free virtual address
	for (i = 0; i < MAX_VPU_BUFFER_POOL; i++) {
		if ((vdi->vpu_common_memory.phys_addr >= vdi->vpu_buffer_pool[i].vdb.phys_addr) &&
			(vdi->vpu_common_memory.phys_addr < (vdi->vpu_buffer_pool[i].vdb.phys_addr +
			vdi->vpu_buffer_pool[i].vdb.size))) {
			vdi->vpu_buffer_pool[i].inuse = 0;
			vdi->vpu_buffer_pool_count--;
			vdb = vdi->vpu_buffer_pool[i].vdb;
			break;
		}
	}
	if (vdb.size > 0U) {
#ifdef __linux__
#ifdef CONFIG_HOBOT_CODEC_PAC
		(void)hb_mem_free_buf_with_vaddr(vdb.virt_addr);
#else
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		(void)munmap((void *)vdb.virt_addr, vdb.size);
#endif
#else	/* qnx */
		vdi_munmap_combuf_vaddr(&vdb);
#endif	/* end of __linux__ */
		osal_memset(&vdi->vpu_common_memory, 0x00, sizeof(vpu_buffer_t));
	}

	vdi->task_num--;
	vdi_unlock(core_idx);
	if (vdi->pvip != NULL) {
		uint32_t tmp_size = 0;
#ifdef USE_MUTEX_IN_KERNEL_SPACE
		tmp_size = (uint32_t)sizeof(hb_vpu_instance_pool_t);
#else
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		tmp_size = sizeof(hb_vpu_instance_pool_t) + sizeof(MUTEX_HANDLE)*
		  VDI_NUM_LOCK_HANDLES;
#endif // USE_MUTEX_IN_KERNEL_SPACE
#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
		tmp_size *= (uint32_t)MAX_NUM_VPU_CORE;
#endif

#ifdef __linux__
		(void)munmap((void *)vdi->pvip, tmp_size);
#else
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		vdi_munmap_instance_pool((uint64_t)vdi->pvip, tmp_size, vdi->shm_fd_instance_pool);
#endif	/* end of __linux__ */
	}

#ifdef USE_ION
	if (vdi->ion_fd >= 0) {
		(void)hb_mem_module_close();
	}
#endif
	(void)close(vdi->vpu_fd);
	osal_memset(vdi, 0x00, sizeof(vdi_info_t));
	vdi->vpu_fd = -1;
	vdi->ion_fd = -1;
	VLOG(INFO, "%s[core%02d] Success to release driver.\n", FILE_TAG, core_idx);
	pthread_mutex_unlock(&s_vdi_mutex[core_idx]);
	return 0;
}

Int32 vdi_get_common_memory(Int32 core_idx, vpu_buffer_t *vb)
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if ((vdi == NULL) || (vb == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p) or vb(%p).\n",
			FILE_TAG, __FUNCTION__, __LINE__, vdi, vb);
		return -1;
	}

	osal_memcpy(vb, &vdi->vpu_common_memory, sizeof(vpu_buffer_t));

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_allocate_common_memory(Int32 core_idx)
{
	vdi_info_t *vdi;
	hb_vpu_drv_buffer_t vdb;
	Int32 i;
#ifdef CONFIG_HOBOT_CODEC_PAC
	Int32 ret;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));

	vdb.size = SIZE_COMMON*MAX_NUM_VPU_CORE;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_GET_COMMON_MEMORY, &vdb, sizeof(vdb)) < 0) {
		VLOG(ERR, "%s Fail to get common memory size=%d([error=%s]).\n",
			FILE_TAG, vdb.size, strerror(errno));
		return -1;
	}
#ifdef CONFIG_HOBOT_CODEC_PAC
	com_buf.flags = hbmem_flags;
	com_buf.phys_addr = vdb.phys_addr;
	com_buf.share_id = vdb.share_id;
	com_buf.size = vdb.size;

	ret = hb_mem_import_com_buf(&com_buf, &out_buf);
	if (ret != 0) {
		VLOG(ERR, "%s %s Fail to import common memory size=%d([error=%d]).\n.",
			FILE_TAG, __func__, vdb.size, ret);
		return -1;
	}
	vdb.fd = out_buf.fd;
	vdb.virt_addr = (uint64_t)out_buf.virt_addr;
#else
#ifdef __linux__
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	vdb.virt_addr = (uint64_t)mmap(NULL, vdb.size, PROT_READ | PROT_WRITE,
				MAP_SHARED, vdi->vpu_fd, (__off_t)vdb.phys_addr);
#else	/* qnx */
	vdb.virt_addr = vdi_mmap_combuf_vaddr(&vdb);
#endif	/* end of __linux__ */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if ((void *)vdb.virt_addr == MAP_FAILED) {
		VLOG(ERR, "%s Fail to map common memory phyaddr=0x%llx, size = %d([error=%s]).\n",
			FILE_TAG, vdb.phys_addr, vdb.size, strerror(errno));
		return -1;
	}
#endif	/* end of CONFIG_HOBOT_CODEC_PAC */

	// convert os driver buffer type to vpu buffer type
#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	vdi->pvip->vpu_common_buffer.size = SIZE_COMMON;
	vdi->pvip->vpu_common_buffer.phys_addr =
		(vdb.phys_addr + ((uint64_t)core_idx * (uint64_t)SIZE_COMMON));
	vdi->pvip->vpu_common_buffer.iova =
		(vdb.iova + ((uint64_t)core_idx * (uint64_t)SIZE_COMMON));
	vdi->pvip->vpu_common_buffer.base =
		(vdb.base + ((uint64_t)core_idx * (uint64_t)SIZE_COMMON));
	vdi->pvip->vpu_common_buffer.virt_addr =
		(vdb.virt_addr + ((uint64_t)core_idx * (uint64_t)SIZE_COMMON));
#ifdef CONFIG_HOBOT_CODEC_PAC
	vdi->pvip->vpu_common_buffer.fd = vdb.fd;
#endif
#else
	vdi->pvip->vpu_common_buffer.size = SIZE_COMMON;
	vdi->pvip->vpu_common_buffer.phys_addr = vdb.phys_addr;
	vdi->pvip->vpu_common_buffer.iova = vdb.iova;
	vdi->pvip->vpu_common_buffer.base = vdb.base;
	vdi->pvip->vpu_common_buffer.virt_addr = vdb.virt_addr;
#ifdef CONFIG_HOBOT_CODEC_PAC
	vdi->pvip->vpu_common_buffer.fd = vdb.fd;
#endif
#endif
	osal_memcpy(&vdi->vpu_common_memory, &vdi->pvip->vpu_common_buffer,
		sizeof(vpu_buffer_t));

	for (i = 0; i < MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].inuse == 0) {
			vdi->vpu_buffer_pool[i].vdb = vdb;
			vdi->vpu_buffer_pool_count++;
			vdi->vpu_buffer_pool[i].inuse = 1;
			break;
		}
	}

	if (i == MAX_VPU_BUFFER_POOL) {
		VLOG(ERR, "%s <%s:%d> Fail to find free buffer pool.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}
	VLOG(INFO, "%s[core%02d] Common memory physaddr=0x%llx, iova=0x%llx, size=%u, virtaddr=0x%llx.\n",
		FILE_TAG, core_idx, vdi->vpu_common_memory.phys_addr,
		vdi->vpu_common_memory.iova,
		vdi->vpu_common_memory.size,
		vdi->vpu_common_memory.virt_addr);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_vpu_instance_pool_t *vdi_get_instance_pool(Int32 core_idx)
{
	vdi_info_t *vdi;
	hb_vpu_drv_buffer_t vdb;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return NULL;
	}

	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));
	if (vdi->pvip == NULL) {
#ifdef USE_MUTEX_IN_KERNEL_SPACE
		vdb.size = (uint32_t)sizeof(hb_vpu_instance_pool_t);
#else
		vdb.size = (uint32_t)((sizeof(hb_vpu_instance_pool_t) + sizeof(MUTEX_HANDLE)*
			VDI_NUM_LOCK_HANDLES) & 0xffffffff);
#endif // USE_MUTEX_IN_KERNEL_SPACE
#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
		vdb.size  *= (uint32_t)MAX_NUM_VPU_CORE;
#endif

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_GET_INSTANCE_POOL, &vdb, sizeof(vdb)) < 0) {
			VLOG(ERR, "%s Fail to allocate get instance pool physical space=%d([error=%s]).\n",
				FILE_TAG, vdb.size, strerror(errno));
			return NULL;
		}

#ifdef __linux__
#ifdef USE_VMALLOC_FOR_INSTANCE_POOL_MEMORY
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		vdb.virt_addr = (uint64_t)mmap(NULL, vdb.size,
			PROT_READ | PROT_WRITE, MAP_SHARED, vdi->vpu_fd, 0);
#else
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		vdb.virt_addr = (uint64_t)mmap(NULL, vdb.size,
			PROT_READ | PROT_WRITE, MAP_SHARED, vdi->vpu_fd, (__off_t)vdb.phys_addr);
#endif
#else	/* qnx */
		vdb.virt_addr = vdi_mmap_instance_pool(VPU_INSTANCE_POOL_PATH, vdb.size, &vdi->shm_fd_instance_pool);
#endif	/* end of __linux__ */
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if ((void *)vdb.virt_addr == MAP_FAILED) {
			VLOG(ERR, "%s Fail to map instance pool phyaddr=0x%llx, size = %d([error=%s]).\n",
				FILE_TAG, vdb.phys_addr, vdb.size, strerror(errno));
			return NULL;
		}
#ifdef USE_MUTEX_IN_KERNEL_SPACE
#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		vdi->pvip = (hb_vpu_instance_pool_t *)(vdb.virt_addr + ((uint32_t)core_idx *
			(sizeof(hb_vpu_instance_pool_t))));
#else
		vdi->pvip = (hb_vpu_instance_pool_t *)(vdb.virt_addr);
#endif
#else

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		vdi->pvip = (hb_vpu_instance_pool_t *)(vdb.virt_addr + ((uint64_t)core_idx*
			(sizeof(hb_vpu_instance_pool_t) + sizeof(MUTEX_HANDLE)*VDI_NUM_LOCK_HANDLES)));
#else
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		vdi->pvip = (hb_vpu_instance_pool_t *)(vdb.virt_addr);
#endif
		//change the pointer of vpu_mutex to at end pointer of hb_vpu_instance_pool_t to assign at allocated position.
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		vdi->vpu_mutex      = (void *)((uint64_t)vdi->pvip + sizeof(hb_vpu_instance_pool_t));
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		vdi->vpu_disp_mutex = (void *)((uint64_t)vdi->pvip + sizeof(hb_vpu_instance_pool_t) + sizeof(MUTEX_HANDLE));
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		vdi->vmem_mutex     = (void *)((uint64_t)vdi->pvip + sizeof(hb_vpu_instance_pool_t) + 2UL * sizeof(MUTEX_HANDLE));
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		vdi->rev1_mutex     = (void *)((uint64_t)vdi->pvip + sizeof(hb_vpu_instance_pool_t) + 4UL * sizeof(MUTEX_HANDLE));
#endif // USE_MUTEX_IN_KERNEL_SPACE

		VLOG(INFO, "%s[core%02d] Instance pool physaddr=0x%llx, virtaddr=0x%llx, "
			"base=0x%llx, size=%d.\n", FILE_TAG, core_idx, vdb.phys_addr,
			vdb.virt_addr, vdb.base, vdb.size);
	}

	return (hb_vpu_instance_pool_t *)vdi->pvip;
}

Int32 vdi_open_instance(Int32 core_idx, Int32 inst_idx, Int32 inst_prio)
{
	Int32 ret = 0;
	vdi_info_t *vdi;
	hb_vpu_drv_inst_t inst_info;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return (Int32)RETCODE_FAILURE;
	}

	inst_info.core_idx = (uint32_t)core_idx;
	inst_info.inst_idx = (uint32_t)inst_idx;
	inst_info.inst_open_count = inst_prio;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_OPEN_INSTANCE, &inst_info, sizeof(inst_info));
	if (ret < 0) {
		VLOG(ERR, "%s Fail to deliver open instance num inst_idx=%d([error=%s]).\n",
			FILE_TAG, inst_idx, strerror(errno));
		return (Int32)RETCODE_FAILURE;
	}
	vdi->pvip->vpu_instance_num = inst_info.inst_open_count;

	return ret;
}

Int32 vdi_close_instance(Int32 core_idx, Int32 inst_idx)
{
	Int32 ret = 0;
	vdi_info_t *vdi;
	hb_vpu_drv_inst_t inst_info = { 0, };

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	inst_info.core_idx = (uint32_t)core_idx;
	inst_info.inst_idx = (uint32_t)inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_CLOSE_INSTANCE, &inst_info, sizeof(inst_info));
	if (ret < 0) {
		VLOG(ERR, "%s Fail to deliver close instance num inst_idx=%d([error=%s]).\n",
			FILE_TAG, inst_idx, strerror(errno));
		return (Int32)RETCODE_FAILURE;
	}
	vdi->pvip->vpu_instance_num = inst_info.inst_open_count;

	return ret;
}

Int32 vdi_get_instance_num(Int32 core_idx)
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	return vdi->pvip->vpu_instance_num;
}

Int32 vdi_hw_reset(Int32 core_idx) // DEVICE_ADDR_SW_RESET
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_RESET, NULL, 0) < 0) {
		VLOG(ERR, "%s Fail to reset hw([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return 0;
}

#ifdef USE_MUTEX_IN_KERNEL_SPACE
Int32 vdi_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
	hb_vpu_mutex_t mutex_type = VPUDRV_MUTEX_VPU;
	Int32 count = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	while (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_VDI_LOCK, (void *)&mutex_type, sizeof(mutex_type)) < 0) {
		count++;
		if (count > (VPU_LOCK_BUSY_CHECK_CNT)) {
			VLOG(ERR, "%s Fail to do vdi lock([error=%s]).\n", FILE_TAG, strerror(errno));
			return -1;
		}
	}

	return 0;
}

/* code review E1: No need to return value */
void vdi_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;
	hb_vpu_mutex_t mutex_type = VPUDRV_MUTEX_VPU;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_VDI_UNLOCK, (void *)&mutex_type, sizeof(mutex_type)) != 0) {
		VLOG(ERR, "%s Fail to do vdi unlock([error=%s]).\n", FILE_TAG, strerror(errno));
	}
}

Int32 vdi_disp_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
	hb_vpu_mutex_t mutex_type = VPUDRV_MUTEX_DISP_FALG;
	Int32 count = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	while (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_VDI_LOCK, (void *)&mutex_type, sizeof(mutex_type)) < 0) {
		count++;
		if (count > (VPU_LOCK_BUSY_CHECK_CNT)) {
			VLOG(ERR, "%s Fail to do disp lock([error=%s]).\n", FILE_TAG, strerror(errno));
			return -1;
		}
	}

	return 0;
}

/* code review E1: No need to return value */
void vdi_disp_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;
	hb_vpu_mutex_t mutex_type = VPUDRV_MUTEX_DISP_FALG;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_VDI_UNLOCK, &mutex_type, sizeof(mutex_type)) != 0) {
		VLOG(ERR, "%s Fail to do disp unlock([error=%s]).\n", FILE_TAG, strerror(errno));
	}
}
static Int32 vmem_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
	hb_vpu_mutex_t mutex_type = VPUDRV_MUTEX_VMEM;
	Int32 count = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	while (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_VDI_LOCK, (void *)&mutex_type, sizeof(mutex_type)) < 0) {
		count++;
		if (count > (VPU_LOCK_BUSY_CHECK_CNT)) {
			VLOG(ERR, "%s Fail to do disp lock([error=%s]).\n", FILE_TAG, strerror(errno));
			return -1;
		}
	}

	return 0;
}

static void vmem_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;
	hb_vpu_mutex_t mutex_type = VPUDRV_MUTEX_VMEM;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_VDI_UNLOCK, &mutex_type, sizeof(mutex_type))) {
		VLOG(ERR, "%s Fail to do vmem unlock([error=%s]).\n", FILE_TAG, strerror(errno));
	}
}

#elif defined(USE_SHARE_SEM_BT_KERNEL_AND_USER)
Int32 vdi_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
	Int32 count, sync_ret, sync_val = getpid(); //inst_idx + 1; // 0 is used as free index
	volatile Int32 *sync_lock_ptr = NULL;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	count = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)vdi->vpu_mutex;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	while ((sync_ret = __sync_val_compare_and_swap(sync_lock_ptr, 0, sync_val)) != 0) {
		count++;
		if (count > (VPU_LOCK_BUSY_CHECK_TIMEOUT)) {
			VLOG(ERR, "%s %s Fail to get lock sync_ret=%d, sync_val=%d, "
				"sync_ptr=%d.\n", FILE_TAG, __FUNCTION__, sync_ret, sync_val,
				*sync_lock_ptr);
			return -1;
		}
		usleep(1000);
	}

	return 0;//lint !e454
}

/* code review E1: No need to return value */
void vdi_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;
	volatile Int32 *sync_lock_ptr = NULL;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)vdi->vpu_mutex;
	__sync_lock_release(sync_lock_ptr);
}

Int32 vdi_disp_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
	Int32 count, sync_ret, sync_val = getpid();
	volatile Int32 *sync_lock_ptr = NULL;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	count = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)vdi->vpu_disp_mutex;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	while ((sync_ret = __sync_val_compare_and_swap(sync_lock_ptr, 0, sync_val)) != 0) {
		count++;
		if (count > (VPU_LOCK_BUSY_CHECK_TIMEOUT)) {
			VLOG(ERR, "%s %s Fail to get lock sync_ret=%d, sync_val=%d, "
				"sync_ptr=%d \n", FILE_TAG, __FUNCTION__, sync_ret, sync_val,
				*sync_lock_ptr);
			return -1;
		}
		usleep(1000);
	}

	return 0;//lint !e454
}

/* code review E1: No need to return value */
void vdi_disp_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;
	volatile Int32 *sync_lock_ptr = NULL;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)vdi->vpu_disp_mutex;
	__sync_lock_release(sync_lock_ptr);
}

static Int32 vmem_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
	Int32 count;
	Int32 sync_ret;
	Int32 sync_val = getpid();
	volatile Int32 *sync_lock_ptr = NULL;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	count = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)vdi->vmem_mutex;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	while ((sync_ret = __sync_val_compare_and_swap(sync_lock_ptr, 0, sync_val)) != 0) {
		count++;
		if (count > (VPU_LOCK_BUSY_CHECK_TIMEOUT)) {
			VLOG(ERR, "%s %s Fail to get lock sync_ret=%d, sync_val=%d, "
				"sync_ptr=%d \n", FILE_TAG, __FUNCTION__, sync_ret, sync_val,
				*sync_lock_ptr);
			return -1;
		}
		usleep(1000);
	}

	return 0;//lint !e454
}

static void vmem_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;
	volatile Int32 *sync_lock_ptr = NULL;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)vdi->vmem_mutex;
	__sync_lock_release(sync_lock_ptr);
}

#else
static void restore_mutex_in_dead(MUTEX_HANDLE *mutex)
{
	Int32 mutex_value;

	if (mutex == NULL) {
		return;
	}
#if defined(ANDROID)
	mutex_value = mutex->value;
#else
	memcpy(&mutex_value, mutex, sizeof(mutex_value));
#endif
	if (mutex_value == (Int32)0xdead10cc) { // destroy by device driver
		pthread_mutexattr_t mutexattr;
		pthread_mutexattr_init(&mutexattr);
		pthread_mutexattr_setpshared(&mutexattr, PTHREAD_PROCESS_SHARED);
		pthread_mutex_init(mutex, &mutexattr);
	}
}

static Int32 vmem_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
#else
	const Int32 MUTEX_TIMEOUT = 0x7fffffff;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
	restore_mutex_in_dead((MUTEX_HANDLE *)vdi->vmem_mutex);
	pthread_mutex_lock((MUTEX_HANDLE*)vdi->vmem_mutex);
#else
	if (pthread_mutex_lock((MUTEX_HANDLE *)vdi->vmem_mutex) != 0) {
		VLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_locK.\n", FILE_TAG, __FUNCTION__,
			__LINE__);
		return -1;
	}
#endif

	return 0;//lint !e454
}

static void vmem_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	pthread_mutex_unlock((MUTEX_HANDLE *)vdi->vmem_mutex);//lint !e455
}

Int32 vdi_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
#else
	const Int32 MUTEX_TIMEOUT = 0x7fffffff;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
	restore_mutex_in_dead((MUTEX_HANDLE *)vdi->vpu_mutex);
	pthread_mutex_lock((MUTEX_HANDLE*)vdi->vpu_mutex);
#else
	if (pthread_mutex_lock((MUTEX_HANDLE *)vdi->vpu_mutex) != 0) {
		VLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_locK\n", FILE_TAG,
			__FUNCTION__, __LINE__);
		return -1;
	}
#endif

	return 0;
}

Int32 vdi_lock_check(Int32 core_idx)
{
	vdi_info_t *vdi;
	Int32 ret;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	ret = pthread_mutex_trylock((MUTEX_HANDLE *)vdi->vpu_mutex);
	if(ret == 0) {
		vdi_unlock(core_idx);
		return -1;
	}

	return 0;
}

/* code review E1: No need to return value */
void vdi_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

	pthread_mutex_unlock((MUTEX_HANDLE *)vdi->vpu_mutex);//lint !e455
}

Int32 vdi_disp_lock(Int32 core_idx)
{
	vdi_info_t *vdi;
#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
#else
	const Int32 MUTEX_TIMEOUT = 5000;  // ms
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
	restore_mutex_in_dead((MUTEX_HANDLE *)vdi->vpu_disp_mutex);
	pthread_mutex_lock((MUTEX_HANDLE*)vdi->vpu_disp_mutex);
#else
	if (pthread_mutex_lock((MUTEX_HANDLE *) vdi->vpu_disp_mutex) != 0) {
		VLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_lock\n", FILE_TAG,
			__FUNCTION__, __LINE__);
		return -1;
	}

#endif /* ANDROID */

	return 0;//lint !e454
}

/* code review E1: No need to return value */
void vdi_disp_unlock(Int32 core_idx)
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

	pthread_mutex_unlock((MUTEX_HANDLE *)vdi->vpu_disp_mutex);//lint !e455
}
#endif // USE_MUTEX_IN_KERNEL_SPACE

/* code review E1: No need to return value */
void vdi_write_register(Int32 core_idx, Uint32 addr, Uint32 data)
{
	vdi_info_t *vdi;
	uint64_t *reg_addr;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	reg_addr = (uint64_t *)(addr + (uint64_t)vdi->vdb_register.virt_addr + ((uint64_t)core_idx * VPU_CORE_BASE_OFFSET));
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	reg_addr = (uint64_t *)(addr + (uint64_t)vdi->vdb_register.virt_addr);
#endif
	*(volatile Uint32 *)reg_addr = data;
}

Uint32 vdi_read_register(Int32 core_idx, Uint32 addr)
{
	vdi_info_t *vdi;
	uint64_t *reg_addr;


	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return (Uint32)-1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	reg_addr = (uint64_t *)(addr + (uint64_t)vdi->vdb_register.virt_addr + ((uint64_t)core_idx*VPU_CORE_BASE_OFFSET));
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	reg_addr = (uint64_t *)(addr + (uint64_t)vdi->vdb_register.virt_addr);
	// VLOG(INFO, "%s <%s:%d> vpu%d read 0x%x data = 0x%x.\n",
	// 	FILE_TAG, __FUNCTION__, __LINE__, core_idx, addr, *(volatile Uint32 *)reg_addr);
#endif
	return *(volatile Uint32 *)reg_addr;
}

#define FIO_TIMEOUT         100

Uint32 vdi_fio_read_register(Int32 core_idx, Uint32 addr)
{
	Uint32 ctrl;
	Uint32 count = 0;
	Uint32 data  = 0xffffffff;

	ctrl  = (addr&0xffffU);
	ctrl |= (0U<<16U);    /* read operation */
	vdi_write_register(core_idx, W5_VPU_FIO_CTRL_ADDR, ctrl);
	count = FIO_TIMEOUT;
	while (count--) {
		ctrl = vdi_read_register(core_idx, W5_VPU_FIO_CTRL_ADDR);
		if (ctrl & 0x80000000) {
			data = vdi_read_register(core_idx, W5_VPU_FIO_DATA);
			break;
		}
	}

	return data;
}

/* code review E1: No need to return value */
void vdi_fio_write_register(Int32 core_idx, Uint32 addr, Uint32 data)
{
	Uint32 ctrl;
	Uint32 count = 0;

	vdi_write_register(core_idx, W5_VPU_FIO_DATA, data);
	ctrl  = (addr&0xffffU);
	ctrl |= (1U<<16U);    /* write operation */
	vdi_write_register(core_idx, W5_VPU_FIO_CTRL_ADDR, ctrl);

	count = FIO_TIMEOUT;
	while (count--) {
		ctrl = vdi_read_register(core_idx, W5_VPU_FIO_CTRL_ADDR);
		if (ctrl & 0x80000000) {
			break;
		}
	}
}

Int32 vdi_clear_memory(Int32 core_idx, PhysicalAddress addr, Int32 len, Int32 endian)
{
	vdi_info_t *vdi;
	hb_vpu_drv_buffer_t vdb, vdb_tmp;
	uint64_t offset;

	Int32 i;
	Uint8 *zero;

	if (len <= 0) {
		VLOG(ERR, "%s <%s:%d> Invalid len(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, len);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));
	osal_memset(&vdb_tmp, 0x00, sizeof(hb_vpu_drv_buffer_t));

	for (i = 0; i < MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].inuse == 1) {
			vdb_tmp = vdi->vpu_buffer_pool[i].vdb;
			if ((addr >= vdb_tmp.phys_addr) &&
				(addr < (vdb_tmp.phys_addr + vdb_tmp.size))) {
				vdb = vdb_tmp;
				break;
			}
		}
	}

	if (vdb.size == 0U) {
		VLOG(ERR, "%s %s address 0x%llx is not mapped address!!!\n",
			FILE_TAG, __FUNCTION__, addr);
		return -1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	zero = (Uint8 *) osal_malloc((size_t)len);
	if (zero == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}
	osal_memset((void *)zero, 0x00, (size_t)len);

	offset = addr - (uint64_t)vdb.phys_addr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	osal_memcpy((void *)((uint64_t)vdb.virt_addr + offset), zero, (size_t)len);

	osal_free(zero);

	return len;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_set_memory(Int32 core_idx, PhysicalAddress addr,
		Int32 len, Int32 endian, Uint32 data)
{
	vdi_info_t *vdi;
	hb_vpu_drv_buffer_t vdb;
	uint64_t offset;

	Int32 i;
	Uint8*  zero;

	if (len <= 0) {
		VLOG(ERR, "%s <%s:%d> Invalid len(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, len);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));

	for (i=0; i < MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].inuse == 1) {
			vdb = vdi->vpu_buffer_pool[i].vdb;
			if ((addr >= vdb.phys_addr) && (addr < (vdb.phys_addr + vdb.size)))
				break;
		}
	}

	if (vdb.size == 0U) {
		VLOG(ERR, "%s %s address 0x%llx is not mapped address!!!\n",
			FILE_TAG, __FUNCTION__, addr);
		return -1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	zero = (Uint8*)osal_malloc((size_t)len);
	if (zero == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}
	osal_memset((void*)zero, (int32_t)data, (size_t)len);

	offset = addr - (uint64_t)vdb.phys_addr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	osal_memcpy((void *)((uint64_t)vdb.virt_addr+offset), zero, (size_t)len);

	osal_free(zero);

	return len;
}

Int32 vdi_write_memory(Int32 core_idx, PhysicalAddress addr,
		unsigned char *data, Int32 len, Int32 endian)
{
	vdi_info_t *vdi;
	hb_vpu_drv_buffer_t vdb, vdb_tmp;
	uint64_t offset;
	Int32 i;

	if (data == NULL || len <= 0) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL data ptr or len(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, len);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));
	osal_memset(&vdb_tmp, 0x00, sizeof(hb_vpu_drv_buffer_t));

	for (i = 0; i < MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].inuse == 1) {
			vdb_tmp = vdi->vpu_buffer_pool[i].vdb;
			if ((addr >= vdb_tmp.phys_addr) &&
				(addr < (vdb_tmp.phys_addr + vdb_tmp.size))) {
				vdb = vdb_tmp;
				break;
			}
		}
	}

	if (vdb.size == 0U) {
		VLOG(ERR, "%s %s address 0x%llx is not mapped address!!!\n",
			FILE_TAG, __FUNCTION__, addr);
		return -1;
	}

#if 0 //def CNM_FPGA_PLATFORM
	// to check some writing of common buffer
	if (vdb.phys_addr >= vdi->vpu_common_memory.phys_addr &&
		vdb.phys_addr < (vdi->vpu_common_memory.phys_addr + SIZE_COMMON))
	{
		if (PRODUCT_CODE_W_SERIES(vdi->product_code))
		{
			if (vdi_read_register(core_idx, W5_VCPU_CUR_PC) != 0)
			{
				VLOG(ERR, "not to permit writing common buffer addr=%x, size=%d\n", (int)vdb.phys_addr, (int)vdb.size);
				VLOG(ERR, "this process will be exit\n");
				exit(-1);
			}
		}
		else if (PRODUCT_CODE_NOT_W_SERIES(vdi->product_code)) {
		}
		else {
			VLOG(ERR, "Unknown product id : %08x\n", vdi->product_code);
			return -1;
		}
	}
#endif
#ifdef CUSTOMER_TEST_WRITE_ENDIAN_IN_ASIC
	unsigned char* data2;
	unsigned int   align_size;

	PhysicalAddress align_mask = DRAM_BUS_WIDTH - 1;
	align_size = (uint32_t)(((uint32_t)len + align_mask) & ~align_mask);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	data2 = osal_malloc(align_size);
	if (NULL == data2) {
		return 0;
	}

	osal_memcpy(data2, data, (size_t)len);
	swap_endian(core_idx, data2, (int32_t)align_size, endian);
	offset = addr - vdb.phys_addr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	osal_memcpy((void *)(vdb.virt_addr + offset), data2, align_size);

	osal_free(data2);
#else
	offset = addr - (uint64_t)vdb.phys_addr;
	swap_endian(core_idx, data, len, endian);
	osal_memcpy((void *)((uint64_t)vdb.virt_addr+offset), data, len);
#endif

	return len;
}

Int32 vdi_read_memory(Int32 core_idx, PhysicalAddress addr,
		    unsigned char *data, Int32 len, Int32 endian)
{
	vdi_info_t *vdi;
	hb_vpu_drv_buffer_t vdb, vdb_tmp;
	uint64_t offset;
	Int32 i;

	if (data == NULL || len <= 0) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL data ptr or len(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, len);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));
	osal_memset(&vdb_tmp, 0x00, sizeof(hb_vpu_drv_buffer_t));

	for (i = 0; i < MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].inuse == 1) {
			vdb_tmp = vdi->vpu_buffer_pool[i].vdb;
			if ((addr >= vdb_tmp.phys_addr) &&
				(addr < (vdb_tmp.phys_addr + vdb_tmp.size))) {
				vdb = vdb_tmp;
				break;
			}
		}
	}

	if (vdb.size == 0U) {
		VLOG(ERR, "%s %s address 0x%llx is not mapped address!!!\n",
			FILE_TAG, __FUNCTION__, addr);
		return -1;
	}

	offset = addr - (uint64_t)vdb.phys_addr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	osal_memcpy(data, (const void *)((uint64_t)vdb.virt_addr+offset), (size_t)len);
	swap_endian(core_idx, data, len,  endian);

	return len;
}

// #define RESERVED_WORK_MEMORY

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 vdi_allocate_dma_memory(Int32 core_idx, vpu_buffer_t * vb,
		MemTypes memTypes, Int32 inst_idx)
{
	vdi_info_t *vdi;
	Int32 i;
	Int32 ret = 0;
	uint64_t tmp;
	hb_vpu_drv_buffer_t vdb;
#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
	hb_vpu_ion_phys_map_t map = {0, };
#else
	hb_vpu_ion_fd_map_t map = {0, };
#endif
#endif
#if defined(J5) || defined(J6)
#ifdef J5
	hb_vpu_ion_phys_map_t phys_map = {0, };
#endif
#endif
	int64_t hbmem_flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	if (vb == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif
	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));

	// cache flags
#ifndef CONFIG_HOBOT_CODEC_PAC
	if ((memTypes == DEC_BS) || (memTypes == ENC_BS) ||
		(memTypes == ENC_SRC) || (memTypes == DEC_FB_LINEAR)) {
#endif
		tmp = (uint64_t)hbmem_flags | (uint64_t)HB_MEM_USAGE_CACHED;
		hbmem_flags = (int64_t)tmp;
#ifndef CONFIG_HOBOT_CODEC_PAC
	}
#endif
	vdb.size = vb->size;
	vdb.flags = (VPU_ION_FLAG << 12 | (uint32_t)inst_idx << 6 | (uint32_t)memTypes) << 16;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_ALLOCATE_PHYSICAL_MEMORY, &vdb, sizeof(vdb)) < 0) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate memory size=%d([error=%s]).\n",
			FILE_TAG, core_idx, inst_idx, vb->size, strerror(errno));
		return -1;
	}
	com_buf.flags = hbmem_flags;
	com_buf.phys_addr = vdb.phys_addr;
	com_buf.share_id = vdb.share_id;
	com_buf.size = vdb.size;

#if defined(J5) || defined(J6)
	if ((memTypes == DEC_WORK) || (memTypes == ENC_WORK)) {
#ifdef __linux__
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		vdb.virt_addr = (uint64_t)mmap(NULL, vdb.size, PROT_READ | PROT_WRITE,
				MAP_SHARED, vdi->vpu_fd, (__off_t)vdb.phys_addr);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if ((void *)vdb.virt_addr == MAP_FAILED) {
			VLOG(ERR, "%s[core%02d]%02d Fail to import memory with paddr, size=%d.\n.",
				FILE_TAG, core_idx, inst_idx, vb->size);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			(void)osal_ioctl(vdi->vpu_fd, VDI_IOCTL_FREE_PHYSICALMEMORY, &vdb, sizeof(vdb));
			return -1;
		}
#else	/* qnx */
		vdb.virt_addr = 0U;	// Not need access work buffer.
#endif	/* end of __linux__ */
		vdb.fd = 0;
		*vb = vdb;
	} else {
#endif
		ret = hb_mem_import_com_buf(&com_buf, &out_buf);
		if (ret != 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to import memory size=%d([error=%d]).\n.",
				FILE_TAG, core_idx, inst_idx, vb->size, ret);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			(void)osal_ioctl(vdi->vpu_fd, VDI_IOCTL_FREE_PHYSICALMEMORY, &vdb, sizeof(vdb));
			return -1;
		}
		vdb.fd = out_buf.fd;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		vdb.virt_addr = (uint64_t)out_buf.virt_addr;
		*vb = vdb;
		/*if (AllocateIonMemory(vb,
			(VPU_ION_FLAG << 16) | memTypes, inst_idx)) {
			return -1;
		}
		vdb.phys_addr = vb->phys_addr;
		vdb.size = vb->size;
		vdb.virt_addr = vb->virt_addr;
		*/
#if defined(J5) || defined(J6)
	}
	if ((memTypes == DEC_WORK) || (memTypes == ENC_WORK)) {
#ifdef J5
		phys_map.phys_addr = vb->phys_addr;
		phys_map.size = vb->size;
		if (vdi_map_ion_phys(core_idx, inst_idx, &phys_map) == 0) {
			vb->iova = phys_map.iova;
		} else {
			VLOG(ERR, "%s[core%02d]%02d %s:Fail to do map ion phys, fd=%d, physaddr=0x%llx, iova=0x%llx, virtaddr=0x%llx~0x%llx, "
				"size=%d\n", FILE_TAG, core_idx, inst_idx, __FUNCTION__,
				vb->fd, vb->phys_addr, vb->iova, vb->virt_addr,
				vb->virt_addr + vb->size, vb->size);
			(void)munmap((void *)vb->virt_addr, vb->size);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			(void)osal_ioctl(vdi->vpu_fd, VDI_IOCTL_FREE_PHYSICALMEMORY, &vdb, sizeof(vdb));
			return -1;
		}
#endif
	} else {
#endif
#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
		map.phys_addr = vb->phys_addr;
		map.size = vb->size;
		if (vdi_map_ion_phys(core_idx, inst_idx, &map) == 0) {
#else
#ifdef __linux__
		map.fd = vb->fd;
#else
		/* Notes: using shareid to support API in QNX */
		map.fd = vb->share_id;
#endif	/* end of __linux__ */
		if (vdi_map_ion_fd(core_idx, inst_idx, &map) == 0) {
#endif

			vb->iova = map.iova;
		} else {
			VLOG(ERR, "%s[core%02d]%02d %s:Fail to do map ion fd=%d, physaddr=0x%llx, iova=0x%llx, virtaddr=0x%llx~0x%llx, "
				"size=%d\n", FILE_TAG, core_idx, inst_idx, __FUNCTION__,
				vb->fd, vb->phys_addr, vb->iova, vb->virt_addr,
				vb->virt_addr + vb->size, vb->size);
			(void)hb_mem_free_buf(vb->fd);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			(void)osal_ioctl(vdi->vpu_fd, VDI_IOCTL_FREE_PHYSICALMEMORY, &vdb, sizeof(vdb));
			return -1;
		}
#if defined(J5) || defined(J6)
	}
#endif
#else
	vb->iova = vb->phys_addr;
#endif

	vmem_lock(core_idx);
	// TODO Modify this, if fail
	for (i=0; i<MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].inuse == 0) {
			vdi->vpu_buffer_pool[i].vdb = vdb;
			vdi->vpu_buffer_pool_count++;
			vdi->vpu_buffer_pool[i].inuse = 1;
			break;
		}
	}
	vmem_unlock(core_idx);
	if (MAX_VPU_BUFFER_POOL == i) {
		VLOG(ERR, "%s[core%02d]%02d Fail to find free poll "
			"vpu_buffer_pool_count=%d MAX_VPU_BUFFER_POOL=%d.\n",
			FILE_TAG, core_idx, inst_idx, vdi->vpu_buffer_pool_count, MAX_VPU_BUFFER_POOL);

#if defined(J5) || defined(J6)
		if ((memTypes == DEC_WORK) || (memTypes == ENC_WORK)) {
#ifdef J5
			(void)vdi_unmap_ion_phys(core_idx, &phys_map);
#endif
#ifdef __linux__
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			(void)munmap((void *)vb->virt_addr, vb->size);
#endif
		} else {
#endif
#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
			(void)vdi_unmap_ion_phys(core_idx, &map);
#else
			(void)vdi_unmap_ion_fd(core_idx, &map);
#endif
#endif
			(void)hb_mem_free_buf(vb->fd);
#if defined(J5) || defined(J6)
		}
#endif
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		(void)osal_ioctl(vdi->vpu_fd, VDI_IOCTL_FREE_PHYSICALMEMORY, &vdb, sizeof(vdb));
		return -1;
	}

	VLOG(INFO,
		"%s[core%02d]%02d %s:fd=%d, physaddr=0x%llx, iova=0x%llx, virtaddr=0x%llx~0x%llx, size=0x%x, memtype=%d, handle=0x%llx.\n",
		FILE_TAG, core_idx, inst_idx, __FUNCTION__, vb->fd, vb->phys_addr, vb->iova, vb->virt_addr,
		vb->virt_addr + vb->size, vb->size, memTypes, vb->handle);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint64_t vdi_get_dma_memory_free_size(Int32 core_idx)
{
	vdi_info_t *vdi;
	Int32 size;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return (uint64_t)-1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_GET_FREE_MEM_SIZE, &size, sizeof(size)) < 0) {
		VLOG(ERR, "%s Fail to get free memory size=%d([error=%s]).\n", FILE_TAG, size, strerror(errno));
		return 0U;
	}

	return (uint64_t)size;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 vdi_attach_dma_memory(Int32 core_idx, vpu_buffer_t *vb)
{
	vdi_info_t *vdi;
	Int32 i;
	hb_vpu_drv_buffer_t vdb;

	if (vb == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif
	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));

	vdb.size = vb->size;
	vdb.phys_addr = vb->phys_addr;
	vdb.base = vb->base;

	vdb.virt_addr = vb->virt_addr;

	vmem_lock(core_idx);
	for (i = 0; i < MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].vdb.phys_addr == vb->phys_addr) {
			vdi->vpu_buffer_pool[i].vdb = vdb;
			vdi->vpu_buffer_pool[i].inuse = 1;
			break;
		} else {
			if (vdi->vpu_buffer_pool[i].inuse == 0) {
				vdi->vpu_buffer_pool[i].vdb = vdb;
				vdi->vpu_buffer_pool_count++;
				vdi->vpu_buffer_pool[i].inuse = 1;
				break;
			}
		}
	}
	vmem_unlock(core_idx);

	if (i == MAX_VPU_BUFFER_POOL) {
		VLOG(ERR, "%s <%s:%d> Fail to find free buffer pool.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_dettach_dma_memory(Int32 core_idx, vpu_buffer_t *vb)
{
	vdi_info_t *vdi;
	Int32 i;

	if (vb == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif
	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (vb->size == 0U) {
		VLOG(ERR, "%s Invalid vb size %d.\n", FILE_TAG, vb->size);
		return -1;
	}

	vmem_lock(core_idx);
	for (i = 0; i < MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].vdb.phys_addr == vb->phys_addr) {
			vdi->vpu_buffer_pool[i].inuse = 0;
			vdi->vpu_buffer_pool_count--;
			break;
		}
	}
	vmem_unlock(core_idx);

	if (i == MAX_VPU_BUFFER_POOL) {
		VLOG(ERR, "%s <%s:%d> Fail to find specified buffer pool.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

	return 0;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void vdi_free_dma_memory(Int32 core_idx, vpu_buffer_t * vb,
		MemTypes memTypes, Int32 inst_idx)
{
	vdi_info_t *vdi;
	Int32 i;
	hb_vpu_drv_buffer_t vdb;
#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
	hb_vpu_ion_phys_map_t map = {0, };
#else
	hb_vpu_ion_fd_map_t map = {0, };
#endif
#endif
#ifdef J5
	hb_vpu_ion_phys_map_t phys_map = {0, };
#endif

	if (vb == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return;
	}

#ifdef USE_ION
	if (vdi->ion_fd < 0) {
		VLOG(ERR, "%s[core%02d]%02d Fail to free dma memory.\n", FILE_TAG, core_idx, inst_idx);
		return;
	}
#endif
	osal_memset(&vdb, 0x00, sizeof(hb_vpu_drv_buffer_t));

	VLOG(INFO,
		"%s[core%02d]%02d %s:fd=%d, physaddr=0x%llx, iova=0x%llx, virtaddr=0x%llx~0x%llx, size=0x%x,  memtype=%d, handle=0x%llx\n",
		FILE_TAG, core_idx, inst_idx, __FUNCTION__, vb->fd, vb->phys_addr, vb->iova, vb->virt_addr,
		vb->virt_addr + vb->size, vb->size, memTypes, vb->handle);

	vmem_lock(core_idx);
	for (i = 0; i < MAX_VPU_BUFFER_POOL; i++) {
		if (vdi->vpu_buffer_pool[i].vdb.phys_addr == vb->phys_addr) {
			vdi->vpu_buffer_pool[i].inuse = 0;
			vdi->vpu_buffer_pool_count--;
			vdb = vdi->vpu_buffer_pool[i].vdb;
			break;
		}
	}
	vmem_unlock(core_idx);

	if (vdb.size == 0U) {
		VLOG(ERR, "%s[core%02d]%02d invalid buffer to free address = 0x%llx\n",
			FILE_TAG, core_idx, inst_idx, vdb.virt_addr);
		return;
	}

#if defined(J5) || defined(J6)
	if ((memTypes == DEC_WORK) || (memTypes == ENC_WORK)) {
#ifdef J5
		phys_map.phys_addr = vb->phys_addr;
		phys_map.iova = vb->iova;
		phys_map.size = vb->size;
		if (vdi_unmap_ion_phys(core_idx, &phys_map) == 0) {
			vb->iova = 0;
		} else {
			VLOG(ERR, "%s[core%02d]%02d %s:Fail to vdi_unmap_ion_phys fd=%d, physaddr=0x%llx, iova=0x%llx"
				"virtaddr=0x%llx~0x%llx, size=%d\n", FILE_TAG, core_idx, inst_idx, __FUNCTION__,
				vb->fd, vb->phys_addr, vb->iova, vb->virt_addr,
				vb->virt_addr + vb->size, vb->size);
		}
#endif
#ifdef __linux__
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		(void)munmap((void *)vb->virt_addr, vb->size);
#endif
	} else {
#endif
#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
		map.phys_addr = vb->phys_addr;
		map.iova = vb->iova;
		map.size = vb->size;
		if (vdi_unmap_ion_phys(core_idx, &map) == 0) {
#else
#ifdef __linux__
		map.fd = vb->fd;
#else
		/* Notes: using shareid to support API in QNX */
		map.fd = vb->share_id;
#endif
		map.iova = vb->iova;
		if (vdi_unmap_ion_fd(core_idx, &map) == 0) {
#endif
			vb->iova = 0;
		} else {
			VLOG(ERR, "%s[core%02d]%02d %s:Fail to vdi_unmap_ion_fd=%d, physaddr=0x%llx, iova=0x%llx"
				"virtaddr=0x%llx~0x%llx, size=%d\n", FILE_TAG, core_idx, inst_idx, __FUNCTION__,
				vb->fd, vb->phys_addr, vb->iova, vb->virt_addr,
				vb->virt_addr + vb->size, vb->size);
		}
#endif
		if (hb_mem_free_buf(vb->fd) != 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to free fd=%d\n",
				FILE_TAG, core_idx, inst_idx, vb->fd);
		}
#if defined(J5) || defined(J6)
	}
#endif

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_FREE_PHYSICALMEMORY, &vdb, sizeof(vdb)) < 0) {
		VLOG(ERR, "%s[core%02d]%02d Fail to free physical memory([error=%s]).\n",
			FILE_TAG, core_idx, inst_idx, strerror(errno));
	}
	//ReleaseIonMemory(vb);

	osal_memset(vb, 0, sizeof(vpu_buffer_t));
}

#ifdef USE_ION
Int32 vdi_invalidate_dma_memory(Int32 core_idx, vpu_buffer_t * vb,
		Uint32 offset, Uint32 size, MemTypes memTypes, Int32 inst_idx)
{
	vdi_info_t *vdi;
	Int32 ret;

	if (vb == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (vdi->ion_fd < 0) {
		VLOG(ERR, "%s[core%02d]%02d Invalid ion fd %d.\n", FILE_TAG, core_idx, inst_idx, vdi->ion_fd);
		return -1;
	}

	ret = InvalidateIonMemory(vb, offset, size);
	if (ret < 0) {
		VLOG(ERR, "%s[core%02d]%02d Fail to invalidate ion memory.\n", FILE_TAG, core_idx, inst_idx);
	}

	return ret;
}

Int32 vdi_flush_dma_memory(Int32 core_idx, vpu_buffer_t * vb,
		Uint32 offset, Uint32 size, MemTypes memTypes, Int32 inst_idx)
{
	vdi_info_t *vdi;
	Int32 ret;

	if (vb == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

#ifdef SUPPORT_MULTI_CORE_IN_ONE_DRIVER
	core_idx = 0;
#endif

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (vdi->ion_fd < 0) {
		VLOG(ERR, "%s[core%02d]%02d Invalid ion fd %d.\n", FILE_TAG, core_idx, inst_idx, vdi->ion_fd);
		return -1;
	}

	ret = FlushIonMemory(vb, offset, size);
	if (ret < 0) {
		VLOG(ERR, "%s[core%02d]%02d Fail to flush ion memory.\n", FILE_TAG, core_idx, inst_idx);
	}

	return ret;
}
#endif
Int32 vdi_get_sram_memory(Int32 core_idx, vpu_buffer_t *vb)
{
	vdi_info_t *vdi = NULL;
	vpu_buffer_t vdb;
	Uint32 sram_size = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	osal_memset(&vdb, 0x00, sizeof(vpu_buffer_t));

	switch (vdi->product_code) {
	case WAVE410_CODE:
	case WAVE4102_CODE:
	case WAVE510_CODE:
		sram_size = VDI_WAVE410_SRAM_SIZE; break;
	case WAVE420_CODE:
		sram_size = VDI_WAVE420_SRAM_SIZE; break;
	case WAVE420L_CODE:
		sram_size = VDI_WAVE420L_SRAM_SIZE; break;
	case BODA7503_CODE:
	case CODA7542_CODE:
	case BODA950_CODE:
	case CODA960_CODE:
	case CODA980_CODE:
	// 4K : 0x34600, FHD : 0x17D00
		sram_size = 0x34600; break;
	case WAVE511_CODE:
	/* 10bit profile : 8Kx8K -> 129024, 4Kx2K -> 64512
	 */
		sram_size = 0x1F800; break;
	case WAVE517_CODE:
	/* 10bit profile : 8Kx8K -> 272384, 4Kx2K -> 104448
	 */
		sram_size = 0x42800; break;
	case WAVE537_CODE:
	/* 10bit profile : 8Kx8K -> 272384, 4Kx2K -> 104448
	 */
		sram_size = 0x42800; break;
	case WAVE521_CODE:
	/* 10bit profile : 8Kx8K -> 126976, 4Kx2K -> 63488
	 */
		sram_size = 0x1F000; break;
	case WAVE521E1_CODE:
	/* 10bit profile : 8Kx8K -> 126976, 4Kx2K -> 63488
	 */
		sram_size = 0x1F000; break;
	case WAVE521C_CODE:
	/* 10bit profile : 8Kx8K -> 129024, 4Kx2K -> 64512
	 * NOTE: Decoder > Encoder
	 */
		sram_size = 0x1F800; break;
	case WAVE521C_DUAL_CODE:
	/* 10bit profile : 8Kx8K -> 129024, 4Kx2K -> 64512
	 * NOTE: Decoder > Encoder
	 */
		sram_size = 0x1F800; break;
	default:
		VLOG(ERR, "[VDI] check product_code(%x)\n", vdi->product_code);
		break;
	}

	// if we can know the sram address directly in vdi layer, we use it first for sdram address
	vb->phys_addr = VDI_SRAM_BASE_ADDR + ((uint64_t)core_idx * (uint64_t)sram_size);    // HOST can set DRAM base addr to VDI_SRAM_BASE_ADDR.
	vb->size = sram_size;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_set_clock_gate(Int32 core_idx, Int32 enable)
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (PRODUCT_CODE_W_SERIES((int32_t)vdi->product_code)) {
		return 0;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_SET_CLOCK_GATE, &enable, sizeof(enable)) < 0) {
		VLOG(ERR, "%s Fail to set clock %d[error=%s]).\n", FILE_TAG, enable, strerror(errno));
		return -1;
	}
	vdi->clock_state = enable;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_get_clock_gate(Int32 core_idx)
{
	vdi_info_t *vdi;
	Int32 ret;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	ret = vdi->clock_state;
	return ret;
}

static Int32 get_pc_addr(Uint32 product_code)
{
	Int32 ret;
	if (PRODUCT_CODE_W_SERIES((int32_t)product_code)) {
		ret = W5_VCPU_CUR_PC;
	} else {
		VLOG(ERR, "Unknown product id : %08x\n", product_code);
		ret = W4_VCPU_CUR_PC;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 vdi_wait_bus_busy(Int32 core_idx, Int32 timeout, Uint32 gdi_busy_flag)
{
	Uint64 elapse, cur;
	Uint32 pc;
	vdi_info_t *vdi;
	vdi = &s_vdi_info[core_idx];

	elapse = osal_gettime();
	pc = (uint32_t)get_pc_addr(vdi->product_code);
	while(1)
	{
#ifdef SUPPORT_SW_UART_ON_NONOS
		SwUartHandler(NULL);
#endif
		if (PRODUCT_CODE_W_SERIES((int32_t)vdi->product_code)) {
#ifdef J6
			Uint32 gdi_status_check_value = 0x00ff1f3f;
#else
			Uint32 gdi_status_check_value = 0x3f;
#endif
			if (vdi_fio_read_register(core_idx, gdi_busy_flag) == gdi_status_check_value) break;
		}
		else if (PRODUCT_CODE_W_SERIES((int32_t)vdi->product_code)) {
			if (vdi_fio_read_register(core_idx, gdi_busy_flag) == 0x738U) break;
		}
		else if (PRODUCT_CODE_NOT_W_SERIES((int32_t)vdi->product_code)) {
			if (vdi_read_register(core_idx, gdi_busy_flag) == 0x77U) break;
		}
		else {
			VLOG(ERR, "Unknown product id : %08x\n", vdi->product_code);
			return -1;
		}

		if (timeout > 0) {
			cur = osal_gettime();

			if ((cur - elapse) > (uint64_t)timeout) {
				print_busy_timeout_status((uint32_t)core_idx, vdi->product_code, pc);
				return -1;
			}
		}
	}
	return 0;
}

Int32 vdi_wait_vpu_busy(Int32 core_idx, Int32 timeout, Uint32 addr_bit_busy_flag)
{
	Uint64 elapse, cur;
	Uint32 pc;
	vdi_info_t *vdi;
	vdi = &s_vdi_info[core_idx];

	elapse = osal_gettime();
	pc = (uint32_t)get_pc_addr(vdi->product_code);
	if (pc == (Uint32)-1)
		return -1;

	while(1)
	{
#ifdef SUPPORT_SW_UART_ON_NONOS
		SwUartHandler(NULL);
#endif
		if (vdi_read_register(core_idx, addr_bit_busy_flag) == 0U)
			break;

		if (timeout > 0) {
			cur = osal_gettime();

			if ((cur - elapse) > (uint64_t)timeout) {
				print_busy_timeout_status((uint32_t)core_idx, vdi->product_code, pc);
				return -1;
			}
		}
	}
	return 0;
}

Int32 vdi_wait_vcpu_bus_busy(Int32 core_idx, Int32 timeout, Uint32 gdi_busy_flag)
{
	Uint64 elapse, cur;
	Uint32 pc;
	vdi_info_t *vdi;
	vdi = &s_vdi_info[core_idx];

	elapse = osal_gettime();

	pc = (uint32_t)get_pc_addr(vdi->product_code);
	if (pc == (Uint32)-1)
		return -1;

	while(1)
	{
#ifdef SUPPORT_SW_UART_ON_NONOS
		SwUartHandler(NULL);
#endif
		if (vdi_fio_read_register(core_idx, gdi_busy_flag) == 0x00U)
			break;
		if (timeout > 0) {
			cur = osal_gettime();

			if ((cur - elapse) > (uint64_t)timeout) {
				print_busy_timeout_status((uint32_t)core_idx, vdi->product_code, pc);
				return -1;
			}
		}
	}
	return 0;
}

#ifdef SUPPORT_MULTI_INST_INTR
Int32 vdi_wait_interrupt(Int32 core_idx, Int32 inst_idx, Int32 timeout)
#else
Int32 vdi_wait_interrupt(Int32 core_idx, Int32 timeout)
#endif
{
	Int32 intr_reason = 0;
#ifdef SUPPORT_INTERRUPT
	Int32 ret;
#endif
	vdi_info_t *vdi;
	hb_vpu_drv_intr_t intr_info = {0, };

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

#ifdef SUPPORT_INTERRUPT
	intr_info.timeout     = (uint32_t)timeout;
	intr_info.intr_reason = 0;
#ifdef SUPPORT_MULTI_INST_INTR
	intr_info.intr_inst_index = inst_idx;
#endif
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_WAIT_INTERRUPT, (void*)&intr_info, sizeof(intr_info));
	if (ret != 0) {
		return -1;
	}
	intr_reason = intr_info.intr_reason;
#else
	struct timeval  tv = {0};
	Uint32          int_sts_reg;
	Uint32          int_reason_reg;
	Uint64          startTime, endTime;

	UNREFERENCED_PARAMETER(intr_info);

	if (PRODUCT_CODE_W_SERIES(vdi->product_code)) {
		int_sts_reg = W5_VPU_VPU_INT_STS;
	} else if (PRODUCT_CODE_NOT_W_SERIES(vdi->product_code)) {
		int_sts_reg = BIT_INT_STS;
	} else {
		VLOG(ERR, "%s Unknown product id : %08x\n", FILE_TAG, vdi->product_code);
		return -1;
	}

	if (PRODUCT_CODE_W_SERIES(vdi->product_code)) {
		int_reason_reg = W5_VPU_VINT_REASON;
	} else {
		int_reason_reg = BIT_INT_REASON;
	}

	startTime = osal_gettime();
	while (TRUE) {
#ifdef SUPPORT_SW_UART_ON_NONOS
		SwUartHandler(NULL);
#endif
		if (vdi_read_register(core_idx, int_sts_reg)) {
			if ((intr_reason = vdi_read_register(core_idx, int_reason_reg))) {
				if (PRODUCT_CODE_W_SERIES(vdi->product_code)) {
					vdi_write_register(core_idx, W5_VPU_VINT_REASON_CLR, intr_reason);
					vdi_write_register(core_idx, W5_VPU_VINT_CLEAR, 0x1);
				} else {
					vdi_write_register(core_idx, BIT_INT_CLEAR, 0x1);
				}
				break;
			}
		}
		endTime = osal_gettime();
		if (timeout > 0 && (endTime-startTime) >= timeout) {
			return -1;
		}
	}
#endif

	return intr_reason;
}

//------------------------------------------------------------------------------
// LOG & ENDIAN functions
//------------------------------------------------------------------------------

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 vdi_get_system_endian(Int32 core_idx)
{
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (PRODUCT_CODE_W_SERIES((int32_t)vdi->product_code)) {
		return (int32_t)VDI_128BIT_BUS_SYSTEM_ENDIAN;
	}
	if(PRODUCT_CODE_NOT_W_SERIES((int32_t)vdi->product_code)) {
		return (int32_t)VDI_SYSTEM_ENDIAN;
	}
	VLOG(ERR, "%s, Unknown product id : %08x\n", FILE_TAG, vdi->product_code);

	return -1;
}

Int32 vdi_convert_endian(Int32 core_idx, Uint32 endian)
{
	vdi_info_t *vdi;
	uint32_t tmp;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (PRODUCT_CODE_W_SERIES((int32_t)vdi->product_code)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		switch (endian) {
		case (uint32_t)VDI_LITTLE_ENDIAN:
			endian = 0x00U;
			break;
		case (uint32_t)VDI_BIG_ENDIAN:
			endian = 0x0fU;
			break;
		case (uint32_t)VDI_32BIT_LITTLE_ENDIAN:
			endian = 0x04U;
			break;
		case (uint32_t)VDI_32BIT_BIG_ENDIAN:
			endian = 0x03U;
			break;
		default:
			// use input value
			break;
		}
	} else if(PRODUCT_CODE_NOT_W_SERIES((int32_t)vdi->product_code)) {
	} else {
		VLOG(ERR, "%s Unknown product id : %08x\n", FILE_TAG, vdi->product_code);
		return -1;
	}

	tmp = endian & 0x0fU;
	return (int32_t)tmp;
}

static Uint32 convert_endian_coda9_to_wave4(Uint32 endian)
{
	Uint32 converted_endian = endian;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	switch(endian) {
	case (uint32_t)VDI_LITTLE_ENDIAN:
		converted_endian = 0U;
		break;
	case (uint32_t)VDI_BIG_ENDIAN:
		converted_endian = 7U;
		break;
	case (uint32_t)VDI_32BIT_LITTLE_ENDIAN:
		converted_endian = 4U;
		break;
	case (uint32_t)VDI_32BIT_BIG_ENDIAN:
		converted_endian = 3U;
		break;
	default:
		VLOG(ERR, "%s Unknown EndianMode\n", FILE_TAG);
		break;
	}

	return converted_endian;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 swap_endian(Int32 core_idx, unsigned char *data, Int32 len, Int32 endian)
{
	vdi_info_t *vdi;
	Int32 changes;
	Int32 sys_endian;
	uint32_t tmp;
	BOOL byteChange, wordChange, dwordChange, lwordChange;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (PRODUCT_CODE_W_SERIES((int32_t)vdi->product_code)) {
		sys_endian = (int32_t)VDI_128BIT_BUS_SYSTEM_ENDIAN;
	}
	else if(PRODUCT_CODE_NOT_W_SERIES((int32_t)vdi->product_code)) {
		sys_endian = (int32_t)VDI_SYSTEM_ENDIAN;
	} else {
		VLOG(ERR, "%s Unknown product id : %08x\n", FILE_TAG, vdi->product_code);
		return -1;
	}

	endian     = vdi_convert_endian(core_idx, (uint32_t)endian);
	sys_endian = vdi_convert_endian(core_idx, (uint32_t)sys_endian);
	if (endian == sys_endian) {
		return 0;
	}

	if (PRODUCT_CODE_W_SERIES((int32_t)vdi->product_code)) {
	}
	else if (PRODUCT_CODE_NOT_W_SERIES((int32_t)vdi->product_code)) {
		endian     = (int32_t)convert_endian_coda9_to_wave4((uint32_t)endian);
		sys_endian = (int32_t)convert_endian_coda9_to_wave4((uint32_t)sys_endian);
	} else {
		VLOG(ERR, "%s Unknown product id : %08x\n", FILE_TAG, vdi->product_code);
		return -1;
	}

	tmp = (uint32_t)endian ^ (uint32_t)sys_endian;
	changes     = (int32_t)tmp;
	byteChange  = (((uint32_t)changes&0x01U) != 0U);
	wordChange  = (((uint32_t)changes&0x02U) == 0x02U);
	dwordChange = (((uint32_t)changes&0x04U) == 0x04U);
	lwordChange = (((uint32_t)changes&0x08U) == 0x08U);

	if (byteChange) {
		byte_swap(data, len);
	}
	if (wordChange) {
		word_swap(data, len);
	}
	if (dwordChange) {
		dword_swap(data, len);
	}
	if (lwordChange) {
		lword_swap(data, len);
	}

	return 1;
}

Int32 vdi_allocate_instance_id(Int32 core_idx)
{
	hb_vpu_drv_inst_t inst_info = {0, };
	vdi_info_t *vdi;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	inst_info.core_idx = (uint32_t)core_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_ALLOCATE_INSTANCE_ID, &inst_info, sizeof(inst_info)) < 0) {
		VLOG(ERR, "%s Fail to allocate instance id([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	if (inst_info.inst_idx >= MAX_NUM_VPU_INSTANCE) {
		VLOG(ERR, "%s Invalid allocated instance idx %d.\n", FILE_TAG, inst_info.inst_idx);
		return -1;
	}

	return (int32_t)inst_info.inst_idx;
}

Int32 vdi_free_instance_id(Int32 core_idx, Int32 inst_idx)
{
	vdi_info_t *vdi;
	hb_vpu_drv_inst_t inst_info = { 0, };

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_VPU_INSTANCE) || (inst_idx < 0)) {
		VLOG(ERR, "%s <%s:%d> Invalid instance idx(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	inst_info.inst_idx = (uint32_t)inst_idx;
	inst_info.core_idx = (uint32_t)core_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(vdi->vpu_fd, VDI_IOCTL_FREE_INSTANCE_ID, &inst_info, sizeof(inst_info)) < 0) {
		VLOG(ERR, "%s Fail to free instance id([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return 0;
}

Int32 vdi_open_poll_fd(Int32 core_idx, Int32 inst_idx, Int32 reason, Int32 *pollFd)
{
	Int32 ret, fd;
	char dev_name[MAX_FILE_PATH];
	hb_vpu_drv_intr_t intr_info = {0, };
#ifdef CONFIG_HOBOT_CODEC_PAC
	char *pac_bus_id;
#endif

	if ((core_idx >= MAX_NUM_VPU_CORE) || (pollFd == NULL)) {
		VLOG(ERR, "%s Invalid core index(%d) or pollfd ptr(%p).\n", FILE_TAG, core_idx, pollFd);
		return -1;
	}

#ifdef CONFIG_HOBOT_CODEC_PAC
	pac_bus_id = getenv(ENV_CODEC_PAC_BUS_ID);
	(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s%s", VPU_DEV_NAME, pac_bus_id);
#else
	(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s", VPU_DEV_NAME);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (core_idx > 0) {
		(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s%d", VPU_DEV_NAME, core_idx);
	}
#endif
#endif
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	fd = open(dev_name, O_RDWR|O_CLOEXEC);
	if (fd < 0) {
		VLOG(ERR, "%s Fail to open vpu driver([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	intr_info.timeout = 0;
	intr_info.intr_reason = reason;
	intr_info.intr_inst_index = inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(fd, VDI_IOCTL_POLL_WAIT_INSTANCE, (void *)&intr_info, sizeof(intr_info));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to set poll instance([error=%s]).\n", FILE_TAG, strerror(errno));
		close(fd);
		return -1;
	}
	*pollFd = fd;

	return 0;
}

Int32 vdi_close_poll_fd(Int32 core_idx, Int32 pollFd)
{
	Int32 ret = 0;

	if ((core_idx >= MAX_NUM_VPU_CORE) || (pollFd <= 0)) {
		VLOG(ERR, "%s Invalid core index(%d) or pollfd(%d).\n", FILE_TAG, core_idx, pollFd);
		return -1;
	}

	ret = close(pollFd);
	if (ret != 0) {
		VLOG(ERR, "%s Fail to close poll fd %d([error=%s]).\n", FILE_TAG, pollFd, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 vdi_signal_poll_fd(Int32 core_idx, Int32 inst_idx, Int32 reason)
{
	vdi_info_t *vdi;
	Int32 ret = 0;
	hb_vpu_drv_intr_t intr_info = {0, };

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_VPU_INSTANCE) || (inst_idx < 0)) {
		VLOG(ERR, "%s <%s:%d> Invalid instance idx(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	intr_info.timeout = 0;
	intr_info.intr_reason = reason;
	intr_info.intr_inst_index = inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_POLL_WAIT_INSTANCE, (void *)&intr_info, sizeof(intr_info));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to signal poll instance([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 vdi_set_mc_ctx_info(Int32 core_idx, Int32 inst_idx, hb_vpu_ctx_info_t * config)
{
	vdi_info_t *vdi;
	Int32 ret = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (config == NULL) {
		VLOG(ERR, "%s Invalid NULL config ptr.\n", FILE_TAG);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_VPU_INSTANCE) || (inst_idx < 0)) {
		VLOG(ERR, "%s <%s:%d> Invalid instance idx(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_SET_CTX_INFO, (void *)config, sizeof(*config));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to set ctx information([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 vdi_set_mc_status(Int32 core_idx, Int32 inst_idx, hb_vpu_status_info_t * status)
{
	vdi_info_t *vdi;
	Int32 ret = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (status == NULL) {
		VLOG(ERR, "%s Invalid NULL status ptr.\n", FILE_TAG);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_VPU_INSTANCE) || (inst_idx < 0)) {
		VLOG(ERR, "%s <%s:%d> Invalid instance idx(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_SET_STATUS_INFO, (void *)status, sizeof(*status));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to set status information([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 vdi_map_ion_fd(Int32 core_idx, Int32 inst_idx, hb_vpu_ion_fd_map_t * map)
{
	vdi_info_t *vdi;
	Int32 ret = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (map == NULL) {
		VLOG(ERR, "%s Invalid NULL map ptr.\n", FILE_TAG);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_VPU_INSTANCE) || (inst_idx < 0)) {
		VLOG(ERR, "%s <%s:%d> Invalid instance idx(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_MAP_ION_FD, (void *)map, sizeof(*map));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to map ion fd %d([error=%s]).\n", FILE_TAG, map->fd, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 vdi_unmap_ion_fd(Int32 core_idx, hb_vpu_ion_fd_map_t * unmap)
{
	vdi_info_t *vdi;
	Int32 ret = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (unmap == NULL) {
		VLOG(ERR, "%s Invalid NULL unmap ptr.\n", FILE_TAG);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_UNMAP_ION_FD, (void *)unmap, sizeof(*unmap));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to unmap ion phys([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 vdi_map_ion_phys(Int32 core_idx, Int32 inst_idx, hb_vpu_ion_phys_map_t * map)
{
	vdi_info_t *vdi;
	Int32 ret = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (map == NULL) {
		VLOG(ERR, "%s Invalid NULL map ptr.\n", FILE_TAG);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_VPU_INSTANCE) || (inst_idx < 0)) {
		VLOG(ERR, "%s <%s:%d> Invalid instance idx(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_MAP_ION_PHYS, (void *)map, sizeof(*map));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to map ion phys([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 vdi_unmap_ion_phys(Int32 core_idx, hb_vpu_ion_phys_map_t * unmap)
{
	vdi_info_t *vdi;
	Int32 ret = 0;

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return -1;
	}

	if (unmap == NULL) {
		VLOG(ERR, "%s Invalid NULL unmap ptr.\n", FILE_TAG);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_UNMAP_ION_PHYS, (void *)unmap, sizeof(*unmap));
	if (ret != 0) {
		VLOG(ERR, "%s Fail to unmap ion phys([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
Int32 vdi_set_enc_dec_pic_fifo(Int32 core_idx, CodecInst* instance)
{
	vdi_info_t *vdi;
	Int32 ret = (Int32)RETCODE_SUCCESS;
	hb_vpu_prio_enc_data_t enc_data = {0, };

	vdi = vdi_get_vdi(core_idx);
	if (vdi == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid vdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, vdi);
		return (Int32)RETCODE_FAILURE;
	}

	enc_data.inst_idx = (uint32_t)instance->instIndex;
	enc_data.priority = (uint32_t)instance->cmd_prio;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(vdi->vpu_fd, VDI_IOCTL_SET_ENC_DEC_PIC, (void *)&enc_data, sizeof(enc_data));
	if (ret != RETCODE_SUCCESS) {
		if (ret == (Int32)RETCODE_CMD_IN_PROCESS) {
			VLOG(WARN, "%s%02d <%s:%d> Command in process now.\n", FILE_TAG, enc_data.inst_idx, __FUNCTION__, __LINE__);
		} else if (ret == (Int32)RETCODE_CMD_QUEUE_NOT_READY) {
			VLOG(TRACE, "%s%02d <%s:%d> Command queue is not ready now.\n", FILE_TAG, enc_data.inst_idx, __FUNCTION__, __LINE__);
		} else if (ret == (Int32)RETCODE_FAILURE) {
			VLOG(ERR, "%s%02d <%s:%d> Timeout to queue this command.\n", FILE_TAG, enc_data.inst_idx, __FUNCTION__, __LINE__);
		} else {
			ret = (Int32)RETCODE_FAILURE;
			VLOG(ERR, "%s%02d <%s:%d> Failed to queue this command.\n", FILE_TAG, enc_data.inst_idx, __FUNCTION__, __LINE__);
		}
	}
	return ret;
}
#endif

// for codec node
Int32 vdi_open_codec_node(char *name)
{
	return open(name, O_RDWR);
}

Int32 vdi_codec_vpf_bind(Int32 fd, Int32 *channel_idx)
{
	Int32 ret = 0;
	_vpf_ext_ctrl_t ext_ctrl;

	if (fd < 0) {
		VLOG(ERR, "invalid param: %d", fd);
		return ret;
	}

	ext_ctrl.id = CODEC_CMD_BIND_VCTX;
	ext_ctrl.arg = channel_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(fd, VIO_IOC_SET_CTRL, &ext_ctrl, sizeof(ext_ctrl));
	if (ret < 0) {
		VLOG(ERR, "failed to ioctl: VIO_IOC_SET_CTRL (%d - %s)\n",
				errno, strerror(errno));
		return ret;
	}

	return 0;
}

Int32 vdi_codec_vpf_get_cfg(Int32 fd, Int32 *num_frames)
{
	Int32 ret = 0;
	_vpf_ext_ctrl_t ext_ctrl;

	if ((fd < 0) || (num_frames == NULL)) {
		VLOG(ERR, "invalid param: %d", fd);
		return ret;
	}

	ext_ctrl.id = CODEC_CMD_GET_CFG;
	ext_ctrl.arg = num_frames;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(fd, VIO_IOC_SET_CTRL, &ext_ctrl, sizeof(ext_ctrl));
	if (ret < 0) {
		VLOG(ERR, "failed to ioctl: VIO_IOC_SET_CTRL (%d - %s)\n",
				errno, strerror(errno));
		return ret;
	}

	return 0;
}

Int32 vdi_codec_vpf_dqbuf(Int32 fd, frame_desc_t *frameinfo)
{
	Int32 ret = 0;
	_vpf_ext_ctrl_t ext_ctrl;

	if ((fd < 0) || (frameinfo == NULL)) {
		VLOG(ERR, "invalid param: %d", fd);
		return ret;
	}

	ext_ctrl.id = CODEC_CMD_DQBUF;
	ext_ctrl.arg = frameinfo;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(fd, VIO_IOC_SET_CTRL, &ext_ctrl, sizeof(ext_ctrl));
	if (ret < 0) {
		if (errno != ETIMEDOUT) {
			VLOG(ERR, "failed to codec_vpf_dqbuf (%d - %s)\n",
				errno, strerror(errno));
		} else {
			ret = HB_MEDIA_ERR_WAIT_TIMEOUT;
		}
	}

	return ret;
}

Int32 vdi_codec_vpf_qbuf(Int32 fd, frame_desc_t *frameinfo)
{
	Int32 ret = 0;
	_vpf_ext_ctrl_t ext_ctrl;

	if ((fd < 0) || (frameinfo == NULL)) {
		VLOG(ERR, "invalid param: %d", fd);
		return ret;
	}

	ext_ctrl.id = CODEC_CMD_QBUF;
	ext_ctrl.arg = frameinfo;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(fd, VIO_IOC_SET_CTRL, &ext_ctrl, sizeof(ext_ctrl));
	if (ret < 0) {
		if (errno != ETIMEDOUT) {
			VLOG(ERR, "failed to codec_vpf_qbuf (%d - %s)\n",
				errno, strerror(errno));
		} else {
			ret = HB_MEDIA_ERR_WAIT_TIMEOUT;
		}
	}

	return ret;
}

Int32 vdi_codec_vpf_querybuf(Int32 fd, struct vbuf_group_info *buffer)
{
	Int32 ret = 0;
	_vpf_ext_ctrl_t ext_ctrl;
	vbuf_attr_t *buf_attr;
	struct vbuf_info *info;
	Int32 i, j;

	if (fd < 0 || buffer == NULL) {
		VLOG(ERR, "invalid param: %d", fd);
		return ret;
	}

	ext_ctrl.id = CODEC_CMD_QUERYBUF;
	ext_ctrl.arg = buffer;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(fd, VIO_IOC_SET_CTRL, &ext_ctrl, sizeof(ext_ctrl));
	if (ret < 0) {
		VLOG(ERR, "failed to ioctl: VIO_IOC_SET_CTRL (%d - %s)\n",
				errno, strerror(errno));
		return ret;
	}

	for (i = 0; i < HB_LAYER_MAXIMUM; i++) {
		if ((1UL << (uint32_t)i & buffer->bit_map) == 0U)
			continue;
		info = &buffer->info[i];
		buf_attr = &info->buf_attr;
		for (j = 0; j < (int32_t)buf_attr->planecount; j++) {
			VLOG(INFO, "plane%d %d 0x%lx 0x%lu\n", j, info->share_id[j], info->paddr[j], info->planeSize[j]);
		}
		VLOG(INFO, "fmt:%d, w:%d, ws:%d, h:%d, vs:%d, contig:%d, pl:%d\n",
            buf_attr->format, buf_attr->width, buf_attr->wstride, buf_attr->height,
			buf_attr->vstride, buffer->is_contig, buf_attr->planecount);
	}

	return 0;
}
