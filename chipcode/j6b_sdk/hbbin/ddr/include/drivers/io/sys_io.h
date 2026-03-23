/**
 * @file        sys_io.h
 * @brief       header file template
 * @details     header file to reference
 * @todo        Pending Reviews
 * @author      peng.liu@horizon.ai
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SYS_IO_H_
#define SYS_IO_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <interface/sys_console.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#ifdef CONFIG_FVP
#define IO_DEBUG(fmt, ...)    i_printf(fmt, ##__VA_ARGS__)
#else
#define IO_DEBUG(fmt, ...)
#endif

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
/**
 * @NO{S03E04C02I0020}
 * @ASIL{D}
 * @brief Standard IO read for 1 byte
 * @param[in] addr: Address to be read
 * @return a 1 byte Value of read
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint8_t readb(uintptr_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	volatile uint8_t *ptr = (volatile uint8_t *)addr;
	uint8_t value = *ptr;

	IO_DEBUG("Read Addr: %#lx Value: %#x\n", addr, value);
	return value;
}

/**
 * @NO{S03E04C02I0019}
 * @ASIL{D}
 * @brief Standard IO read for 2 byte
 * @param[in] addr: Address to be read
 * @return A 2 byte Value of read
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint16_t readw(uintptr_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	volatile uint16_t *ptr = (volatile uint16_t *)addr;
	uint16_t value = *ptr;

	IO_DEBUG("Read Addr: %#lx Value: %#x\n", addr, value);
	return value;
}

/**
 * @NO{S03E04C02I0018}
 * @ASIL{D}
 * @brief Standard IO read for 4 byte
 * @param[in] addr: Address to be read
 * @return A 4 byte value of read
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t readl(uintptr_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	volatile uint32_t *ptr = (volatile uint32_t *)addr;
	uint32_t value = *ptr;

	IO_DEBUG("Read Addr: %#lx Value: %#x\n", addr, value);
	return value;
}

/**
 * @NO{S03E04C02I0017}
 * @ASIL{D}
 * @brief Standard IO read for 8 byte
 * @param[in] addr: Address to be read
 * @return A 8 byte value of read
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint64_t readq(uintptr_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	volatile uint64_t *ptr = (volatile uint64_t *)addr;
	uint64_t value = *ptr;

	IO_DEBUG("Read Addr: %#lx Value: %#llx\n", addr, value);
	return value;
}

/**
 * @NO{S03E04C02I0016}
 * @ASIL{D}
 * @brief Standard IO write for 1 byte
 * @param[in] value: Value to write
 * @param[in] addr: Address to be written
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void writeb(uint8_t value, uintptr_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	volatile uint8_t *ptr = (volatile uint8_t *)addr;

	*ptr = value;

	IO_DEBUG("Write Addr: %#lx Value: %#x\n", addr, value);
}

/**
 * @NO{S03E04C02I0015}
 * @ASIL{D}
 * @brief Standard IO write for 2 byte
 * @param[in] value: Value to write
 * @param[in] addr: Address to be written
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void writew(uint16_t value, uintptr_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	volatile uint16_t *ptr = (volatile uint16_t *)addr;

	*ptr = value;
	IO_DEBUG("Write Addr: %#lx Value: %#x\n", addr, value);
}

/**
 * @NO{S03E04C02I0014}
 * @ASIL{D}
 * @brief Standard IO write for 4 byte
 * @param[in] value: Value to write
 * @param[in] addr: Address to be written
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void writel(uint32_t value, uintptr_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	volatile uint32_t *ptr = (volatile uint32_t *)addr;

	*ptr = value;

	IO_DEBUG("Write Addr: %#lx Value: %#x\n", addr, value);
}

/**
 * @NO{S03E04C02I0013}
 * @ASIL{D}
 * @brief Standard IO write for 8 byte
 * @param[in] value: Value to write
 * @param[in] addr: Address to be written
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void writeq(uint64_t value, uintptr_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	volatile uint64_t *ptr = (volatile uint64_t *)addr;

	*ptr = value;

	IO_DEBUG("Write Addr: %#lx Value: %#llx\n", addr, value);
}

/**
 * @NO{S03E04C02I0012}
 * @ASIL{D}
 * @brief Standard IO clear for bits within 1 byte
 * @param[in] addr: Address to be cleared
 * @param[in] clear: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void clrbits_8(uintptr_t addr, uint8_t clear)
{
	writeb(readb(addr) & ~clear, addr);
}

/**
 * @NO{S03E04C02I0011}
 * @ASIL{D}
 * @brief Standard IO clear for bits within 2 byte
 * @param[in] addr: Address to be cleared
 * @param[in] clear: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void clrbits_16(uintptr_t addr, uint16_t clear)
{
	writew(readw(addr) & ~clear, addr);
}

/**
 * @NO{S03E04C02I0010}
 * @ASIL{D}
 * @brief Standard IO clear for bits within 4 byte
 * @param[in] addr: Address to be cleared
 * @param[in] clear: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void clrbits_32(uintptr_t addr, uint32_t clear)
{
	writel(readl(addr) & ~clear, addr);
}

/**
 * @NO{S03E04C02I0009}
 * @ASIL{D}
 * @brief Standard IO clear for bits within 8 byte
 * @param[in] addr: Address to be cleared
 * @param[in] clear: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void clrbits_64(uintptr_t addr, uint64_t clear)
{
	writeq(readq(addr) & ~clear, addr);
}

/**
 * @NO{S03E04C02I0008}
 * @ASIL{D}
 * @brief Standard IO set for bits within 1 byte
 * @param[in] addr: Address to be set
 * @param[in] set: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void setbits_8(uintptr_t addr, uint8_t set)
{
	writeb(readb(addr) | set, addr);
}

/**
 * @NO{S03E04C02I0007}
 * @ASIL{D}
 * @brief Standard IO set for bits within 2 byte
 * @param[in] addr: Address to be set
 * @param[in] set: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void setbits_16(uintptr_t addr, uint16_t set)
{
	writew(readw(addr) | set, addr);
}

/**
 * @NO{S03E04C02I0006}
 * @ASIL{D}
 * @brief Standard IO set for bits within 4 byte
 * @param[in] addr: Address to be set
 * @param[in] set: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void setbits_32(uintptr_t addr, uint32_t set)
{
	writel(readl(addr) | set, addr);
}

/**
 * @NO{S03E04C02I0005}
 * @ASIL{D}
 * @brief Standard IO set for bits within 8 byte
 * @param[in] addr: Address to be set
 * @param[in] set: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void setbits_64(uintptr_t addr, uint64_t set)
{
	writeq(readq(addr) | set, addr);
}

/**
 * @NO{S03E04C02I0004}
 * @ASIL{D}
 * @brief Standard IO clear and set for bits within 1 byte
 * @param[in] addr: Address to be cleared and set
 * @param[in] clear: Operations bits
 * @param[in] set: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void clrsetbits_8(uintptr_t addr, uint8_t clear, uint8_t set)
{
	writeb((readb(addr) & ~clear) | set, addr);
}

/**
 * @NO{S03E04C02I0003}
 * @ASIL{D}
 * @brief Standard IO clear and set for bits within 2 byte
 * @param[in] addr: Address to be cleared and set
 * @param[in] clear: Operations bits
 * @param[in] set: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void clrsetbits_16(uintptr_t addr, uint16_t clear, uint16_t set)
{
	writew((readw(addr) & ~clear) | set, addr);
}

/**
 * @NO{S03E04C02I0002}
 * @ASIL{D}
 * @brief Standard IO clear and set for bits within 4 byte
 * @param[in] addr: Address to be cleared and set
 * @param[in] clear: Operations bits
 * @param[in] set: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void clrsetbits_32(uintptr_t addr, uint32_t clear, uint32_t set)
{
	writel((readl(addr) & ~clear) | set, addr);
}

/**
 * @NO{S03E04C02I0001}
 * @ASIL{D}
 * @brief Standard IO clear and set for bits within 8 byte
 * @param[in] addr: Address to be cleared and set
 * @param[in] clear: Operations bits
 * @param[in] set: Operations bits
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void clrsetbits_64(uintptr_t addr, uint64_t clear, uint64_t set)
{
	writeq((readq(addr) & ~clear) | set, addr);
}

#endif /* SYS_IO_H_ */
