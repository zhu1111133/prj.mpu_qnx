/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2021 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#include "isp_drv.h"

/**
 *   Initialize access to ISP I/O memory.
 *
 *   This function initialize access to ISP I/O memory.
 *
 *   @return 0 on success
 */
int32_t system_isp_init(uint32_t hw_id)
{
#ifdef ISP_J6
	vio_reset_control(ISP_MODULE, hw_id, "isp_rst");
#else
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "p_hw_ctx = %pK, is null!\n", p_hw_ctx);
		return HB_FAILURE;
	}

	if (p_hw_ctx->hw_id == ISP0_HW_ID) {
		vio_reset_module((uint32_t)ISP0_RST, SOFT_RST_ALL);
	} else if (p_hw_ctx->hw_id == ISP1_HW_ID) {
		vio_reset_module((uint32_t)ISP1_RST, SOFT_RST_ALL);
	} else {
		LOG(LOG_ERR, "wrong hw id = %d\n", p_hw_ctx->hw_id);
	}

#endif
	return HB_SUCCESS;
}

/**
 *   DeInitialize access to ISP I/O memory.
 *
 *   This function DeInitialize access to ISP I/O memory.
 *
 */
void system_isp_deinit(uint32_t hw_id)
{
#ifdef ISP_J6
	vio_reset_control(ISP_MODULE, hw_id, "isp_rst");
#endif
	LOG(LOG_DEBUG, "IO functionality has been closed");
}

uint8_t system_isp_mem_read(void *dst, void *src, uint32_t elem, uint8_t elemSz)
{
	int32_t result = 0;

	memcpy(dst, src, elem * elemSz);

	return result;
}

void *phy_addr_to_ker_virt_addr(uint32_t addr, HB_BOOL *pbIsiomem)
{
	void *p_virt_addr = NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t i;

	for (i = 0; i < ISP_IP_MAX; i++) {
		p_hw_ctx = isp_drv_get_hw_ctx(i);
		if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "p_hw_ctx = %pK, is null!\n", p_hw_ctx);
			return NULL;
		}

		if ((p_hw_ctx->isp_addr.reg_base_vir == NULL)
			|| (p_hw_ctx->isp_addr.cdma_base_vir == NULL)
			|| (p_hw_ctx->isp_addr.cdma_slot_start_vir == NULL)) {
			LOG(LOG_ERR, "Failed to read memory from address %#x. Base pointer is null ", addr);
			return NULL;
		}

		*pbIsiomem = HB_FALSE;
		if ((addr >= p_hw_ctx->isp_addr.regs_base_phy)
		     && (addr < (p_hw_ctx->isp_addr.regs_base_phy + LEN_ADDR_ISP))) {
			*pbIsiomem = HB_TRUE;
			return p_virt_addr = (void *)(p_hw_ctx->isp_addr.reg_base_vir + addr - p_hw_ctx->isp_addr.regs_base_phy);
		} else if ((addr >= p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32) && 
			     (addr < (p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32 + LEN_ADDR_ISP + (FIRMWARE_CONTEXT_NUMBER) * (LEN_ADDR_ISP + LEN_ADDR_META)))) {
			return p_virt_addr = (void *)(p_hw_ctx->isp_addr.cdma_base_vir + addr - p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32);
		} else {
			continue;
		}
	}

	LOG(LOG_ERR, "Memory address %#x is wrong ", addr);

	return NULL;
}

void system_isp_read_reg(uint32_t hw_id, void *mem_start, uint32_t offset, uint32_t size)
{
	HB_BOOL bIsiomem;
	void *reg_start;

	if (NULL == mem_start) {
		LOG(LOG_ERR, "Buffer addr err");
		return;
	}

	reg_start = phy_addr_to_ker_virt_addr(phy_addr_isp(hw_id) + offset, &bIsiomem);
	if (NULL == reg_start) {
		LOG(LOG_ERR, "Reg addr err");
		return;
	}
	mem_start += offset;
	memcpy_fromio(mem_start, reg_start, size);
}

uint32_t system_isp_read_32(uint32_t addr)
{
	uint32_t result = 0;
	void *ptr = NULL;
	HB_BOOL bIsiomem;

	ptr = phy_addr_to_ker_virt_addr(addr, &bIsiomem);
	if (NULL == ptr) {
		return -1;
	}

	if (HB_TRUE == bIsiomem) {
		result = ioread32(ptr);
	} else {
		result = *(volatile uint32_t *)ptr;
	}

	return result;
}

uint16_t system_isp_read_16(uint32_t addr)
{
	uint32_t result = 0;
	void *ptr = NULL;
	HB_BOOL bIsiomem;

	ptr = phy_addr_to_ker_virt_addr(addr, &bIsiomem);
	if (NULL == ptr) {
		return -1;
	}

	if (HB_TRUE == bIsiomem) {
		result = ioread16(ptr);
	} else {
		result = *(volatile uint16_t *)ptr;
	}

	return result;
}

uint8_t system_isp_read_8(uint32_t addr)
{
	uint32_t result = 0;
	void *ptr = NULL;
	HB_BOOL bIsiomem;

	ptr = phy_addr_to_ker_virt_addr(addr, &bIsiomem);
	if (NULL == ptr) {
		return -1;
	}

	if (HB_TRUE == bIsiomem) {
		result = ioread8(ptr);
	} else {
		result = *(volatile uint8_t *)ptr;
	}

	return result;
}

void system_isp_write_32(uint32_t addr, uint32_t data)
{
	void *ptr = NULL;
	HB_BOOL bIsiomem;

	ptr = phy_addr_to_ker_virt_addr(addr, &bIsiomem);
	if (NULL == ptr) {
		return;
	}

	if (HB_TRUE == bIsiomem) {
		iowrite32(data, ptr);
	} else {
		*(volatile uint32_t *)ptr = data;
	}

	return;
}

int32_t system_isp_loading_lut(uint32_t addr, void *pdata, uint32_t len)
{
	void *ptr = NULL;
	HB_BOOL bIsiomem;

	if ((NULL == pdata) || (0 == len)) {
		LOG(LOG_ERR, "pdata = %pK is null, or len = %d is zero !\n", pdata, len);
		return HB_FAILURE;
	}

	ptr = phy_addr_to_ker_virt_addr(addr, &bIsiomem);
	if ((NULL == ptr) || (HB_TRUE == bIsiomem)) {
		LOG(LOG_ERR, "ptr = %pK is null, or bIsiomem = %d is HB_TRUE !\n", ptr, bIsiomem);
		return HB_FAILURE;
	}

	memcpy(ptr, pdata, len);

	return HB_SUCCESS;
}

void system_isp_write_16(uint32_t addr, uint16_t data)
{
	void *ptr = NULL;
	HB_BOOL bIsiomem;

	ptr = phy_addr_to_ker_virt_addr(addr, &bIsiomem);
	if (NULL == ptr) {
		return;
	}

	if (HB_TRUE == bIsiomem) {
		iowrite16(data, ptr);
	} else {
		*(volatile uint16_t *)ptr = data;
	}

	return;
}

void system_isp_write_8(uint32_t addr, uint8_t data)
{
	void *ptr = NULL;
	HB_BOOL bIsiomem;

	ptr = phy_addr_to_ker_virt_addr(addr, &bIsiomem);
	if (NULL == ptr) {
		return;
	}

	if (HB_TRUE == bIsiomem) {
		iowrite8(data, ptr);
	} else {
		*(volatile uint8_t *)ptr = data;
	}

	return;
}
