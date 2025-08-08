#ifndef HB_HBM_FIREWALL_FLAG
#define HB_HBM_FIREWALL_FLAG

#define MFW_DISABLE_NONSEC_READ		0x01
#define MFW_DISABLE_NONSEC_WRITE	0x02

/* CPU SYS */
#define MFW_MASTER_ID_CPU			0x01

/* AON SYS */
#define MFW_MASTER_ID_MSTAR			0x02
#define MFW_MASTER_ID_BIFSPI0		0x03
#define MFW_MASTER_ID_BIFSPI1		0x04
#define MFW_MASTER_ID_DMA			0x05
#define MFW_MASTER_ID_ETH0			0x06

/* PERI SYS */
#define MFW_MASTER_ID_CSIGHT		0x08
#define MFW_MASTER_ID_PCIE			0x09
#define MFW_MASTER_ID_ETH1			0x0a
#define MFW_MASTER_ID_EMMC0			0x0b
#define MFW_MASTER_ID_EMMC1			0x0c
#define MFW_MASTER_ID_DMA1			0x0d
#define MFW_MASTER_ID_SPACC			0x0e

/* Camera SYS */
#define MFW_MASTER_ID_IAR0			0x10
#define MFW_MASTER_ID_IAR1			0x11
#define MFW_MASTER_ID_CIM			0x12
#define MFW_MASTER_ID_ISP0			0x14
#define MFW_MASTER_ID_IPU0			0x15
#define MFW_MASTER_ID_PYD0			0x16
#define MFW_MASTER_ID_MSTAR2		0x17
#define MFW_MASTER_ID_ISP1			0x18
#define MFW_MASTER_ID_IPU1			0x19
#define MFW_MASTER_ID_PYD1			0x1a
#define MFW_MASTER_ID_MSTAR3		0x1b

/* Video SYS */
#define MFW_MASTER_ID_CODEC			0x20
#define MFW_MASTER_ID_MJPEG			0x21

/* CV SYS */
#define MFW_MASTER_ID_OF			0x24
#define MFW_MASTER_ID_VDSP0			0x25
#define MFW_MASTER_ID_VDSP1			0x26

/* BPU SYS0 */
#define MFW_MASTER_ID_BPU0_D			(0x31)
#define MFW_MASTER_ID_BPU0_I			(0x32)
#define MFW_MASTER_ID_BPU1_D			(0x39)
#define MFW_MASTER_ID_BPU1_I			(0x3a)

#define MASTER_ID_TO_MASK(id)			(1UL << id)

#include <stdint.h>

struct hb_fw_region {
	uint64_t region_addr;
	uint64_t region_end;
	uint64_t master_read_disable;
	uint64_t master_write_disable;
	uint32_t security_cfg;
};

#endif
