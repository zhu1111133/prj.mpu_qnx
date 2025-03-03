#ifndef _OSAL_LINUX_COMPAT_IO_H
#define _OSAL_LINUX_COMPAT_IO_H

#ifndef __iomem
#define __iomem
#endif

#define __raw_readl readl
#define __raw_writeb __raw_writeb
#define __raw_writew __raw_writew
#define __raw_writel __raw_writel
#define __raw_writeq __raw_writeq

static inline void writeb(uint8_t value, volatile void *addr)
{
	*(volatile uint8_t *)addr = value;
}

static inline void writew(uint16_t value, volatile void *addr)
{
	*(volatile uint16_t *)addr = value;
}

static inline void writel(uint32_t value, volatile void *addr)
{
	*(volatile uint32_t *)addr = value;
}

static inline void __raw_writeb(u8 val, volatile void __iomem *addr)
{
	asm volatile("strb %w0, [%1]" : : "rZ" (val), "r" (addr));
}

static inline void __raw_writew(u16 val, volatile void __iomem *addr)
{
	asm volatile("strh %w0, [%1]" : : "rZ" (val), "r" (addr));
}

static inline void __raw_writel(u32 val, volatile void __iomem *addr)
{
	asm volatile("str %w0, [%1]" : : "rZ" (val), "r" (addr));
}

static inline void __raw_writeq(u64 val, volatile void __iomem *addr)
{
	asm volatile("str %x0, [%1]" : : "rZ" (val), "r" (addr));
}

static inline u8 __raw_readb(const volatile void __iomem *addr)
{
	return *(const volatile u8 *)addr;
}

static inline u64 __raw_readq(const volatile void __iomem *addr)
{
	return *(const volatile u64 *)addr;
}

static inline uint32_t readl(const volatile void *addr)
{
	return *(const volatile uint32_t *)addr;
}

static inline uint16_t readw(const volatile void *addr)
{
	uint16_t    __data;
	__data = *(volatile uint16_t *)addr;
	return(__data);
}


static inline uint8_t readb(const volatile void *addr)
{
	uint8_t __data;
	__data = *(volatile uint8_t *)addr;
	return(__data);
}

static inline u32 ioread32(const volatile void __iomem *addr)
{
	return readl(addr);
}

static inline void iowrite32(u32 value, volatile void __iomem *addr)
{
	__raw_writel(value, addr);
}

static inline u16 ioread16(const volatile void __iomem *addr)
{
	return readw(addr);
}

static inline void iowrite16(u16 value, volatile void __iomem *addr)
{
	__raw_writew(value, addr);
}

static inline u8 ioread8(const volatile void __iomem *addr)
{
	return readb(addr);
}

static inline void iowrite8(u8 value, volatile void __iomem *addr)
{
	__raw_writeb(value, addr);
}

#endif
