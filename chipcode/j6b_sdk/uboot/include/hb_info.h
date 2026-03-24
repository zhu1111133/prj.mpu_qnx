/*
 *    COPYRIGHT NOTICE
 *   Copyright 2023 Horizon Robotics, Inc.
 *    All rights reserved.
 */

#ifndef __HB_INFO_H__
#define __HB_INFO_H__

#include <common.h>
#include <linux/types.h>
#include <dt-bindings/board/hb_board_id.h>
#include <../board/hobot/common/include/RunImage_Lld_Ddr.h>

#define HB_CHECK_ISR_REGISTER() \
    do { \
        uint64_t isr; \
        asm volatile("mrs %[result], isr_el1" : [result] "=r" (isr)); \
        if (isr & BIT(8)) \
            printf("[%s:%d] Current ISR register value: 0x%llx\n", __FILE__, __LINE__, isr); \
    } while(0)

#define HB_SWINFO_MEM_ADDR              0x020ff000
#define HB_SWINFO_MEM_MAGIC             0x57534248
#define HB_SWINFO_BOOT_OFFSET           0x4
#define HB_SWINFO_DUMP_OFFSET           0x8
#define HB_SWINFO_BOOT_SPLONCE          0x1
#define HB_SWINFO_BOOT_UBOOTONCE        0x2
#define HB_SWINFO_BOOT_SPLWAIT          0x3
#define HB_SWINFO_BOOT_UBOOTWAIT        0x4
#define HB_SWINFO_BOOT_UDUMPTF          0x5
#define HB_SWINFO_BOOT_UDUMPEMMC        0x6
#define HB_SWINFO_BOOT_UDUMPUSB         0x7

/* auto detection */
#define AUTO_DETECTION          0x0

/* ddr manufacture */
#define DDR_MANU_HYNIX          0x1
#define DDR_MANU_MICRON         0x2
#define PIN_DDR_TYPE_SEL(x)     ((x) & 0x1)

/* ddr type */
#define DDR_TYPE_LPDDR4         0x1
#define DDR_TYPE_LPDDR4X        0x2
#define DDR_TYPE_DDR4           0x3
#define DDR_TYPE_DDR3L          0x4

/* ddr frequency */
#define DDR_FREQC_667           0x1
#define DDR_FREQC_1600          0x2
#define DDR_FREQC_2133          0x3
#define DDR_FREQC_2666          0x4
#define DDR_FREQC_3200          0x5
#define DDR_FREQC_3733          0x6
#define DDR_FREQC_4266          0x7

/* ddr capacity */
#define DDR_CAPACITY_1G         0x1
#define DDR_CAPACITY_2G         0x2
#define DDR_CAPACITY_4G         0x3

/* Boot strap Bit0 is reserved */
#define PIN_1STBOOT_SEL(x)      ((x) & 0x1)
#define PIN_2NDBOOT_SEL(x)      (((x) >> 1) & 0x7)

/* PIN_2ND_... is from boot strap pin. */
#define PIN_BOOTSEC_IS_SERIAL(x)	(((x) >> 2) & 0x1)
#define PIN_2ND_SERIALSRC(x) 	 	((x) & 0x3)
#define PIN_2ND_UART 				0x0
#define PIN_2ND_CAN 				0x1
#define PIN_2ND_USB0 				0x2
#define PIN_2ND_USB1 				0x3

typedef enum {
	BOOT_MODE_UNKNOWN = 0,
	BOOT_MODE_FLASH,
	BOOT_MODE_UART,
	BOOT_MODE_CAN,
	BOOT_MODE_USB,
	BOOT_MODE_NUM,
} bootmode;

/*
	Aon bootinfo infomation
	NextDownloadSrc: 2 bits located at bits 0-1.
	NextBootSrc: 1 bit located at bit 2.
	NextBootMode: 2 bits located at bits 3-4.
	Reserved1: 11 bits located at bits 5-15.
	NextSkipDownload: 1 bit located at bit 16.
	Reserved2: 7 bits located at bits 17-23.
	Valid: 8 bits located at bits 24-31.
*/
#define PIN_AONBOOTINFO_VAILD(x)  ((x) >> 24 & 0xFFu)
#define PIN_BOOTINFO_IS_VAILD		0x54

/* BLOCK DEVICE from strap pin*/
#define PIN_KERNEL_IN_UFS           0x0
#define PIN_KERNEL_IN_EMMC          0x1
#define PIN_KERNEL_IN_NVME          0x2
#define PIN_KERNEL_IN_SD            0x3
#define PIN_KERNEL_IN_NOR           0x4
#define PIN_KERNEL_IN_SEL(x)      (((x) >> 12) & 0x3)
#define PIN_KERNEL_IN_SEL_NOR(x)  (((x) >> 14) & 0x1)

/*
  Define the image type
*/
typedef enum {
	IMG_TYPE_BL31_CONF,
	IMG_TYPE_BL31,
	IMG_TYPE_OPTEE,
	IMG_TYPE_UBOOT,
	IMG_TYPE_RESERVED1,
	IMG_TYPE_MAX,
} hbot_img_t;

#define PIN_IS_SECURE(x) (!(((x) >> 6) & 0x1))

#define PIN_BOOTMODE_IS_1X 			0x0
#define PIN_BOOTMODE_IS_2X			0x1
#define PIN_BOOTMODE_IS_3X			0x2
#define PIN_BOOTMODE_IS_4X			0x3
#define PIN_BOOTMODE_IS_N(x)		(((x) >> 3) & 0x3)
//#define HB_RESERVED_USER_SIZE SZ_16K          /* reserved in top of TBL <= 24K */
//#define HB_RESERVED_USER_ADDR (HB_USABLE_RAM_TOP - HB_RESERVED_USER_SIZE)

#define PIN_IS_SECURE(x) (!(((x) >> 6) & 0x1))

#define PIN_BOOTMODE_IS_1X 			0x0
#define PIN_BOOTMODE_IS_2X			0x1
#define PIN_BOOTMODE_IS_3X			0x2
#define PIN_BOOTMODE_IS_4X			0x3
#define PIN_BOOTMODE_IS_N(x)		(((x) >> 3) & 0x3)

#define HB_BOOTINFO_ADDR        (0x10000000)
#define HB_DTB_CONFIG_ADDR      (HB_BOOTINFO_ADDR + 0x1000)
#define DTB_MAPPING_ADDR        0x140000
#define DTB_MAX_NUM             20
#define DTB_MAPPING_SIZE        0x400
#define DTB_NAME_MAX_LEN        32
#define DTB_RESERVE_SIZE        ((DTB_MAPPING_SIZE - (DTB_MAX_NUM*48) - 20)/4)
#define KERNEL_HEAD_ADDR        0x234400
#define RECOVERY_HEAD_ADDR      0x1634400
#define SEC_REG_BASE            0xA6008000
#define EFUSE_S_OFF             0x100
#define SEFUSE_SECURE_CHIP      (1<<1)
#define SEFUSE_NON_SECURE_CHIP  (1<<4)

#define PIN_DEV_MODE_SEL(x)     (((x) >> 4) & 0x1)

#define SERIAL_BAUD_115200		115200
#define SERIAL_BAUD_921600		921600
#define PIN_SERIAL_SPEED(x)		(((x) >> 9) & 0x1)

/*
	verify HB_APDP get plat_debug
	x is debug_mask
	*/
#define PLAT_DEBUG_IS_UNLOCK(x) ((x) >> 27 & 0x1)

#ifdef CONFIG_ENV_IS_IN_UBI
#define CONFIG_ENV_UBI_PART "sys"
#define CONFIG_ENV_UBI_VOLUME "ubootenv"
#define CONFIG_ENV_UBI_VOLUME_REDUND "ubootenvbak"
#endif

#define BOARD_TYPE_NUM    (64U)
#define DDR_TYPE_NUM      (12U)

#define SLOT_MAX 3

#ifdef CONFIG_HOBOT_J6P
#define BOOTROM_BOOTCOUNT_FAILCOUNT_UART   (13u)
#define BOOTROM_BOOTCOUNT_FAILCOUNT_SERIAL (12u)
#else
#define BOOTROM_BOOTCOUNT_FAILCOUNT_UART   (9u)
#define BOOTROM_BOOTCOUNT_FAILCOUNT_SERIAL (8u)
#endif

#define ROMBOOTCOUNT(x) ((x) & 0xff)

extern uint32_t hobot_board_id;
extern uint32_t hobot_som_type;

struct hb_image_hdr {
	uint32_t img_addr;
	uint32_t img_size;
	uint32_t img_csum;
};

struct hb_dtb_hdr {
	uint32_t board_id;
	uint32_t gpio_id;
	uint32_t dtb_addr;          /* Address in storage */
	uint32_t dtb_size;
	unsigned char dtb_name[DTB_NAME_MAX_LEN];
};

struct hb_kernel_hdr {
	uint32_t Image_addr;        /* Address in storage */
	uint32_t Image_size;
	uint32_t Recovery_addr;     /* Address in storage */
	uint32_t Recovery_size;
	uint32_t dtb_number;

	struct hb_dtb_hdr dtb[DTB_MAX_NUM];

	uint32_t reserved[DTB_RESERVE_SIZE];
};

struct hb_flash_kernel_hdr {
	unsigned char magic[16];        /* FLASH0 */
	uint32_t Image_addr;
	uint32_t Image_size;
	unsigned char dtbname[32];
	uint32_t dtb_addr;
	uint32_t dtb_size;
};

struct hb_boardinfo_t {
    uint32_t board_id;
    char* soc_name;
    char* hw_name;
    char* pcie_mode;
    char* version;
};

struct hb_ddrinfo_t {
    uint32_t ddr_id;
    char* ddr_type;
};


int hb_hardware_name_set(const char *name);
char *hb_ethact_name_get(void);
int hb_ethact_name_set(const char *name);

int hb_board_id_set(uint32_t board_id);

char *hb_sboard_name_get(void);

char *hb_sboard_j6_get(void);
int hb_sboard_j6_set(const char *board_j5);
char *hb_eth0_ip_get(void);
int hb_eth0_ip_set(const char *eth0_ip);
char *hb_eth1_ip_get(void);
int hb_eth1_ip_set(const char *eth1_ip);
char *hb_pcie_mode_get(void);
int hb_pcie_mode_set(const char *pcie_mode_type);
char *hb_board_name_get(void);
int hb_board_name_set(const char *name);
int hb_device_init(void);
char *hb_bootargs_console(void);
int32_t hb_label_set(const char *name);

int32_t hb_get_socid(char *socid);
int hb_get_boot_slot(void);
void hb_get_ddr_board_info(uint32_t *ddr_size_t,
		uint32_t *ddr_type_t, uint32_t *ddr_vender_t);

void hb_spl_set_ddr_label(uint32_t ddr_init_status);
void hb_spl_set_ddr_bank(const struct ddr_para_out *ddr_para);
void hb_spl_set_sci_boot_flags(void);
int32_t hb_set_sci_boot_flags(void);
uint32_t hb_get_chipid(void);
uint32_t hb_get_adc_code(void);
uint32_t hb_get_secure_lifecycle(void);

uint32_t hb_get_pg_map(void);
int hb_get_boot_mode(void);

char *hb_get_soc_name(void);
char *hb_get_hw_name(void);
char *hb_get_version(void);
char *hb_get_pcie_mode(void);
char *hb_get_pxe_lable(void);
char *hb_get_fdt_feat(void);

int hb_get_bootmode(void);
int hb_check_secure_flags(void);

int hb_get_bootcount(void);
int hb_get_slot(void);
int hb_get_boot_device(void);
int hb_get_aon_blk_type(void);
int hb_fdt_set_board_info(void *fdt_blob);

int hb_boot_dev_get(void);
uint32_t hb_get_boardidinfo(void);
uint64_t hb_get_low_bank_top(void);

int hb_get_boot_trylimit(void);
int hb_get_boot_trycnt(void);
void hb_increase_boot_trycnt(void);
void hb_check_load_retry(uint32_t trycnt);
int hb_clear_boot_trycnt(void);

extern uint32_t hb_Load_debug_mask;
extern struct hb_boardinfo_t g_board_info[BOARD_TYPE_NUM];
extern struct hb_ddrinfo_t g_ddr_info[DDR_TYPE_NUM];


#ifdef CONFIG_SPL_BUILD
int hb_antirollbackversion_get(void);
#else
int hb_get_dtboverlay_result(void);
#endif

#define MISC_WRITE_CMD 4
struct fimage_update_t {
	uint32_t cmdtype;
	uint32_t offset;
	uint32_t length;
	uint32_t signlen;
	uint32_t reserved[4];
	uint8_t sig_data[1024];
	uint8_t miscdata[0];
};

void add_fimage_updata_data(struct fimage_update_t *update_misc);

#endif /* __HB_INFO_H__ */
