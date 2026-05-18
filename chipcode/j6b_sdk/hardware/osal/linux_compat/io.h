#ifndef _OSAL_LINUX_COMPAT_IO_H
#define _OSAL_LINUX_COMPAT_IO_H

#ifndef __iomem
#define __iomem
#endif

#define cpu_to_le16(val) (val)
#define cpu_to_le32(val) (val)
#define cpu_to_le64(val) (val)
#define le16_to_cpu(val) (val)
#define le32_to_cpu(val) (val)
#define le64_to_cpu(val) (val)

#define isb()		__asm__ volatile("isb" : : : "memory")
/* coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02 */
#define dmb(opt)	__asm__ volatile("dmb " #opt : : : "memory")
/* coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02 */
#define dsb_opt(opt)	__asm__ volatile("dsb " #opt : : : "memory")

#define dma_mb()	dmb(osh)
#define dma_rmb()	dmb(oshld)
#define dma_wmb()	dmb(oshst)

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
#define __raw_writeb __raw_writeb
static inline void __raw_writeb(u8 val, volatile void __iomem *addr)
{
	__asm__ volatile("strb %w0, [%1]" : : "rZ" (val), "r" (addr));
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
#define __raw_writew __raw_writew
static inline void __raw_writew(u16 val, volatile void __iomem *addr)
{
	__asm__ volatile("strh %w0, [%1]" : : "rZ" (val), "r" (addr));
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
#define __raw_writel __raw_writel
static inline void __raw_writel(u32 val, volatile void __iomem *addr)
{
	__asm__ volatile("str %w0, [%1]" : : "rZ" (val), "r" (addr));
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
#define __raw_writeq __raw_writeq
static inline void __raw_writeq(u64 val, volatile void __iomem *addr)
{
	__asm__ volatile("str %x0, [%1]" : : "rZ" (val), "r" (addr));
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
#define __raw_readb __raw_readb
static inline u8 __raw_readb(const volatile void __iomem *addr)
{
	u8 val;
	__asm__ volatile("ldrb %w0, [%1]"
		     : "=r" (val) : "r" (addr));
	return val;
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
#define __raw_readw __raw_readw
static inline u16 __raw_readw(const volatile void __iomem *addr)
{
	u16 val;

	__asm__ volatile("ldrh %w0, [%1]"
		     : "=r" (val) : "r" (addr));
	return val;
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
#define __raw_readl __raw_readl
static inline u32 __raw_readl(const volatile void __iomem *addr)
{
	u32 val;
	__asm__ volatile("ldr %w0, [%1]"
		     : "=r" (val) : "r" (addr));
	return val;
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
#define __raw_readq __raw_readq
static inline u64 __raw_readq(const volatile void __iomem *addr)
{
	u64 val;
	__asm__ volatile("ldr %0, [%1]"
		     : "=r" (val) : "r" (addr));
	return val;
}

/* IO barriers */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define __io_ar(v)							\
({									\
	unsigned long tmp;						\
									\
	dma_rmb();								\
									\
	/*								\
	 * Create a dummy control dependency from the IO read to any	\
	 * later instructions. This ensures that a subsequent call to	\
	 * udelay() will be ordered due to the ISB in get_cycles().	\
	 */								\
	__asm__ volatile("eor	%0, %1, %1\n"				\
		     "cbnz	%0, ."					\
		     : "=r" (tmp) : "r" ((unsigned long)(v))		\
		     : "memory");					\
})

#define __io_bw()		dmb(oshst)
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define __io_br(v)
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define __io_aw(v)

/* arm64-specific, don't use in portable drivers */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define __iormb(v)		__io_ar(v)
#define __iowmb()		__io_bw()
#define __iomb()		dma_mb()


static inline void writeb(uint8_t value, volatile void *addr)
{
	__io_bw();
	__raw_writeb(value, addr);
	__io_aw();
}

static inline void writew(uint16_t value, volatile void *addr)
{
	__io_bw();
	__raw_writew((u16)cpu_to_le16(value), addr);
	__io_aw();
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
static inline void writel(uint32_t value, volatile void *addr)
{
	__io_bw();
	__raw_writel((u32)cpu_to_le32(value), addr);
	__io_aw();
}

static inline void writeq(uint64_t value, volatile void *addr)
{
	__io_bw();
	__raw_writeq((uint64_t)cpu_to_le64(value), addr);
	__io_aw();
}

static inline uint8_t readb(const volatile void *addr)
{
	uint8_t val;

	__io_br();
	val = __raw_readb(addr);
	__io_ar(val);

	return val;
}

static inline u16 readw(const volatile void *addr)
{
	u16 val;

	__io_br();
	val = le16_to_cpu((u16)__raw_readw(addr));
	__io_ar(val);

	return val;
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
static inline u32 readl(const volatile void *addr)
{
	u32 val;

	__io_br();
	val = le32_to_cpu((u32)__raw_readl(addr));
	__io_ar(val);

	return val;
}

static inline u64 readq(const volatile void *addr)
{
	u64 val;

	__io_br();
	val = le64_to_cpu((u64)__raw_readq(addr));
	__io_ar(val);

	return val;
}

static inline u32 ioread32(const volatile void __iomem *addr)
{
	return readl(addr);
}

static inline void iowrite32(u32 value, volatile void __iomem *addr)
{
	writel(value, addr);
}

static inline u16 ioread16(const volatile void __iomem *addr)
{
	return readw(addr);
}

static inline void iowrite16(u16 value, volatile void __iomem *addr)
{
	writew(value, addr);
}

static inline u8 ioread8(const volatile void __iomem *addr)
{
	return readb(addr);
}

static inline void iowrite8(u8 value, volatile void __iomem *addr)
{
	writeb(value, addr);
}

static inline u64 ioread64(const volatile void __iomem *addr)
{
	return readq(addr);
}

static inline void iowrite64(u64 value, volatile void __iomem *addr)
{
	writeq(value, addr);
}

#endif
