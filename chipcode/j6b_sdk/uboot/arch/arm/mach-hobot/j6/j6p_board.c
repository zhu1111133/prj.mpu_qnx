// SPDX-License-Identifier: GPL-2.0+
/*
 * Common board-specific code
 *
 * Copyright (c) 2023 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <command.h>
#include <inttypes.h>
#include <init.h>
#include <fdt_support.h>
#include <asm/sections.h>
#include <linux/sizes.h>
#include <exports.h>
#include <env.h>
#include <env_internal.h>
#include <lmb.h>
#include <search.h>
#include <memdump.h>
#include <hb_info.h>
#include <hobot_common.h>
#include <dm/ofnode.h>
#include <regmap.h>
#include <asm/arch/hb_regmap.h>
#include <asm/arch/hb_fdt_setup.h>
#include <asm/io.h>
#include <blk.h>
#include <bootstage.h>
#include <configs/hobot-j6p.h>
#include <hobot/hb_scmi_control.h>


#define CONFIG_SYS_J6P_LOW_DDR_BASE 0x80000000

DECLARE_GLOBAL_DATA_PTR;

static char *bootinf_str[] = {"scsi", "mmc", "scsi", "scsi"};
static char *bootdev_str[] = {"0", "0", "0", "0"};

void acore_boot_monitor_wdt_reset(void)
{
	writel(0x2, 0x32220068);
	udelay(1);
	writel(0x0, 0x32220068);
}

#if CONFIG_IS_ENABLED(SHOW_BOOT_PROGRESS)
/* this will be called when enter uboot console */
void show_boot_progress(int progress)
{
	if (progress == BOOTSTAGE_ID_ENTER_CLI_LOOP) {
		if (IS_ENABLED(CONFIG_SILENT_CONSOLE))
			gd->flags &= ~GD_FLG_SILENT; /* set console not silent */
		acore_boot_monitor_wdt_reset();
	}
	return;
}
#endif

uint64_t hb_regmap_read_u64(uint32_t offset)
{
	uint64_t value = 0;
	uint32_t v = 0;

	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
		offset + sizeof(uint32_t), &v);
	value = v;
	value <<=32;
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
		offset, &v);
	value |= v;

	return value;
}

uint64_t hb_board_get_usable_ram_top(void)
{
	return CONFIG_SYS_J6P_LOW_DDR_BASE + SZ_2G - SZ_256M - 1;
}

ulong board_get_usable_ram_top(ulong total_size)
{
	return hb_board_get_usable_ram_top();
}


int dram_init(void)
{
    if (fdtdec_setup_mem_size_base() != 0)
        return -EINVAL;

    return 0;
}

__weak void hb_dram_init_banksize(void)
{
	int i;
	uint64_t magic;

	if (NULL == hobot_sci_regmap(SCI_BOOT_FLAGS)) {
		debug("No valid regmap %s found, disable dram auto detect\n",
			SCI_BOOT_FLAGS);
		return;
	}

	magic = hb_regmap_read_u64(HOBOT_SCI_MAGIC);
	/*
	 * If regmap is not readable, have no permission on bl31,
	 * magic will be all zero.
	 */
	if (!J6X_FIELD_EXISTS(magic, HOBOT_SCI_DRAM_START)) {
		debug("dram bank field not exists in boot configs magic: 0x%"
			PRIx64", skip dram auto detect\n", magic);
		return;
	}

	for (i = 0; i < CONFIG_NR_DRAM_BANKS; ++i) {
		gd->bd->bi_dram[i].start = hb_regmap_read_u64(HOBOT_SCI_DRAM_START +
							sizeof(struct j6_ddr_info) * i);
		gd->bd->bi_dram[i].size = hb_regmap_read_u64(HOBOT_SCI_DRAM_SIZE +
							sizeof(struct j6_ddr_info) * i);
	}
}

int dram_init_banksize(void)
{
	fdtdec_setup_memory_banksize();

	hb_dram_init_banksize();

    return 0;
}

void* board_fdt_blob_setup(int *err)
{
#ifndef CONFIG_SPL_BUILD
	icache_enable();
#endif
	/* set uart pinmux */
	writel(0x0, 0x3380114c);
	writel(0x0, 0x33801150);
	*err = 0;
	return &_end;
}

#if defined(CONFIG_OF_LIBFDT) && defined(CONFIG_OF_SYSTEM_SETUP)
__weak int ft_system_setup(void *blob, struct bd_info *bd)
{
	return 0;
}
#endif


int hb_serial_set(void)
{
	char serialno_str[17] = "";
	char socid[64] = "";

	hb_get_socid(socid);
	snprintf(serialno_str, sizeof(serialno_str), "%s", socid);

	if (!env_get("serial#"))
	{
		for(int i=0; i < 16; i++)
		{
			if (serialno_str[i] != '0')
			{
				env_set("serial#", serialno_str);
				break;
			}
		}
	}

	return 0;
}

uint32_t hb_get_uart_baud(void)
{
	uint32_t strap_pin = 0;
#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS), HOBOT_SCI_STRIP_PIN, &strap_pin);
#endif
	return PIN_SERIAL_SPEED(strap_pin) ? SERIAL_BAUD_921600 : SERIAL_BAUD_115200;
}

static int32_t hb_get_kernel_in_device(void)
{
	uint32_t strap_pin = 0;
#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
			HOBOT_SCI_STRIP_PIN, &strap_pin);
#endif
	return PIN_KERNEL_IN_SEL(strap_pin);
}

static void board_env_setup(void)
{
	int32_t boot_block_device = 0;
	char kernel_dev_str[20] = {0};
	env_set("bootcmd",
		"run " ENV_AB_SELECT_CMD ";"
		"run " ENV_AVB_VERIFY_BOOT_CMD ";"
		"run " ENV_DISTRO_BOOTCMD ";");
	boot_block_device = hb_get_kernel_in_device();
	printf("boot_block_device [%d]\n", boot_block_device);
	snprintf(kernel_dev_str, sizeof(kernel_dev_str), "%s%s", bootinf_str[boot_block_device], bootdev_str[boot_block_device]);
	env_set("kernel_in_dev", kernel_dev_str);
	env_set("boot_targets", kernel_dev_str);
	env_set("bootintf", bootinf_str[boot_block_device]);
	env_set("bootdev", bootdev_str[boot_block_device]);
	env_set("pxe_label_override", hb_get_pxe_lable());
	/* set fastboot env */
	env_set("fastboot.bootintf", bootinf_str[boot_block_device]);
	env_set_ulong("fastboot.secflag", hb_check_secure_flags());
	env_set("fastboot.soc_name", hb_get_soc_name());
	env_set("fastboot.hw_name", hb_get_hw_name());
	env_set("fastboot.version", hb_get_version());
	env_set_ulong("fastboot.lifecycle", hb_get_secure_lifecycle());
	hb_serial_set();
}

#ifdef CONFIG_LAST_STAGE_INIT

int chip_last_stage_init(void)
{
	char * const default_envs[] = {
		ENV_AB_SELECT_CMD,
		ENV_AVB_VERIFY_BOOT_CMD,
		ENV_ENTER_SAFETY_CMD,
		//ENV_FASTBOOT_BOOT_CMD,
#ifdef CONFIG_HB_UBOOT_RELEASE
		ENV_CONSOLE_SILENT,
		ENV_SILENT_LINUX,
#endif
		ENV_KEYMGT_VER,
		ENV_KERNEL_ADDR_R,
		ENV_RAMDISK_ADDR_R,
		ENV_RAMDISK_MAX_SIZE,
		ENV_FDT_ADDR_R,
		ENV_LANTIN_ADDR_R,
		ENV_DOMU1_ADDR_R,
		ENV_DOMU1_RAMDISK_ADDR_R,
		ENV_DOMU1_RAMDISK_END_ADDR_R,
		ENV_DOMU1_FDT_ADDR_R,
		ENV_HB_DUMU1_FDT_CMD,
	};
	hb_set_sci_boot_flags();
	env_set_default_vars(ARRAY_SIZE(default_envs), default_envs, H_FORCE);
	return 0;
}

static int32_t hb_gpt_extend(void)
{
	char cmd_buf[128] = {0};
	int32_t ret = 0;
	char *bootintf = env_get("bootintf");
	char *bootdev = env_get("bootdev");

	if (0 == (strncmp(bootintf, "mmc", sizeof("mmc"))) || 0 == (strncmp(bootintf, "scsi", sizeof("scsi")))) {
		snprintf(cmd_buf, sizeof(cmd_buf),  "gpt extend %s %s", bootintf, bootdev);
		ret = run_command(cmd_buf, 0);
	}
	return ret;
}

static void auto_fastboot(void)
{
	int32_t ret = 0;
	switch(hb_get_boot_mode()){
			case BOOT_MODE_UART:
				acore_boot_monitor_wdt_reset();
				printf("uart boot\n");
				break;
			case BOOT_MODE_CAN:
				acore_boot_monitor_wdt_reset();
				printf("can boot\n");
				break;
			case BOOT_MODE_USB:
				acore_boot_monitor_wdt_reset();
				printf("usb boot auto fastboot usb ing ....\n");
				ret = run_command("fastboot 0", 0);
				if(ret)
					printf("fastboot usb failed\n");
				break;
			case BOOT_MODE_FLASH:
				printf("flash boot\n");
				break;
			default:
				printf("unknown boot mode\n");
				break;
	}
}

int last_stage_init(void)
{
	chip_last_stage_init();
	board_env_setup();
	auto_fastboot();
	eval_memdump();
	hb_gpt_extend();

	return 0;
}
#endif


enum env_location env_get_location(enum env_operation op, int prio)
{
	int32_t boot_block_device;
	enum env_location hb_env_location = ENVL_UNKNOWN;

	if (prio >= 1)
		return ENVL_UNKNOWN;

	boot_block_device = hb_get_kernel_in_device();
	switch(boot_block_device) {
		case 0 :
		case 2 :
		case 3 :
			hb_env_location = ENVL_SCSI;
			break;
		case 1 :
			hb_env_location = ENVL_MMC;
			break;
		default :
			hb_env_location = ENVL_NOWHERE;
			break;
	}

	return hb_env_location;
}

void board_bootargs_setup(void)
{
	int ret;
	char boot_args[2048] = { 0 }, slot_suffix[3] = { '_', 'a', '\0'};
	char console_args[64] = { 0 };
	char *ipaddr, *slot, *console, *serial_no;
	char *cmdline = env_get("bootargs");
	uint32_t uart_baud = hb_get_uart_baud();
	uint32_t len;
//	uint32_t reason;
//	uint64_t timestamp;
//	uint8_t reason_name[16];

	ipaddr = env_get("ipaddr");
	if (ipaddr)
		printf("ipaddr in uboot-env is %s\n", ipaddr);
	else
		printf("no ipaddr exist in uboot-env \n");

	slot = env_get("bootslot");
	if (slot == NULL || strlen(slot) > 1) {
		pr_warn("skip set hobotboot.slot_suffix in bootargs\n");
	} else {
		slot_suffix[1] = slot[0];
	}

	console = env_get("console");
	if (console == NULL || strncmp(console, "tty", 3)) {
		snprintf(console_args, sizeof(console_args), "ttyS0,%dn8", uart_baud);
	} else {
		if (strchr(console, ',')) {
			len = strchr(console, ',') - console;
			strncpy(console_args, console, len);
			snprintf(console_args+len, sizeof(console_args)-len, ",%dn8", uart_baud);
		} else {
			snprintf(console_args, sizeof(console_args), "%s,%dn8", console, uart_baud);
		}
	}

	//hb_reboot_reason_get(&reason, &timestamp, reason_name);
	serial_no = env_get("serial#");
	snprintf(boot_args, sizeof(boot_args),
		"console=%s "
		"systemd.show-status=auto "
		"loglevel=%ld hobot.kernel_in=%s "
		"hobotboot.socname=%s board.hwname=%s board.ver=%s "
		"board.pcie_mode=%s "
//		"hobotboot.reason=%s "
		"hobotboot.slot_suffix=%s "
		"hobotboot.mode=normal "
		"hobotboot.secureboot=%d "
		"hobotboot.bootcount=%d "
		"systemd.unified_cgroup_hierarchy=0 "
		"hobotboot.serial=%s "
		" %s %s",
		console_args,
		env_get_ulong("loglevel", 10, 1), env_get("kernel_in_dev"),
		hb_get_soc_name(), hb_get_hw_name(), hb_get_version(),
		hb_get_pcie_mode(),
//		reason_name,
		slot_suffix,
		hb_check_secure_flags(),
		ROMBOOTCOUNT(hb_get_bootcount()),
		serial_no == NULL ? "J6_Journey" : serial_no,
		env_get_yesno("clk_ignore_unused") ? "clk_ignore_unused": "",
		cmdline ? cmdline : "");

	printf("os cmdline: %s\n", boot_args);

	ret = env_set("bootargs", boot_args);
	if (ret) {
		pr_err("%s setup bootargs environment failed, ret:%d\n", __func__, ret);
	}
}

void board_lmb_reserve(struct lmb *lmb)
{
	board_bootargs_setup();
}

#if defined(CONFIG_MULTI_DTB_FIT)
int board_fit_config_name_match(const char *name)
{
	if (strcmp(name, hb_get_fdt_feat()) == 0)
		return 0;

	return -1;
}
#endif

int board_early_init_r(void)
{
	/* config as 128 block and 128 entry */
	blkcache_configure(128, 128);

	return 0;
}

typedef struct {
    uint64_t start;
    uint64_t size;
} sys_region_t;

typedef struct {
    uint64_t memory_magic;
    uint64_t memory_version;
    uint64_t region_num;
    sys_region_t regions[SYS_REGION_MAX_NUM];
} sysmem_regions_info_t;

typedef struct {
    uint64_t cpu_cluster_magic;
    uint64_t cpu_cluster_version;
    uint64_t cpu_cluster_level;
    uint64_t cpu_cluster_max_id;
    uint64_t cpu_cluster_bitmaps[CLUSTER_MAX_NUM];
} cpu_cluster_bitmaps_info_t;

typedef struct {
    sysmem_regions_info_t sysmem_regions;
    cpu_cluster_bitmaps_info_t cpu_cluster_bitmaps;
} lantinhv_sys_info_t;

static void hb_lantin_sys_mem_setup(void)
{
	u32 pg_map = hb_get_pg_map();
	int bank;
	struct bd_info *bd = gd->bd;
	int idx, i, j;
	uint32_t lockstep_conf = 0;

#if CONFIG_IS_ENABLED(HOBOT_PROTECT_SECURE_MEMORY)
	sys_region_t mmap_low_ddr_regions[] = {
		{MMAP_LOW_DDR_BASE1, MMAP_LOW_DDR_SIZE1},
		// bl31 log 64K need to be memmap
		{MMAP_LOW_DDR_BASE2 - SZ_64K, MMAP_LOW_DDR_SIZE2 + SZ_64K},
		{MMAP_LOW_DDR_BASE3, MMAP_LOW_DDR_SIZE3},
		{MMAP_LOW_DDR_BASE4, MMAP_LOW_DDR_SIZE4},
	};
#endif
	/* set sys mem regions according hardware type */
	lantinhv_sys_info_t *lantinhv_sys_info_ptr = (lantinhv_sys_info_t *)PADDR_SYSMEM_REGIONS_INFO_BASE;
	sysmem_regions_info_t *sys_mem_ptr = &lantinhv_sys_info_ptr->sysmem_regions;
	for (bank = 0, idx = 0; bank < CONFIG_NR_DRAM_BANKS && idx < SYS_REGION_MAX_NUM; bank++) {
		if (bd->bi_dram[bank].size == 0)
			break;
#if CONFIG_IS_ENABLED(HOBOT_PROTECT_SECURE_MEMORY)
		if (bd->bi_dram[bank].start == MMAP_LOW_DDR_BASE1 &&
			bd->bi_dram[bank].size == SZ_2G) {
			for (i = 0; i < ARRAY_SIZE(mmap_low_ddr_regions); ++i) {
				sys_mem_ptr->regions[idx].start = mmap_low_ddr_regions[i].start;
				sys_mem_ptr->regions[idx].size = mmap_low_ddr_regions[i].size;
				idx++;
				if (idx >= SYS_REGION_MAX_NUM)
					break;
			}
			continue;
		}
#endif
		sys_mem_ptr->regions[idx].start = bd->bi_dram[bank].start;
		sys_mem_ptr->regions[idx].size = bd->bi_dram[bank].size;
		idx++;
	}

	printf("\n");
	for (int j = 0; j < idx; ++j) {
		printf("sys_mem region %d start: 0x%llx\n", j, sys_mem_ptr->regions[j].start);
		printf("sys_mem region %d size: 0x%llx\n", j, sys_mem_ptr->regions[j].size);
	}

	sys_mem_ptr->region_num = idx;
	sys_mem_ptr->memory_version = 1;
	sys_mem_ptr->memory_magic = SYS_MEM_INFO_MAGIC;

	cpu_cluster_bitmaps_info_t *cpu_cluster_bitmaps_ptr = &lantinhv_sys_info_ptr->cpu_cluster_bitmaps;
	cpu_cluster_bitmaps_ptr->cpu_cluster_magic = CPU_CLUSTER_BITMAPS_MAGIC;
	cpu_cluster_bitmaps_ptr->cpu_cluster_version = CPU_CLUSTER_BITMAPS_VERSION;
	cpu_cluster_bitmaps_ptr->cpu_cluster_level = 4;
	cpu_cluster_bitmaps_ptr->cpu_cluster_max_id = 5;
#ifdef CONFIG_HOBOT_LOCKSTEP
	{
		int ret;
		ret = hb_scmi_variable_get("hb_lockstep_conf", &lockstep_conf);
		if (ret) {
			printf("get hb_lockstep_conf failed with status %d\n", ret);
		} else {
			printf("%s: lockstep_conf = 0x%08x\n", __func__, lockstep_conf);
		}
	}
#endif
	for (i = 0, j = 0; i < MP4_CLUSTER_COUNT; i++) {
		if (pg_map & BIT(PGMAP_FIRST_MP4_BIT+i)) {
			cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[i] = MP4_CLUSTER_DISABLE;
		} else {
			cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[i] = MP4_CLUSTER_ENABLE;
			if (lockstep_conf & (1 << j))
				cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[i] = MP4_CLUSTER_LOCKSTEP;
			j++;
		}
	}

	cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[4] = MP2_CLUSTER_ENABLE;

	printf("cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[0] = %llx\n", cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[0]);
	printf("cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[1] = %llx\n", cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[1]);
	printf("cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[2] = %llx\n", cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[2]);
	printf("cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[3] = %llx\n", cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[3]);
	printf("cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[4] = %llx\n", cpu_cluster_bitmaps_ptr->cpu_cluster_bitmaps[4]);

	return;
}

static int hb_domu_arch_fixup_fdt(void * blob)
{
	int ret = 0;
	struct bd_info *bd = gd->bd;
	int bank;
	u64 start[CONFIG_NR_DRAM_BANKS];
	u64 size[CONFIG_NR_DRAM_BANKS];

	for (bank = 0; bank < CONFIG_NR_DRAM_BANKS; bank++) {

		start[bank] = bd->bi_dram[bank].start;
		size[bank] = bd->bi_dram[bank].size;
		/* mask the region for lantin in vm */
		if (start[bank] == 0x80000000 && size[bank] == 0x80000000)
			size[bank] = 0x70000000;
	}

	ret = fdt_fixup_memory_banks(blob, start, size, CONFIG_NR_DRAM_BANKS);
	if (ret)
		return ret;

	hb_lantin_sys_mem_setup();

	return 0;
}

int board_domu_fdt_setup(int domuid)
{
	int fdt_ret;
	void *blob = (void *)env_get_ulong("domu1_fdt_addr_r", 16, 0);
	ulong initrd_start = env_get_ulong("domu1_ramdisk_addr_r", 16, 0);
	ulong initrd_end = env_get_ulong("domu1_ramdisk_end_addr_r", 16, 0);

	fdt_shrink_to_minimum(blob, 32768);
	board_bootargs_setup();

	if (fdt_root(blob) < 0) {
		printf("ERROR: root node setup failed\n");
		goto err;
	}
	if (fdt_chosen(blob) < 0) {
		printf("ERROR: /chosen node create failed\n");
		goto err;
	}
	if (hb_domu_arch_fixup_fdt(blob) < 0) {
		printf("ERROR: arch-specific fdt fixup failed\n");
		goto err;
	}

	if (IS_ENABLED(CONFIG_OF_BOARD_SETUP)) {
		const char *skip_board_fixup;

		skip_board_fixup = env_get("skip_board_fixup");
		if (skip_board_fixup && ((int)simple_strtol(skip_board_fixup, NULL, 10) == 1)) {
			printf("skip board fdt fixup\n");
		} else {
			fdt_ret = ft_board_setup(blob, gd->bd);
			if (fdt_ret) {
				printf("ERROR: board-specific fdt fixup failed: %s\n",
				       fdt_strerror(fdt_ret));
				goto err;
			}
		}
	}
	if (IS_ENABLED(CONFIG_OF_SYSTEM_SETUP)) {
		fdt_ret = ft_system_setup(blob, gd->bd);
		if (fdt_ret) {
			printf("ERROR: system-specific fdt fixup failed: %s\n",
			       fdt_strerror(fdt_ret));
			goto err;
		}
	}

	fdt_initrd(blob, initrd_start, initrd_end);
	if (!ft_verify_fdt(blob))
		goto err;

	return 0;
err:
	return -1;
}
