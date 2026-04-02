/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#ifdef    _KERNEL_
#include <linux/delay.h>
#endif
#include <fcntl.h>        /* fcntl */
#include <pthread.h>
#include <sys/mman.h>        /* mmap */
#include <sys/ioctl.h>        /* fopen/fread */
#include <sys/types.h>
#ifdef __linux__
#include <sys/errno.h>        /* fopen/fread */
#else
#include <errno.h>
#endif
#include "../jdi.h"
#include "vdi_osal.h"
#include "vputypes.h"
#include "regdefine.h"
#ifdef JDI_USE_ION
#include "main_helper.h"
#endif
#include "hb_mem_mgr.h"

#define JDI_INSTANCE_POOL_SIZE          sizeof(hb_jpu_drv_instance_pool_t)

#ifdef JPU_USE_MUTEX_IN_KERNEL_SPACE
#elif defined(JPU_USE_SHARE_SEM_BT_KERNEL_AND_USER)
typedef void * MUTEX_HANDLE;
#define JDI_INSTANCE_POOL_TOTAL_SIZE    (JDI_INSTANCE_POOL_SIZE + (sizeof(MUTEX_HANDLE) * JDI_NUM_LOCK_HANDLES))
#else
typedef pthread_mutex_t MUTEX_HANDLE;
#define JDI_INSTANCE_POOL_TOTAL_SIZE    (JDI_INSTANCE_POOL_SIZE + (sizeof(MUTEX_HANDLE) * JDI_NUM_LOCK_HANDLES))
#endif

#define FILE_TAG "[JDI]"

#define JDI_DRAM_PHYSICAL_BASE          (0x00)
#define JDI_DRAM_PHYSICAL_SIZE          (64*1024*1024)
#define JDI_SYSTEM_ENDIAN               JDI_LITTLE_ENDIAN
#define JPU_REG_SIZE                    (0x300)
#define JDI_NUM_LOCK_HANDLES            (4U)

typedef struct jpudrv_buffer_pool_t
{
	hb_jpu_drv_buffer_t jdb;
	BOOL inuse;
} jpudrv_buffer_pool_t;

typedef struct {
	Int32 jpu_fd;
#ifdef JDI_USE_ION
	Int32 ion_fd;
#endif
#ifdef __QNX__
	Int32                   shm_fd_instance_pool;
#endif
	hb_jpu_drv_instance_pool_t* pjip;
	Int32                   task_num;
	Int32                   clock_state;
	hb_jpu_drv_buffer_t     jdb_register;
	jpudrv_buffer_pool_t    jpu_buffer_pool[MAX_JPU_BUFFER_POOL];
	Int32                   jpu_buffer_pool_count;
#ifdef JPU_USE_MUTEX_IN_KERNEL_SPACE
#else
	void*                   jpu_mutex;
	void*                   jmem_mutex;
#endif
	BOOL                    version_flag;
} jdi_info_t;

/**
 * Purpose: unique jdi information
 * Value: NA
 * Range: jdi.c
 * Attention: NA
 */
static jdi_info_t s_jdi_info[MAX_NUM_JPU_CORE] = {
		{.jpu_fd = -1, .ion_fd = -1},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		{.jpu_fd = -1, .ion_fd = -1},
		{.jpu_fd = -1, .ion_fd = -1},
#endif
};
/**
 * Purpose: lock for jdi information
 * Value: NA
 * Range: jdi.c
 * Attention: NA
 */
static pthread_mutex_t s_jdi_mutex[MAX_NUM_JPU_CORE] = {
	PTHREAD_MUTEX_INITIALIZER,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	PTHREAD_MUTEX_INITIALIZER,
	PTHREAD_MUTEX_INITIALIZER
#endif
};

static Int32 swap_endian(BYTE* data, Uint32 len, Uint32 endian);

static inline jdi_info_t *jdi_get_jdi(Int32 core_idx)
{
	jdi_info_t * jdi;

	if (core_idx >= MAX_NUM_JPU_CORE) {
		VLOG(ERR, "%s <%s:%d> Invalid core index(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, core_idx);
		return NULL;
	}

	jdi = &s_jdi_info[core_idx];

	if (jdi->jpu_fd < 0 ) {
		VLOG(ERR, "%s <%s:%d> Invalid jpu fd(%d).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi->jpu_fd);
		return NULL;
	}

	return jdi;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 jdi_version_check(Int32 core_idx, Uint32 major, Uint32 minor)
{
	jdi_info_t *jdi;
	Int32 ret = 0;
	hb_jpu_version_info_data_t verion_data = {0 ,};

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_GET_VERSION_INFO, &verion_data, sizeof(hb_jpu_version_info_data_t));
	if (ret != 0) {
		JLOG(ERR, "%s Fail to get jpu version info([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	if ((verion_data.major != major) || (verion_data.minor < minor)) {
		JLOG(ERR, "%s <%s:%d> check jpu version failed, lib magor:%d, lib minor:%d, driver major:%d, driver minor:%d!\n",
			FILE_TAG, __FUNCTION__, __LINE__, major, minor, verion_data.major, verion_data.minor);
		return -1;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 jdi_probe(Int32 core_idx)
{
	Int32 ret;

	ret = jdi_init(core_idx);

	if (ret == 0) {
		ret = jdi_release(core_idx);
	}

	return ret;
}

/* @return number of tasks.
 */
Int32 jdi_get_task_num(Int32 core_idx)
{
	jdi_info_t *jdi;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	return jdi->task_num;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 jdi_init(Int32 core_idx)
{
	jdi_info_t *jdi;
	Uint32 i;
	Uint32 major, minor;
	char dev_name[MAX_FILE_PATH];
#ifdef CONFIG_HOBOT_CODEC_PAC
	char *pac_bus_id;
#endif

	pthread_mutex_lock(&s_jdi_mutex[core_idx]);
	jdi = &s_jdi_info[core_idx];

	if (jdi->jpu_fd >= 0) {
		jdi->task_num++;
		JLOG(INFO, "%s Jdi has been initialized (task number = %d).\n",
			FILE_TAG, jdi->task_num);
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		return 0;
	}
	/* setting loglevel for this progress. */
	SettingLogLevel();

#ifdef CONFIG_HOBOT_CODEC_PAC
	pac_bus_id = osal_getenv(ENV_CODEC_PAC_BUS_ID);
	(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s%s", JPU_DEV_NAME, pac_bus_id);
#else
	(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s", JPU_DEV_NAME);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (core_idx > 0) {
		(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s%d", JPU_DEV_NAME, core_idx);
	}
#endif
#endif

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	jdi->jpu_fd = open(dev_name, O_RDWR|O_CLOEXEC);
	if (jdi->jpu_fd < 0 ) {
		JLOG(ERR, "%s Fail to open jpu driver([error=%s]).\n",
			FILE_TAG, strerror(errno));
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		return -1;
	}

	major = USER_API_VERSION_MAJOR;
	minor = USER_API_VERSION_MINOR;
	if (jdi->version_flag == FALSE) {
		if (jdi_version_check(core_idx, major, minor) < 0) {
			JLOG(ERR, " %s JPU check version failed\n", FILE_TAG);
			return -1;
		}
		jdi->version_flag = TRUE;
	}

	osal_memset(jdi->jpu_buffer_pool, 0x00, sizeof(jpudrv_buffer_pool_t) * (uint32_t)MAX_JPU_BUFFER_POOL);

	if (jdi_get_instance_pool(core_idx) == NULL) {
		JLOG(ERR, "%s Fail to create instance pool for saving context.\n", FILE_TAG);
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		(void)jdi_release(core_idx);
		return -1;
	}

	if (jdi->pjip->instance_pool_inited == 0) {
		Uint32* pCodecInst;
#ifdef JPU_USE_MUTEX_IN_KERNEL_SPACE
#elif defined(JPU_USE_SHARE_SEM_BT_KERNEL_AND_USER)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(long *)jdi->jmem_mutex = 0;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(long *)jdi->jpu_mutex = 0;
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
		pthread_mutex_init((MUTEX_HANDLE *)jdi->jpu_mutex, &mutexattr);
		pthread_mutex_init((MUTEX_HANDLE *)jdi->jmem_mutex, &mutexattr);
#endif

		for (i = 0; i < MAX_NUM_JPU_INSTANCE; i++) {
			pCodecInst    = (Uint32*)jdi->pjip->jpgInstPool[i];
			pCodecInst[1] = i;    // indicate inst_idx of CodecInst
			pCodecInst[0] = 0;    // indicate inUse of CodecInst
		}
		jdi->pjip->instance_pool_inited = 1;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_GET_REGISTER_INFO, &jdi->jdb_register, sizeof(jdi->jdb_register)) < 0) { /*PRQA S ALL*/
		JLOG(ERR, "%s Fail to get host interface register([error=%s]).\n", FILE_TAG, strerror(errno));
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		(void)jdi_release(core_idx);
		return -1;
	}
#ifdef __linux__
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	jdi->jdb_register.virt_addr = (Uint64)mmap(NULL, jdi->jdb_register.size, PROT_READ | PROT_WRITE, MAP_SHARED, jdi->jpu_fd, (int32_t)jdi->jdb_register.phys_addr);
#else
	jdi->jdb_register.virt_addr = jdi_mmap_register_addr(jdi->jdb_register.phys_addr, jdi->jdb_register.size);
#endif
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (jdi->jdb_register.virt_addr == (Uint64)MAP_FAILED) {
		JLOG(ERR, "%s Fail to map jpu registers([error=%s]).\n", FILE_TAG, strerror(errno));
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		(void)jdi_release(core_idx);
		return -1;
	}
	JLOG(INFO, "%s Map jdb_register virtaddr=0x%llx, size=%d.\n", FILE_TAG,
		jdi->jdb_register.virt_addr, jdi->jdb_register.size);

	if (jdi_lock(core_idx) < 0) {
		JLOG(ERR, "%s <%s:%d> Fail to handle lock function.\n", FILE_TAG, __FUNCTION__, __LINE__);
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		(void)jdi_release(core_idx);
		return -1;
	}
#ifdef JDI_USE_ION
	if (hb_mem_module_open() != 0) {
		JLOG(ERR, "%s Fail to open ion device.\n", FILE_TAG);
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		jdi_unlock(core_idx);
		(void)jdi_release(core_idx);
		return -1;
	}
	jdi->ion_fd = 1;
#endif
	(void)jdi_set_clock_gate(core_idx, 1);

	jdi->task_num++;
	(void)jdi_set_clock_gate(core_idx, 0);
	jdi_unlock(core_idx);

	JLOG(INFO, "%s Success to init driver.\n", FILE_TAG);
	pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 jdi_release(Int32 core_idx)
{
	jdi_info_t *jdi;

	pthread_mutex_lock(&s_jdi_mutex[core_idx]);
	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (jdi_lock(core_idx) < 0) {
		JLOG(ERR, "%s <%s:%d> Fail to handle lock function.\n", FILE_TAG, __FUNCTION__, __LINE__);
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		return -1;
	}

	if (jdi->task_num > 1) { // means that the opened instance remains
		jdi->task_num--;
		JLOG(INFO, "%s Jdi is still working (task number = %d).\n", FILE_TAG,
			jdi->task_num);
		jdi_unlock(core_idx);
		pthread_mutex_unlock(&s_jdi_mutex[core_idx]);
		return 0;
	}

#ifdef JDI_USE_ION
	if (jdi->ion_fd >= 0) {
		(void)hb_mem_module_close();
	}
#endif

	if (jdi->jdb_register.virt_addr) {
#ifdef __linux__
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (munmap((void *)jdi->jdb_register.virt_addr, jdi->jdb_register.size) < 0) { //lint !e511
			JLOG(ERR, "%s <%s:%d> Fail to munmap([error=%s]).\n", FILE_TAG,
				__FUNCTION__, __LINE__, strerror(errno));
		}
#else	/* qnx */
		jdi_munmap_register_addr(jdi->jdb_register.virt_addr, jdi->jdb_register.size);
#endif	/* end of __linux__ */
	}
	memset(&jdi->jdb_register, 0x00, sizeof(hb_jpu_drv_buffer_t));
	jdi_unlock(core_idx);

	if (jdi->pjip != NULL) {
#ifdef JPU_USE_MUTEX_IN_KERNEL_SPACE
		uint32_t size = (uint32_t)JDI_INSTANCE_POOL_SIZE;
#else
		uint32_t size = (uint32_t)JDI_INSTANCE_POOL_TOTAL_SIZE;
#endif
#ifdef __linux__
		if (munmap((void *)jdi->pjip, size) < 0) {
			JLOG(ERR, "%s <%s:%d> Fail to munmap([error=%s]).\n", FILE_TAG,
				__FUNCTION__, __LINE__, strerror(errno));
		}
#else	/* qnx */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		jdi_munmap_instance_pool((uint64_t)jdi->pjip, size, jdi->shm_fd_instance_pool);
#endif	/* end of __linux__ */
	}

	jdi->task_num--;
	(void)close(jdi->jpu_fd);
	memset(jdi, 0x00, sizeof(jdi_info_t));
	jdi->jpu_fd = -1;
	jdi->ion_fd = -1;
	JLOG(INFO, "%s Success to release driver.\n", FILE_TAG);
	pthread_mutex_unlock(&s_jdi_mutex[core_idx]);

	return 0;
}

hb_jpu_drv_instance_pool_t *jdi_get_instance_pool(Int32 core_idx)
{
	jdi_info_t *jdi;
	hb_jpu_drv_buffer_t jdb;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return NULL;
	}

	memset(&jdb, 0x00, sizeof(hb_jpu_drv_buffer_t));
	if (jdi->pjip == NULL) {
#ifdef JPU_USE_MUTEX_IN_KERNEL_SPACE
		jdb.size = (uint32_t)JDI_INSTANCE_POOL_SIZE;
#else
		jdb.size = (uint32_t)JDI_INSTANCE_POOL_TOTAL_SIZE;
#endif
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_GET_INSTANCE_POOL, &jdb, sizeof(jdb)) < 0) {
			JLOG(ERR, "%s Fail to get instance pool physical space=%d([error=%s]).\n",
				FILE_TAG, jdb.size, strerror(errno));
			return NULL;
		}

#ifdef __linux__
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		jdb.virt_addr = (uint64_t)mmap(NULL, jdb.size, PROT_READ | PROT_WRITE, MAP_SHARED, jdi->jpu_fd, 0);
#else	/* qnx */
		jdb.virt_addr = jdi_mmap_instance_pool(JPU_INSTANCE_POOL_PATH, jdb.size, &jdi->shm_fd_instance_pool);
#endif	/* end of __linux__ */
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (jdb.virt_addr == (uint64_t)MAP_FAILED) {
			JLOG(ERR, "%s Fail to map instance pool phyaddr=0x%llx, size=%d([error=%s]).\n",
				FILE_TAG, jdb.phys_addr, jdb.size, strerror(errno));
			return NULL;
		}

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		jdi->pjip = (hb_jpu_drv_instance_pool_t *)jdb.virt_addr;//lint !e511
#ifdef JPU_USE_MUTEX_IN_KERNEL_SPACE
#else
		//change the pointer of jpu_mutex to at end pointer of hb_jpu_drv_instance_pool_t to assign at allocated position.
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		jdi->jpu_mutex = (void *)((uint64_t)jdi->pjip + sizeof(hb_jpu_drv_instance_pool_t));
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		jdi->jmem_mutex = (void *)((uint64_t)jdi->pjip + sizeof(hb_jpu_drv_instance_pool_t) + sizeof(MUTEX_HANDLE));
#endif
		JLOG(INFO, "%s Instance pool physaddr=0x%llx, virtaddr=0x%llx, base=0x%llx, size=%d.\n",
			FILE_TAG, jdb.phys_addr, jdb.virt_addr, jdb.base, jdb.size);
	}

	return (hb_jpu_drv_instance_pool_t *)jdi->pjip;
}

Int32 jdi_open_instance(Int32 core_idx, Int32 inst_idx)
{
	jdi_info_t *jdi;
	hb_jpu_drv_inst_t inst_info;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	inst_info.inst_idx = (uint32_t)inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_OPEN_INSTANCE, &inst_info, sizeof(inst_info)) < 0) {
		JLOG(ERR, "%s Fail to deliver open instance num inst_idx=%d([error=%s]).\n",
			FILE_TAG, inst_idx, strerror(errno));
		return -1;
	}
	jdi->pjip->jpu_instance_num = inst_info.inst_open_count;

	return 0;
}

Int32 jdi_close_instance(Int32 core_idx, Int32 inst_idx)
{
	jdi_info_t *jdi;
	hb_jpu_drv_inst_t inst_info;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	inst_info.inst_idx = (uint32_t)inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_CLOSE_INSTANCE, &inst_info, sizeof(inst_info)) < 0) {
		JLOG(ERR, "%s Fail to deliver close instance num inst_idx=%d([error=%s]).\n",
			FILE_TAG, inst_idx, strerror(errno));
		return -1;
	}
	jdi->pjip->jpu_instance_num = inst_info.inst_open_count;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 jdi_get_instance_num(Int32 core_idx)
{
	jdi_info_t *jdi;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	return jdi->pjip->jpu_instance_num;
}

Int32 jdi_hw_reset(Int32 core_idx)
{
	jdi_info_t *jdi;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_RESET, NULL, 0) < 0) {
		JLOG(ERR, "%s Fail to reset hw([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return 0;
}

#ifdef JPU_USE_MUTEX_IN_KERNEL_SPACE
static Int32 jmem_lock(jdi_info_t* jdi)
{
	hb_jpu_mutex_t mutex_type = JPUDRV_MUTEX_JMEM;
	Int32 count = 0;

	if((jdi == NULL) || (jdi->jpu_fd < 0 )) {
		JLOG(ERR, "%s <%s:%d> JDI handle isn't initialized.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	while (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_JDI_LOCK, &mutex_type, sizeof(mutex_type)) < 0) {
		count++;
		if (count > (JPU_LOCK_BUSY_CHECK_CNT)) {
			JLOG(ERR, "%s Fail to do jmem lock([error=%s]).\n", FILE_TAG, strerror(errno));
			return -1;
		}
	}

	return 0;
}

static void jmem_unlock(jdi_info_t* jdi)
{
	hb_jpu_mutex_t mutex_type = JPUDRV_MUTEX_JMEM;

	if((jdi == NULL) || (jdi->jpu_fd < 0 )) {
		JLOG(ERR, "%s <%s:%d> JDI handle isn't initialized.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_JDI_UNLOCK, &mutex_type, sizeof(mutex_type)) != 0) {
		JLOG(ERR, "%s Fail to do jmem unlock([error=%s]).\n", FILE_TAG, strerror(errno));
	}
}

Int32 jdi_lock(Int32 core_idx)
{
	jdi_info_t *jdi;
	hb_jpu_mutex_t mutex_type = JPUDRV_MUTEX_JPU;
	Int32 count = 0;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	while (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_JDI_LOCK, &mutex_type, sizeof(mutex_type)) < 0) {
		count++;
		if (count > (JPU_LOCK_BUSY_CHECK_CNT)) {
			JLOG(ERR, "%s Fail to do jdi lock([error=%s]).\n", FILE_TAG, strerror(errno));
			return -1;
		}
	}

	return 0;
}

/* code review E1: No need to return value */
void jdi_unlock(Int32 core_idx)
{
	jdi_info_t *jdi;
	hb_jpu_mutex_t mutex_type = JPUDRV_MUTEX_JPU;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return ;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_JDI_UNLOCK, &mutex_type, sizeof(mutex_type)) != 0) {
		VLOG(ERR, "%s Fail to do jdi unlock([error=%s]).\n", FILE_TAG, strerror(errno));
	}
}

#elif defined(JPU_USE_SHARE_SEM_BT_KERNEL_AND_USER)
static Int32 jmem_lock(jdi_info_t* jdi)
{
	Int32 count;
	Int32 sync_ret;
	Int32 sync_val = getpid(); //inst_idx + 1; // 0 is used as free index
	volatile Int32 *sync_lock_ptr = NULL;

	if((jdi == NULL) || (jdi->jpu_fd < 0 )) {
		JLOG(ERR, "%s <%s:%d> JDI handle isn't initialized.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

	count = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)jdi->jmem_mutex;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	while((sync_ret = __sync_val_compare_and_swap(sync_lock_ptr, 0, sync_val)) != 0) {
		count++;
		if (count > (JPU_BUSY_CHECK_TIMEOUT)) {
			JLOG(ERR, "%s %s Fail to get lock sync_ret=%d, sync_val=%d, "
				"sync_ptr=%d.\n", FILE_TAG, __FUNCTION__, sync_ret, sync_val,
				*sync_lock_ptr);
			return -1;
		}
		usleep(1000);
	}
	return 0;//lint !e454
}

static void jmem_unlock(jdi_info_t* jdi)
{
	volatile Int32 *sync_lock_ptr = NULL;

	if((jdi == NULL) || (jdi->jpu_fd < 0 )) {
		JLOG(ERR, "%s <%s:%d> JDI handle isn't initialized.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)jdi->jmem_mutex;
	__sync_lock_release(sync_lock_ptr);
}

Int32 jdi_lock(Int32 core_idx)
{
	jdi_info_t *jdi;
	Int32 count;
	Int32 sync_ret;
	Int32 sync_val = getpid(); //inst_idx + 1; // 0 is used as free index
	volatile Int32 *sync_lock_ptr = NULL;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	count = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)jdi->jpu_mutex;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	while((sync_ret = __sync_val_compare_and_swap(sync_lock_ptr, 0, sync_val)) != 0) {
		count++;
		if (count > (JPU_BUSY_CHECK_TIMEOUT)) {
			JLOG(ERR, "%s %s Fail to get lock sync_ret=%d, sync_val=%d, "
				"sync_ptr=%d.\n", FILE_TAG, __FUNCTION__, sync_ret, sync_val,
				*sync_lock_ptr);
			return -1;
		}
		usleep(1000);
	}
	return 0;//lint !e454
}

/* code review E1: No need to return value */
void jdi_unlock(Int32 core_idx)
{
	jdi_info_t *jdi;
	volatile Int32 *sync_lock_ptr = NULL;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return ;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sync_lock_ptr = (volatile Int32 *)jdi->jpu_mutex;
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

static Int32 jmem_lock(jdi_info_t* jdi)
{
#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
#else
	const Int32 MUTEX_TIMEOUT = 0x7fffffff;
#endif

#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
	restore_mutex_in_dead((MUTEX_HANDLE *)jdi->jmem_mutex);
	pthread_mutex_lock((MUTEX_HANDLE*)jdi->jmem_mutex);
#else
	if (pthread_mutex_lock((MUTEX_HANDLE *)jdi->jmem_mutex) != 0) {
		JLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_locK.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}
#endif

	return 0; //lint !e454
}

static void jmem_unlock(jdi_info_t* jdi)
{
	pthread_mutex_unlock((MUTEX_HANDLE *)jdi->jmem_mutex);//lint !e455
}

Int32 jdi_lock(Int32 core_idx)
{
	jdi_info_t *jdi;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

#if defined(ANDROID) || !defined(PTHREAD_MUTEX_ROBUST_NP)
	restore_mutex_in_dead((MUTEX_HANDLE *)jdi->jpu_mutex);
	pthread_mutex_lock((MUTEX_HANDLE*)jdi->jpu_mutex);
#else
	if (pthread_mutex_lock(&jdi->jpu_mutex) != 0) {
		JLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_locK.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}
#endif

	return 0;//lint !e454
}

/* code review E1: No need to return value */
void jdi_unlock(Int32 core_idx)
{
	jdi_info_t *jdi;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return ;
	}

	pthread_mutex_unlock((MUTEX_HANDLE *)jdi->jpu_mutex);//lint !e455
}
#endif	/* end of JPU_USE_MUTEX_IN_KERNEL_SPACE */
/* code review E1: No need to return value */
void jdi_write_register(Int32 core_idx, Uint64 addr, Uint32 data)
{
	jdi_info_t *jdi;
	Uint64 *reg_addr;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return ;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	reg_addr = (Uint64 *)(addr + (Uint64)jdi->jdb_register.virt_addr);
	*(volatile Uint32 *)reg_addr = data;
}

Uint64 jdi_read_register(Int32 core_idx, Uint64 addr)
{
	jdi_info_t *jdi;
	Uint64 *reg_addr;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return (Uint64)-1;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	reg_addr = (Uint64 *)(addr + (Uint64)jdi->jdb_register.virt_addr);
	return *(volatile Uint32 *)reg_addr;
}

Int32 jdi_write_memory(Int32 core_idx, Uint64 addr, unsigned char *data, Int32 len, Int32 endian)
{
	jdi_info_t *jdi;
	hb_jpu_drv_buffer_t jdb;
	uint64_t          offset;
	Uint32          i;


	if (data == NULL || len <= 0) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL data ptr or len(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, len);
		return -1;
	}
	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	memset(&jdb, 0x00, sizeof(hb_jpu_drv_buffer_t));

	for (i = 0; i < (uint32_t)MAX_JPU_BUFFER_POOL; i++) {
		if (jdi->jpu_buffer_pool[i].inuse == TRUE) {
			jdb = jdi->jpu_buffer_pool[i].jdb;
			if ((addr >= jdb.phys_addr) && (addr < (jdb.phys_addr + jdb.size))) {
				break;
			}
		}
	}

	if (i == (uint32_t)MAX_JPU_BUFFER_POOL) {
		JLOG(ERR, "%s <%s:%d> NOT FOUND ADDRESS: 0x%llx.\n", FILE_TAG, __FUNCTION__, __LINE__, addr);
		return -1;
	}

	if (jdb.size == 0U) {
		JLOG(ERR, "%s %s Address 0x%llx is not mapped address!!!\n", FILE_TAG, __FUNCTION__, addr);
		return -1;
	}

	offset = addr - jdb.phys_addr;
	swap_endian(data, (uint32_t)len, (uint32_t)endian);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	memcpy((void *)(jdb.virt_addr+offset), (void *)data, (size_t)len);

	return len;
}

Int32 jdi_read_memory(Int32 core_idx, Uint64 addr, unsigned char *data, Int32 len, Int32 endian)
{
	jdi_info_t *jdi;
	hb_jpu_drv_buffer_t jdb;
	Uint64 offset;
	Int32 i;

	if (data == NULL || len <= 0) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL data ptr or len(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, len);
		return -1;
	}
	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	memset(&jdb, 0x00, sizeof(hb_jpu_drv_buffer_t));

	for (i = 0; i < MAX_JPU_BUFFER_POOL; i++) {
		if (jdi->jpu_buffer_pool[i].inuse == TRUE) {
			jdb = jdi->jpu_buffer_pool[i].jdb;
			if ((addr >= jdb.phys_addr) && (addr < (jdb.phys_addr + jdb.size))) {
				break;
			}
		}
	}

	if (jdb.size == 0U) {
		JLOG(ERR, "%s %s Address 0x%llx is not mapped address!!!\n", FILE_TAG, __FUNCTION__, addr);
		return -1;
	}

	offset = addr - (Uint64)jdb.phys_addr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	memcpy((void *)data, (const void *)((Uint64)jdb.virt_addr+offset), (size_t)len);
	swap_endian(data, (uint32_t)len,  (uint32_t)endian);

	return len;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 jdi_allocate_dma_memory(Int32 core_idx, jpu_buffer_t *vb, MemTypes memTypes, Int32 inst_idx)
{
	jdi_info_t *jdi;
	Int32 ret, i;
	uint64_t tmp;
	hb_jpu_drv_buffer_t jdb;
#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
	hb_jpu_ion_phys_map_t map = {0, };
#else
	hb_jpu_ion_fd_map_t map = {0, };
#endif
#endif
	int64_t hbmem_flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	if (vb == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	memset(&jdb, 0x00, sizeof(hb_jpu_drv_buffer_t));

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
	jdb.size = vb->size;
	jdb.flags = ((uint32_t)JPU_ION_FLAG << 12U | (uint32_t)inst_idx << 6U | (uint32_t)memTypes) << 16;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_ALLOCATE_PHYSICAL_MEMORY, &jdb, sizeof(jdb)) < 0) {
		JLOG(ERR, "%s%02d Fail to allocate memory size=%d([error=%s]).\n",
			FILE_TAG, inst_idx, vb->size, strerror(errno));
		return -1;
	}

	com_buf.flags = hbmem_flags;
	com_buf.phys_addr = jdb.phys_addr;
	com_buf.share_id = jdb.share_id;
	com_buf.size = jdb.size;

	ret = hb_mem_import_com_buf(&com_buf, &out_buf);
	if (ret != 0) {
		JLOG(ERR, "%s%02d Fail to import memory size=%d([error=%d])\n.",
			FILE_TAG, inst_idx, vb->size, ret);
		(void)close(jdb.fd);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		(void)osal_ioctl(jdi->jpu_fd, JDI_IOCTL_FREE_PHYSICAL_MEMORY, &jdb, sizeof(jdb));
		return -1;
	}
	jdb.fd = out_buf.fd;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	jdb.virt_addr = (uint64_t)out_buf.virt_addr;
	vb->base = jdb.base;
	vb->phys_addr = jdb.phys_addr;
	vb->virt_addr = jdb.virt_addr;
	vb->iova = jdb.iova;
	vb->size = jdb.size;
	vb->fd = jdb.fd;
	vb->handle = jdb.handle;
	vb->flags = jdb.flags;
	vb->share_id = jdb.share_id;
	/*if (AllocateIonMemory((vpu_buffer_t*)vb,
		(JPU_ION_FLAG << 16) | memTypes, inst_idx) < 0) {
		return -1;
	}*/

#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
	map.phys_addr = vb->phys_addr;
	map.size = vb->size;
	if (jdi_map_ion_phys(core_idx, inst_idx, &map) == 0) {
#else	/* !CONFIG_HOBOT_CODEC_PAC */
#ifdef __linux__
	map.fd = vb->fd;
#else
	/* Notes: using shareid to support API in QNX */
	map.fd = vb->share_id;
#endif	/* end of __linux__ */
	if (jdi_map_ion_fd(core_idx, inst_idx, &map) == 0) {
#endif
		vb->iova = map.iova;
	} else {
		JLOG(ERR, "%s%02d %s:Fail to do map ion fd=%d, physaddr=0x%llx, iova=0x%llx, virtaddr=0x%llx~0x%llx, "
			"size=%d.\n", FILE_TAG, inst_idx, __FUNCTION__,
			vb->fd, vb->phys_addr, vb->iova, vb->virt_addr, vb->virt_addr + vb->size, vb->size);
		(void)hb_mem_free_buf(vb->fd);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		(void)osal_ioctl(jdi->jpu_fd, JDI_IOCTL_FREE_PHYSICAL_MEMORY, &jdb, sizeof(jdb));
		return -1;
	}
#else
	vb->iova = vb->phys_addr;
#endif

	jmem_lock(jdi);
	// TODO Modify this, if fail
	for (i = 0; i < MAX_JPU_BUFFER_POOL; i++) {
		if (jdi->jpu_buffer_pool[i].inuse == FALSE) {
			jdi->jpu_buffer_pool[i].jdb = jdb;
			jdi->jpu_buffer_pool_count++;
			jdi->jpu_buffer_pool[i].inuse = TRUE;
			break;
		}
	}
	jmem_unlock(jdi);
	if (MAX_JPU_BUFFER_POOL == i) {
		JLOG(ERR, "%s%02d Fail to find free poll "
			"jpu_buffer_pool_count=%d MAX_JPU_BUFFER_POOL=%d.\n",
			FILE_TAG, inst_idx, jdi->jpu_buffer_pool_count, MAX_JPU_BUFFER_POOL);
#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
		(void)jdi_unmap_ion_phys(core_idx, &map);
#else
		(void)jdi_unmap_ion_fd(core_idx, &map);
#endif
#endif
		(void)hb_mem_free_buf(vb->fd);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		(void)osal_ioctl(jdi->jpu_fd, JDI_IOCTL_FREE_PHYSICAL_MEMORY, &jdb, sizeof(jdb));
		return -1;
	}

	JLOG(INFO,
		"%s%02d %s:fd=%d, iova=0x%llx, physaddr=0x%llx, virtaddr=0x%llx~0x%llx, size=0x%x, memtype=%d, handle=0x%llx.\n",
		FILE_TAG, inst_idx, __FUNCTION__, vb->fd, vb->iova, vb->phys_addr, vb->virt_addr,
		vb->virt_addr + vb->size, vb->size, memTypes, vb->handle);

	return 0;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void jdi_free_dma_memory(Int32 core_idx, jpu_buffer_t *vb)
{
	jdi_info_t *jdi;
	Uint32 i;
	hb_jpu_drv_buffer_t jdb;
#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
	hb_jpu_ion_phys_map_t map = {0, };
#else
	hb_jpu_ion_fd_map_t map = {0, };
#endif
#endif

	if (vb == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return ;
	}

	JLOG(INFO,
		"%s %s:fd=%d, physaddr=0x%llx, iova=0x%llx, virtaddr=0x%llx~0x%llx, size=0x%x, handle=0x%llx.\n",
		FILE_TAG, __FUNCTION__, vb->fd, vb->phys_addr, vb->iova, vb->virt_addr,
		vb->virt_addr + vb->size, vb->size, vb->handle);

	memset(&jdb, 0x00, sizeof(hb_jpu_drv_buffer_t));
	jmem_lock(jdi);
	for (i = 0U; i < (uint32_t)MAX_JPU_BUFFER_POOL; i++) {
		if (jdi->jpu_buffer_pool[i].jdb.phys_addr == vb->phys_addr) {
			jdi->jpu_buffer_pool[i].inuse = FALSE;
			jdi->jpu_buffer_pool_count--;
			jdb = jdi->jpu_buffer_pool[i].jdb;
			break;
		}
	}
	jmem_unlock(jdi);

	if (jdb.size == 0U) {
		JLOG(ERR, "%s Invalid buffer to free address = 0x%llx.\n", FILE_TAG, jdb.virt_addr);
		return;
	}

#if defined(J5) || defined(J6)
#ifdef CONFIG_HOBOT_CODEC_PAC
	map.phys_addr = vb->phys_addr;
	map.size = vb->size;
	map.iova = vb->iova;
	if (jdi_unmap_ion_phys(core_idx, &map) == 0) {
#else
#ifdef __linux__
	map.fd = vb->fd;
#else
	/* Notes: using shareid to support API in QNX */
	map.fd = vb->share_id;
#endif
	map.iova = vb->iova;
	if (jdi_unmap_ion_fd(core_idx, &map) == 0) {
#endif
		vb->iova = 0;
	} else {
		JLOG(ERR, "%s %s:Fail to jdi_unmap_ion_fd=%d, physaddr=0x%llx, iova=0x%llx"
			"virtaddr=0x%llx~0x%llx, size=%d.\n", FILE_TAG, __FUNCTION__,
			vb->fd, vb->phys_addr, vb->iova, vb->virt_addr,
			vb->virt_addr + vb->size, vb->size);
	}
#endif

	if (hb_mem_free_buf(vb->fd) != 0) {
		JLOG(ERR, "%s Fail to free fd=%d\n",
			FILE_TAG, vb->fd);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_FREE_PHYSICAL_MEMORY, &jdb, sizeof(jdb)) < 0) {
		JLOG(ERR, "%s Fail to free physical memory([error=%s]).\n",
			FILE_TAG, strerror(errno));
	}
	//ReleaseIonMemory((vpu_buffer_t*)vb);

	osal_memset(vb, 0x00, sizeof(jpu_buffer_t));
}

#ifdef USE_ION
Int32 jdi_invalidate_dma_memory(Int32 core_idx, jpu_buffer_t *vb, Uint32 offset, Uint32 size)
{
	jdi_info_t *jdi;
	Int32 ret;

	if (vb == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (jdi->ion_fd < 0) {
		JLOG(ERR, "%s Invalid ion fd %d.\n", FILE_TAG, jdi->ion_fd);
		return -1;
	}

	ret = InvalidateIonMemory(vb, offset, size);
	if (ret < 0) {
		JLOG(ERR, "%s Fail to invalidate ion memory.\n", FILE_TAG);
	}

	return ret;
}

Int32 jdi_flush_dma_memory(Int32 core_idx, jpu_buffer_t * vb, Uint32 offset, Uint32 size)
{
	jdi_info_t *jdi;
	Int32 ret;

	if (vb == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid NULL vb ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return -1;
	}

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (jdi->ion_fd < 0) {
		JLOG(ERR, "%s Invalid ion fd %d.\n", FILE_TAG, jdi->ion_fd);
		return -1;
	}

	ret = FlushIonMemory(vb, offset, size);
	if (ret < 0) {
		JLOG(ERR, "%s Fail to flush ion memory.\n", FILE_TAG);
	}

	return ret;
}
#endif

Int32 jdi_set_clock_gate(Int32 core_idx, Int32 enable)
{
	jdi_info_t *jdi;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_SET_CLOCK_GATE, &enable, sizeof(enable)) < 0) { /*PRQA S ALL*/
		JLOG(ERR, "%s Fail to set clock %d[error=%s]).\n", FILE_TAG, enable, strerror(errno));
		return -1;
	}
	jdi->clock_state = enable;

	return 0;
}

Int32 jdi_get_clock_gate(Int32 core_idx)
{
	jdi_info_t *jdi;
	Int32 ret;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	ret = jdi->clock_state;

	return ret;
}

Int32 jdi_wait_inst_ctrl_busy(Int32 core_idx, Int32 timeout, Uint32 addr_flag_reg, Uint32 flag)
{
	Int64 elapse, cur;
	Uint32 data_flag_reg;
	struct timespec tv;
	Int32 retry_count;
	tv.tv_sec = 0;
	tv.tv_nsec = 0;
	clock_gettime(CLOCK_MONOTONIC, &tv);
	elapse = tv.tv_sec*1000 + tv.tv_nsec/1000000;

	while(1)
	{
		data_flag_reg = (uint32_t)jdi_read_register(core_idx, addr_flag_reg);

		if (((data_flag_reg >> 4U)&0xfU) == flag)
			break;

		clock_gettime(CLOCK_MONOTONIC, &tv);
		cur = tv.tv_sec*1000 + tv.tv_nsec/1000000;

		if (timeout > 0 && (cur - elapse) > timeout)
		{

			for (retry_count=0; retry_count<10; retry_count++) {
				JLOG(ERR, "%s jdi_wait_inst_ctrl_busy timeout, 0x%x=0x%llx.\n",
					FILE_TAG, addr_flag_reg,
					jdi_read_register(core_idx, addr_flag_reg));
			}
			return -1;
		}
	}
	return 0;

}

Int32 jdi_wait_interrupt(Int32 core_idx, Int32 timeout, Uint32 addr_int_reason, Int32 inst_idx)
{
	Int32 intr_reason = 0;
	jdi_info_t *jdi;
	Int32 ret;
	hb_jpu_drv_intr_t intr_info;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	intr_info.timeout     = (Uint32)timeout;
	intr_info.intr_reason = 0;
	intr_info.inst_idx    = (Uint32)inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_WAIT_INTERRUPT, &intr_info, sizeof(intr_info)); /*PRQA S ALL*/
	if (ret != 0) {
		return -1;
	}
	intr_reason = (int32_t)intr_info.intr_reason;

	return intr_reason;
}

Int32 jdi_allocate_instance_id(Int32 core_idx)
{
	jdi_info_t *jdi;
	hb_jpu_drv_inst_t inst_info = {0, };

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_ALLOCATE_INSTANCE_ID, &inst_info, sizeof(inst_info)) < 0) { /*PRQA S ALL*/
		JLOG(ERR, "%s Fail to allocate instance id([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	if (inst_info.inst_idx >= MAX_NUM_JPU_INSTANCE) {
		JLOG(ERR, "%s Invalid allocated instance idx %d.\n", FILE_TAG, inst_info.inst_idx);
		return -1;
	}

	return (int32_t)inst_info.inst_idx;
}

Int32 jdi_release_instance_id(Int32 core_idx, Int32 inst_idx)
{
	hb_jpu_drv_inst_t inst_info = {0, };
	jdi_info_t *jdi;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_JPU_INSTANCE) || (inst_idx < 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid instance idx %d.\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	inst_info.inst_idx = (uint32_t)inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_ioctl(jdi->jpu_fd, JDI_IOCTL_FREE_INSTANCE_ID, &inst_info.inst_idx, sizeof(inst_info.inst_idx)) < 0) { /*PRQA S ALL*/
		JLOG(ERR, "%s Fail to free instance id([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return 0;
}

Int32 jdi_openPollFd(Int32 core_idx, Int32 inst_idx, Int32 reason, Int32 *pollFd)
{
	Int32 ret = 0;
	char dev_name[MAX_FILE_PATH];
	Int32 fd;
	hb_jpu_drv_intr_t intr_info;
#ifdef CONFIG_HOBOT_CODEC_PAC
	char *pac_bus_id;
#endif

	if (pollFd == NULL) {
		JLOG(ERR, "%s Invalid pollfd ptr(%p).\n", FILE_TAG, pollFd);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_JPU_INSTANCE) || (inst_idx < 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid instance idx %d.\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}
#ifdef CONFIG_HOBOT_CODEC_PAC
	pac_bus_id = osal_getenv(ENV_CODEC_PAC_BUS_ID);
	(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s%s", JPU_DEV_NAME, pac_bus_id);
#else
	(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s", JPU_DEV_NAME);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (core_idx > 0) {
		(void)snprintf(dev_name, sizeof(dev_name), "/dev/%s%d", JPU_DEV_NAME, core_idx);
	}
#endif
#endif
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	fd = open(dev_name, O_RDWR|O_CLOEXEC);
	if (fd < 0) {
		JLOG(ERR, "%s Fail to open jpu driver([error=%s]).\n",
			FILE_TAG, strerror(errno));
		return -1;
	}

	intr_info.timeout = 0;
	intr_info.intr_reason = (uint32_t)reason;
	intr_info.inst_idx = (uint32_t)inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(fd, JDI_IOCTL_POLL_WAIT_INSTANCE, &intr_info, sizeof(intr_info));
	if (ret != 0) {
		JLOG(ERR, "%s Fail to set poll instance([error=%s]).\n", FILE_TAG, strerror(errno));
		close(fd);
		return -1;
	}
	*pollFd = fd;

	return 0;
}

Int32 jdi_closePollFd(Int32 coreIdx, Int32 pollFd)
{
	Int32 ret;

	if (pollFd <= 0) {
		JLOG(ERR, "%s Invalid pollfd(%d).\n", FILE_TAG, pollFd);
		return -1;
	}

	ret = close(pollFd);
	if (ret < 0) {
		JLOG(ERR, "%s Fail to close poll fd %d([error=%s]).\n", FILE_TAG, pollFd, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 jdi_signalPollFd(Int32 core_idx, Int32 inst_idx, Int32 reason)
{
	Int32 ret = -1;
	hb_jpu_drv_intr_t intr_info;
	jdi_info_t *jdi;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_JPU_INSTANCE) || (inst_idx < 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid instance idx %d.\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	intr_info.timeout = 0;
	intr_info.intr_reason = (uint32_t)reason; // this means signal operation
	intr_info.inst_idx = (Uint32)inst_idx;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_POLL_WAIT_INSTANCE, &intr_info, sizeof(intr_info)); /*PRQA S ALL*/
	if (ret != 0) {
		JLOG(ERR, "%s Fail to signal poll instance([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 jdi_set_mc_ctx_info(Int32 core_idx, Int32 inst_idx, hb_jpu_ctx_info_t * config)
{
	jdi_info_t *jdi;
	Int32 ret = 0;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (config == NULL) {
		JLOG(ERR, "%s Invalid NULL config ptr.\n", FILE_TAG);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_JPU_INSTANCE) || (inst_idx < 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid instance idx %d.\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_SET_CTX_INFO, config, sizeof(*config)); /*PRQA S ALL*/
	if (ret != 0) {
		JLOG(ERR, "%s Fail to set ctx information([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 jdi_set_mc_status(Int32 core_idx, Int32 inst_idx, hb_jpu_status_info_t * status)
{
	jdi_info_t *jdi;
	Int32 ret = 0;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (status == NULL) {
		JLOG(ERR, "%s Invalid NULL status ptr.\n", FILE_TAG);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_JPU_INSTANCE) || (inst_idx < 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid instance idx %d.\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_SET_STATUS_INFO, status, sizeof(*status)); /*PRQA S ALL*/
	if (ret != 0) {
		JLOG(ERR, "%s Fail to set status information([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 jdi_map_ion_fd(Int32 core_idx, Int32 inst_idx, hb_jpu_ion_fd_map_t * map)
{
	jdi_info_t *jdi;
	Int32 ret = 0;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (map == NULL) {
		JLOG(ERR, "%s Invalid NULL map ptr.\n", FILE_TAG);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_JPU_INSTANCE) || (inst_idx < 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid instance idx %d.\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_MAP_ION_FD, map, sizeof(*map)); /*PRQA S ALL*/
	if (ret != 0) {
		JLOG(ERR, "%s Fail to map ion fd %d([error=%s]).\n", FILE_TAG, map->fd, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 jdi_unmap_ion_fd(Int32 core_idx, hb_jpu_ion_fd_map_t * unmap)
{
	jdi_info_t *jdi;
	Int32 ret = 0;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (unmap == NULL) {
		JLOG(ERR, "%s Invalid NULL unmap ptr.\n", FILE_TAG);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_UNMAP_ION_FD, unmap, sizeof(*unmap)); /*PRQA S ALL*/
	if (ret != 0) {
		JLOG(ERR, "%s Fail to unmap ion phys([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 jdi_map_ion_phys(Int32 core_idx, Int32 inst_idx, hb_jpu_ion_phys_map_t * map)
{
	jdi_info_t *jdi;
	Int32 ret = 0;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (map == NULL) {
		JLOG(ERR, "%s Invalid NULL map ptr.\n", FILE_TAG);
		return -1;
	}

	if ((inst_idx >= (int32_t)MAX_NUM_JPU_INSTANCE) || (inst_idx < 0)) {
		JLOG(ERR, "%s <%s:%d> Invalid instance idx %d.\n", FILE_TAG, __FUNCTION__, __LINE__, inst_idx);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_MAP_ION_PHYS, map, sizeof(*map)); /*PRQA S ALL*/
	if (ret != 0) {
		JLOG(ERR, "%s Fail to map ion phys([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

Int32 jdi_unmap_ion_phys(Int32 core_idx, hb_jpu_ion_phys_map_t * unmap)
{
	jdi_info_t *jdi;
	Int32 ret = 0;

	jdi = jdi_get_jdi(core_idx);
	if (jdi == NULL) {
		JLOG(ERR, "%s <%s:%d> Invalid jdi(%p).\n", FILE_TAG, __FUNCTION__, __LINE__, jdi);
		return -1;
	}

	if (unmap == NULL) {
		JLOG(ERR, "%s Invalid NULL unmap ptr.\n", FILE_TAG);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_ioctl(jdi->jpu_fd, JDI_IOCTL_UNMAP_ION_PHYS, unmap, sizeof(*unmap)); /*PRQA S ALL*/
	if (ret != 0) {
		JLOG(ERR, "%s Fail to unmap ion phys([error=%s]).\n", FILE_TAG, strerror(errno));
		return -1;
	}

	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void jdi_log(Int32 core_idx, Int32 cmd, Int32 step, Int32 inst)
{
	Uint32   i;
	Uint32 idx = (Uint32)inst;

	switch(cmd)
	{
	case (Int32)JDI_LOG_CMD_PICRUN:
		if (step == 1)    //
			JLOG(INFO, "\n**PIC_RUN INST=%d start\n", inst);
		else
			JLOG(INFO, "\n**PIC_RUN INST=%d  end \n", inst);
		break;
	case (Int32)JDI_LOG_CMD_INIT:
		if (step == 1)    //
			JLOG(INFO, "\n**INIT INST=%d  start\n", inst);
		else
			JLOG(INFO, "\n**INIT INST=%d  end \n", inst);
		break;
	case (Int32)JDI_LOG_CMD_RESET:
		if (step == 1)    //
			JLOG(INFO, "\n**RESET INST=%d  start\n", inst);
		else
			JLOG(INFO, "\n**RESET INST=%d  end \n", inst);
		break;
	case (Int32)JDI_LOG_CMD_PAUSE_INST_CTRL:
		if (step == 1)    //
			JLOG(INFO, "\n**PAUSE INST_CTRL  INST=%d start\n",
			inst);
		else
			JLOG(INFO, "\n**PAUSE INST_CTRL  INST=%d end\n", inst);
		break;
	default:
		JLOG(ERR, "\n**INVALID CMD: %d\n", inst);
		break;
	}

	for (i=(idx*NPT_REG_SIZE); i<=((idx*NPT_REG_SIZE)+0x250U); i=i+16U)
	{
		//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
		JLOG(INFO, "%s 0x%04xh: 0x%08lx 0x%08lx 0x%08lx 0x%08lx\n", FILE_TAG, i,
			jdi_read_register(core_idx, i), jdi_read_register(core_idx, (Uint64)i+4U),
			jdi_read_register(core_idx, (Uint64)i+8U), jdi_read_register(core_idx, (Uint64)i+0xcU));
	}

	//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
	JLOG(INFO, "%s 0x%04xh: 0x%16llx 0x%16llx 0x%16llx 0x%16llx\n", FILE_TAG, NPT_PROC_BASE,
		jdi_read_register(core_idx, NPT_PROC_BASE + 0x00U),
		jdi_read_register(core_idx, NPT_PROC_BASE + 4U),
		jdi_read_register(core_idx, NPT_PROC_BASE + 8U),
		jdi_read_register(core_idx, NPT_PROC_BASE + 0xcU));
}

static void SwapByte(Uint8* data, Uint32 len)
{
	Uint8   temp;
	Uint32  i;

	for (i=0; i<len; i+=2U) {
		temp      = data[i];
		data[i]   = data[i+1U];
		data[i+1U] = temp;
	}
}

static void SwapWord(BYTE* data, Uint32 len)
{
	Uint16  temp;
	Uint16* ptr = (Uint16 *)data;
	Uint32   i, size = (Uint32)(len/sizeof(Uint16));

	for (i=0U; i<size; i+=2U) {
		temp      = ptr[i];
		ptr[i]   = ptr[i+1U];
		ptr[i+1U] = temp;
	}
}

static void SwapDword(BYTE* data, Uint32 len)
{
	Uint32  temp;
	Uint32* ptr = (Uint32 *)data;
	Uint32   i, size = (Uint32)(len/sizeof(Uint32));

	for (i=0U; i<size; i+=2U) {
		temp      = ptr[i];
		ptr[i]   = ptr[i+1U];
		ptr[i+1U] = temp;
	}
}


static Int32 swap_endian(BYTE* data, Uint32 len, Uint32 endian)
{
	Uint8   endianMask[8] = {   // endianMask : [2] - 4byte unit swap
		0x00, 0x07, 0x04, 0x03, //              [1] - 2byte unit swap
		0x06, 0x05, 0x02, 0x01  //              [0] - 1byte unit swap
	};
	Uint8   targetEndian;
	Uint8   systemEndian;
	Uint8   changes;
	BOOL    byteSwap=FALSE, wordSwap=FALSE, dwordSwap=FALSE;

	if (endian > 7U) {
		JLOG(ERR, "%s Invalid endian mode: %d, expected value: 0~7\n",
			FILE_TAG, endian);
		return -1;
	}

	targetEndian = endianMask[endian];
	systemEndian = endianMask[JDI_SYSTEM_ENDIAN];
	changes      = targetEndian ^ systemEndian;
	byteSwap     = (changes & 0x01U) != 0U ? TRUE : FALSE;
	wordSwap     = (changes & 0x02U) != 0U ? TRUE : FALSE;
	dwordSwap    = (changes & 0x04U) != 0U ? TRUE : FALSE;

	if (byteSwap == TRUE) {
		SwapByte(data, len);
	}
	if (wordSwap == TRUE) {
		SwapWord(data, len);
	}
	if (dwordSwap == TRUE) {
		SwapDword(data, len);
	}

	return (changes == 0U) ? 0 : 1;
}
