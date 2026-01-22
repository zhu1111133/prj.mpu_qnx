// SPDX-License-Identifier: GPL-2.0+
/*
 * Qnx Boot Firmware
 *
 * Copyright (c) 2025 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <asm/global_data.h>
#include <command.h>
#include <env.h>
#include <fdt_support.h>
#include <hobot/hb_boot.h>
#include <hb_info.h>
#ifdef CONFIG_BOOTSTAGE_REPORT
#include <bootstage.h>
#endif
#ifdef CONFIG_HB_SEC_ENHANCE
#include <hb_sec_boot.h>
#endif

DECLARE_GLOBAL_DATA_PTR;

extern void board_bootargs_setup(void);

unsigned long do_bootqnx(ulong (*entry)(int, char * const []), int argc, char *const argv[])
{
	return entry(argc, argv);
}

static int setup_qnxbootargs_info(void *blob)
{
	char *cmdline;
	int ret;
	int nodeoff;

	cmdline = env_get("bootargs");
	nodeoff = fdt_path_offset(blob, "/soc");
	if (nodeoff < 0) {
		pr_err("cannot find /soc\n");
		return -1;
	}
	nodeoff = fdt_add_subnode(blob, nodeoff, "bootargs");
	if (nodeoff < 0) {
		pr_err("cannot create subnode\n");
		return -1;
	}

	ret = fdt_setprop_string(blob, nodeoff, "cmdline", cmdline);
	if (nodeoff < 0) {
		pr_err("cannot setprop qnx cmdline\n");
		return -1;
	}

	return ret;
}

static int hb_qtd_add_args(void)
{
	int ret = 0;
	char *qtd_enable;
	char boot_args[2048] = { 0 };
	char *cmdline = env_get("bootargs");

#ifdef QTD_ENABLE
	if (hb_check_secure_flags())
		qtd_enable = "yes";
	else
		qtd_enable = "no";
#else
	qtd_enable = "no";
#endif

	snprintf(boot_args, sizeof(boot_args), " %s qtd_enable=%s", cmdline ? cmdline : "", qtd_enable);

	ret = env_set("bootargs", boot_args);
	if (ret) {
		pr_err("%s setup bootargs environment failed, ret:%d\n",
		       __func__, ret);
	}

	return ret;
}

int hb_do_bootqnx()
{
	ulong	addr, rc;
	int     rcode = 0;
	int fdt_ret;
	int argc = 3;
	void *blob;
	char *go_hbqnx_argv[] = { "go", NULL, NULL, NULL, NULL};


	go_hbqnx_argv[1] = env_get("qnx_addr_r");
	go_hbqnx_argv[2] = env_get("qnx_fdt_addr_r");

	addr = hextoul(go_hbqnx_argv[1], NULL);
	blob = (void *)hextoul(go_hbqnx_argv[2], NULL);

	fdt_shrink_to_minimum(blob, 32768);
	board_bootargs_setup();
	hb_qtd_add_args();

	fdt_ret = ft_board_setup(blob, gd->bd);
	if (fdt_ret) {
		printf("ERROR: board-specific fdt fixup failed: %s\n", fdt_strerror(fdt_ret));
		return fdt_ret;
	}

	fdt_ret = setup_qnxbootargs_info(blob);
	if (fdt_ret) {
		printf("ERROR: setup qnxbootargs info failed: %s\n", fdt_strerror(fdt_ret));
		return fdt_ret;
	}

	bootstage_mark_name(BOOTSTAGE_ID_BOOTM_HANDOFF, "start_qnx");
#ifdef CONFIG_BOOTSTAGE_REPORT
	/* bootstage_report(); */
#endif

#ifdef CONFIG_HB_SEC_ENHANCE
	hb_board_prep_os();
#endif
	printf ("## Starting QNX at 0x%08lX ...\n", addr);

	/*
	 * pass address parameter as argv[0] (aka command name),
	 * and all remaining args
	 */
	rc = do_bootqnx ((void *)addr, argc - 1, go_hbqnx_argv + 1);
	if (rc != 0) rcode = 1;

	printf ("## Application terminated, rc = 0x%lX\n", rc);
	return rcode;
}
