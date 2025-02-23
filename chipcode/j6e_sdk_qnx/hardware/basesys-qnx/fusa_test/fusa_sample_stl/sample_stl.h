#ifndef __SAMPLE_STL_H__
#define __SAMPLE_STL_H__

/* Warning! The following contents are all examples,
 *	please modify according to the actual situation!!! */
#define SAMPLE_STL_MAX_ERRCODE 255
#define FUSA_STATUS_REG_OFFSET (0xA004)
#define FUSA_PASSWD_REG_OFFSET (0xA000)
#define FUSA_INJECT_REG_OFFSET_1 (0x404)
#define FUSA_INJECT_REG_OFFSET_2 (0x408)
#define FUSA_INJECT_REG_OFFSET_3 (0x400)
#define	CLEAR_BIT(x, bit)	(x &= ~(1 << bit))

#define UNLOCK_PASSWORD		(0x95F2D303u)
#define LOCK_PASSWORD		(0x0u)

#define VAL_1 1
#define VAL_2 2
#define VAL_3 3
#define VAL_4 4

#define INJECT_ERR_INTERVAL 10

#define ERRCODE_1 1
#define ERRCODE_2 2

/* status_reg_val vs evenvid */
struct error_val_event {
	uint8_t bit;
	uint16_t bit_val;
	uint16_t event_id;
};

static inline uint32_t stl_reg_read32(void __iomem *reg_base, uint32_t offset)
{
	void *addr = NULL;

	addr = reg_base + offset;
	return __raw_readl(addr);
}

static inline void stl_reg_write32(uint32_t val, void __iomem *reg_base, uint32_t offset)
{
	void *addr = NULL;

	addr = reg_base + offset;
	__raw_writel(val, addr);
}

#endif
