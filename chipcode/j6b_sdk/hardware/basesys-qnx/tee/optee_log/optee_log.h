/*
 * optee_log.h
 *
 *	Copyright (C) 2022 horizon.
 *  Created on: Apr 20, 2022
 *      Author: root
 */

#ifndef SRC_HARDWARE_OPTEE_OPTEE_LOG_OPTEE_LOG_H_
#define SRC_HARDWARE_OPTEE_OPTEE_LOG_OPTEE_LOG_H_

#include <sys/types.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <hw/inout.h>

#define PAGE_SIZE               getpagesize() /*(_AC(1,UL) << PAGE_SHIFT)*/
/**
 * roundup - round up to the next specified multiple
 * @x: the value to up
 * @y: multiple to round up to
 *
 * Rounds @x up to next multiple of @y. If @y will always be a power
 * of 2, consider using the faster round_up().
 */
#define roundup(x, y) (					\
{							\
	typeof(y) __y = y;				\
	(((x) + (__y - 1)) / __y) * __y;		\
}							\
)
/**
 * rounddown - round down to next specified multiple
 * @x: the value to round
 * @y: multiple to round down to
 *
 * Rounds @x down to next multiple of @y. If @y will always be a power
 * of 2, consider using the faster round_down().
 */
#define rounddown(x, y) (				\
{							\
	typeof(x) __x = (x);				\
	__x - (__x % (y));				\
}							\
)
typedef uint64_t phys_addr_t;

static void __write_once_size(volatile void *p, void *res, int size)
{
	switch (size) {
	case 1: *(volatile uint8_t *)p = *(uint8_t*)res; break;
	case 2: *(volatile uint16_t *)p = *(uint16_t *)res; break;
	case 4: *(volatile uint32_t *)p = *(uint32_t *)res; break;
	case 8: *(volatile uint64_t *)p = *(uint64_t *)res; break;
	default:
		mem_barrier();
		memcpy((void *)p, (const void *)res, size);
		mem_barrier();
	}
}


#define WRITE_ONCE(x, val)				\
({							\
	union { typeof(x) __val; char __c[1]; } __u =	\
		{ .__val = (val) }; 			\
	__write_once_size(&(x), __u.__c, sizeof(x));	\
	__u.__val;					\
})


#define READ_ONCE(var) (*((volatile typeof(var) *)(&(var))))

/**
 * struct arm_smccc_res - Result from SMC/HVC call
 * @a0-a3 result values from registers 0 to 3
 */
struct arm_smccc_res {
    unsigned long a0;
    unsigned long a1;
    unsigned long a2;
    unsigned long a3;
};

/**
 * struct arm_smccc_quirk - Contains quirk information
 * @id: quirk identification
 * @state: quirk specific information
 * @a6: Qualcomm quirk entry for returning post-smc call contents of a6
 */
struct arm_smccc_quirk {
    int id;
    union {
        unsigned long a6;
    } state;
};

/**
 * __arm_smccc_smc() - make SMC calls
 * @a0-a7: arguments passed in registers 0 to 7
 * @res: result values from registers 0 to 3
 * @quirk: points to an arm_smccc_quirk, or NULL when no quirks are required.
 *
 * This function is used to make SMC calls following SMC Calling Convention.
 * The content of the supplied param are copied to registers 0 to 7 prior
 * to the SMC instruction. The return values are updated with the content
 * from register 0 to 3 on return from the SMC instruction.  An optional
 * quirk structure provides vendor specific behavior.
 */
void __arm_smccc_smc(unsigned long a0, unsigned long a1,
            unsigned long a2, unsigned long a3, unsigned long a4,
            unsigned long a5, unsigned long a6, unsigned long a7,
            struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);
#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)
#define HB_SIP_LOG_CONFIG 0x8200000a
#define HB_SIP_LOG_DEBUG  0x8200000b
#define HB_SIP_LOG_SYNC_TIME 0x8200000d
#define LOG_BUF_ACCESS      0

struct optee_smc_get_log_config_result {
	unsigned long status;
	unsigned long start;
	unsigned long size;
	unsigned long bl31_log_sync;
};

struct hobot_log_handle {
	uint32_t rp;
	uint32_t wp;
	uint32_t used_rp;  ///< used for proc log
	uint32_t reserved;
	char log_buf[0];
} __attribute__((aligned(4)));;


#endif // SRC_HARDWARE_OPTEE_OPTEE_LOG_OPTEE_LOG_H_
