// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2000-2003
 * Wolfgang Denk, DENX Software Engineering, wd@denx.de.
 */

/*
 * Misc boot support
 */
#include <common.h>
#include <command.h>
#include <net.h>
#ifdef CONFIG_HOBOT_J6
#include <linux/arm-smccc.h>
#endif
#ifdef CONFIG_HB_SEC_ENHANCE
#include <hb_sec_boot.h>
#endif

#ifdef CONFIG_BOOTSTAGE_REPORT
#include <bootstage.h>
#endif

#ifdef CONFIG_CMD_GO

#ifdef CONFIG_HOBOT_J6
extern void board_bootargs_setup(void);
#endif

/* Allow ports to override the default behavior */
__attribute__((weak))
unsigned long do_go_exec(ulong (*entry)(int, char * const []), int argc,
				 char *const argv[])
{
	return entry (argc, argv);
}

static int do_go(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	ulong	addr, rc;
	int     rcode = 0;

	if (argc < 2)
		return CMD_RET_USAGE;

	addr = hextoul(argv[1], NULL);

	printf ("## Starting application at 0x%08lX ...\n", addr);

	/*
	 * pass address parameter as argv[0] (aka command name),
	 * and all remaining args
	 */
	rc = do_go_exec ((void *)addr, argc - 1, argv + 1);
	if (rc != 0) rcode = 1;

	printf ("## Application terminated, rc = 0x%lX\n", rc);
	return rcode;
}

int do_go_hbqnx(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	ulong	addr, rc;
	int     rcode = 0;
	char *fdt_addr = NULL;
	char buffer[128];
	int ret;

	if (argc < 2)
		return CMD_RET_USAGE;

	board_bootargs_setup();

	addr = hextoul(argv[1], NULL);

	fdt_addr = env_get("fdt_addr_r");
	snprintf(buffer, sizeof(buffer), "fdt addr %s", fdt_addr);
	ret = run_command(buffer, 0);
	if (ret) {
		printf("execute %s failed\n", buffer);
		return -1;
	}
	snprintf(buffer, sizeof(buffer), "fdt resize 0x10000");
	ret = run_command(buffer, 0);
	if (ret) {
		printf("execute %s failed\n", buffer);
		return -1;
	}
	snprintf(buffer, sizeof(buffer), "fdt boardsetup");
	ret = run_command(buffer, 0);
	if (ret) {
		printf("execute %s failed\n", buffer);
		return -1;
	}
	/*
	 * pass address parameter as argv[0] (aka command name),
	 * and all remaining args
	 */
	bootstage_mark_name(BOOTSTAGE_ID_BOOTM_HANDOFF, "start_qnx");
#ifdef CONFIG_BOOTSTAGE_REPORT
	bootstage_report();
#endif
#ifdef CONFIG_HB_SEC_ENHANCE
	hb_board_prep_os();
#endif
	printf ("\n## Starting QNX at 0x%08lX ...\n", addr);
	rc = do_go_exec ((void *)addr, argc - 1, argv + 1);
	if (rc != 0) rcode = 1;

	printf ("## Application terminated, rc = 0x%lX\n", rc);
	return rcode;
}

/* -------------------------------------------------------------------- */

U_BOOT_CMD(
	go, CONFIG_SYS_MAXARGS, 1,	do_go,
	"start application at address 'addr'",
	"addr [arg ...]\n    - start application at address 'addr'\n"
	"      passing 'arg' as arguments"
);

#endif

#ifdef CONFIG_HOBOT_J6
static int hb_clear_boot_count(void)
{
	unsigned long aon_boot_cnt;
	struct arm_smccc_res res;

	arm_smccc_smc(0x82000009, 0, 0x23200024, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("read aon bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}
	aon_boot_cnt = res.a1;

	debug("read aon cnt = %ld\n", aon_boot_cnt);

	arm_smccc_smc(0x82000009, 1, 0x23200024, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("write aon bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}

	arm_smccc_smc(0x82000009, 0, 0x23200024, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("read aon bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}
	aon_boot_cnt = res.a1;

	printf("read aon boot cnt = %ld\n", aon_boot_cnt);

	return 0;
}

static int do_reset_cmd(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	printf("try to clear boot count...\n");
	(void)hb_clear_boot_count();
	return do_reset(cmdtp, flag, argc, argv);
}
#endif

U_BOOT_CMD(
	reset, 2, 0,	do_reset_cmd,
	"Perform RESET of the CPU",
	"- cold boot without level specifier\n"
	"reset -w - warm reset if implemented"
);

#ifdef CONFIG_CMD_POWEROFF
U_BOOT_CMD(
	poweroff, 1, 0,	do_poweroff,
	"Perform POWEROFF of the device",
	""
);
#endif
