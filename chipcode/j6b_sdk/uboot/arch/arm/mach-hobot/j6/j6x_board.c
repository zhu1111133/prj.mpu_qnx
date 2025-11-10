// SPDX-License-Identifier: GPL-2.0+
/*
 * Common board-specific code
 *
 * Copyright (c) 2023 Horizon Robotics Co., Ltd
 */
#define DEBUG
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
#include <rand.h>
#include <hobot/hb_reboot_reason_ctrl.h>
#include <asm/io.h>
#include <bootstage.h>
#include <blk.h>
#ifdef CONFIG_HB_SEC_ENHANCE
#include <hb_sec_boot.h>
#include <image.h>
#endif

struct hb_j6x_btype_node {
	uint32_t boardid_lsb;
	uint32_t boardid_msb;
	char fdt_feat[32];
	char pxe_label[32];
};

const static struct hb_j6x_btype_node hb_j6x_btype_list[] = {
	{0x3, 0x9, "hobot-j6e-evm", "j6e-evm-kernel"},
	{0x3, 0xA, "hobot-j6e-evm", "j6e-evm-kernel"},
	{0x3, 0xB, "hobot-j6e-evm", "j6e-evm-kernel"},
	{0x3, 0xC, "hobot-j6e-evm", "j6e-evm-kernel"},
	{0x4, 0x2, "hobot-j6e-matrixA", "j6e-matrixA-kernel"},
	{0x4, 0x3, "hobot-j6e-matrixA", "j6e-matrixA-kernel"},
	{0x4, 0x4, "hobot-j6e-matrixB", "j6e-matrixB-kernel"},
	{0x4, 0x5, "hobot-j6e-matrixB", "j6e-matrixB-kernel"},
	{0x4, 0x8, "hobot-j6e-matrix", "j6e-matrix-kernel"},
	{0x4, 0xA, "hobot-j6e-matrixA", "j6e-matrixA-kernel"},
	{0x4, 0xB, "hobot-j6e-matrixA", "j6e-matrixA-kernel"},
	{0x4, 0xC, "hobot-j6e-matrixB", "j6e-matrixB-kernel"},
	{0x4, 0xD, "hobot-j6e-matrixB", "j6e-matrixB-kernel"},
	{0x6, 0x0, "hobot-j6e-matrix-sip", "j6e-matrix-sip-kernel"},
	{0x6, 0x1, "hobot-j6e-matrix-sip", "j6e-matrix-sip-kernel"},
	{0x6, 0x2, "hobot-j6e-matrix-sipA", "j6e-matrix-sipA-kernel"},
	{0x6, 0x3, "hobot-j6e-matrix-sipA", "j6e-matrix-sipA-kernel"},
	{0x6, 0x4, "hobot-j6e-matrix-sipB", "j6e-matrix-sipB-kernel"},
	{0x6, 0x5, "hobot-j6e-matrix-sipB", "j6e-matrix-sipB-kernel"},
	{0x6, 0xA, "hobot-j6e-matrix-sipB", "j6e-matrix-sipB-kernel"},
	{0x6, 0xB, "hobot-j6e-matrix-sipB", "j6e-matrix-sipB-kernel"},
	{0xC, 0x0, "hobot-j6e-matrix", "j6e-matrix-galaxy-kernel"},
	{0xC, 0x1, "hobot-j6e-matrix", "j6e-matrix-galaxy-kernel"},
	{0xC, 0x2, "hobot-j6e-matrix", "j6e-matrix-galaxy-kernel"},
	{0xC, 0x3, "hobot-j6e-matrix", "j6e-matrix-galaxy-kernel"},
	{0xD, 0x8, "hobot-j6e-brandy", "j6e-brandy-kernel"},
	{0xD, 0xA, "hobot-j6e-brandy", "j6e-brandy-kernel"},
	{0xD, 0xB, "hobot-j6e-brandy", "j6e-brandy-kernel"},
	{0xE, 0x8, "hobot-j6e-starfish-sip", "j6e-starfish-sip-kernel"},
	{0xE, 0x9, "hobot-j6e-starfish-sip", "j6e-starfish-sip-kernel"},
	{0xE, 0xA, "hobot-j6e-starfish-sip", "j6e-starfish-sip-kernel"},
	{0xE, 0xB, "hobot-j6e-starfish-sip", "j6e-starfish-sip-kernel"},
	{0xF, 0x0, "hobot-j6e-galaxy", "j6e-galaxy-kernel"},
	{0xF, 0x1, "hobot-j6e-galaxy", "j6e-galaxy-kernel"},
	{0xF, 0x2, "hobot-j6e-galaxy", "j6e-galaxy-kernel"},
	{0xF, 0x3, "hobot-j6e-galaxy", "j6e-galaxy-kernel"},
	{0xB, 0x3, "hobot-j6e-galaxy", "j6e-galaxy-kernel"},
	{0x9, 0x3, "hobot-j6e-galaxy", "j6e-galaxy-kernel"},
};

static struct hb_j6x_btype_node btype_select_node = {0, 0, "hobot-j6e-evm", "j6e-evm-kernel"};

extern void *config_dtb_addr;
DECLARE_GLOBAL_DATA_PTR;
#ifdef CONFIG_TARGET_EVM_J6E
static char *bootinf_str[] = {"scsi", "mmc", "mmc", "scsi", "mmc"};
static char *bootdev_str[] = {"0", "0", "0", "0", "0"};
#else
static char *bootinf_str[] = {"scsi", "mmc", "nvme", "scsi", "mtd"};
static char *bootdev_str[] = {"0", "0", "0", "0", "0"};
#endif
__weak void fixup_addr_env(void) { return; }
__weak void hb_dram_init(void) { return; }

#if defined(CONFIG_OF_LIBFDT) && defined(CONFIG_OF_SYSTEM_SETUP)
__weak int ft_system_setup(void *blob, struct bd_info *bd)
{
	return 0;
}
#endif

void acore_boot_monitor_wdt_reset(void)
{
	writel(0x1, 0x300a0068);
	udelay(1);
	writel(0x0, 0x300a0068);
}
#if CONFIG_IS_ENABLED(SHOW_BOOT_PROGRESS)
void show_boot_progress(int progress)
{
	if (progress == BOOTSTAGE_ID_ENTER_CLI_LOOP) {
		if (IS_ENABLED(CONFIG_SILENT_CONSOLE))
			gd->flags &= ~GD_FLG_SILENT; /* set console not silent */
		acore_boot_monitor_wdt_reset();
	}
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

static int32_t hb_get_kernel_in_device(void)
{
	uint32_t strap_pin = 0;
#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
			HOBOT_SCI_STRIP_PIN, &strap_pin);
#endif
	return PIN_KERNEL_IN_SEL(strap_pin);
}
uint32_t hb_get_uart_baud(void)
{
	uint32_t strap_pin = 0;
#ifndef CONFIG_TARGET_FPGA_J6E
#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
			HOBOT_SCI_STRIP_PIN, &strap_pin);
#endif
#endif
	return PIN_SERIAL_SPEED(strap_pin) ? SERIAL_BAUD_921600 : SERIAL_BAUD_115200;
}
#ifdef CONFIG_RANDOM_KERNEL_ADDR
static void set_kernel_random_addr(uint32_t len)
{

	uint32_t seed; // NOT INITIALIZED ON PURPOSE
	uint32_t result = 0;

	uint32_t kernel_random_offset, kernel_addr_base;
	char kernel_addr_r[11] = {0};

	seed = get_timer(0) ^ rand();

	srand(seed);
	result = rand() % len;

	kernel_random_offset = result * SZ_2M;
	kernel_addr_base = hextoul(env_get("kernel_addr_r"), NULL);
	snprintf(kernel_addr_r, sizeof(kernel_addr_r), "0x%x",
		kernel_addr_base + kernel_random_offset);
	env_set("kernel_addr_r", kernel_addr_r);
}
#endif
void* board_fdt_blob_setup(int *err)
{
	writel(0x0, 0x39ff50e4);
	writel(0x0, 0x39ff50e8);
	*err = 0;
	return &_end;
}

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
	snprintf(kernel_dev_str, sizeof(kernel_dev_str), "%s%s",
		bootinf_str[boot_block_device],
		bootdev_str[boot_block_device]);
	env_set("kernel_in_dev", kernel_dev_str);
#ifdef CONFIG_TARGET_VIRT
	strlcat(kernel_dev_str, " virtio0", sizeof(kernel_dev_str));
#endif
	env_set("boot_targets", kernel_dev_str);
	env_set("bootintf", bootinf_str[boot_block_device]);
	env_set("bootdev", bootdev_str[boot_block_device]);
#ifdef CONFIG_RANDOM_KERNEL_ADDR
	set_kernel_random_addr(32);
#endif
	env_set("pxe_label_override", btype_select_node.pxe_label);
	/* set fastboot env */
	env_set("fastboot.bootintf", bootinf_str[boot_block_device]);
	env_set_ulong("fastboot.secflag", hb_check_secure_flags());
	env_set("fastboot.soc_name", hb_get_soc_name());
	env_set("fastboot.hw_name", hb_get_hw_name());
	env_set("fastboot.version", hb_get_version());
	env_set_ulong("fastboot.lifecycle", hb_get_secure_lifecycle());
	hb_serial_set();
#ifdef __QNX__
#ifdef QTD_ENABLE
	env_set_ulong("qtd_enable", hb_check_secure_flags());
#else
	env_set_ulong("qtd_enable", 0);
#endif
#endif
}


/*
 * Get the top of usable RAM
 *
 * Assuming the size of the OCM is 32MiB
 */
ulong board_get_usable_ram_top(ulong total_size)
{
	return hb_board_get_usable_ram_top();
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
#ifdef __QNX__
		ENV_QNX_ADDR_R,
		ENV_QNX_FDT_ADDR_R,
#endif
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

#if 0
static inline int is_zero_eth4(const u8 *addr)
{
	return !(addr[0] | addr[1] | addr[2] | addr[3]);
}
static inline int is_zero_ethaddr(const u8 *addr)
{
	return !(addr[0] | addr[1] | addr[2] | addr[3] | addr[4] | addr[5]);
}

static int eth_4hex_to_env(char *env_str, size_t sci_offset)
{
	int32_t ret;
	char cmd_str[64];
	uint8_t hex_temp[4] = {0};
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
		sci_offset, (uint32_t *)hex_temp);
   if (is_zero_eth4(hex_temp)) {
        pr_info("The %s array is all zero.\n", env_str);
		ret = 0;
		goto exit;
    }
	snprintf(cmd_str, sizeof(cmd_str), "setenv %s %d.%d.%d.%d",
			env_str, hex_temp[0], hex_temp[1], hex_temp[2], hex_temp[3]);
	ret = run_command(cmd_str, 0);
	if (ret) {
		pr_err("run %s failed!\n", cmd_str);
		ret = -1;
		goto exit;
	}
	debug("run %s success.\n", cmd_str);
exit:
	return ret;
}


static void set_eth_uart_boot(void)
{
	int ret;
	char cmd_str[64];
	eth_4hex_to_env("ipaddr", HOBOT_SCI_IPV4_HEX);
	eth_4hex_to_env("gatewayip", HOBOT_SCI_GETWAY_HEX);
	eth_4hex_to_env("serverip", HOBOT_SCI_SERVERIP_HEX);
	eth_4hex_to_env("netmask", HOBOT_SCI_NETMASK_HEX);
	struct sci_boot_flags * sci_flags = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;
	if (is_zero_ethaddr(sci_flags->mac_hex)) {
		pr_info("The ethaddr array is all zero.\n");
		return;
	}
	ret = run_command("env delete -f ethaddr", 0);
	if (ret) {
		pr_err("delete ethaddr failed.\n");
		return;
	}
	snprintf(cmd_str, sizeof(cmd_str), "setenv ethaddr %pM",
			sci_flags->mac_hex);
	ret = run_command(cmd_str, 0);
	if (ret) {
		pr_err("set ethaddr failed.\n");
		return;
	}
	debug("run %s success.\n", cmd_str);
}
#endif
static void auto_fastboot(void)
{
	int32_t ret = 0;
	switch(hb_get_boot_mode()){
			case BOOT_MODE_UART:
				acore_boot_monitor_wdt_reset();
				//set_eth_uart_boot();
				//run_command("fastboot udp", 0);
				printf("uart boot\n");
				break;
			case BOOT_MODE_CAN:
				acore_boot_monitor_wdt_reset();
				/* todo: can */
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

static void scmi_debug_control(void)
{
	char *value = NULL;
	char scmi_command_buf[128] = { 0x0 };
	int ret;
	int i;

	static struct {
		const char *env;
		const char *variable;
	} scmi_variables[] = {
		{ .env = "scmi-pwr-en", .variable = "pwr_en", },
		{ .env = "scmi-gate-en", .variable = "gate_en", },
		{ .env = "noc-debug-en", .variable = "noc_dbg", },
	};

	for (i = 0; i < ARRAY_SIZE(scmi_variables); i++) {
		value = env_get(scmi_variables[i].env);
		if (NULL == value) {
			continue;
		}

                snprintf(scmi_command_buf, sizeof(scmi_command_buf),
			"hb_scmi_control set %s %s",
			scmi_variables[i].variable, value);

		printf("run command %s\n", scmi_command_buf);
		ret = run_command(scmi_command_buf, 0x0);
		if (ret) {
			printf("run command %s failed with status %d\n",
				scmi_command_buf, ret);
		}
	}
}


int last_stage_init(void)
{
	scmi_debug_control();
	chip_last_stage_init();
	board_env_setup();
#ifndef CONFIG_TARGET_VIRT
	auto_fastboot();
#endif
	eval_memdump();
	fixup_addr_env();
	hb_gpt_extend();

	return 0;
}
#endif

int dram_init(void)
{
	if (fdtdec_setup_mem_size_base() != 0)
		return -EINVAL;
	hb_dram_init();

	return 0;
}

int dram_init_banksize(void)
{
#ifdef UBOOT_DDR_8GB_VERSION
	gd->bd->bi_dram[0].start = 0x80000000;
	gd->bd->bi_dram[0].size = SZ_2G;
	gd->bd->bi_dram[1].start = 0x400000000;
	gd->bd->bi_dram[1].size = SZ_4G * 2;
	gd->bd->bi_dram[2].start = 0x800000000;
	gd->bd->bi_dram[2].size = SZ_4G * 2;
	gd->bd->bi_dram[3].start = 0xc00000000;
	gd->bd->bi_dram[3].size = SZ_4G + SZ_2G;

#else
	fdtdec_setup_memory_banksize();

	hb_dram_init_banksize();
#endif
	return 0;
}

enum env_location env_get_location(enum env_operation op, int prio)
{
	int32_t boot_block_device;
	enum env_location hb_env_location = ENVL_UNKNOWN;

	if (prio >= 1)
		return ENVL_UNKNOWN;

	boot_block_device = hb_get_kernel_in_device();
	switch(boot_block_device) {
		case 0 :
		case 3 :
			hb_env_location = ENVL_SCSI;
			break;
		case 1 :
			hb_env_location = ENVL_MMC;
			break;
		default :
			hb_env_location = ENVL_MMC;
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
	uint32_t reason;
	uint64_t timestamp;
	uint8_t reason_name[16];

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

	hb_reboot_reason_get(&reason, &timestamp, reason_name);
	serial_no = env_get("serial#");
	snprintf(boot_args, sizeof(boot_args),
		"console=%s "
		"systemd.show-status=auto "
		"loglevel=%ld hobot.kernel_in=%s "
		"hobotboot.socname=%s board.hwname=%s board.ver=%s "
		"board.pcie_mode=%s "
		"hobotboot.reason=%s "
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
		reason_name,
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
	if (strcmp(name, btype_select_node.fdt_feat) == 0)
		return 0;

	return -1;
}
#endif

static void do_board_detect(void)
{
	int32_t i;
	uint32_t btype_lsb, btype_msb;
	void *bdinfo_addr = (void *)(((uint64_t)config_dtb_addr - 0xb000000) & 0xFFE00000);
	struct sci_boot_flags *hb_sci_boot = (struct sci_boot_flags *)bdinfo_addr;

	btype_lsb = hb_sci_boot->boardid_adc_ch0;
	btype_msb = hb_sci_boot->boardid_adc_ch1;

	for(i = 0; i < (sizeof(hb_j6x_btype_list) / sizeof(struct hb_j6x_btype_node)); i++) {
		if ((btype_lsb == hb_j6x_btype_list[i].boardid_lsb) && (btype_msb == hb_j6x_btype_list[i].boardid_msb)) {
			btype_select_node = hb_j6x_btype_list[i];
			break;
		}
	}
}

#ifdef CONFIG_DTB_RESELECT
int embedded_dtb_select(void)
{
	do_board_detect();
	fdtdec_setup();

	return 0;
}
#endif

int board_early_init_r(void)
{
	/* config as 128 block and 128 entry */
	blkcache_configure(128, 128);

	return 0;
}

#ifdef CONFIG_HB_SEC_ENHANCE
#ifdef __QNX__
static uint32_t uboot_code_fw0_region_idx = HB_FIREWALL_REGION_COUNT;
static uint32_t uboot_code_fw1_region_idx = HB_FIREWALL_REGION_COUNT;
static uint32_t uboot_code_fw2_region_idx = HB_FIREWALL_REGION_COUNT;

int hb_uboot_early_prepare_boot(void)
{
	hb_protect_code_region_by_fw(DDR0_FW, UBOOT_CODE_BASE, UBOOT_CODE_SIZE, &uboot_code_fw0_region_idx, 1);
	hb_protect_code_region_by_fw(DDR1_FW, UBOOT_CODE_BASE, UBOOT_CODE_SIZE, &uboot_code_fw1_region_idx, 1);
	hb_protect_code_region_by_fw(DDR2_FW, UBOOT_CODE_BASE, UBOOT_CODE_SIZE, &uboot_code_fw2_region_idx, 1);
	return 0;
}

int hb_board_prep_os(void)
{
	hb_protect_code_region_by_fw(DDR0_FW, UBOOT_CODE_BASE, UBOOT_CODE_SIZE, &uboot_code_fw0_region_idx, 0);
	hb_protect_code_region_by_fw(DDR1_FW, UBOOT_CODE_BASE, UBOOT_CODE_SIZE, &uboot_code_fw1_region_idx, 0);
	hb_protect_code_region_by_fw(DDR2_FW, UBOOT_CODE_BASE, UBOOT_CODE_SIZE, &uboot_code_fw2_region_idx, 0);
	return 0;
}


void board_prep_linux(bootm_headers_t *images)
{
	hb_board_prep_os();
}
#endif
#endif
