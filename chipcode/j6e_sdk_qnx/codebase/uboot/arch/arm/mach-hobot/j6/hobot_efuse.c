/*
 * tee_efuse.c<uboot> --- Description
 *
 * Copyright (C) 2023, all rights reserved.
 *
 * THE SOFTWARE.
 */

#include <config.h>
#include <common.h>
#include <tee.h>
#include <hobot_efuse.h>
#include <dm/ofnode.h>
#include <dm.h>
#include <linux/arm-smccc.h>
#include <asm/gpio.h>
//#include <asm/arch-j5/regs/efuse_autosense_reg_bit_define.h>

static int32_t do_hb_autosense_read(struct udevice *tee, uint32_t session,
		uint32_t bank, uint32_t *value)
{
	struct tee_param efuse_param = {0};
	struct tee_invoke_arg efuse_arg;

	efuse_param.attr = TEE_PARAM_ATTR_TYPE_VALUE_INOUT;
	efuse_param.u.value.a = bank;

	memset(&efuse_arg, 0, sizeof(efuse_arg));
	efuse_arg.func = TA_AUTOSENSE_CMD_READ;
	efuse_arg.session = session;

	if (tee_invoke_func(tee, &efuse_arg, 1, &efuse_param)) {
		pr_err("%s: tee_invoke_func failed\n", __func__);
		return -1;
	}

	if (efuse_arg.ret != TEE_SUCCESS) {
		pr_err("%s: efuse_arg.ret error\n", __func__);
		return -1;
	}

	*value = efuse_param.u.value.a;

	return 0;
}

static int32_t hb_efuse_init(struct udevice **tee, uint32_t *session)
{
	const struct tee_optee_ta_uuid efuse_uuid = HB_AUTOSENSE_UUID;
	struct tee_open_session_arg open_efuse_arg;
	int ret;

	/* open session */
	*tee = tee_find_device(NULL, NULL, NULL, NULL);
	if (!*tee) {
		pr_err("%s: tee_find_device failed\n", __func__);
		return -1;
	}

	memset(&open_efuse_arg, 0, sizeof(open_efuse_arg));
	tee_optee_ta_uuid_to_octets(open_efuse_arg.uuid, &efuse_uuid);
	ret = tee_open_session(*tee, &open_efuse_arg, 0, NULL);
	if (ret != TEE_SUCCESS) {
		pr_err("%s: tee_open_session failed\n", __func__);
		return -1;
	}
	*session = open_efuse_arg.session;
	return 0;
}

static int32_t hb_efuse_deinit(struct udevice *tee, uint32_t session)
{
	/* close session */
	tee_close_session(tee, session);
	return 0;
}

int32_t hb_autosense_read(uint32_t bank, uint32_t *value)
{
	struct udevice *tee = NULL;
	int32_t ret = 0;
	uint32_t session = 0;

	ret = hb_efuse_init(&tee, &session);
	if (ret) {
		printf("init optee device failed\n");
		return ret;
	}
	ret = do_hb_autosense_read(tee, session, bank, value);
	if (ret) {
		printf("read autosense efuse failed\n");
		hb_efuse_deinit(tee, session);
		return ret;
	}
	hb_efuse_deinit(tee, session);
	return 0;
}