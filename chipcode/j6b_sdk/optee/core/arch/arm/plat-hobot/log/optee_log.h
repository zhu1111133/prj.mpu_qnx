#ifndef __OPTEE_LOG_H__
#define __OPTEE_LOG_H__
#include <mm/core_memprot.h>

struct hobot_opee_log_handle {
	volatile uint32_t tag;
	volatile uint32_t rp;
	volatile uint32_t wp;
        volatile uint32_t index;
	uint32_t reserved[4];
	char log_buf[0];
} __attribute__((aligned(4)));

TEE_Result hobot_log_handle_get_wprp_check(struct hobot_opee_log_handle *log_handle,
	uint32_t *rp, uint32_t *wp, uint32_t buf_len);
TEE_Result optee_log_init(paddr_t log_pa, size_t log_len);
struct hobot_opee_log_handle *opteelog_get_currenthandle(void);
struct hobot_opee_log_handle *opteelog_get_pasthandle(void);
uint32_t opteelog_getlen(void);

#endif //__OPTEE_LOG_H__