#include "stdint.h"
#include "stddef.h"
#include "optee_log.h"
#include <mm/core_memprot.h>
#include <string.h>

#define TEE_LOG_TAG	(0x4f505445U) //OPTE

#define LOG_MODIFY_TIMEOUT 100

#define LOG_HANDLE_SIZE sizeof(struct hobot_opee_log_handle)

#define MAX_UINT32 (0xffffffff)

static struct hobot_opee_log_handle *g_log_handle[2] = {NULL, NULL};		/*0 current log; 1 past log*/
static uint32_t log_buf_len = 0;

TEE_Result hobot_log_handle_get_wprp_check(struct hobot_opee_log_handle *log_handle,
	uint32_t *rp, uint32_t *wp, uint32_t buf_len)
{
	if (log_handle == NULL || log_handle->tag != TEE_LOG_TAG) {
		return TEE_ERROR_CORRUPT_OBJECT;
	}

	*rp = log_handle->rp;
	*wp = log_handle->wp;

	if (*rp >= buf_len || *wp >= buf_len) {
		return TEE_ERROR_CORRUPT_OBJECT;
	}

	return TEE_SUCCESS;
}

static void hobot_writeb(unsigned long addr, char c)
{
	uint32_t off = ((uint32_t)addr % 4U);
	uint32_t val = 0;
	unsigned long addr_align = (addr & (~0x3U));

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	val = *(volatile uint32_t *)addr_align;

	val = (uint32_t)((val & ~(0xffUL << (off * 8U))) | (((uint32_t)c) << (off * 8U)));

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*(volatile uint32_t *)addr_align = val;

	return;
}

static int32_t hobot_log_write(char c)
{
	uint32_t wp = 0, rp = 0;

	if (hobot_log_handle_get_wprp_check(g_log_handle[0], &rp, &wp, log_buf_len)) {
		return -1;
	}

        if (wp == rp) { ///< log buf is full
		return 1;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	hobot_writeb((unsigned long)&g_log_handle[0]->log_buf[wp], c);

	wp++;
	if (wp >= log_buf_len) {
		wp = 0;
	}
	g_log_handle[0]->wp = wp;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
void plat_trace_ext_puts(const char *str)
{
	const char *p;

	for (p = str; *p; p++)
		hobot_log_write(*p);
}

static uint32_t optee_log_inited_check(struct hobot_opee_log_handle *log_handle) {
	if (log_handle->tag != TEE_LOG_TAG ||
	    log_handle->wp >= log_buf_len ||
	    log_handle->rp >= log_buf_len) {
		return 0;
	}
	return 1;
}

static TEE_Result optee_log_init_log_handle(struct hobot_opee_log_handle *log_handle) {
	log_handle->tag = TEE_LOG_TAG;
	log_handle->wp = 1;
	log_handle->rp = 0;
	log_handle->index = 0;
	memset(log_handle->reserved, 0, 4 * 4);
	return TEE_SUCCESS;
}

static void optee_log_init_g_log_handle(struct hobot_opee_log_handle *handle_current, struct hobot_opee_log_handle *handle_past)
{
	g_log_handle[0] = handle_current;
	g_log_handle[1] = handle_past;
}

TEE_Result optee_log_init(paddr_t log_pa, size_t log_len)
{
	struct hobot_opee_log_handle *log_handle[2];
	size_t len = log_len / 2U;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	log_handle[0] = phys_to_virt_io(log_pa, len);
	if (log_handle[0] == NULL) {
		EMSG("log_handle[0] get fail %lx log_len %lx", log_pa, log_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	log_handle[1] = phys_to_virt_io(log_pa + len, len);
	if (log_handle[1] == NULL) {
		EMSG("log_handle[1] get fail %lx log_len %lx", log_pa, log_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	log_buf_len = (uint32_t)(len - sizeof(struct hobot_opee_log_handle));

	if (optee_log_inited_check(log_handle[0])) {
		if (optee_log_inited_check(log_handle[1])) {
			if (log_handle[0]->index > log_handle[1]->index) {
				optee_log_init_g_log_handle(log_handle[1], log_handle[0]);
			} else {
				optee_log_init_g_log_handle(log_handle[0], log_handle[1]);
			}
		} else {
			optee_log_init_g_log_handle(log_handle[1], log_handle[0]);
		}
	} else {
		if (optee_log_inited_check(log_handle[1]) == 0U) {
			optee_log_init_log_handle(log_handle[1]);
		}
		optee_log_init_g_log_handle(log_handle[0], log_handle[1]);
	}

	if (g_log_handle[1]->index == MAX_UINT32)
		g_log_handle[1]->index = 0;
	optee_log_init_log_handle(g_log_handle[0]);
	g_log_handle[0]->index = g_log_handle[1]->index + 1U;

	return TEE_SUCCESS;
}

struct hobot_opee_log_handle *opteelog_get_currenthandle(void)
{
	return g_log_handle[0];
}

struct hobot_opee_log_handle *opteelog_get_pasthandle(void)
{
	return g_log_handle[1];
}

uint32_t opteelog_getlen(void)
{
	return log_buf_len;
}
