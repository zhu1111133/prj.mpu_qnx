/*
 * COPYRIGHT NOTICE
 * Copyright (C) 2020-2023 Horizon Robotics, Inc.
 * All rights reserved.
 *
 */
#ifndef __BPU_STL_H__
#define __BPU_STL_H__ /*PRQA S 0603*/ /* Linux header define style */

#define BPU_FUSA_CORE_NUM	(2u)
#define FC_SIZE					(64u)

/* The Special value to enable the fusa register */
#define PASSWD_KEY			(0x95F2D303u)
#define DEFAULT_PASSWD_KEY	(0x0badbeefu)
#define ALL_INT_MASK		(0xFFFFFFFFu)

/* BPU sys regs*/
#define SYS_PASSWORD			(0x00u)
#define SYS_FUSACTRL			(0x04u)
#define SYS_MINTMASK0			(0x10u)
#define SYS_MINTSTATSET0		(0x20u)
#define SYS_MINTSTAT0			(0x30u)

#define SYS_PARITY_DE_EN		((uint32_t)0x1u << 0u)
#define SYS_FAULT_INJECT_EN		((uint32_t)0x1u << 1u)
#define SYS_PARITY_FAULT_INJECT_SHIFT	(8u)
#define SYS_PARITY_FAULT_INJECT_MASK	((uint32_t)0xFu << 8u)
#define SYS_PARITY_ERR_APB_SHIFT	(0u)

/* BPU FUSA Register OFFSET */
#define PASSWORD			(0x00u)
#define FUSACTRL			(0x04u)
#define WTD_CLR				(0x08u)
#define FC_WTD_T			(0x0Cu)
#define INST_WTD_T			(0x10u)
//#define RSZ_WTD_T			(0x14u)

#define STATUSSET			(0x18u)

/* MissionIntMask */
#define MINTMASK0			(0x1Cu)
#define MINTMASK1			(0x20u)
#define MINTMASK2			(0x24u)
#define MINTMASK3			(0x28u)
#define MINTMASK4			(0x2Cu)
#define MINTMASK5			(0x30u)
#define MINTMASK6			(0x34u)
#define MINTMASK7			(0x38u)
#define MINTMASK8			(0x3Cu)
#define MINTMASK9			(0x40u)
#define MINTMASK10			(0x44u)
#define MINTMASK11			(0x48u)
#define MINTMASK12			(0x4Cu)
#define MINTMASK13			(0x50u)
#define MINTMASK14			(0x54u)
#define MINTMASK15			(0x58u)
#define MINTMASK16			(0x5Cu)
#define MINTMASK17			(0x60u)
#define MINTMASK18			(0x64u)
#define MINTMASK19			(0x68u)
#define MINTMASK20			(0x6Cu)
#define MINTMASK21			(0x70u)
#define MINTMASK22			(0x74u)
#define MINTMASK23			(0x78u)
#define MINTMASK24			(0x7Cu)
#define MINTMASK25			(0x80u)
#define MINTMASK26			(0x84u)
#define MINTMASK27			(0x88u)
#define MINTMASK28			(0x8Cu)
#define MINTMASK29			(0x90u)
#define MINTMASK30			(0x94u)
#define MINTMASK31			(0x98u)
#define MINTMASK32			(0x9Cu)
#define MINTMASK33			(0xA0u)
#define MINTMASK34			(0xA4u)
#define MINTMASK35			(0xA8u)
#define MINTMASK_END		MINTMASK35

/* LatentIntEn */
#define LINTMASK0			(0xACu)
#define LINTMASK1			(0xB0u)
#define LINTMASK2			(0xB4u)
#define LINTMASK3			(0xB8u)
#define LINTMASK4			(0xBCu)
#define LINTMASK5			(0xC0u)
#define LINTMASK6			(0xC4u)
#define LINTMASK7			(0xC8u)
#define LINTMASK8			(0xCCu)
#define LINTMASK9			(0xD0u)
#define LINTMASK10			(0xD4u)
#define LINTMASK11			(0xD8u)
#define LINTMASK12			(0xDCu)
#define LINTMASK13			(0xE0u)
#define LINTMASK14			(0xE4u)
#define LINTMASK15			(0xE8u)
#define LINTMASK16			(0xECu)
#define LINTMASK17			(0xF0u)
#define LINTMASK18			(0xF4u)
#define LINTMASK19			(0xF8u)
#define LINTMASK20			(0xFCu)
#define LINTMASK21			(0x100u)
#define LINTMASK22			(0x104u)
#define LINTMASK23			(0x108u)
#define LINTMASK24			(0x10Cu)
#define LINTMASK25			(0x110u)
#define LINTMASK26			(0x114u)
#define LINTMASK27			(0x118u)
#define LINTMASK28			(0x11Cu)
#define LINTMASK29			(0x120u)
#define LINTMASK30			(0x124u)
#define LINTMASK31			(0x128u)
#define LINTMASK32			(0x12Cu)
#define LINTMASK33			(0x130u)
#define LINTMASK_END		LINTMASK33

/* MissionIntStatus */
#define MINTSTAT0			(0x134u)
#define MINTSTAT1			(0x138u)
#define MINTSTAT2			(0x13Cu)
#define MINTSTAT3			(0x140u)
#define MINTSTAT4			(0x144u)
#define MINTSTAT5			(0x148u)
#define MINTSTAT6			(0x14Cu)
#define MINTSTAT7			(0x150u)
#define MINTSTAT8			(0x154u)
#define MINTSTAT9			(0x158u)
#define MINTSTAT10			(0x15Cu)
#define MINTSTAT11			(0x160u)
#define MINTSTAT12			(0x164u)
#define MINTSTAT13			(0x168u)
#define MINTSTAT14			(0x16Cu)
#define MINTSTAT15			(0x170u)
#define MINTSTAT16			(0x174u)
#define MINTSTAT17			(0x178u)
#define MINTSTAT18			(0x17Cu)
#define MINTSTAT19			(0x180u)
#define MINTSTAT20			(0x184u)
#define MINTSTAT21			(0x188u)
#define MINTSTAT22			(0x18Cu)
#define MINTSTAT23			(0x190u)
#define MINTSTAT24			(0x194u)
#define MINTSTAT25			(0x198u)
#define MINTSTAT26			(0x19Cu)
#define MINTSTAT27			(0x1A0u)
#define MINTSTAT28			(0x1A4u)
#define MINTSTAT29			(0x1A8u)
#define MINTSTAT30			(0x1ACu)
#define MINTSTAT31			(0x1B0u)
#define MINTSTAT32			(0x1B4u)
#define MINTSTAT33			(0x1B8u)
#define MINTSTAT34			(0x1BCu)
#define MINTSTAT35			(0x1C0u)
#define MINTSTAT_END		MINTSTAT35

/* LatentIntStatus */
#define LINTSTAT0			(0x1C4u)
#define LINTSTAT1			(0x1C8u)
#define LINTSTAT2			(0x1CCu)
#define LINTSTAT3			(0x1D0u)
#define LINTSTAT4			(0x1D4u)
#define LINTSTAT5			(0x1D8u)
#define LINTSTAT6			(0x1DCu)
#define LINTSTAT7			(0x1E0u)
#define LINTSTAT8			(0x1E4u)
#define LINTSTAT9			(0x1E8u)
#define LINTSTAT10			(0x1ECu)
#define LINTSTAT11			(0x1F0u)
#define LINTSTAT12			(0x1F4u)
#define LINTSTAT13			(0x1F8u)
#define LINTSTAT14			(0x1FCu)
#define LINTSTAT15			(0x200u)
#define LINTSTAT16			(0x204u)
#define LINTSTAT17			(0x208u)
#define LINTSTAT18			(0x20Cu)
#define LINTSTAT19			(0x210u)
#define LINTSTAT20			(0x214u)
#define LINTSTAT21			(0x218u)
#define LINTSTAT22			(0x21Cu)
#define LINTSTAT23			(0x220u)
#define LINTSTAT24			(0x224u)
#define LINTSTAT25			(0x228u)
#define LINTSTAT26			(0x22Cu)
#define LINTSTAT27			(0x230u)
#define LINTSTAT28			(0x234u)
#define LINTSTAT29			(0x238u)
#define LINTSTAT30			(0x23Cu)
#define LINTSTAT31			(0x240u)
#define LINTSTAT32			(0x244u)
#define LINTSTAT33			(0x248u)
#define LINTSTAT_END		LINTSTAT33

/* FUSACTL Bits */
#define ECC_EN_EN			((uint32_t)0x1u << 0u)
#define ECC_DE_EN			((uint32_t)0x1u << 1u)
#define PARITY_EN_EN		((uint32_t)0x1u << 2u)
#define PARITY_DE_EN		((uint32_t)0x1u << 3u)
#define DCLS_COMP_EN		((uint32_t)0x1u << 4u)
#define PATTERN_EN			((uint32_t)0x1u << 5u)
#define AXI_TRAN_EN			((uint32_t)0x0u << 6u) // j5p bit reserved
#define AXI_MUX_EN			((uint32_t)0x0u << 7u) // j5p bit reserved
#define RSZ_WTD_EN			((uint32_t)0x0u << 8u) // j5p bit reserved
#define INST_WTD_EN			((uint32_t)0x1u << 9u)
#define FC_WTD_EN			((uint32_t)0x1u << 10u)

//#define RSZ_WTD_CLR			((uint32_t)0x1u << 0u)
#define INST_WTD_CLR		((uint32_t)0x1u << 1u)
#define FC_WTD_CLR			((uint32_t)0x1u << 2u)

#define FAULT_INJECT_EN		((uint32_t)0x1u << 15u)
#define PARITY_FAULT_INJECT_SHIFT	(16u)
#define PARITY_FAULT_INJECT_MASK	((uint32_t)0xFu << 16u)
#define PARITY_ERR_APB_SHIFT	(24u)

/* follow for watchdog default limit */
//#define RSZ_WTD_LIMIT		(0xffffffffu)
#define INST_WTD_LIMIT		(0xffffffffu)
#define FC_WTD_LIMIT		(0xffffffffu)

static uint32_t error_code_base[] = {(297u - 4u), (341 - 4u)};
/* the error bus offset 4u */
#define SYS_MINTERR		(4u)
#define LINTERR_START	(5u)
#define LINTERR_END		(22u)
#define MINTERR_START	(23u)
#define MINTERR_END		(42u)

#define BPU_FUSA_TEST_CSR	(0x4602008Cu)
#define BPU_FUSA_SYS_TEST_CSR	(0x46010038u)
#define BPU_FUSA_CORE_CSR_GAP	(0x800000u)

static inline uint32_t bpu_fusa_stat_reg_march(uint32_t index)
{
	if ((index >= 8) && (index <= 15)) {
		return (index - 8) * 2 + 8;
	} else if(index > 15) {
		return index + 16;
	} else {
		return index;
	}
}

static uint16_t bpu_inject_code[BPU_FUSA_CORE_NUM][4] = {
	{335, 332, 334, 297},
	{379, 376, 378, 341}
};

static uint64_t fusa_fc_inst[] = {
	0x000000000000f005,
	0x000000000000000f
};

static uint64_t fusa_fc_sram_init_inst[] = {
	0x00000003ffff0181, 0x00000003ffff0187, 0x000000000000f003, 0x4000840000000013, 0x00007000f07ff023,
    0x0000004000000033, 0x4000840000020053, 0x0000000000000073, 0x0000000000000113, 0x0000000000003903,
    0x0000000000008800, 0x000000000000f003, 0x40005c0000020013, 0x00007016f07ff023, 0x000005c002017033,
    0x4000840000000053, 0x0000000000000073, 0x0000000000000113, 0x0000000000003903, 0x0000000000008800,
    0x000000000000f001, 0x0000900008000901, 0x0000000000002800, 0x4000180000240011, 0x00007001f0007021,
    0x0000004008000031, 0x40000c0000000051, 0x000070023000b061, 0x000000400c000071, 0x0000012900018141,
    0x0000480005081901, 0x0000000000002800, 0x000000000000f007, 0x0000900008000907, 0x0000000000080800,
    0x4000180000240017, 0x00007001f0007027, 0x0000004008000037, 0x40000c0000000057, 0x000070023000b067,
    0x000000400c000077, 0x0000012900018147, 0x0000480005081907, 0x0000000000080800, 0x000000000000f001,
    0x4000840000240011, 0x0001f000f0003021, 0x0000004000002031, 0x40000c0000000051, 0x0009f00130007061,
    0x0000004008008071, 0x40008400002a0091, 0x00000040000020b1, 0x0000652900018141, 0x000048000109a901,
    0x0000000000002800, 0x000000000000f007, 0x4000840000240017, 0x0001f000f0003027, 0x0000004000002037,
    0x40000c0000000057, 0x0009f00130007067, 0x0000004008008077, 0x40008400002a0097, 0x00000040000020b7,
    0x0000652900018147, 0x000048000109a907, 0x0000000000080800, 0x000000000000f002, 0x00003000f0007062,
    0x8000840000180052, 0x0000004000000072, 0x0100400000000902, 0x0000000000004800, 0x000000000000f002,
    0x4000180000240012, 0x0000000000000032, 0x00007000f0001062, 0x40000c0000000052, 0x0000000000000072,
    0x0110000000000902, 0x0000000000004800, 0x000000000000f004, 0x4000180000240014, 0x00007000f0001024,
    0x0000000000000034, 0x40000c0000000054, 0x00007001f0003064, 0x0000004004000074, 0x0000000000080134,
    0x0000000000008904, 0x0000000000010800, 0x000000000000f002, 0x8000840000040012, 0x00007007d0000022,
    0x0000000000001032, 0x4008840000000052, 0x00007007d0000062, 0x0000000000001072, 0x4000840000020092,
    0x00000200000010b2, 0xc0009000000800d2, 0x00000000020020f2, 0x0114500000000102, 0x0008000000000912,
    0x0000000000004800, 0x0000000000000000, 0x0000000000000181, 0x0000000000000187, 0x000000000000000f,
};

static inline int32_t bpu_fusa_fill_fc_data(void *fc_data,
		uint32_t inst_addr, uint32_t inst_size)
{
	uint32_t *tmp_val;
	if (fc_data == NULL) {
		return -EINVAL;
	}

/* Test Fc create data */
	tmp_val = (uint32_t *)fc_data;
	tmp_val[0] = inst_addr;
	tmp_val[1] = inst_size;

	return 0;
}

static inline int32_t bpu_fusa_fill_sram_fc_data(void *fc_data,
		uint32_t inst_addr, uint32_t inst_size, uint32_t sram_data_addr)
{
	uint32_t *tmp_val;
	if (fc_data == NULL) {
		return -EINVAL;
	}

	tmp_val = (uint32_t *)fc_data;
	tmp_val[0] = inst_addr;
	tmp_val[1] = inst_size;

	return 0;
}

#endif
