/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file mbox_common.c
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#include "mbox_os.h"
#include "mbox_common.h"

#define IPCMxSOURCE(x, m)	(x + (m) * 0x40)/**< mbox source register*/
#define IPCMxDSET(x, m)		(x + ((m) * 0x40) + 0x004)/**< mbox destination set register*/
#define IPCMxDCLEAR(x, m)	(x + ((m) * 0x40) + 0x008)/**< mbox destination clear register*/
#define IPCMxDSTATUS(x, m)	(x + ((m) * 0x40) + 0x00C)/**< mbox destination status register*/
#define IPCMxMODE(x, m)		(x + ((m) * 0x40) + 0x010)/**< mbox mode register*/
#define IPCMxMSET(x, m)		(x + ((m) * 0x40) + 0x014)/**< mbox mask set register*/
#define IPCMxMCLEAR(x, m)	(x + ((m) * 0x40) + 0x018)/**< mbox mask clear register*/
#define IPCMxMSTATUS(x, m)	(x + ((m) * 0x40) + 0x01C)/**< mbox mask status register*/
#define IPCMxSEND(x, m)		(x + ((m) * 0x40) + 0x020)/**< mbox send register*/
#define IPCMxDR(x, m, dr)	(x + ((m) * 0x40) + ((dr) * 4) + 0x024)/**< mbox data register*/
#define IPCMMIS(x, irq)		(x + ((irq) * 8) + 0x800)/**< mbox mask interrupt status registr*/
#define IPCMRIS(x, irq)		(x + ((irq) * 8) + 0x804)/**< mbox raw interrupt status registr*/

uint32_t com_get_src(uint8_t *base, uint8_t mbox_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxSOURCE(base, mbox_id);

	return os_read_register(addr);
}

int32_t com_set_src(uint8_t *base, uint8_t mbox_id, uint8_t src_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxSOURCE(base, mbox_id);

	if (os_read_register(addr) != 0U) {
		mbox_err("src access denied\n");

		return -EACCES;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	(void)os_write_register(addr, BIT(src_id));

	return 0;
}

int32_t com_clear_src(uint8_t *base, uint8_t mbox_id, uint8_t src_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxSOURCE(base, mbox_id);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	if (os_read_register(addr) != (uint32_t)BIT(src_id)) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		mbox_dbg("access denied\n");

		return -EACCES;
	}

	(void)os_write_register(addr, 0);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t com_get_dst(uint8_t *base, uint8_t mbox_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxDSTATUS(base, mbox_id);

	return os_read_register(addr);
}

void com_set_dst(uint8_t *base, uint8_t mbox_id, uint8_t dst_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxDSET(base, mbox_id);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint32_t val = (com_get_dst(base, mbox_id)) | (uint32_t)(BIT(dst_id));

	(void)os_write_register(addr, val);
}

#if 0//reserved
void com_clear_dst(uint8_t *base, uint8_t mbox_id, uint8_t dst_id)
{
	uint8_t *addr = IPCMxDCLEAR(base, mbox_id);
	uint32_t val = (com_get_dst(base, mbox_id)) & (BIT(dst_id));
	(void)os_write_register(addr, val);
}
#endif
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t com_get_irq_cfgstatus(uint8_t *base, uint8_t mbox_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxMSTATUS(base, mbox_id);

	return os_read_register(addr);
}

void com_enable_irq(uint8_t *base, uint8_t mbox_id, uint8_t int_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxMSET(base, mbox_id);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint32_t val = (com_get_irq_cfgstatus(base, mbox_id)) | (BIT(int_id));

	(void)os_write_register(addr, val);
}

void com_disable_irq(uint8_t *base, uint8_t mbox_id, uint8_t int_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxMCLEAR(base, mbox_id);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint32_t val = (com_get_irq_cfgstatus(base, mbox_id)) & (BIT(int_id));

	(void)os_write_register(addr, val);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t com_get_mode(uint8_t *base, uint8_t mbox_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxMODE(base, mbox_id);

	return os_read_register(addr);
}

void com_set_mode(uint8_t *base, uint8_t mbox_id, uint32_t mode)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxMODE(base, mbox_id);
	uint32_t val = os_read_register(addr) | mode;

	(void)os_write_register(addr, val);
}

uint32_t com_get_sendreg(uint8_t *base, uint8_t mbox_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxSEND(base, mbox_id);

	return os_read_register(addr);
}

void com_clear_sendreg(uint8_t *base, uint8_t mbox_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxSEND(base, mbox_id);

	(void)os_write_register(addr, (uint32_t)0);
}

void com_tx_notify(uint8_t *base, uint8_t mbox_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxSEND(base, mbox_id);

	(void)os_write_register(addr, (uint32_t)SEND_NOTIFY);
}

void com_ack_notify(uint8_t *base, uint8_t mbox_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxSEND(base, mbox_id);

	(void)os_write_register(addr, (uint32_t)ACK_NOTIFY);
}

uint32_t com_get_ipcmmis(uint8_t *base, uint8_t int_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMMIS(base, int_id);

	return os_read_register(addr);
}

uint32_t com_get_ipcmris(uint8_t *base, uint8_t int_id)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMRIS(base, int_id);

	return os_read_register(addr);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t com_get_mboxdata(uint8_t *base, uint8_t mbox_id, uint8_t dr)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	uint8_t *addr = IPCMxDR(base, mbox_id, dr);

	return os_read_register(addr);
}

uint8_t *com_get_mboxdata_addr(uint8_t *base, uint8_t mbox_id, uint8_t dr)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	return IPCMxDR(base, mbox_id, dr);
}
