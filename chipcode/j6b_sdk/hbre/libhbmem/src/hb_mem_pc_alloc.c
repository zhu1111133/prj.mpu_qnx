//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/ioctl.h>

#include "hb_mem_pc_alloc.h"
#ifdef __linux__
#include "hobot_ep_drv_hbmem_pc_alloc.h"
#endif

#define hbmem_err printf
#define hbmem_warn printf

#define ENV_HBMEM_PAC_BUS_ID "HOBOT_PAC_BUS_ID"	/**< the pac bus id*/
#define HOBOT_MAX_DEV_NAME_LEN 64	/**< the max device name*/

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief alloc hobot memory
 *
 * @param[in] size: Size of memory space to be allocated
					range: (0, ); default: 0
 * @param[in] flag: Request identifier @hbmem_backends
 * @param[in] lable: String to identify the memory space
 *
 * @retval "NULL": failed
 * @retval "handle": hbmem pc buffer handle
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
hb_mem_pc_handle_t hb_mem_pc_alloc(uint32_t size, uint64_t flag, const char* label)
{
    int32_t ret;
    hb_mem_pc_handle_t handle;
    struct hbmem_cmd_data cmd_data = {0};
	char devname[HOBOT_MAX_DEV_NAME_LEN] = {0};
    const char *pac_bus_id;

    if (size == 0UL) {
        (void)hbmem_err("the size is %d\n", size);
        return NULL;
    }

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    handle = malloc(sizeof(*handle));
    if (handle == NULL) {
        (void)hbmem_err("malloc for handle fail\n");
        return NULL;
    }

	pac_bus_id = getenv(ENV_HBMEM_PAC_BUS_ID);
	(void)snprintf(devname, HOBOT_MAX_DEV_NAME_LEN, "/dev/hbmem_pac%s", pac_bus_id);
    //coverity[misra_c_2012_directive_4_14_violation], ## violation reason SYSSW_V_4.14_01
    handle->fd = open(devname, O_RDWR);
    if (handle->fd < 0) {
        (void)hbmem_err("open /dev/hbmem fail\n");
        //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
        free(handle);
        return NULL;
    }

    cmd_data.size = size;
    cmd_data.share_fd = -1;
    ret = ioctl(handle->fd, HOBOT_HBMEM_PMEM_IOC_ALLOC_MEM, &cmd_data);
    if (ret < 0) {
        (void)hbmem_err("ioctl alloc mem fail\n");
        (void)close(handle->fd);
        //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
        free(handle);
        return NULL;
    }
    handle->size = cmd_data.size;
    handle->phys = cmd_data.phys;

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    handle->vaddr = (void *)mmap(NULL, size, (int32_t)((uint32_t)PROT_READ | (uint32_t)PROT_WRITE), MAP_SHARED, handle->fd, 0);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    if (handle->vaddr == MAP_FAILED) {
        (void)hbmem_err("mmap fail\n");
        (void)close(handle->fd);
        //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
        free(handle);
        return NULL;
    }

    return handle;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief free hobot memory
 *
 * @param[in] handle: hbmem pc buffer handle
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_mem_pc_free(hb_mem_pc_handle_t handle)
{
    int32_t ret;

    if (handle == NULL) {
        (void)hbmem_err("invaild handle!\n");
        return;
    }

    if (handle->fd <= 0) {
        (void)hbmem_err("invaild fd!!\n");
        return;
    }

    if (handle->vaddr == NULL) {
        (void)hbmem_err("invaild vaddr!!\n");
        return;
    }

    if (handle->size == 0ULL) {
        (void)hbmem_err("invaild size!!\n");
        return;
    }

    (void)munmap(handle->vaddr, handle->size);

    ret = ioctl(handle->fd, HOBOT_HBMEM_PMEM_IOC_FREE_MEM);
    if (ret < 0) {
        (void)hbmem_warn("ioctl free mem fail\n");
    }

    (void)close(handle->fd);

    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
    free(handle);
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Clean operation on hidden objects in hbmem memory space
 *
 * @param[in] handle: the hbmem pc buffer handle
 * @param[in] size: the clean size
					range: (0, ); default: 0
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_mem_pc_cache_clean(hb_mem_pc_handle_t handle, uint32_t size)
{
    int32_t ret;

    if (handle == NULL) {
        (void)hbmem_err("invaild handle!!\n");
        return;
    }
    if (handle->fd < 0) {
        (void)hbmem_err("invaild fd!!\n");
        return;
    }
    if ((handle->phys + size) > (handle->phys + handle->size)) {
        (void)hbmem_err("phys + size is out of range!!\n");
        return;
    }

    ret = ioctl(handle->fd, HOBOT_HBMEM_PMEM_IOC_FLUSH_MEM);
    if (ret < 0) {
        (void)hbmem_err("ioctl flush mem fail\n");
        return;
    }
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Invalid operation on hidden objects in hbmem memory space
 *
 * @param[in] handle: the hbmem pc buffer handle
 * @param[in] size: the invalid size
					range: (0, ); default: 0
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_mem_pc_cache_invalid(hb_mem_pc_handle_t handle, uint32_t size)
{
    int32_t ret;

    if (handle == NULL) {
        (void)hbmem_err("invaild handle\n");
        return;
    }
    if (handle->fd < 0) {
        (void)hbmem_err("invaild fd!!\n");
        return;
    }

    if ((handle->phys + size) > (handle->phys + handle->size)) {
        (void)hbmem_err("phys + size is out of range!!\n");
        return;
    }

    ret = ioctl(handle->fd, HOBOT_HBMEM_PMEM_IOC_INVAILD_MEM);
    if (ret < 0) {
        (void)hbmem_err("ioctl invaild handle fail\n");
        return;
    }
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the actual ddr physical address corresponding to the hbmem memory space address
 *
 * @param[in] handle: the hbmem pc buffer handle
 *
 * @retval "=0": failed
 * @retval "!=0": succeed,physical address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint64_t hb_mem_pc_phyaddr(hb_mem_pc_handle_t handle)
{
    if (handle == NULL) {
        (void)hbmem_err("invaild handle\n");
        return 0;
    }

    return handle->phys;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the real virtual address corresponding to the hbmem memory space address
 *
 * @param[in] handle: the hbmem pc buffer handle
 *
 * @retval "=0": Invalid virtual address
 * @retval "!=0": virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint64_t hb_mem_pc_virtaddr(hb_mem_pc_handle_t handle)
{
    if (handle == NULL) {
        (void)hbmem_err("invaild handle\n");
        return 0;
    }

    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
    return (uint64_t)handle->vaddr;
}
