/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <asm/io.h>
#include <linux/delay.h>
#include <time.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/* =========================================================================
 * Register Definitions: PYM IP
 * ========================================================================= */
#define PYM_BASE_ADDR		0x24160000

#define REG_PYM_CTRL_GLOBAL	0x000
#define REG_PYM_STATUS		0x008
#define REG_PYM_TRIGGER		0x0bc
#define REG_PYM_CFG_D0		0x0d0
#define REG_PYM_CFG_D4		0x0d4
#define REG_PYM_CFG_F8		0x0f8

#define REG_PYM_IN_SIZE		0x404
#define REG_PYM_IN_STRIDE	0x464
#define REG_PYM_CFG_468		0x468
#define REG_PYM_MODE		0x4c4
#define REG_PYM_OUT_STRIDE	0x4d0
#define REG_PYM_OUT_SIZE	0x4d8

#define REG_PYM_SRC_ADDR_Y	0x560
#define REG_PYM_SRC_ADDR_UV	0x564
#define REG_PYM_DST_ADDR_Y	0x570
#define REG_PYM_DST_ADDR_UV	0x574

#define PYM_STATUS_DONE		0x3
#define PYM_TRIGGER_START	0x1
#define MODE_Y_UV		0x1
#define MODE_Y_ONLY		0x101

/* =========================================================================
 * Register Definitions: Lite MMU
 * ========================================================================= */
#define LITEMMU_BASE_ADDR		0x24030000
#define HOBOT_LITEMMU_CFG_LOCK_OFFSET	0x400U
#define HOBOT_LITEMMU_CFG_LOCK_VALUE	0xA5A5A5A5U
#define HOBOT_REG_EN_OFFSET		0x404U
#define HOBOT_REG_ENABLE		1U
#define HOBOT_MAX_CFG_REG_NUM		16U

/*
 * Lite MMU Logic:
 * Each register covers 256MB. 16 registers cover 4GB.
 * Value in register is PFN (Physical Address >> 28).
 */
#define LITEMMU_PAGE_SHIFT	28
#define LITEMMU_SEGMENT_SIZE	0x100000000ULL /* 4GB */
#define LITEMMU_SEGMENT_MASK	0xFFFFFFFF00000000ULL

/* =========================================================================
 * Configuration Constants
 * ========================================================================= */
#define PYM_ADDR_ALIGN		0x10
#define PYM_ALIGN_MASK		(PYM_ADDR_ALIGN - 1)

#define PYM_RAW_MAX_DIM		5696
#define PYM_MAX_WIDTH		(PYM_RAW_MAX_DIM & ~PYM_ALIGN_MASK)
#define PYM_MAX_HEIGHT		PYM_RAW_MAX_DIM

#define CHUNK_SIZE_Y_MAX	((uint32_t)PYM_MAX_WIDTH * (uint32_t)PYM_MAX_HEIGHT)
#define CHUNK_SIZE_YUV_MAX	(CHUNK_SIZE_Y_MAX + (CHUNK_SIZE_Y_MAX / 2))

/* Macros for Register Access */
#define PYM_REG(offset)		((void __iomem *)(PYM_BASE_ADDR + (offset)))
#define LITEMMU_REG(offset)	((void __iomem *)(LITEMMU_BASE_ADDR + (offset)))

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/


/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/

/*
 * @brief Write to a Lite MMU configuration register with Lock protection.
 *
 * @param offset Register offset.
 * @param value Value to write.
 */
static void hobot_iommu_write_cfg(uint32_t offset, uint32_t value)
{
	/* Unlock cfg register */
	writel(HOBOT_LITEMMU_CFG_LOCK_VALUE, LITEMMU_REG(HOBOT_LITEMMU_CFG_LOCK_OFFSET));
	/* Write value */
	writel(value, LITEMMU_REG((ulong)offset));
}

/*
static void hobot_iommu_reg_dump(void)
{
	uint32_t i;

	printf("Lite MMU Register Dump:\n");
	for (i = 0; i < HOBOT_MAX_CFG_REG_NUM; i++) {
		uint32_t val = readl(LITEMMU_REG((ulong)(i * 4)));
		printf("  Reg[%02u] = 0x%08x\n", i, val);
	}

	uint32_t val = readl(LITEMMU_REG(HOBOT_REG_EN_OFFSET));
	printf("  Reg[EN ] = 0x%08x\n", val);
}
*/

/*
 * @brief Configure all 16 Lite MMU registers to map a specific 4GB segment.
 *
 * Rules:
 * - Segment 0x0_... : Write 0x00 - 0x0F
 * - Segment 0x2_... : Write 0x20 - 0x2F
 * - Segment 0x3_... : Write 0x30 - 0x3F
 *
 * @param segment_base_pfn The high 4 bits of the 32-bit PFN (e.g., 0x20 for 0x2_8000_0000).
 */
static void hobot_iommu_reg_set(uint32_t segment_base_pfn)
{
	uint32_t i;

	/* Write all 16 registers linearly */
	for (i = 0; i < HOBOT_MAX_CFG_REG_NUM; i++) {
		/*
		 * Calculate the PFN for this 256MB slot.
		 * Since the mapping is linear 1:1 within the 4GB segment,
		 * we simply add the index 'i' to the base PFN.
		 */
		hobot_iommu_write_cfg(i * 4, segment_base_pfn + i);
	}

	/* Enable Lite MMU */
	writel(HOBOT_REG_ENABLE, LITEMMU_REG(HOBOT_REG_EN_OFFSET));

	/* Debug dump if needed */
	/* hobot_iommu_reg_dump(); */
}

/*
 * @brief Clear all Lite MMU registers and disable it.
 */
static void hobot_iommu_cleanup(void)
{
	uint32_t i;

	/* Clear all 16 registers */
	for (i = 0; i < HOBOT_MAX_CFG_REG_NUM; i++) {
		hobot_iommu_write_cfg(i * 4, 0);
	}

	/* Disable Lite MMU (Write 0 to enable bit) */
	writel(0, LITEMMU_REG(HOBOT_REG_EN_OFFSET));
}

/* =========================================================================
 * Internal Helper Functions: PYM
 * ========================================================================= */

static void pym_config_global(void)
{
	writel(0xCBC, PYM_REG(REG_PYM_CTRL_GLOBAL));
	writel(0x1,   PYM_REG(REG_PYM_CFG_D0));
	writel(0x1,   PYM_REG(REG_PYM_CFG_D4));
	writel(0x8,   PYM_REG(REG_PYM_CFG_F8));
	writel(0x4,   PYM_REG(REG_PYM_CFG_468));
}

/*
 * @brief Execute a single transfer using 32-bit virtual addresses.
 */
static int32_t pym_execute_transfer(uint32_t src_virt, uint32_t dst_virt,
				    uint32_t width, uint32_t height,
				    uint32_t mode, uint32_t timeout_us)
{
	ulong start_time = get_timer_us(0);
	uint32_t size_val;
	uint32_t stride_val;
	uint32_t plane_offset;

	/* Safety Check for Y+UV mode alignment */
	if (mode == MODE_Y_UV) {
		if (((width * height) & PYM_ALIGN_MASK) != 0) {
			return -2;
		}
	}

	writel(mode, PYM_REG(REG_PYM_MODE));

	size_val = (height << 16) | (width & 0xFFFF);
	stride_val = ((width & 0xFFFF) << 16) | (width & 0xFFFF);

	writel(size_val,   PYM_REG(REG_PYM_IN_SIZE));
	writel(stride_val, PYM_REG(REG_PYM_IN_STRIDE));
	writel(size_val,   PYM_REG(REG_PYM_OUT_SIZE));
	writel(stride_val, PYM_REG(REG_PYM_OUT_STRIDE));

	writel(src_virt, PYM_REG(REG_PYM_SRC_ADDR_Y));
	writel(dst_virt, PYM_REG(REG_PYM_DST_ADDR_Y));

	if (mode == MODE_Y_UV) {
		plane_offset = width * height;
		writel(src_virt + plane_offset, PYM_REG(REG_PYM_SRC_ADDR_UV));
		writel(dst_virt + plane_offset, PYM_REG(REG_PYM_DST_ADDR_UV));
	}

	writel(PYM_TRIGGER_START, PYM_REG(REG_PYM_TRIGGER));

	while (1) {
		if (readl(PYM_REG(REG_PYM_STATUS)) == PYM_STATUS_DONE) {
			writel(PYM_STATUS_DONE, PYM_REG(REG_PYM_STATUS));
			return 0;
		}
		if ((get_timer_us(start_time)) > timeout_us) {
			printf("pym_execute_transfer timeout\n");
			printf("REG_PYM_STATUS is 0x%08x\n", readl(PYM_REG(REG_PYM_STATUS)));
			return -1;
		}
	}
}

/* =========================================================================
 * Public API
 * ========================================================================= */

/*
 * @brief Perform memory copy using PYM hardware with 64-bit address support.
 *
 * This function handles memory transfers that may cross 4GB segments.
 * It dynamically reconfigures the Lite MMU when the address boundary (0x...FFFF_FFFF)
 * is crossed.
 *
 * Limitation:
 * At any given moment, both Source and Destination addresses MUST belong to
 * the SAME 4GB segment. The hardware does not support reading from Segment A
 * and writing to Segment B simultaneously because there is only one MMU context.
 *
 * @param dst_addr Destination physical address (64-bit, 0x10 aligned).
 * @param src_addr Source physical address (64-bit, 0x10 aligned).
 * @param size Total size to copy in bytes (uint64_t to support >4GB).
 * @param timeout_ms Timeout in milliseconds.
 * @return int32_t 0 on success, -1 on timeout, -2 on alignment error, -3 on segment mismatch.
 */
int32_t pym_memcpy(uint64_t dst_addr, uint64_t src_addr, uint64_t size, uint32_t timeout_ms)
{
	uint64_t remaining;
	uint64_t curr_src_phys;
	uint64_t curr_dst_phys;
	ulong start_time;
	uint32_t timeout_us;
	uint64_t active_segment_pfn = 0xFFFFFFFF; /* Invalid initial value */
	int32_t ret = 0;

	if (size == 0) return 0;

	/* Check 16-byte alignment */
	if ((src_addr & PYM_ALIGN_MASK) || (dst_addr & PYM_ALIGN_MASK)) {
		return -2;
	}

	pym_config_global();

	remaining = size;
	curr_src_phys = src_addr;
	curr_dst_phys = dst_addr;

	timeout_us = timeout_ms * 1000;
	start_time = get_timer_us(0);

	while (remaining > 0) {
		uint32_t width, height, mode, chunk_bytes;
		uint64_t src_segment, dst_segment;
		uint64_t dist_to_boundary_src, dist_to_boundary_dst, dist_limit;
		uint32_t curr_src_virt, curr_dst_virt;
		uint32_t current_base_pfn;
		ulong elapsed;

		/*
		 * 1. Determine current 4GB segment for Source and Dest
		 */
		src_segment = curr_src_phys & LITEMMU_SEGMENT_MASK;
		dst_segment = curr_dst_phys & LITEMMU_SEGMENT_MASK;

		/*
		 * Hardware Constraint:
		 * We cannot map two different 4GB segments simultaneously.
		 * Both addresses must reside in the same segment for the current transfer.
		 */
		if (src_segment != dst_segment) {
			hobot_iommu_cleanup();
			return -3;
		}

		/*
		 * 2. Configure MMU if segment changed
		 */
		current_base_pfn = (uint32_t)(src_segment >> LITEMMU_PAGE_SHIFT);

		if (active_segment_pfn != current_base_pfn) {
			hobot_iommu_reg_set(current_base_pfn);
			active_segment_pfn = current_base_pfn;
		}

		/*
		 * 3. Calculate Virtual Addresses
		 * Since MMU maps the 4GB segment 1:1 to 32-bit space,
		 * Virtual Address = Physical Address & 0xFFFFFFFF
		 */
		curr_src_virt = (uint32_t)(curr_src_phys & 0xFFFFFFFF);
		curr_dst_virt = (uint32_t)(curr_dst_phys & 0xFFFFFFFF);

		/*
		 * 4. Calculate Distance to 4GB Boundary
		 * We must stop before crossing the boundary to allow MMU reconfiguration.
		 */
		dist_to_boundary_src = LITEMMU_SEGMENT_SIZE - (uint64_t)curr_src_virt;
		dist_to_boundary_dst = LITEMMU_SEGMENT_SIZE - (uint64_t)curr_dst_virt;

		/* Use the smaller distance to ensure neither crosses the boundary */
		dist_limit = (dist_to_boundary_src < dist_to_boundary_dst) ?
			     dist_to_boundary_src : dist_to_boundary_dst;

		/*
		 * 5. Determine Chunk Size
		 * Priority: Boundary Limit > Remaining Size > Hardware Max
		 */

		/* Case 1: Y+UV Max */
		if (remaining >= CHUNK_SIZE_YUV_MAX && dist_limit >= CHUNK_SIZE_YUV_MAX) {
			width = PYM_MAX_WIDTH;
			height = PYM_MAX_HEIGHT;
			mode = MODE_Y_UV;
			chunk_bytes = CHUNK_SIZE_YUV_MAX;
		}
		/* Case 2: Y-Only Max */
		else if (remaining >= CHUNK_SIZE_Y_MAX && dist_limit >= CHUNK_SIZE_Y_MAX) {
			width = PYM_MAX_WIDTH;
			height = PYM_MAX_HEIGHT;
			mode = MODE_Y_ONLY;
			chunk_bytes = CHUNK_SIZE_Y_MAX;
		}
		/* Case 3: Flexible Y-Only */
		else {
			mode = MODE_Y_ONLY;

			/*
			 * Cap effective remaining by boundary limit.
			 * Note: dist_limit can be up to 4GB, so we cast carefully.
			 * Since we are in the 'else' block, we know remaining or dist_limit
			 * is smaller than CHUNK_MAX (approx 48MB), so uint32_t cast is safe here.
			 */
			uint64_t effective_remaining_64 = (remaining > dist_limit) ?
							  dist_limit : remaining;
			uint32_t effective_remaining = (uint32_t)effective_remaining_64;

			if (effective_remaining > PYM_MAX_WIDTH) {
				width = PYM_MAX_WIDTH;
				height = effective_remaining / PYM_MAX_WIDTH;
				chunk_bytes = width * height;
			} else {
				width = effective_remaining;
				height = 1;
				chunk_bytes = effective_remaining;
			}
		}

		/* Check timeout */
		elapsed = get_timer_us(start_time);
		if (elapsed > timeout_us) {
			ret = -1;
			break;
		}

		/* Execute transfer */
		ret = pym_execute_transfer(curr_src_virt, curr_dst_virt, width, height, mode,
					   (uint32_t)(timeout_us - elapsed));
		if (ret != 0) {
			break;
		}

		remaining -= chunk_bytes;
		curr_src_phys += chunk_bytes;
		curr_dst_phys += chunk_bytes;
	}

	/* Clean up MMU */
	hobot_iommu_cleanup();

	return ret;
}