// SPDX-License-Identifier: GPL-2.0+
/*
 * Common board-specific code
 *
 * Copyright (c) 2025 Horizon Robotics Co., Ltd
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
#include <mach/hobot_mmap.h>

#define CONFIG_SYS_J6P_LOW_DDR_BASE 0x90000000

DECLARE_GLOBAL_DATA_PTR;

static char *bootinf_str[] = {"mmc", "mmc", "mmc", "mmc"};
static char *bootdev_str[] = {"0", "0", "0", "0"};

void acore_boot_monitor_wdt_reset(void)
{
	writel(0x1, 0x21030004);
	udelay(1);
	writel(0x0, 0x21030004);
	return;
}

#if CONFIG_IS_ENABLED(SHOW_BOOT_PROGRESS)
/* this will be called when enter uboot console */
void show_boot_progress(int progress)
{
	if (progress == BOOTSTAGE_ID_ENTER_CLI_LOOP) {
		acore_boot_monitor_wdt_reset();
		(void)hb_clear_boot_trycnt();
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
	uint64_t ram_top_t = hb_get_low_bank_top();

	return ram_top_t;
}

ulong board_get_usable_ram_top(ulong total_size)
{
	return hb_board_get_usable_ram_top();
}


int dram_init(void)
{
    build_mem_map();

    if (fdtdec_setup_mem_size_base() != 0)
        return -EINVAL;

    return 0;
}

__weak void hb_dram_init_banksize(void)
{
	return;
}

int dram_init_banksize(void)
{
	fdtdec_setup_memory_banksize();

	hb_dram_init_banksize();

    return 0;
}

void* board_fdt_blob_setup(int *err)
{
	/* set uart pinmux */
	writel(0x0, 0x2500912c);
	writel(0x0, 0x25009130);
	*err = 0;
	return &_end;
}

#if defined(CONFIG_OF_LIBFDT) && defined(CONFIG_OF_SYSTEM_SETUP)
__weak int ft_system_setup(void *blob, struct bd_info *bd)
{
	return 0;
}
#endif

static int32_t hb_get_kernel_in_device(void)
{
	return PIN_KERNEL_IN_EMMC;
}

uint32_t hb_get_uart_baud(void)
{
	return SERIAL_BAUD_921600;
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
//	hb_serial_set();
#ifdef __QNX__
#ifdef QTD_ENABLE
	env_set_ulong("qtd_enable", hb_check_secure_flags());
#else
	env_set_ulong("qtd_enable", 0);
#endif
#endif
	return;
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
				printf("auto fastboot udp boot\n");
				ret = run_command("fastboot udp", 0);
				if(ret)
					printf("fastboot udp failed\n");
				break;
			case BOOT_MODE_CAN:
				acore_boot_monitor_wdt_reset();
				printf("can boot\n");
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
//	eval_memdump();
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
		snprintf(console_args, sizeof(console_args),
			"ttyS0,%dn8", uart_baud);
	} else {
		if (strchr(console, ',')) {
			len = strchr(console, ',') - console;
			strncpy(console_args, console, len);
			snprintf(console_args+len, sizeof(console_args)-len,
				",%dn8", uart_baud);
		} else {
			snprintf(console_args, sizeof(console_args),
				"%s,%dn8", console, uart_baud);
		}
	}

	serial_no = env_get("serial#");
	snprintf(boot_args, sizeof(boot_args),
		"console=%s "
		"systemd.show-status=auto "
		"loglevel=%ld hobot.kernel_in=%s "
		"hobotboot.socname=%s board.hwname=%s board.ver=%s "
		"board.pcie_mode=%s "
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
		slot_suffix,
		hb_check_secure_flags(),
		ROMBOOTCOUNT(hb_get_bootcount()),
		serial_no == NULL ? "J6_Journey" : serial_no,
		env_get_yesno("clk_ignore_unused") ? "clk_ignore_unused": "",
		cmdline ? cmdline : "");

	printf("os cmdline: %s\n", boot_args);

	ret = env_set("bootargs", boot_args);
	if (ret) {
		pr_err("%s setup bootargs environment failed, ret:%d\n",
		       __func__, ret);
	}

#if CONFIG_UBOOT_SPL_VERIFY
	/**
	 * setup boot stats to success
	 * maybe should setup boot success flags to OS kernel.
	 */
	setup_success_boot();
#endif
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
	/* mask sdhci cap for mmc */
	writel(0x546E0000, 0x250070bc);
	writel(0x70, 0x250070c0);
	/* config as 128 block and 128 entry */
	blkcache_configure(128, 128);

	return 0;
}
