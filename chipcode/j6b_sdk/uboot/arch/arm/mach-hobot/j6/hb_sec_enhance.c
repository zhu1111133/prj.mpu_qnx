// SPDX-License-Identifier: GPL-2.0+
/*
 * Security Enhancement Support
 *
 * Copyright (c) 2023 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <asm/io.h>
#include <linux/sizes.h>
#include <hb_sec_boot.h>

/* 7 region total */
#define REGION_CFG_BASE 0x00UL
#define REGION_SIZE	0x60U
/* for region setup register, there is a gap. use different size. */
#define REGION_REG_SIZE 0x58UL

/* register offset in echo region */
#define MFW_START_ADDR_L              0x00U
#define MFW_START_ADDR_H              0x04U
#define MFW_END_ADDR_L                0x08U
#define MFW_END_ADDR_H                0x0cU
// bitmap 8 * 32 = 256bit
#define MFW_MASTER_READ_DISABLE 0x10U
// bitmap 8 * 32 = 256bit
#define MFW_MASTER_WRITE_DISABLE 0x30U

#define MFW_NONSECURE_ACCESS_DISABLE  0x50U
#define MFW_CFG_LOCK                  0x54U


#define MFW_PASSWD                    0x1EACUL
#define MFW_FUSA_CTRL                 0x1EB0UL
#define MFW_FUSA_MISSION_MASK         0x1EB4UL
#define MFW_FUSA_MISSION_SET          0x1EB8UL
#define MFW_FUSA_MISSION_STATUS       0x1EBCUL

#define PASSWD_DEFAULT                0x0badbeefU
#define PASSWD_WRITE_ENABLE           0x95F2D303U

#define STEP_SIZE     0x04U
#define STEP_BIT_MASK (32U - 1U)

#define HB_FW_REG_BIT_NUM          32U
#define HB_FIREWALL_REGION_COUNT   64U
#define HB_FW_MAX_MASTER_REGS      8UL

#define	MFW_REGION_OFFSET(regin_idx, offset) \
	(REGION_CFG_BASE + (uint32_t) (((regin_idx) * REGION_SIZE) + (offset)))


static inline uint32_t _hb_firewall_region_read(uint32_t fw_base,
					uint32_t index, uint32_t offset)
{
	return readl(fw_base + MFW_REGION_OFFSET(index, offset));
}

static inline void _hb_firewall_region_write(uint32_t fw_base,
                                             uint32_t index,
                                             uint32_t offset, uint32_t val)
{
	uint32_t v;
	uint32_t try = 3U;
	uint32_t i;
	uint64_t fw_base_t = fw_base;
	void *base = (void *)fw_base_t + MFW_REGION_OFFSET(index, offset);

	for (i = 0U; i < try; ++i) {
		writel(val, base);
		v = _hb_firewall_region_read(fw_base, index, offset);
		if (v == val)
			break;
		if (i == try - 1U) {
			debug("Write fw base %#08x, val 0x%x failed.\n", fw_base, val);
		}
	}
}

static bool is_region_locked(uint32_t fw_base, uint32_t index)
{
	return _hb_firewall_region_read(fw_base, index, MFW_CFG_LOCK) != 0x0U ?
		true : false;
}

static uint32_t hb_firewall_is_region_unused(uint32_t fw_base, uint32_t index)
{
	uint32_t value;
	uint32_t i;

	if (true == is_region_locked(fw_base, index))
		return 0;

	for (i = 0; i < 8U; i++) {
		value = _hb_firewall_region_read(
			fw_base, index,
			MFW_MASTER_READ_DISABLE + i * STEP_SIZE);
		if (value)
			return 0;
	}

	for (i = 0; i < 8U; i++) {
		value = _hb_firewall_region_read(
			fw_base, index,
			MFW_MASTER_WRITE_DISABLE + i * STEP_SIZE);
		if (value)
			return 0;
	}
	value = _hb_firewall_region_read(
		fw_base, index, MFW_NONSECURE_ACCESS_DISABLE);
	if (value != 0UL)
		return 0;

	value = _hb_firewall_region_read(fw_base, index, MFW_CFG_LOCK);
	if (value != 0UL)
		return 0;

	return 1;
}

static uint32_t hb_firewall_find_unused_region(uint32_t fw_base)
{
	uint32_t i;

	for (i = 0; i < HB_FIREWALL_REGION_COUNT; i++) {
		if (1U == hb_firewall_is_region_unused(fw_base, (uint32_t) i))
			return i;
	}

	return HB_FIREWALL_REGION_COUNT;
}

int hb_protect_code_region_by_fw(uint32_t fw_base, uint64_t base, uint64_t size, uint32_t *index, uint32_t set)
{
	size_t i;
	uint32_t offset;
	uint64_t end;

	if (*index == HB_FIREWALL_REGION_COUNT) {
		*index = hb_firewall_find_unused_region(fw_base);
		if (*index == HB_FIREWALL_REGION_COUNT) {
			debug("No available firewall region.\n");
			return 1;
		}
	}

	/* Set start/end addr. */
	if (set) {
		end = base + size - SZ_4K;
		_hb_firewall_region_write(fw_base, *index, MFW_START_ADDR_L,
					  (uint32_t) (base & 0xffffffffUL));
		_hb_firewall_region_write(fw_base, *index, MFW_START_ADDR_H,
					  (uint32_t) ((base >> HB_FW_REG_BIT_NUM) & 0xffffffffUL));
		_hb_firewall_region_write(fw_base, *index, MFW_END_ADDR_L,
					   (uint32_t) (end & 0xffffffffUL));
		_hb_firewall_region_write(fw_base, *index, MFW_END_ADDR_H,
					  (uint32_t) ((end >> HB_FW_REG_BIT_NUM) & 0xffffffffUL));
	} else {
		_hb_firewall_region_write(fw_base, *index, MFW_START_ADDR_L, 0x0U);
		_hb_firewall_region_write(fw_base, *index, MFW_START_ADDR_H, 0x0U);
		_hb_firewall_region_write(fw_base, *index, MFW_END_ADDR_L, 0x0U);
		_hb_firewall_region_write(fw_base, *index, MFW_END_ADDR_H, 0x0U);
	}

	/* Only cpu master read/write enable */
	if (set) {
		for (i = 0; i < HB_FW_MAX_MASTER_REGS; i++) {
			offset = MFW_MASTER_READ_DISABLE + i * STEP_SIZE;
			if (i == HB_FW_MAX_MASTER_REGS - 1)
				_hb_firewall_region_write(fw_base, *index, offset,
							  (uint32_t) (0xFFC067FFUL));
			else
				_hb_firewall_region_write(fw_base, *index, offset,
							  (uint32_t) (0xffffffffUL));
		}

		for (i = 0; i < HB_FW_MAX_MASTER_REGS; i++) {
			offset = MFW_MASTER_WRITE_DISABLE + i * STEP_SIZE;
			if (i == HB_FW_MAX_MASTER_REGS - 1)
				_hb_firewall_region_write(fw_base, *index, offset,
							  (uint32_t) (0xFFC067FFUL));
			else
				_hb_firewall_region_write(fw_base, *index, offset,
							  (uint32_t) (0xffffffffUL));
		}
	} else {
		for (i = 0; i < HB_FW_MAX_MASTER_REGS; i++) {
			offset = MFW_MASTER_READ_DISABLE + i * STEP_SIZE;
			_hb_firewall_region_write(fw_base, *index, offset, 0x0U);
		}

		for (i = 0; i < HB_FW_MAX_MASTER_REGS; i++) {
			offset = MFW_MASTER_WRITE_DISABLE + i * STEP_SIZE;
			_hb_firewall_region_write(fw_base, *index, offset, 0x0U);
		}
	}

	/* Nonsecure access enable */
	_hb_firewall_region_write(fw_base, *index, MFW_NONSECURE_ACCESS_DISABLE, 0x0U);

	return 0;
}

__weak int hb_spl_early_prepare_boot(void)
{
	return 0;
}

__weak int hb_spl_board_prep_uboot(void)
{
	return 0;
}

__weak int hb_uboot_early_prepare_boot(void)
{
	return 0;
}

__weak int hb_board_prep_os(void)
{
	return 0;
}

