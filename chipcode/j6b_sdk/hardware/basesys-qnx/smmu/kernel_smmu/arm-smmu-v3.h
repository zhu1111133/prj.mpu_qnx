/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * IOMMU API for ARM architected SMMUv3 implementations.
 *
 * Copyright (C) 2015 ARM Limited
 */
/**
 * @file arm-smmu-v3.h
 *
 * @NO{S17E08C01I}
 * @ASIL{B}
 */
#ifndef _ARM_SMMU_V3_H
#define _ARM_SMMU_V3_H

#ifndef __QNX__
#include <linux/bitfield.h>
#include <linux/iommu.h>
#include <linux/kernel.h>
#include <linux/mmzone.h>
#include <linux/sizes.h>
#include <linux/pm_runtime.h>

#else
#include <stdint.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/cache.h>
#include <sys/wait.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <stdatomic.h>

#include "osal.h"
#include "rbtree.h"
#include "linux/refcount.h"
#include "regmap.h"
#include "hobot_smmu.h"
#include "iommu.h"

#define	SMMU_CHRDEV_NAME		"smmu"
#define HOBOT_SMMU_DEVICE_NAME_LEN	32U

#define IOMMU_PASID_INVALID	((uint32_t)(-1))

#define IOMMU_FAULT_PERM_READ	(1U << 0) /* read */
#define IOMMU_FAULT_PERM_WRITE	(1U << 1) /* write */
#define IOMMU_FAULT_PERM_EXEC	(1U << 2) /* exec */
#define IOMMU_FAULT_PERM_PRIV	(1U << 3) /* privileged */

/* Generic fault types, can be expanded IRQ remapping fault */
enum iommu_fault_type {
	IOMMU_FAULT_DMA_UNRECOV = 1,	/* unrecoverable fault */
	IOMMU_FAULT_PAGE_REQ,		/* page request fault */
};

enum iommu_fault_reason {
	IOMMU_FAULT_REASON_UNKNOWN = 0,

	/* Could not access the PASID table (fetch caused external abort) */
	IOMMU_FAULT_REASON_PASID_FETCH,

	/* PASID entry is invalid or has configuration errors */
	IOMMU_FAULT_REASON_BAD_PASID_ENTRY,

	/*
	 * PASID is out of range (e.g. exceeds the maximum PASID
	 * supported by the IOMMU) or disabled.
	 */
	IOMMU_FAULT_REASON_PASID_INVALID,

	/*
	 * An external abort occurred fetching (or updating) a translation
	 * table descriptor
	 */
	IOMMU_FAULT_REASON_WALK_EABT,

	/*
	 * Could not access the page table entry (Bad address),
	 * actual translation fault
	 */
	IOMMU_FAULT_REASON_PTE_FETCH,

	/* Protection flag check failed */
	IOMMU_FAULT_REASON_PERMISSION,

	/* access flag check failed */
	IOMMU_FAULT_REASON_ACCESS,

	/* Output address of a translation stage caused Address Size fault */
	IOMMU_FAULT_REASON_OOR_ADDRESS,
};
#endif


/* MMIO registers */
#define ARM_SMMU_IDR0			0x0
#define IDR0_ST_LVL			GENMASK(28, 27)
#define IDR0_ST_LVL_2LVL		1
#define IDR0_STALL_MODEL		GENMASK(25, 24)
#define IDR0_STALL_MODEL_STALL		0
#define IDR0_STALL_MODEL_FORCE		2
#define IDR0_TTENDIAN			GENMASK(22, 21)
#define IDR0_TTENDIAN_MIXED		0
#define IDR0_TTENDIAN_LE		2
#define IDR0_TTENDIAN_BE		3
#define IDR0_CD2L			(1U << 19)
#define IDR0_VMID16			(1U << 18)
#define IDR0_PRI			(1U << 16)
#define IDR0_SEV			(1U << 14)
#define IDR0_MSI			(1U << 13)
#define IDR0_ASID16			(1U << 12)
#define IDR0_ATS			(1U << 10)
#define IDR0_HYP			(1U << 9)
#define IDR0_COHACC			(1U << 4)
#define IDR0_TTF			GENMASK(3, 2)
#define IDR0_TTF_AARCH64		2
#define IDR0_TTF_AARCH32_64		3
#define IDR0_S1P			(1U << 1)
#define IDR0_S2P			(1U << 0)

#define ARM_SMMU_IDR1			0x4
#define IDR1_TABLES_PRESET		(1U << 30)
#define IDR1_QUEUES_PRESET		(1U << 29)
#define IDR1_REL			(1U << 28)
#define IDR1_CMDQS			GENMASK(25, 21)
#define IDR1_EVTQS			GENMASK(20, 16)
#define IDR1_PRIQS			GENMASK(15, 11)
#define IDR1_SSIDSIZE			GENMASK(10, 6)
#define IDR1_SIDSIZE			GENMASK(5, 0)

#define ARM_SMMU_IDR3			0xc
#define IDR3_RIL			(1U << 10)

#define ARM_SMMU_IDR5			0x14
#define IDR5_STALL_MAX			GENMASK(31, 16)
#define IDR5_GRAN64K			(1U << 6)
#define IDR5_GRAN16K			(1U << 5)
#define IDR5_GRAN4K			(1U << 4)
#define IDR5_OAS			GENMASK(2, 0)
#define IDR5_OAS_32_BIT			0
#define IDR5_OAS_36_BIT			1
#define IDR5_OAS_40_BIT			2
#define IDR5_OAS_42_BIT			3
#define IDR5_OAS_44_BIT			4
#define IDR5_OAS_48_BIT			5
#define IDR5_OAS_52_BIT			6
#define IDR5_VAX			GENMASK(11, 10)
#define IDR5_VAX_52_BIT			1

#define ARM_SMMU_CR0			0x20
#define CR0_ATSCHK			(1U << 4)
#define CR0_CMDQEN			(1U << 3)
#define CR0_EVTQEN			(1U << 2)
#define CR0_PRIQEN			(1U << 1)
#define CR0_SMMUEN			(1U << 0)

#define ARM_SMMU_CR0ACK			0x24

#define ARM_SMMU_CR1			0x28
#define CR1_TABLE_SH			GENMASK(11, 10)
#define CR1_TABLE_OC			GENMASK(9, 8)
#define CR1_TABLE_IC			GENMASK(7, 6)
#define CR1_QUEUE_SH			GENMASK(5, 4)
#define CR1_QUEUE_OC			GENMASK(3, 2)
#define CR1_QUEUE_IC			GENMASK(1, 0)
/* CR1 cacheability fields don't quite follow the usual TCR-style encoding */
#define CR1_CACHE_NC			0
#define CR1_CACHE_WB			1
#define CR1_CACHE_WT			2

#define ARM_SMMU_CR2			0x2c
#define CR2_PTM				(1U << 2)
#define CR2_RECINVSID			(1U << 1)
#define CR2_E2H				(1U << 0)

#define ARM_SMMU_GBPA			0x44
#define GBPA_UPDATE			(1U << 31)
#define GBPA_ABORT			(1U << 20)

#define ARM_SMMU_IRQ_CTRL		0x50
#define IRQ_CTRL_EVTQ_IRQEN		(1U << 2)
#define IRQ_CTRL_PRIQ_IRQEN		(1U << 1)
#define IRQ_CTRL_GERROR_IRQEN		(1U << 0)

#define ARM_SMMU_IRQ_CTRLACK		0x54

#define ARM_SMMU_GERROR			0x60
#define GERROR_SFM_ERR			(1U << 8)
#define GERROR_MSI_GERROR_ABT_ERR	(1U << 7)
#define GERROR_MSI_PRIQ_ABT_ERR		(1U << 6)
#define GERROR_MSI_EVTQ_ABT_ERR		(1U << 5)
#define GERROR_MSI_CMDQ_ABT_ERR		(1U << 4)
#define GERROR_PRIQ_ABT_ERR		(1U << 3)
#define GERROR_EVTQ_ABT_ERR		(1U << 2)
#define GERROR_CMDQ_ERR			(1U << 0)
#define GERROR_ERR_MASK			0x1fdU

#define ARM_SMMU_GERRORN		0x64

#define ARM_SMMU_GERROR_IRQ_CFG0	0x68
#define ARM_SMMU_GERROR_IRQ_CFG1	0x70
#define ARM_SMMU_GERROR_IRQ_CFG2	0x74

#define ARM_SMMU_STRTAB_BASE		0x80
#define STRTAB_BASE_RA			(1UL << 62)
#define STRTAB_BASE_ADDR_MASK		GENMASK_ULL(51, 6)

#define ARM_SMMU_STRTAB_BASE_CFG	0x88
#define STRTAB_BASE_CFG_FMT		GENMASK(17, 16)
#define STRTAB_BASE_CFG_FMT_LINEAR	0
#define STRTAB_BASE_CFG_FMT_2LVL	1
#define STRTAB_BASE_CFG_SPLIT		GENMASK(10, 6)
#define STRTAB_BASE_CFG_LOG2SIZE	GENMASK(5, 0)

#define ARM_SMMU_CMDQ_BASE		0x90
#define ARM_SMMU_CMDQ_PROD		0x98
#define ARM_SMMU_CMDQ_CONS		0x9c

#define ARM_SMMU_EVTQ_BASE		0xa0
#define ARM_SMMU_EVTQ_PROD		0xa8
#define ARM_SMMU_EVTQ_CONS		0xac
#define ARM_SMMU_EVTQ_IRQ_CFG0		0xb0
#define ARM_SMMU_EVTQ_IRQ_CFG1		0xb8
#define ARM_SMMU_EVTQ_IRQ_CFG2		0xbc

#define ARM_SMMU_PRIQ_BASE		0xc0
#define ARM_SMMU_PRIQ_PROD		0xc8
#define ARM_SMMU_PRIQ_CONS		0xcc
#define ARM_SMMU_PRIQ_IRQ_CFG0		0xd0
#define ARM_SMMU_PRIQ_IRQ_CFG1		0xd8
#define ARM_SMMU_PRIQ_IRQ_CFG2		0xdc

#define ARM_SMMU_REG_SZ			0xe00

/* Common MSI config fields */
#define MSI_CFG0_ADDR_MASK		GENMASK_ULL(51, 2)
#define MSI_CFG2_SH			GENMASK(5, 4)
#define MSI_CFG2_MEMATTR		GENMASK(3, 0)

/* Common memory attribute values */
#define ARM_SMMU_SH_NSH			0
#define ARM_SMMU_SH_OSH			2
#define ARM_SMMU_SH_ISH			3
#define ARM_SMMU_MEMATTR_DEVICE_nGnRE	0x1
#define ARM_SMMU_MEMATTR_OIWB		0xf

#define Q_IDX(llq, p)			((p) & (((u32)1 << (llq)->max_n_shift) - (u32)1))
#define Q_WRP(llq, p)			((p) & ((u32)1 << (llq)->max_n_shift))
#define Q_OVERFLOW_FLAG			((u32)1 << 31)
#define Q_OVF(p)			((p) & Q_OVERFLOW_FLAG)
#define Q_ENT(q, p)			((q)->base +			\
					 Q_IDX(&((q)->llq), p) *	\
					 (q)->ent_dwords)

#define Q_BASE_RWA			(1UL << 62)
#define Q_BASE_ADDR_MASK		GENMASK_ULL(51, 5)
#define Q_BASE_LOG2SIZE			GENMASK(4, 0)

/* Ensure DMA allocations are naturally aligned */
#ifdef CONFIG_CMA_ALIGNMENT
#define Q_MAX_SZ_SHIFT			(PAGE_SHIFT + CONFIG_CMA_ALIGNMENT)
#else
#define Q_MAX_SZ_SHIFT			(PAGE_SHIFT + MAX_ORDER - 1)
#endif
#define Q_MIN_SZ_SHIFT			(PAGE_SHIFT)

/*
 * Stream table.
 *
 * Linear: Enough to cover 1 << IDR1.SIDSIZE entries
 * 2lvl: 128k L1 entries,
 *       256 lazy entries per table (each table covers a PCI bus)
 */
#define STRTAB_L1_SZ_SHIFT		20U
#define STRTAB_SPLIT			8U

#define STRTAB_L1_DESC_DWORDS		1U
#define STRTAB_L1_DESC_SPAN		GENMASK_ULL(4, 0)
#define STRTAB_L1_DESC_L2PTR_MASK	GENMASK_ULL(51, 6)

#define STRTAB_STE_DWORDS		8U
#define STRTAB_STE_0_V			(1UL << 0)
#define STRTAB_STE_0_CFG		GENMASK_ULL(3, 1)
#define STRTAB_STE_0_CFG_ABORT		0
#define STRTAB_STE_0_CFG_BYPASS		4
#define STRTAB_STE_0_CFG_S1_TRANS	5
#define STRTAB_STE_0_CFG_S2_TRANS	6

#define STRTAB_STE_0_S1FMT		GENMASK_ULL(5, 4)
#define STRTAB_STE_0_S1FMT_LINEAR	0
#define STRTAB_STE_0_S1FMT_64K_L2	2
#define STRTAB_STE_0_S1CTXPTR_MASK	GENMASK_ULL(51, 6)
#define STRTAB_STE_0_S1CDMAX		GENMASK_ULL(63, 59)

#define STRTAB_STE_1_S1DSS		GENMASK_ULL(1, 0)
#define STRTAB_STE_1_S1DSS_TERMINATE	0x0
#define STRTAB_STE_1_S1DSS_BYPASS	0x1
#define STRTAB_STE_1_S1DSS_SSID0	0x2

#define STRTAB_STE_1_S1C_CACHE_NC	0UL
#define STRTAB_STE_1_S1C_CACHE_WBRA	1UL
#define STRTAB_STE_1_S1C_CACHE_WT	2UL
#define STRTAB_STE_1_S1C_CACHE_WB	3UL
#define STRTAB_STE_1_S1CIR		GENMASK_ULL(3, 2)
#define STRTAB_STE_1_S1COR		GENMASK_ULL(5, 4)
#define STRTAB_STE_1_S1CSH		GENMASK_ULL(7, 6)

#define STRTAB_STE_1_S1STALLD		(1UL << 27)

#define STRTAB_STE_1_EATS		GENMASK_ULL(29, 28)
#define STRTAB_STE_1_EATS_ABT		0UL
#define STRTAB_STE_1_EATS_TRANS		1UL
#define STRTAB_STE_1_EATS_S1CHK		2UL

#define STRTAB_STE_1_STRW		GENMASK_ULL(31, 30)
#define STRTAB_STE_1_STRW_NSEL1		0UL
#define STRTAB_STE_1_STRW_EL2		2UL

#define STRTAB_STE_1_MEMATTR		GENMASK_ULL((99-64), (96-64))

#define STRTAB_STE_1_MTCFG		(1UL << (100-64))
#define STRTAB_STE_1_MTCFG_INCOMING 	0UL
#define STRTAB_STE_1_MTCFG_REPLACE_BY_MEMATTR 	1UL

#define STRTAB_STE_1_ALLOCCFG		GENMASK_ULL((104-64), (101-64))
#define STRTAB_STE_1_SHCFG_NON_SHAREABLE	0UL
#define STRTAB_STE_1_SHCFG_OUTER_SHAREABLE	2UL

#define STRTAB_STE_1_SHCFG		GENMASK_ULL(45, 44)
#define STRTAB_STE_1_SHCFG_INCOMING	1UL

#define STRTAB_STE_2_S2VMID		GENMASK_ULL(15, 0)
#define STRTAB_STE_2_VTCR		GENMASK_ULL(50, 32)
#define STRTAB_STE_2_VTCR_S2T0SZ	GENMASK_ULL(5, 0)
#define STRTAB_STE_2_VTCR_S2SL0		GENMASK_ULL(7, 6)
#define STRTAB_STE_2_VTCR_S2IR0		GENMASK_ULL(9, 8)
#define STRTAB_STE_2_VTCR_S2OR0		GENMASK_ULL(11, 10)
#define STRTAB_STE_2_VTCR_S2SH0		GENMASK_ULL(13, 12)
#define STRTAB_STE_2_VTCR_S2TG		GENMASK_ULL(15, 14)
#define STRTAB_STE_2_VTCR_S2PS		GENMASK_ULL(18, 16)
#define STRTAB_STE_2_S2AA64		(1UL << 51)
#define STRTAB_STE_2_S2ENDI		(1UL << 52)
#define STRTAB_STE_2_S2PTW		(1UL << 54)
#define STRTAB_STE_2_S2R		(1UL << 58)

#define STRTAB_STE_3_S2TTB_MASK		GENMASK_ULL(51, 4)

/*
 * Context descriptors.
 *
 * Linear: when less than 1024 SSIDs are supported
 * 2lvl: at most 1024 L1 entries,
 *       1024 lazy entries per table.
 */
#define CTXDESC_SPLIT			10U
#define CTXDESC_L2_ENTRIES		(1U << CTXDESC_SPLIT)

#define CTXDESC_L1_DESC_DWORDS		1U
#define CTXDESC_L1_DESC_V		(1UL << 0)
#define CTXDESC_L1_DESC_L2PTR_MASK	GENMASK_ULL(51, 12)

#define CTXDESC_CD_DWORDS		8U
#define CTXDESC_CD_0_TCR_T0SZ		GENMASK_ULL(5, 0)
#define CTXDESC_CD_0_TCR_TG0		GENMASK_ULL(7, 6)
#define CTXDESC_CD_0_TCR_IRGN0		GENMASK_ULL(9, 8)
#define CTXDESC_CD_0_TCR_ORGN0		GENMASK_ULL(11, 10)
#define CTXDESC_CD_0_TCR_SH0		GENMASK_ULL(13, 12)
#define CTXDESC_CD_0_TCR_EPD0		(1ULL << 14)
#define CTXDESC_CD_0_TCR_EPD1		(1ULL << 30)

#define CTXDESC_CD_0_ENDI		(1UL << 15)
#define CTXDESC_CD_0_V			(1UL << 31)

#define CTXDESC_CD_0_TCR_IPS		GENMASK_ULL(34, 32)
#define CTXDESC_CD_0_TCR_TBI0		(1ULL << 38)

#define CTXDESC_CD_0_AA64		(1UL << 41)
#define CTXDESC_CD_0_S			(1UL << 44)
#define CTXDESC_CD_0_R			(1UL << 45)
#define CTXDESC_CD_0_A			(1UL << 46)
#define CTXDESC_CD_0_ASET		(1UL << 47)
#define CTXDESC_CD_0_ASID		GENMASK_ULL(63, 48)

#define CTXDESC_CD_1_TTB0_MASK		GENMASK_ULL(51, 4)

/*
 * When the SMMU only supports linear context descriptor tables, pick a
 * reasonable size limit (64kB).
 */
#define CTXDESC_LINEAR_CDMAX		ilog2(SZ_64K / (CTXDESC_CD_DWORDS << 3))

/* Command queue */
#define CMDQ_ENT_SZ_SHIFT		4U
#define CMDQ_ENT_DWORDS			((1U << CMDQ_ENT_SZ_SHIFT) >> 3)
#define CMDQ_MAX_SZ_SHIFT		(Q_MAX_SZ_SHIFT - CMDQ_ENT_SZ_SHIFT)

#define CMDQ_CONS_ERR			GENMASK(30, 24)
#define CMDQ_ERR_CERROR_NONE_IDX	0
#define CMDQ_ERR_CERROR_ILL_IDX		1
#define CMDQ_ERR_CERROR_ABT_IDX		2
#define CMDQ_ERR_CERROR_ATC_INV_IDX	3

#define CMDQ_PROD_OWNED_FLAG		Q_OVERFLOW_FLAG

/*
 * This is used to size the command queue and therefore must be at least
 * BITS_PER_LONG so that the valid_map works correctly (it relies on the
 * total number of queue entries being a multiple of BITS_PER_LONG).
 */
#define CMDQ_BATCH_ENTRIES		BITS_PER_LONG

#define CMDQ_0_OP			GENMASK_ULL(7, 0)
#define CMDQ_0_SSV			(1UL << 11)

#define CMDQ_PREFETCH_0_SID		GENMASK_ULL(63, 32)
#define CMDQ_PREFETCH_1_SIZE		GENMASK_ULL(4, 0)
#define CMDQ_PREFETCH_1_ADDR_MASK	GENMASK_ULL(63, 12)

#define CMDQ_CFGI_0_SSID		GENMASK_ULL(31, 12)
#define CMDQ_CFGI_0_SID			GENMASK_ULL(63, 32)
#define CMDQ_CFGI_1_LEAF		(1UL << 0)
#define CMDQ_CFGI_1_RANGE		GENMASK_ULL(4, 0)

#define CMDQ_TLBI_0_NUM			GENMASK_ULL(16, 12)
#define CMDQ_TLBI_RANGE_NUM_MAX		31U
#define CMDQ_TLBI_0_SCALE		GENMASK_ULL(24, 20)
#define CMDQ_TLBI_0_VMID		GENMASK_ULL(47, 32)
#define CMDQ_TLBI_0_ASID		GENMASK_ULL(63, 48)
#define CMDQ_TLBI_1_LEAF		(1UL << 0)
#define CMDQ_TLBI_1_TTL			GENMASK_ULL(9, 8)
#define CMDQ_TLBI_1_TG			GENMASK_ULL(11, 10)
#define CMDQ_TLBI_1_VA_MASK		GENMASK_ULL(63, 12)
#define CMDQ_TLBI_1_IPA_MASK		GENMASK_ULL(51, 12)

#define CMDQ_ATC_0_SSID			GENMASK_ULL(31, 12)
#define CMDQ_ATC_0_SID			GENMASK_ULL(63, 32)
#define CMDQ_ATC_0_GLOBAL		(1UL << 9)
#define CMDQ_ATC_1_SIZE			GENMASK_ULL(5, 0)
#define CMDQ_ATC_1_ADDR_MASK		GENMASK_ULL(63, 12)

#define CMDQ_PRI_0_SSID			GENMASK_ULL(31, 12)
#define CMDQ_PRI_0_SID			GENMASK_ULL(63, 32)
#define CMDQ_PRI_1_GRPID		GENMASK_ULL(8, 0)
#define CMDQ_PRI_1_RESP			GENMASK_ULL(13, 12)

#define CMDQ_RESUME_0_RESP_TERM		0UL
#define CMDQ_RESUME_0_RESP_RETRY	1UL
#define CMDQ_RESUME_0_RESP_ABORT	2UL
#define CMDQ_RESUME_0_RESP		GENMASK_ULL(13, 12)
#define CMDQ_RESUME_0_SID		GENMASK_ULL(63, 32)
#define CMDQ_RESUME_1_STAG		GENMASK_ULL(15, 0)

#define CMDQ_SYNC_0_CS			GENMASK_ULL(13, 12)
#define CMDQ_SYNC_0_CS_NONE		0
#define CMDQ_SYNC_0_CS_IRQ		1
#define CMDQ_SYNC_0_CS_SEV		2
#define CMDQ_SYNC_0_MSH			GENMASK_ULL(23, 22)
#define CMDQ_SYNC_0_MSIATTR		GENMASK_ULL(27, 24)
#define CMDQ_SYNC_0_MSIDATA		GENMASK_ULL(63, 32)
#define CMDQ_SYNC_1_MSIADDR_MASK	GENMASK_ULL(51, 2)

/* Event queue */
#define EVTQ_ENT_SZ_SHIFT		5U
#define EVTQ_ENT_DWORDS			((1U << EVTQ_ENT_SZ_SHIFT) >> 3)
#define EVTQ_MAX_SZ_SHIFT		(Q_MAX_SZ_SHIFT - EVTQ_ENT_SZ_SHIFT)

#define EVTQ_0_ID			GENMASK_ULL(7, 0)

#define EVT_ID_TRANSLATION_FAULT	0x10
#define EVT_ID_ADDR_SIZE_FAULT		0x11
#define EVT_ID_ACCESS_FAULT		0x12
#define EVT_ID_PERMISSION_FAULT		0x13

#define EVTQ_0_SSV			(1UL << 11)
#define EVTQ_0_SSID			GENMASK_ULL(31, 12)
#define EVTQ_0_SID			GENMASK_ULL(63, 32)
#define EVTQ_1_STAG			GENMASK_ULL(15, 0)
#define EVTQ_1_STALL			(1UL << 31)
#define EVTQ_1_PnU			(1UL << 33)
#define EVTQ_1_InD			(1UL << 34)
#define EVTQ_1_RnW			(1UL << 35)
#define EVTQ_1_S2			(1UL << 39)
#define EVTQ_1_CLASS			GENMASK_ULL(41, 40)
#define EVTQ_1_TT_READ			(1UL << 44)
#define EVTQ_2_ADDR			GENMASK_ULL(63, 0)
#define EVTQ_3_IPA			GENMASK_ULL(51, 12)

/* PRI queue */
#define PRIQ_ENT_SZ_SHIFT		4U
#define PRIQ_ENT_DWORDS			((1U << PRIQ_ENT_SZ_SHIFT) >> 3)
#define PRIQ_MAX_SZ_SHIFT		(Q_MAX_SZ_SHIFT - PRIQ_ENT_SZ_SHIFT)

#define PRIQ_0_SID			GENMASK_ULL(31, 0)
#define PRIQ_0_SSID			GENMASK_ULL(51, 32)
#define PRIQ_0_PERM_PRIV		(1UL << 58)
#define PRIQ_0_PERM_EXEC		(1UL << 59)
#define PRIQ_0_PERM_READ		(1UL << 60)
#define PRIQ_0_PERM_WRITE		(1UL << 61)
#define PRIQ_0_PRG_LAST			(1UL << 62)
#define PRIQ_0_SSID_V			(1UL << 63)

#define PRIQ_1_PRG_IDX			GENMASK_ULL(8, 0)
#define PRIQ_1_ADDR_MASK		GENMASK_ULL(63, 12)

/* High-level queue structures */
//#define ARM_SMMU_POLL_TIMEOUT_US	1000000 /* 1s! */
#ifndef __QNX__
#define ARM_SMMU_POLL_TIMEOUT_US	50000 /* 50ms */
#else
#define ARM_SMMU_POLL_TIMEOUT_US	5000000000 /* 50ms */
#endif
#define ARM_SMMU_POLL_SPIN_COUNT	10

#define MSI_IOVA_BASE			0x8000000
#define MSI_IOVA_LENGTH			0x100000

#define ARRAY_INDEX1	0
#define ARRAY_INDEX2	1
#define ARRAY_CNTS 2
#define AXMMU_ID_SEL_OFFSET 4

enum pri_resp {
	PRI_RESP_DENY = 0,
	PRI_RESP_FAIL = 1,
	PRI_RESP_SUCC = 2,
};

struct arm_smmu_cmdq_ent {
	/* Common fields */
	uint8_t				opcode;
	bool				substream_valid;

	/* Command-specific fields */
	union {
		#define CMDQ_OP_PREFETCH_CFG	0x1
		struct {
			uint32_t			sid;
		} prefetch;

		#define CMDQ_OP_CFGI_STE	0x3
		#define CMDQ_OP_CFGI_ALL	0x4
		#define CMDQ_OP_CFGI_CD		0x5
		#define CMDQ_OP_CFGI_CD_ALL	0x6
		struct {
			uint32_t			sid;
			uint32_t			ssid;
			union {
				bool		leaf;
				uint8_t		span;
			};
		} cfgi;

		#define CMDQ_OP_TLBI_NH_ASID	0x11
		#define CMDQ_OP_TLBI_NH_VA	0x12
		#define CMDQ_OP_TLBI_EL2_ALL	0x20
		#define CMDQ_OP_TLBI_EL2_ASID	0x21
		#define CMDQ_OP_TLBI_EL2_VA	0x22
		#define CMDQ_OP_TLBI_S12_VMALL	0x28
		#define CMDQ_OP_TLBI_S2_IPA	0x2a
		#define CMDQ_OP_TLBI_NSNH_ALL	0x30
		struct {
			uint8_t			num;
			uint8_t			scale;
			uint16_t			asid;
			uint16_t			vmid;
			bool			leaf;
			uint8_t			ttl;
			uint8_t			tg;
			uint64_t			addr;
		} tlbi;

		#define CMDQ_OP_ATC_INV		0x40
		#define ATC_INV_SIZE_ALL	52
		struct {
			uint32_t			sid;
			uint32_t			ssid;
			uint64_t			addr;
			uint8_t			size;
			bool			global;
		} atc;

		#define CMDQ_OP_PRI_RESP	0x41
		struct {
			uint32_t			sid;
			uint32_t			ssid;
			uint16_t			grpid;
			enum pri_resp		resp;
		} pri;

		#define CMDQ_OP_RESUME		0x44
		struct {
			uint32_t			sid;
			uint16_t			stag;
			uint8_t			resp;
		} resume;

		#define CMDQ_OP_CMD_SYNC	0x46
		struct {
			uint64_t			msiaddr;
		} sync;
	};
};

struct arm_smmu_ll_queue {
	union {
		uint64_t			val;
		struct {
			uint32_t		prod;
			uint32_t		cons;
		};
		struct {
			osal_atomic_t	prod;
			osal_atomic_t	cons;
		} atomic;
		uint8_t			__pad[SMP_CACHE_BYTES];
	} __attribute__((__aligned__(SMP_CACHE_BYTES)));
//	} ____cacheline_aligned_in_smp;
	uint32_t				max_n_shift;
};

struct arm_smmu_queue {
	struct arm_smmu_ll_queue	llq;
	int				irq; /* Wired interrupt */

	__le64				*base;
	dma_addr_t			base_dma;
	uint64_t				q_base;

	size_t				ent_dwords;

	uint32_t __iomem			*prod_reg;
	uint32_t __iomem			*cons_reg;
};

struct arm_smmu_queue_poll {
	ktime_t				timeout;
	unsigned int			delay;
	unsigned int			spin_cnt;
	bool				wfe;
};

struct arm_smmu_cmdq {
	struct arm_smmu_queue		q;
	osal_spinlock_t				cmdq_lock;
	osal_atomic_long_t			*valid_map;
	osal_atomic_t			owner_prod;
	osal_atomic_t			lock;
};

struct arm_smmu_cmdq_batch {
	uint64_t				cmds[CMDQ_BATCH_ENTRIES * CMDQ_ENT_DWORDS];
	int				num;
};

struct arm_smmu_evtq {
	struct arm_smmu_queue		q;
	struct iopf_queue		*iopf;
	uint32_t				max_stalls;
};

struct arm_smmu_priq {
	struct arm_smmu_queue		q;
};

/* High-level stream table and context descriptor structures */
struct arm_smmu_strtab_l1_desc {
	uint8_t				span;

	__le64				*l2ptr;
	dma_addr_t			l2ptr_dma;
};

struct arm_smmu_ctx_desc {
	uint16_t				asid;
	uint64_t				ttbr;
	uint64_t				tcr;
	uint64_t				mair;

	refcount_t			refs;
	struct mm_struct		*mm;
};

struct arm_smmu_l1_ctx_desc {
	__le64				*l2ptr;
	dma_addr_t			l2ptr_dma;
};

struct arm_smmu_ctx_desc_cfg {
	__le64				*cdtab;
	dma_addr_t			cdtab_dma;
	struct arm_smmu_l1_ctx_desc	*l1_desc;
	unsigned int			num_l1_ents;
};

struct arm_smmu_s1_cfg {
	struct arm_smmu_ctx_desc_cfg	cdcfg;
	struct arm_smmu_ctx_desc	cd;
	uint8_t				s1fmt;
	uint8_t				s1cdmax;
};

struct arm_smmu_s2_cfg {
	uint16_t				vmid;
	uint64_t				vttbr;
	uint64_t				vtcr;
};

struct arm_smmu_strtab_cfg {
	__le64				*strtab;
	dma_addr_t			strtab_dma;
	struct arm_smmu_strtab_l1_desc	*l1_desc;
	unsigned int			num_l1_ents;

	uint64_t				strtab_base;
	uint32_t				strtab_base_cfg;
};

struct smmu_pwr_qch_mask_info {
	uint32_t pwr_qacceptn_mask;
	uint32_t pwr_qactive_mask;
	uint32_t pwr_qreqn_mask;
	uint32_t pwr_qdeny_mask;
};

struct smmu_pwr_qch_bridge_mask_info {
	uint32_t pwr_qacceptn_bridge;
	uint32_t pwr_qactive_bridge;
	uint32_t pwr_qreqn_bridge;
};

struct smmu_pwr_qch_chk_bridge_mask_info {
	uint32_t pwr_qacceptn_chk_bridge;
	uint32_t pwr_qactive_chk_bridge;
	uint32_t pwr_qreqn_chk_bridge;
};

struct smmu_reset_info {
	struct smmu_pwr_qch_mask_info tbu;
	struct smmu_pwr_qch_mask_info tcu;
	struct smmu_pwr_qch_bridge_mask_info bridge_mask;
	struct smmu_pwr_qch_chk_bridge_mask_info chk_bridge_mask;

	uint32_t tbu_qch_offset;
	uint32_t tcu_qch_offset;
	uint32_t bridge_offset;
	uint32_t chk_bridge_offset;
	uint32_t bridge_pwr_offset;
	uint32_t rst_offset;
	uint32_t rst_mask;
	uint32_t reg_base;			/**< sys reg*/
	uint32_t reg_size;
};

#define BIT_0		BIT(0)
#define BIT_1		BIT(1)
#define BIT_2		BIT(2)
#define BIT_3		BIT(3)

#define HOBOT_SMMU_CLK_MAX_NUM	3

struct arm_smmu_pm_info {
        struct device *dev_pm;
        const char *dev_pm_name;
};

struct arm_smmu_bypass_cfg {
	uint32_t sid;
	uint32_t config_attr;
};

/* An SMMUv3 instance */
/**
 * @struct arm_smmu_device
 * @brief Define the descriptor of smmu device
 * @NO{S17E08C01I}
 */
struct arm_smmu_device {
	struct device			*dev;	/**< the device of smmu.*/
	void __iomem			*base;	/**< the smmu device resource base address.*/
	void __iomem			*page1;	/**< the smmu device page1 register address.*/

#define ARM_SMMU_FEAT_2_LVL_STRTAB	(1U << 0)
#define ARM_SMMU_FEAT_2_LVL_CDTAB	(1U << 1)
#define ARM_SMMU_FEAT_TT_LE		(1U << 2)
#define ARM_SMMU_FEAT_TT_BE		(1U << 3)
#define ARM_SMMU_FEAT_PRI		(1U << 4)
#define ARM_SMMU_FEAT_ATS		(1U << 5)
#define ARM_SMMU_FEAT_SEV		(1U << 6)
#define ARM_SMMU_FEAT_MSI		(1U << 7)
#define ARM_SMMU_FEAT_COHERENCY		(1U << 8)
#define ARM_SMMU_FEAT_TRANS_S1		(1U << 9)
#define ARM_SMMU_FEAT_TRANS_S2		(1U << 10)
#define ARM_SMMU_FEAT_STALLS		(1U << 11)
#define ARM_SMMU_FEAT_HYP		(1U << 12)
#define ARM_SMMU_FEAT_STALL_FORCE	(1U << 13)
#define ARM_SMMU_FEAT_VAX		(1U << 14)
#define ARM_SMMU_FEAT_RANGE_INV		(1U << 15)
#define ARM_SMMU_FEAT_BTM		(1U << 16)
#define ARM_SMMU_FEAT_SVA		(1U << 17)
#define ARM_SMMU_FEAT_E2H		(1U << 18)
	uint32_t				features;	/**< smmu features*/

#define ARM_SMMU_OPT_SKIP_PREFETCH	(1U << 0)
#define ARM_SMMU_OPT_PAGE0_REGS_ONLY	(1U << 1)
#define ARM_SMMU_OPT_MSIPOLL		(1U << 2)
	uint32_t				options;		/**< the smmu options*/

	struct arm_smmu_cmdq		cmdq;	/**< the command queue structure*/
	struct arm_smmu_evtq		evtq;	/**< the event queue structure*/
	struct arm_smmu_priq		priq;	/**< the priq structure*/

	int				gerr_irq;		/**< gerro interrupt number*/
	int				cmd_sync_irq;	/**< command sync interrupt number*/
	int				combined_irq;	/**< conbined interrupt number*/

	unsigned long			ias;	/**< the internel physical bits*/
	unsigned long			oas;	/**< the physical address bits*/
	unsigned long			pgsize_bitmap;	/**< the page size bit map*/

#define ARM_SMMU_MAX_ASIDS		(1U << 16)	/**< the max asid*/
	unsigned int			asid_bits;	/**< the asid bits*/

#define ARM_SMMU_MAX_VMIDS		(1U << 16)	/**< the max vmid*/
	unsigned int			vmid_bits;	/**< vmid bits*/
	DECLARE_BITMAP(vmid_map, ARM_SMMU_MAX_VMIDS);	/**< the bit map for vmid*/

	unsigned int			ssid_bits;	/**< substream id bits*/
	unsigned int			sid_bits;	/**< stream id bits*/

	struct arm_smmu_strtab_cfg	strtab_cfg;	/**< STE table configure*/

	/* IOMMU core code handle */
	struct iommu_device		iommu;		/**< iommu device structure*/

	struct rb_root			streams;		/**< stream rbtree root*/
	osal_mutex_t			streams_mutex;	/**< streams rbtree mutex*/
	struct smmu_reset_info	*reset_info;
	struct dentry *mmu_dbg_fs;
	uint32_t 			bypass_sid;	/**< bypass sid*/
	uint32_t			resume_flag;	/**<flag for resume,1:enable*/
	uint32_t			pm_flag;	/**<flag: whether control power,1:control*/
	struct arm_smmu_pm_info 	*smmu_pm_info;
	int32_t 			pm_count;
	uint32_t			clk_flag;	/**<flag: whether control clk, 1:control*/
	struct clk 			*smmu_clk[HOBOT_SMMU_CLK_MAX_NUM];	/**<smmu clk struct*/
	uint32_t			config_page_size;		/**< sys config smmu map page size*/
	uint32_t			module_id;

#define SID_BYPASS_OVERRIDE_INCOMING 0
#define SID_BYPASS_OVERRIDE_UNCOHERENT 1
#define SID_BYPASS_OVERRIDE_COHERENT 2
	int32_t				bypass_sid_cnts;
	struct arm_smmu_bypass_cfg *bypass_cfg;	/**smmu bypass sid config*/
};

/**
 * @struct arm_smmu_stream
 * @brief Define the descriptor of smmu stream
 * @NO{S17E08C01I}
 */
struct arm_smmu_stream {
	uint32_t				id;		/**< the stream id.*/
	struct arm_smmu_master		*master;	/**< the smmu master structure*/
	struct rb_node			node;		/**< the smmu stream rb node*/
};

struct hobot_smmu_noc_sel {
	uint32_t reg_base;
	uint32_t reg_size;
	uint32_t data_line;
	uint32_t default_dataline;
};

/* SMMU private data for each master */
/**
 * @struct arm_smmu_master
 * @brief Define the descriptor of smmu master
 * @NO{S17E08C01I}
 */
struct arm_smmu_master {
	struct arm_smmu_device		*smmu;	/**< the smmu device structure.*/
	struct device			*dev;		/**< the master device structure.*/
	struct arm_smmu_domain		*domain;	/**< the smmu domain structure*/
	struct list_head		domain_head;	/**< the domain list.*/
	struct arm_smmu_stream		*streams;	/**< the smmu streams.*/
	unsigned int			num_streams;	/**< the stream is number.*/
	bool				ats_enabled;		/**< indicates whether ATS is enabled*/
	bool				stall_enabled;		/**< indicates whether stall is enabled*/
	bool				sva_enabled;		/**< indicates whether sva is enabled*/
	bool				iopf_enabled;		/**< indicates whether IOPF is enabled*/
	struct list_head		bonds;			/**< the master device list.*/
	unsigned int			ssid_bits;		/**< the substream id bits.*/
	struct hobot_smmu_noc_sel	*sel_noc;	/**< the noc sel configure information.*/
	void *vmm_data;		/**< the vmm data for iovmm*/
	uint32_t			indirect_mapping_done;	/** indirect mapping flag*/
#ifdef __QNX__
	char			device_name[HOBOT_SMMU_DEVICE_NAME_LEN];
	struct rb_node			hb_node;
#endif
};

/* SMMU private data for an IOMMU domain */
/**
 * @enum arm_smmu_domain_stage
 * Describe the domain stage
 */
enum arm_smmu_domain_stage {
	ARM_SMMU_DOMAIN_S1 = 0,		/**< smmu domain stage1.*/
	ARM_SMMU_DOMAIN_S2,			/**< smmu domain stage2.*/
	ARM_SMMU_DOMAIN_NESTED,		/**< smmu domain stage1+stage2.*/
	ARM_SMMU_DOMAIN_BYPASS,		/**< smmu domain bypass.*/
};

/**
 * @struct arm_smmu_domain
 * @brief Define the descriptor of smmu domain
 * @NO{S17E08C01I}
 */
struct arm_smmu_domain {
	struct arm_smmu_device		*smmu;	/**< a pointer to the arm_smmu_device structure.*/
	osal_mutex_t			init_mutex;	/**< a mutex used to protect the smmu pointer during domain initialization.*/

	struct io_pgtable_ops		*pgtbl_ops;	/**< a pointer to the io_pgtable_ops structure*/
	bool				stall_enabled;	/**< a boolean indicating whether stall is enabled for this domain*/
	osal_atomic_t			nr_ats_masters;	/**< an atomic integer representing the number of ARM Translation Service (ATS) masters associated with this domain*/

	enum arm_smmu_domain_stage	stage;	/**< an enum representing the translation stage for this domain. It can be either S1 or S2*/
	union {
		struct arm_smmu_s1_cfg	s1_cfg;	/**< representing the S1 configuration for this domain.*/
		struct arm_smmu_s2_cfg	s2_cfg;	/**< representing the S2 configuration for this domain.*/
	};

	struct iommu_domain		domain;	/**< an iommu_domain structure representing the generic IOMMU domain to which this ARM SMMU domain belongs.*/

	struct list_head		devices;	/**< a list of devices that are associated with this domain*/
	osal_spinlock_t			devices_lock;	/**< a spinlock used to protect the devices list*/

	struct list_head		mmu_notifiers;	/**< a list of notifiers that are associated with this domain.*/
};

static inline struct arm_smmu_domain *to_smmu_domain(const struct iommu_domain *dom)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return container_of(dom, struct arm_smmu_domain, domain);
}

#ifndef __QNX__
extern struct xarray arm_smmu_asid_xa;
extern osal_mutex_t arm_smmu_asid_lock;
#else
static inline void *dev_iommu_priv_get(struct device *dev)
{
	if (dev->iommu != NULL)
		return dev->iommu->priv;
	else
		return NULL;
}

static inline void dev_iommu_priv_set(struct device *dev, void *priv)
{
	dev->iommu->priv = priv;
}
int arm_smmu_init_sid_strtab(struct arm_smmu_device *smmu, u32 sid);
void arm_smmu_install_ste_for_dev(struct arm_smmu_master *master);
void arm_smmu_free_cd_tables(struct arm_smmu_domain *smmu_domain);
int arm_smmu_domain_finalise(struct iommu_domain *domain,
				    struct arm_smmu_master *master);
void arm_smmu_domain_free(struct iommu_domain *domain);
int32_t hobot_smmu_module_init(void);
#endif
extern struct arm_smmu_ctx_desc quiet_cd;

int arm_smmu_write_ctx_desc(struct arm_smmu_domain *smmu_domain, int ssid,
			    struct arm_smmu_ctx_desc *cd);
void arm_smmu_tlb_inv_asid(struct arm_smmu_device *smmu, uint16_t asid);
void arm_smmu_tlb_inv_range_asid(unsigned long iova, size_t size, int asid,
				 size_t granule, bool leaf,
				 struct arm_smmu_domain *smmu_domain);
bool arm_smmu_free_asid(struct arm_smmu_ctx_desc *cd);
int arm_smmu_atc_inv_domain(struct arm_smmu_domain *smmu_domain, int ssid,
			    unsigned long iova, size_t size);

#ifdef CONFIG_ARM_SMMU_V3_SVA
bool arm_smmu_sva_supported(struct arm_smmu_device *smmu);
bool arm_smmu_master_sva_supported(struct arm_smmu_master *master);
bool arm_smmu_master_sva_enabled(struct arm_smmu_master *master);
int arm_smmu_master_enable_sva(struct arm_smmu_master *master);
int arm_smmu_master_disable_sva(struct arm_smmu_master *master);
bool arm_smmu_master_iopf_supported(struct arm_smmu_master *master);
struct iommu_sva *arm_smmu_sva_bind(struct device *dev, struct mm_struct *mm,
				    void *drvdata);
void arm_smmu_sva_unbind(struct iommu_sva *handle);
uint32_t arm_smmu_sva_get_pasid(struct iommu_sva *handle);
void arm_smmu_sva_notifier_synchronize(void);
#else /* CONFIG_ARM_SMMU_V3_SVA */
static inline bool arm_smmu_sva_supported(struct arm_smmu_device *smmu)
{
	return false;
}

static inline bool arm_smmu_master_sva_supported(struct arm_smmu_master *master)
{
	return false;
}

static inline bool arm_smmu_master_sva_enabled(struct arm_smmu_master *master)
{
	return false;
}

static inline int arm_smmu_master_enable_sva(struct arm_smmu_master *master)
{
	return -ENODEV;
}

static inline int arm_smmu_master_disable_sva(struct arm_smmu_master *master)
{
	return -ENODEV;
}

static inline bool arm_smmu_master_iopf_supported(struct arm_smmu_master *master)
{
	return false;
}

static inline struct iommu_sva *
arm_smmu_sva_bind(struct device *dev, struct mm_struct *mm, void *drvdata)
{
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return ERR_PTR(-ENODEV);
}

static inline void arm_smmu_sva_unbind(struct iommu_sva *handle) {}

static inline uint32_t arm_smmu_sva_get_pasid(struct iommu_sva *handle)
{
	return IOMMU_PASID_INVALID;
}

static inline void arm_smmu_sva_notifier_synchronize(void) {}
#endif /* CONFIG_ARM_SMMU_V3_SVA */

#endif /* _ARM_SMMU_V3_H */