#include <stdio.h>
#include <stdlib.h>
#include <tee_types.h>
#include <errno.h>
#include <linux/align.h>
#include <linux/genalloc.h>


#include <stdint.h>
#include <string.h>
#include <fcntl.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/mman.h>
#include <hw/inout.h>


#include "optee_private.h"
#include <tee_drv.h>
#include "tee_private.h"
#include <asm/arm-smccc.h>
#include <sys/procmgr.h>
#include "tee_shm_pool.h"
#include "optee_smc.h"
#include "optee_rpc_cmd.h"
#include <linux/idr.h>
#include <optee_com.h>
#include "of_fdt.h"

#define OPTEE_MIN_STATIC_POOL_ALIGN    9 /* 512 bytes aligned */
#define TEE_NUM_DEVICES 32
#define OPTEE_SHM_NUM_PRIV_PAGES	128
//Todo, Use define in src/hardware/startup/lib/public/aarch64/hobot_j5.h
#define OPTEE_SHM_START_ADDR 0x80470000
#define OPTEE_SHM_SIZE 0x4f8000
//#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define OPTEE_SHM_ADDR	"/memory/below4G/ram/mcu_ddr_region/optee_shm"
#else
#define OPTEE_SHM_ADDR	"/memory/below4G/ram/optee_region/optee_shm"
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static DECLARE_BITMAP(dev_mask, TEE_NUM_DEVICES);
static osal_spinlock_t driver_lock;

static int optee_smc_do_call_with_arg(struct tee_context *ctx,
				      struct tee_shm *shm, u_int offs);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct optee_r *optee_g;
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct optee_r * get_optee_env()
{
	return optee_g;
}

/*
 * 1. Convert between struct tee_param and struct optee_msg_param
 *
 * optee_from_msg_param() and optee_to_msg_param() are the main
 * functions.
 */

static int from_msg_param_tmp_mem(struct tee_param *p, u32 attr,
				  const struct optee_msg_param *mp)
{
	struct tee_shm *shm;
	phys_addr_t pa;
	int rc;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	p->attr = (u64)(TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT +
		  attr - OPTEE_MSG_ATTR_TYPE_TMEM_INPUT);
	p->u.memref.size = mp->u.tmem.size;
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	shm = (struct tee_shm *)(unsigned long)mp->u.tmem.shm_ref;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!shm) {
		p->u.memref.shm_offs = 0;
		p->u.memref.shm = NULL;
		return 0;
	}

	rc = tee_shm_get_pa(shm, 0, &pa);
	if (rc)
		return rc;

	p->u.memref.shm_offs = mp->u.tmem.buf_ptr - pa;
	p->u.memref.shm = shm;

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void from_msg_param_reg_mem(struct tee_param *p, u32 attr,
				   const struct optee_msg_param *mp)
{
	struct tee_shm *shm;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	p->attr = (u64)(TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT +
		  attr - OPTEE_MSG_ATTR_TYPE_RMEM_INPUT);
	p->u.memref.size = mp->u.rmem.size;
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	shm = (struct tee_shm *)(unsigned long)mp->u.rmem.shm_ref;

    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (shm) {
		p->u.memref.shm_offs = mp->u.rmem.offs;
		p->u.memref.shm = shm;
	} else {
		p->u.memref.shm_offs = 0;
		p->u.memref.shm = NULL;
	}
}

/**
 * optee_from_msg_param() - convert from OPTEE_MSG parameters to
 *			    struct tee_param
 * @optee:	main service struct
 * @params:	subsystem internal parameter representation
 * @num_params:	number of elements in the parameter arrays
 * @msg_params:	OPTEE_MSG parameters
 * Returns 0 on success or <0 on failure
 */
static int optee_from_msg_param(struct optee_r *optee, struct tee_param *params,
				size_t num_params,
				const struct optee_msg_param *msg_params)
{
	int rc;
	size_t n;

	for (n = 0; n < num_params; n++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		struct tee_param *p = params + n;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		const struct optee_msg_param *mp = msg_params + n;
		u32 attr = (u32)(mp->attr & OPTEE_MSG_ATTR_TYPE_MASK);

		switch (attr) {
		case OPTEE_MSG_ATTR_TYPE_NONE:
			p->attr = TEE_IOCTL_PARAM_ATTR_TYPE_NONE;
			memset(&p->u, 0, sizeof(p->u));
			break;
		case OPTEE_MSG_ATTR_TYPE_VALUE_INPUT:
		case OPTEE_MSG_ATTR_TYPE_VALUE_OUTPUT:
		case OPTEE_MSG_ATTR_TYPE_VALUE_INOUT:
			optee_from_msg_param_value(p, attr, mp);
			break;
		case OPTEE_MSG_ATTR_TYPE_TMEM_INPUT:
		case OPTEE_MSG_ATTR_TYPE_TMEM_OUTPUT:
		case OPTEE_MSG_ATTR_TYPE_TMEM_INOUT:
			rc = from_msg_param_tmp_mem(p, attr, mp);
			if (rc)
				return rc;
			break;
		case OPTEE_MSG_ATTR_TYPE_RMEM_INPUT:
		case OPTEE_MSG_ATTR_TYPE_RMEM_OUTPUT:
		case OPTEE_MSG_ATTR_TYPE_RMEM_INOUT:
			from_msg_param_reg_mem(p, attr, mp);
			break;

		default:
			return -EINVAL;
		}
	}
	return 0;
}

static int to_msg_param_tmp_mem(struct optee_msg_param *mp,
				const struct tee_param *p)
{
	int rc;
	phys_addr_t pa;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	mp->attr = OPTEE_MSG_ATTR_TYPE_TMEM_INPUT + p->attr -
		   TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT;

    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	mp->u.tmem.shm_ref = (unsigned long)p->u.memref.shm;
	mp->u.tmem.size = p->u.memref.size;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!p->u.memref.shm) {
		mp->u.tmem.buf_ptr = 0;
		return 0;
	}

	rc = tee_shm_get_pa(p->u.memref.shm, p->u.memref.shm_offs, &pa);
	if (rc)
		return rc;

	mp->u.tmem.buf_ptr = pa;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	mp->attr |= OPTEE_MSG_ATTR_CACHE_PREDEFINED <<
		    OPTEE_MSG_ATTR_CACHE_SHIFT;

	return 0;
}

static int to_msg_param_reg_mem(struct optee_msg_param *mp,
				const struct tee_param *p)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	mp->attr = OPTEE_MSG_ATTR_TYPE_RMEM_INPUT + p->attr -
		   TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT;

    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	mp->u.rmem.shm_ref = (unsigned long)p->u.memref.shm;
	mp->u.rmem.size = p->u.memref.size;
	mp->u.rmem.offs = p->u.memref.shm_offs;
	return 0;
}


/**
 * optee_to_msg_param() - convert from struct tee_params to OPTEE_MSG parameters
 * @optee:	main service struct
 * @msg_params:	OPTEE_MSG parameters
 * @num_params:	number of elements in the parameter arrays
 * @params:	subsystem itnernal parameter representation
 * Returns 0 on success or <0 on failure
 */
static int optee_to_msg_param(struct optee_r *optee,
			      struct optee_msg_param *msg_params,
			      size_t num_params, const struct tee_param *params)
{
	int rc;
	size_t n;

	for (n = 0; n < num_params; n++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		const struct tee_param *p = params + n;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		struct optee_msg_param *mp = msg_params + n;

		switch (p->attr) {
		case TEE_IOCTL_PARAM_ATTR_TYPE_NONE:
			mp->attr = TEE_IOCTL_PARAM_ATTR_TYPE_NONE;
			memset(&mp->u, 0, sizeof(mp->u));
			break;
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_OUTPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INOUT:
			optee_to_msg_param_value(mp, p);
			break;
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_OUTPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INOUT:
			if (tee_shm_is_dynamic(p->u.memref.shm))
				rc = to_msg_param_reg_mem(mp, p);
			else
				rc = to_msg_param_tmp_mem(mp, p);
			if (rc)
				return rc;
			break;
		default:
			return -EINVAL;
		}
	}
	return 0;
}

/*
 * 2. Low level support functions to register shared memory in secure world
 *
 * Functions to enable/disable shared memory caching in secure world, that
 * is, lazy freeing of previously allocated shared memory. Freeing is
 * performed when a request has been compled.
 *
 * Functions to register and unregister shared memory both for normal
 * clients and for tee-supplicant.
 */

/**
 * optee_enable_shm_cache() - Enables caching of some shared memory allocation
 *                in OP-TEE
 * @optee:  main service struct
 */
static void optee_enable_shm_cache(struct optee_r *optee)
{
    struct optee_call_waiter w;

    /* struct optee_call_waiter w; */
    /* We need to retry until secure world isn't busy. */
    optee_cq_wait_init(&optee->call_queue, &w);
    while (true) {
        struct arm_smccc_res res;

        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        optee->smc.invoke_fn(OPTEE_SMC_ENABLE_SHM_CACHE,
                     0, 0, 0, 0, 0, 0, 0, &res);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (res.a0 == OPTEE_SMC_RETURN_OK)
            break;
        optee_cq_wait_for_completion(&optee->call_queue, &w);
    }
    optee_cq_wait_final(&optee->call_queue, &w);
}

/**
 * __optee_disable_shm_cache() - Disables caching of some shared memory
 *               allocation in OP-TEE
 * @optee:  main service struct
 * @is_mapped:  true if the cached shared memory addresses were mapped by this
 *      kernel, are safe to dereference, and should be freed
 */
static void __optee_disable_shm_cache(struct optee_r *optee, bool is_mapped)
{
    struct optee_call_waiter w;
    /* We need to retry until secure world isn't busy. */
    optee_cq_wait_init(&optee->call_queue, &w);
    while (true) {
        union {
            struct arm_smccc_res smccc;
            struct optee_smc_disable_shm_cache_result result;
        } res;

        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        optee->smc.invoke_fn(OPTEE_SMC_DISABLE_SHM_CACHE,
                     0, 0, 0, 0, 0, 0, 0, &res.smccc);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (res.result.status == OPTEE_SMC_RETURN_ENOTAVAIL)
            break; /* All shm's freed */
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (res.result.status == OPTEE_SMC_RETURN_OK) {
            struct tee_shm *shm;

            /*
             * Shared memory references that were not mapped by
             * this kernel must be ignored to prevent a crash.
             */
            if (!is_mapped)
                continue;

            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
            shm = reg_pair_to_ptr((u32)(res.result.shm_upper32),
                          (u32)(res.result.shm_lower32));
            tee_shm_free(shm);
        } else {
            osal_pr_info("[%s:%d]optee_disable_shm_cache waiting...", __func__, __LINE__);
            optee_cq_wait_for_completion(&optee->call_queue, &w);
        }
    }
    optee_cq_wait_final(&optee->call_queue, &w);
}

/**
 * optee_disable_unmapped_shm_cache() - Disables caching of shared memory
 *                  allocations in OP-TEE which are not
 *                  currently mapped
 * @optee:  main service struct
 */
static void optee_disable_unmapped_shm_cache(struct optee_r *optee)
{
    return __optee_disable_shm_cache(optee, false);
}

static void optee_get_version(struct tee_device *teedev,
                  struct tee_ioctl_version_data *vers)
{
    struct tee_ioctl_version_data v = {
        .impl_id = TEE_IMPL_ID_OPTEE,
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        .impl_caps = TEE_OPTEE_CAP_TZ,
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        .gen_caps = TEE_GEN_CAP_GP,
    };
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&teedev->dev);

    if (optee->smc.sec_caps & OPTEE_SMC_SEC_CAP_DYNAMIC_SHM)
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        v.gen_caps |= TEE_GEN_CAP_REG_MEM;
    if (optee->smc.sec_caps & OPTEE_SMC_SEC_CAP_MEMREF_NULL)
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        v.gen_caps |= TEE_GEN_CAP_MEMREF_NULL;
    *vers = v;
}

__attribute__((unused)) static void optee_bus_scan(struct work_struct *work)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    WARN_ON((int)optee_enumerate_devices(PTA_CMD_GET_DEVICES_SUPP));
}

static int optee_open(struct tee_context *ctx, bool cap_memref_null)
{
    struct optee_context_data *ctxdata;
    struct tee_device *teedev = ctx->teedev;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&teedev->dev);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ctxdata = osal_kzalloc(sizeof(*ctxdata), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (!ctxdata)
        return -ENOMEM;

    if (teedev == optee->supp_teedev) {
        bool busy = true;
        osal_mutex_lock(&optee->supp.mutex);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
        //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
        if (!optee->supp.ctx) {
            busy = false;
            optee->supp.ctx = ctx;
        }
        osal_mutex_unlock(&optee->supp.mutex);
        if (busy) {
            osal_kfree(ctxdata);
            return -EBUSY;
        }
#if 0
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
        if (!optee->scan_bus_done) {
            INIT_WORK(&optee->scan_bus_work, optee_bus_scan);
            /* optee->scan_bus_wq = create_workqueue("optee_bus_scan"); */
            optee->scan_bus_wq = alloc_workqueue("optee_bus_scan", 0 , 0);
            //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
            if (!optee->scan_bus_wq) {
                osal_kfree(ctxdata);
                return -ECHILD;
            }
            queue_work(optee->scan_bus_wq, &optee->scan_bus_work);
            optee->scan_bus_done = true;
        }
#endif
    }
    osal_mutex_init(&ctxdata->mutex);
    osal_list_head_init(&ctxdata->sess_list);

    ctx->cap_memref_null = cap_memref_null;
    ctx->data = ctxdata;
    return 0;
}

static int optee_smc_open(struct tee_context *ctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
    u32 sec_caps = optee->smc.sec_caps;

    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
    return optee_open(ctx, (bool)(sec_caps & OPTEE_SMC_SEC_CAP_MEMREF_NULL));
}

static void optee_release_helper(struct tee_context *ctx,
                 int (*close_session)(struct tee_context *ctx,
                              u32 session))
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct optee_context_data *ctxdata = ctx->data;
    struct optee_session *sess;
    struct optee_session *sess_tmp;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (!ctxdata)
        return;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    osal_list_for_each_entry_safe(sess, sess_tmp, &ctxdata->sess_list,
                 list_node) {
        osal_list_del(&sess->list_node);
        close_session(ctx, sess->session_id);
        osal_kfree(sess);
    }
    osal_kfree(ctxdata);
    ctx->data = NULL;
}

static void optee_release(struct tee_context *ctx)
{
    optee_release_helper(ctx, optee_close_session_helper);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void optee_release_supp(struct tee_context *ctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);

	optee_release_helper(ctx, optee_close_session_helper);
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (optee->scan_bus_wq) {
#if 0
        destroy_workqueue(optee->scan_bus_wq);
#endif
		optee->scan_bus_wq = NULL;
	}
	optee_supp_release(&optee->supp);
}

static int optee_shm_unregister_supp(struct tee_context *ctx, struct tee_shm *shm)
{
    /*
	 * We don't want to register supplicant memory in OP-TEE.
	 * Instead information about it will be passed in RPC code.
	 */
    return 0;
}

static int optee_shm_register_supp(struct tee_context *ctx, struct tee_shm *shm,
                    void *pages, u64 num_pages,
                    unsigned long start)
{
	return 0;
}

static int optee_shm_register(struct tee_context *ctx, struct tee_shm *shm,
                    void *pages, u64 num_pages,
                    unsigned long start)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
	struct optee_msg_arg *msg_arg;
	struct tee_shm *shm_arg;
	/* u64 *pages_list; */
	size_t sz;
	int rc;

	/* if (!num_pages)
	 *     return -EINVAL; */

	/* rc = optee_check_mem_type(start, num_pages);
	 * if (rc)
	 *     return rc; */

	/* pages_list = optee_allocate_pages_list(num_pages);
	 * if (!pages_list)
	 *     return -ENOMEM; */

	/*
	 * We're about to register shared memory we can't register shared
	 * memory for this request or there's a catch-22.
	 *
	 * So in this we'll have to do the good old temporary private
	 * allocation instead of using optee_get_msg_arg().
	 */
	sz = optee_msg_arg_size(optee->rpc_param_count);
	shm_arg = tee_shm_alloc_priv_buf(ctx, sz);
	if (IS_ERR(shm_arg)) {
		rc = (int)PTR_ERR(shm_arg);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg_arg = tee_shm_get_va(shm_arg, 0);
	if (IS_ERR(msg_arg)) {
		rc = (int)PTR_ERR(msg_arg);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	/* optee_fill_pages_list(pages_list, pages, num_pages,
	 *               tee_shm_get_page_offset(shm)); */

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	memset(msg_arg, 0, OPTEE_MSG_GET_ARG_SIZE(1));
	msg_arg->num_params = 1;
	msg_arg->cmd = OPTEE_MSG_CMD_REGISTER_SHM;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	msg_arg->params->attr = OPTEE_MSG_ATTR_TYPE_TMEM_OUTPUT |
				OPTEE_MSG_ATTR_NONCONTIG;
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	msg_arg->params->u.tmem.shm_ref = (unsigned long)shm;
	msg_arg->params->u.tmem.size = tee_shm_get_size(shm);
	/*
	 * In the least bits of msg_arg->params->u.tmem.buf_ptr we
	 * store buffer offset from 4k page, as described in OP-TEE ABI.
	 */
	/* msg_arg->params->u.tmem.buf_ptr = virt_to_phys(pages_list) | */
	  /* (tee_shm_get_page_offset(shm) & (OPTEE_MSG_NONCONTIG_PAGE_SIZE - 1)); */
	rc = mem_offset64(shm->kaddr, NOFD, 1, (off64_t *)&shm->paddr, NULL);
	if (rc != 0) {
		osal_pr_err("[%s:%d] Fail to do mem_offset64(%s).\n",
                __func__, __LINE__, strerror(rc));
		return -EFAULT;
	}
    msg_arg->params->u.tmem.buf_ptr = shm->paddr;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (optee->ops->do_call_with_arg(ctx, shm_arg, 0) ||
	    msg_arg->ret != TEEC_SUCCESS)
		rc = -EINVAL;

	tee_shm_free(shm_arg);
out:
	/* optee_free_pages_list(pages_list, num_pages); */
	return rc;
}

static int optee_shm_unregister(struct tee_context *ctx, struct tee_shm *shm)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
	struct optee_msg_arg *msg_arg;
	struct tee_shm *shm_arg;
	int rc = 0;
	size_t sz;

	/*
	 * We're about to unregister shared memory and we may not be able
	 * register shared memory for this request in case we're called
	 * from optee_shm_arg_cache_uninit().
	 *
	 * So in order to keep things simple in this function just as in
	 * optee_shm_register() we'll use temporary private allocation
	 * instead of using optee_get_msg_arg().
	 */
	sz = optee_msg_arg_size(optee->rpc_param_count);
	shm_arg = tee_shm_alloc_priv_buf(ctx, sz);
	if (IS_ERR(shm_arg))
		return (int)PTR_ERR(shm_arg);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	msg_arg = tee_shm_get_va(shm_arg, 0);
	if (IS_ERR(msg_arg)) {
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		rc = (int)PTR_ERR(msg_arg);
		goto out;
	}

	memset(msg_arg, 0, sz);
	msg_arg->num_params = 1;
	msg_arg->cmd = OPTEE_MSG_CMD_UNREGISTER_SHM;
	msg_arg->params[0].attr = OPTEE_MSG_ATTR_TYPE_RMEM_INPUT;
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	msg_arg->params[0].u.rmem.shm_ref = (unsigned long)shm;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (optee->ops->do_call_with_arg(ctx, shm_arg, 0) ||
	    msg_arg->ret != TEEC_SUCCESS)
		rc = -EINVAL;
out:
	tee_shm_free(shm_arg);
	return rc;

}

/* Simple wrapper functions to be able to use a function pointer */
//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
static void optee_smccc_smc(unsigned long a0, unsigned long a1,
			    unsigned long a2, unsigned long a3,
			    unsigned long a4, unsigned long a5,
			    unsigned long a6, unsigned long a7,
			    struct arm_smccc_res *res)
{
	int ret = 0;

	/* coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02 */
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_2);
	if(ret != EOK) {
		osal_pr_err("[%s:%d]ThreadCtl errno %d\n", __func__, __LINE__, errno);
		return;
	}

	arm_smccc_smc(a0, a1, a2, a3, a4, a5, a6, a7, res);

	/* coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02 */
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_NONE);
	if(ret != EOK) {
		osal_pr_err("[%s:%d]ThreadCtl errno %d\n", __func__, __LINE__, errno);
		return;
	}
}

//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
static void optee_smccc_hvc(unsigned long a0, unsigned long a1,
			    unsigned long a2, unsigned long a3,
			    unsigned long a4, unsigned long a5,
			    unsigned long a6, unsigned long a7,
			    struct arm_smccc_res *res)
{
	int ret = 0;

	/* coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02 */
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_2);
	if(ret != EOK) {
		osal_pr_err("[%s:%d]ThreadCtl errno %d\n", __func__, __LINE__, errno);
		return;
	}

	arm_smccc_hvc(a0, a1, a2, a3, a4, a5, a6, a7, res);

	/* coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02 */
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_NONE);
	if(ret != EOK) {
		osal_pr_err("[%s:%d]ThreadCtl errno %d\n", __func__, __LINE__, errno);
		return;
	}
}

static bool optee_msg_api_uid_is_optee_api(optee_invoke_fn *invoke_fn)
{
	struct arm_smccc_res res;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	invoke_fn(OPTEE_SMC_CALLS_UID, 0, 0, 0, 0, 0, 0, 0, &res);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.a0 == OPTEE_MSG_UID_0 && res.a1 == OPTEE_MSG_UID_1 &&
		res.a2 == OPTEE_MSG_UID_2 && res.a3 == OPTEE_MSG_UID_3)
		return true;
	return false;
}

static int enable_async_notif(optee_invoke_fn *invoke_fn)
{
    struct arm_smccc_res res;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    invoke_fn(OPTEE_SMC_ENABLE_ASYNC_NOTIF, 0, 0, 0, 0, 0, 0, 0, &res);

    if (res.a0)
        return -EINVAL;
    return 0;
}

static void optee_msg_get_os_revision(optee_invoke_fn *invoke_fn)
{
    union {
        struct arm_smccc_res smccc;
        struct optee_smc_call_get_os_revision_result result;
    } res = {
        .result = {
            .build_id = 0
        }
    };

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    invoke_fn(OPTEE_SMC_CALL_GET_OS_REVISION, 0, 0, 0, 0, 0, 0, 0,
          &res.smccc);

    if (res.result.build_id) {
        osal_pr_info("[%s:%d] revision %lu.%lu (%08lx)\n", __func__, __LINE__,
                res.result.major, res.result.minor, res.result.build_id);
    } else {
        osal_pr_info("[%s:%d] revision %lu.%lu\n",
                __func__, __LINE__, res.result.major, res.result.minor);
    }
}

static bool optee_msg_api_revision_is_compatible(optee_invoke_fn *invoke_fn)
{
	union {
		struct arm_smccc_res smccc;
		struct optee_smc_calls_revision_result result;
	} res;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	invoke_fn(OPTEE_SMC_CALLS_REVISION, 0, 0, 0, 0, 0, 0, 0, &res.smccc);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.result.major == OPTEE_MSG_REVISION_MAJOR &&
            (int)res.result.minor >= OPTEE_MSG_REVISION_MINOR)
		return true;

	return false;
}

static bool optee_msg_exchange_capabilities(optee_invoke_fn *invoke_fn,
                        u32 *sec_caps, u32 *max_notif_value,
                        unsigned int *rpc_param_count)
{
    union {
        struct arm_smccc_res smccc;
        struct optee_smc_exchange_capabilities_result result;
    } res;
    u32 a1 = 0;

    /*
     * TODO This isn't enough to tell if it's UP system (from kernel
     * point of view) or not, is_smp() returns the information
     * needed, but can't be called directly from here.
     */
    /* if (!IS_ENABLED(CONFIG_SMP) || nr_cpu_ids == 1) */
        /* a1 |= OPTEE_SMC_NSEC_CAP_UNIPROCESSOR; */

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    invoke_fn(OPTEE_SMC_EXCHANGE_CAPABILITIES, a1, 0, 0, 0, 0, 0, 0,
          &res.smccc);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (res.result.status != OPTEE_SMC_RETURN_OK)
        return false;

    *sec_caps = (u32)(res.result.capabilities);
    if (*sec_caps & OPTEE_SMC_SEC_CAP_ASYNC_NOTIF)
        *max_notif_value = (u32)(res.result.max_notif_value);
    else
        *max_notif_value = OPTEE_DEFAULT_MAX_NOTIF_VALUE;
    if (*sec_caps & OPTEE_SMC_SEC_CAP_RPC_ARG)
        *rpc_param_count = (u8)res.result.data;
    else
        *rpc_param_count = 0;

    return true;
}

/*
 * 3. Dynamic shared memory pool based on alloc_pages()
 *
 * Implements an OP-TEE specific shared memory pool which is used
 * when dynamic shared memory is supported by secure world.
 *
 * The main function is optee_shm_pool_alloc_pages().
 */
static int optee_pool_op_alloc_helper(struct tee_shm_pool *pool, struct tee_shm *shm,
			       size_t size, size_t align,
			       int (*shm_register)(struct tee_context *ctx,
						   struct tee_shm *shm,
						   void *pages,
						   size_t num_pages,
						   unsigned long start))
{
	int32_t ret = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t prot_flags = PROT_READ | PROT_WRITE;
	int32_t map_flags = 0; //MAP_PHYS | MAP_ANON;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	size = PAGE_ALIGN(size);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	prot_flags |= PROT_NOCACHE;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	map_flags |= MAP_SHARED | MAP_NOINHERIT;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	shm->kaddr = mmap(NULL, size, prot_flags, map_flags, (int)(pool->fd), 0);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	if (shm->kaddr == MAP_FAILED) {
		osal_pr_err("[%s:%d] Fail to do mmap(%s).\n",
                __func__, __LINE__, strerror(ret));
		return -EFAULT;
	}
	ret = mem_offset64(shm->kaddr, NOFD, 1, (off64_t *)&shm->paddr, NULL);
	if (ret != 0) {
		munmap(shm->kaddr, size);
		osal_pr_err("[%s:%d] Fail to do mem_offset64(%s).\n",
                __func__, __LINE__, strerror(ret));
		return -EFAULT;
	}

	shm->size = size;

	memset(shm->kaddr, 0x00, size);

    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (shm_register) {
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
        //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
		ret = shm_register(shm->ctx, shm, 0, 0,
				  (unsigned long)shm->kaddr);
		if (ret)
		    osal_pr_err("[%s:%d] Fail to do shm_register(%s).\n",
                    __func__, __LINE__, strerror(ret));
	}

	return 0;
}

static void optee_pool_op_free_helper(struct tee_shm_pool *pool, struct tee_shm *shm,
			       int (*shm_unregister)(struct tee_context *ctx,
						     struct tee_shm *shm))
{
	if (munmap(shm->kaddr, shm->size) != 0) {
		osal_pr_err("[%s:%d]  Fail to do munmap.\n", __func__, __LINE__);
	}

    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (shm_unregister)
		shm_unregister(shm->ctx, shm);
	shm->kaddr = NULL;
}

static int pool_op_pyhs(struct tee_shm *shm, phys_addr_t *addr, size_t *len)
{
	*addr = shm->paddr;
	*len = shm->size;

	return 0;
}

static int pool_op_alloc(struct tee_shm_pool *pool,
			 struct tee_shm *shm, size_t size, size_t align)
{
	/*
	 * Shared memory private to the OP-TEE driver doesn't need
	 * to be registered with OP-TEE.
	 */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (shm->flags & TEE_SHM_PRIV)
		return optee_pool_op_alloc_helper(pool, shm, size, align, NULL);

	return optee_pool_op_alloc_helper(pool, shm, size, align,
					  optee_shm_register);
}

static void pool_op_free(struct tee_shm_pool *pool,
			 struct tee_shm *shm)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (!(shm->flags & TEE_SHM_PRIV))
		optee_pool_op_free_helper(pool, shm, optee_shm_unregister);
	else
		optee_pool_op_free_helper(pool, shm, NULL);
}

static void pool_op_destroy_pool(struct tee_shm_pool *pool)
{
    close((int)(pool->fd));
	osal_kfree(pool);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct tee_shm_pool_ops pool_ops = {
	.alloc = pool_op_alloc,
	.free = pool_op_free,
	.destroy_pool = pool_op_destroy_pool,
    .phys = pool_op_pyhs
};

/**
 * optee_shm_pool_alloc_pages() - create page-based allocator pool
 *
 * This pool is used when OP-TEE supports dymanic SHM. In this case
 * command buffers and such are allocated from kernel's own memory.
 */
static struct tee_shm_pool *optee_shm_pool_alloc_pages(void)
{
	int ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct tee_shm_pool *pool = osal_kzalloc(sizeof(*pool), OSAL_KMALLOC_KERNEL);

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (!pool)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        return ERR_PTR(-ENOMEM);

    ret = snprintf(pool->name, sizeof(pool->name), "%s", "/memory/optee_shm");
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret < 0 || ret > sizeof(pool->name)) {
		osal_pr_err("[%s:%d] shm pool alloc failde.\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(pool);
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        return ERR_PTR(-ENOMEM);
	}
	pool->fd = (uint32_t)posix_typed_mem_open(pool->name, O_RDWR,
				POSIX_TYPED_MEM_ALLOCATE_CONTIG);
    pool->ops = &pool_ops;

    return pool;
}

static struct tee_shm_pool *
optee_config_shm_memremap(optee_invoke_fn *invoke_fn, void **memremaped_shm) __attribute__((unused));
static struct tee_shm_pool *
optee_config_shm_memremap(optee_invoke_fn *invoke_fn, void **memremaped_shm)
{
	union {
		struct arm_smccc_res smccc;
		struct optee_smc_get_shm_config_result result;
	} res;
	unsigned long vaddr;
	phys_addr_t paddr;
	size_t size;
	phys_addr_t begin;
	phys_addr_t end;
	void *va;
	void *rc;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	invoke_fn(OPTEE_SMC_GET_SHM_CONFIG, 0, 0, 0, 0, 0, 0, 0, &res.smccc);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.result.status != OPTEE_SMC_RETURN_OK) {
		osal_pr_err("[%s:%d] shm service not available\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOENT);
	}

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.result.settings != OPTEE_SMC_SHM_CACHED) {
		osal_pr_err("[%s:%d] only normal cached shared memory supported\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	}

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	begin = roundup(res.result.start, PAGE_SIZE);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	end = rounddown(res.result.start + res.result.size, PAGE_SIZE);
	paddr = begin;
	size = end - begin;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    va = mmap_device_memory(0, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, paddr);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
    if (va == MAP_FAILED) {
        osal_pr_err("[%s:%d] mmap_device_memory for physical address %lx failed",
                __func__, __LINE__, paddr);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
    }
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	vaddr = (unsigned long)va;

	rc = tee_shm_pool_alloc_res_mem(vaddr, paddr, size,
					OPTEE_MIN_STATIC_POOL_ALIGN);
	if (IS_ERR(rc))
        munmap_device_memory(va, size);
	else
		*memremaped_shm = va;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return rc;
}

static struct tee_shm_pool *
qnx_optee_config_shm_memremap(optee_invoke_fn *invoke_fn, void **memremaped_shm)
{
	union {
		struct arm_smccc_res smccc;
		struct optee_smc_get_shm_config_result result;
	} res;
	unsigned long vaddr;
	phys_addr_t paddr;
	size_t size;
	phys_addr_t begin;
	phys_addr_t end;
	void *rc;
    int fd;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	invoke_fn(OPTEE_SMC_GET_SHM_CONFIG, 0, 0, 0, 0, 0, 0, 0, &res.smccc);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.result.status != OPTEE_SMC_RETURN_OK) {
		osal_pr_err("[%s:%d] shm service not available\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOENT);
	}

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.result.settings != OPTEE_SMC_SHM_CACHED) {
		osal_pr_err("[%s:%d] only normal cached shared memory supported\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	}

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	begin = roundup(res.result.start, PAGE_SIZE);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	end = rounddown(res.result.start + res.result.size, PAGE_SIZE);
	paddr = begin;
	size = end - begin;

    fd = posix_typed_mem_open(OPTEE_SHM_ADDR, O_RDWR,
				POSIX_TYPED_MEM_ALLOCATE);
    if (fd < 0) {
        osal_pr_err("[%s:%d] create optee_shm failed\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        return ERR_PTR(-EINVAL);
    }

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    vaddr =  (unsigned long)mmap(0, size, PROT_READ | PROT_WRITE, MAP_SHARED , fd, 0);
	rc = qnx_tee_shm_pool_alloc_res_mem(fd, vaddr, paddr, size,
					OPTEE_MIN_STATIC_POOL_ALIGN);
	if (IS_ERR(rc)) {
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
        munmap((void *)vaddr, size);
		close(fd);
    } else {
		*memremaped_shm = NULL;
    }

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return rc;
}

/*
 * 4. Do a normal scheduled call into secure world
 *
 * The function optee_smc_do_call_with_arg() performs a normal scheduled
 * call into secure world. During this call may normal world request help
 * from normal world using RPCs, Remote Procedure Calls. This includes
 * delivery of non-secure interrupts to for instance allow rescheduling of
 * the current task.
 */

static void handle_rpc_func_cmd_shm_free(struct tee_context *ctx,
					 struct optee_msg_arg *arg)
{
	struct tee_shm *shm;

	arg->ret_origin = TEEC_ORIGIN_COMMS;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (arg->num_params != 1 ||
	    arg->params[0].attr != OPTEE_MSG_ATTR_TYPE_VALUE_INPUT) {
		arg->ret = TEEC_ERROR_BAD_PARAMETERS;
		return;
	}

    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	shm = (struct tee_shm *)(unsigned long)arg->params[0].u.value.b;
	switch (arg->params[0].u.value.a) {
	case OPTEE_RPC_SHM_TYPE_APPL:
		optee_rpc_cmd_free_suppl(ctx, shm);
		break;
	case OPTEE_RPC_SHM_TYPE_KERNEL:
		tee_shm_free(shm);
		break;
	default:
		arg->ret = TEEC_ERROR_BAD_PARAMETERS;
	}
	arg->ret = TEEC_SUCCESS;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void handle_rpc_func_cmd_shm_alloc(struct tee_context *ctx,
					  struct optee_r *optee,
					  struct optee_msg_arg *arg,
					  struct optee_call_ctx *call_ctx)
{
	phys_addr_t pa;
	struct tee_shm *shm;
	size_t sz;
	size_t n;

	arg->ret_origin = TEEC_ORIGIN_COMMS;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (!arg->num_params ||
	    arg->params[0].attr != OPTEE_MSG_ATTR_TYPE_VALUE_INPUT) {
		arg->ret = TEEC_ERROR_BAD_PARAMETERS;
		return;
	}

	for (n = 1; n < arg->num_params; n++) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (arg->params[n].attr != OPTEE_MSG_ATTR_TYPE_NONE) {
			arg->ret = TEEC_ERROR_BAD_PARAMETERS;
			return;
		}
	}

	sz = arg->params[0].u.value.b;
	switch (arg->params[0].u.value.a) {
	case OPTEE_RPC_SHM_TYPE_APPL:
		shm = optee_rpc_cmd_alloc_suppl(ctx, sz);
		break;
	case OPTEE_RPC_SHM_TYPE_KERNEL:
		shm = tee_shm_alloc_priv_buf(optee->ctx, sz);
		break;
	default:
		arg->ret = TEEC_ERROR_BAD_PARAMETERS;
		return;
	}

	if (IS_ERR(shm)) {
		arg->ret = TEEC_ERROR_OUT_OF_MEMORY;
		return;
	}

	if (tee_shm_get_pa(shm, 0, &pa)) {
		arg->ret = TEEC_ERROR_BAD_PARAMETERS;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto bad;
	}

	sz = tee_shm_get_size(shm);

	if (tee_shm_is_dynamic(shm)) {
        int rc;
		/* struct page **pages;
		 * u64 *pages_list;
		 * size_t page_num; */

		/* pages = tee_shm_get_pages(shm, &page_num);
		 * if (!pages || !page_num) {
		 *     arg->ret = TEEC_ERROR_OUT_OF_MEMORY;
		 *     goto bad;
		 * } */

		/* pages_list = optee_allocate_pages_list(page_num);
		 * if (!pages_list) {
		 *     arg->ret = TEEC_ERROR_OUT_OF_MEMORY;
		 *     goto bad;
		 * } */

		/* call_ctx->pages_list = pages_list;
		 * call_ctx->num_entries = page_num; */

        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		arg->params[0].attr = OPTEE_MSG_ATTR_TYPE_TMEM_OUTPUT |
				      OPTEE_MSG_ATTR_NONCONTIG;
		/*
		 * In the least bits of u.tmem.buf_ptr we store buffer offset
		 * from 4k page, as described in OP-TEE ABI.
		 */
        /* arg->params[0].u.tmem.buf_ptr = virt_to_phys(pages_list) |
         *     (tee_shm_get_page_offset(shm) &
         *      (OPTEE_MSG_NONCONTIG_PAGE_SIZE - 1)); */
        rc = mem_offset64(shm->kaddr, NOFD, 1, (off64_t *)&shm->paddr, NULL);
        if (rc != 0) {
            osal_pr_err("[%s:%d] Fail to do mem_offset64(%s).\n",
                    __func__, __LINE__, strerror(rc));
            return;
        }
        arg->params[0].u.tmem.buf_ptr = shm->paddr;
		arg->params[0].u.tmem.size = tee_shm_get_size(shm);
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		arg->params[0].u.tmem.shm_ref = (unsigned long)shm;

		/* optee_fill_pages_list(pages_list, pages, page_num,
		 *               tee_shm_get_page_offset(shm)); */
	} else {
		arg->params[0].attr = OPTEE_MSG_ATTR_TYPE_TMEM_OUTPUT;
		arg->params[0].u.tmem.buf_ptr = pa;
		arg->params[0].u.tmem.size = sz;
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		arg->params[0].u.tmem.shm_ref = (unsigned long)shm;
	}

	arg->ret = TEEC_SUCCESS;
	return;
bad:
	tee_shm_free(shm);
}

static void free_pages_list(struct optee_call_ctx *call_ctx)
{
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void optee_rpc_finalize_call(struct optee_call_ctx *call_ctx)
{
	free_pages_list(call_ctx);
}

static void handle_rpc_func_cmd(struct tee_context *ctx, struct optee_r *optee,
				struct optee_msg_arg *arg,
				struct optee_call_ctx *call_ctx)
{
	switch (arg->cmd) {
	case OPTEE_RPC_CMD_SHM_ALLOC:
		free_pages_list(call_ctx);
		handle_rpc_func_cmd_shm_alloc(ctx, optee, arg, call_ctx);
		break;
	case OPTEE_RPC_CMD_SHM_FREE:
		handle_rpc_func_cmd_shm_free(ctx, arg);
		break;
	default:
		optee_rpc_cmd(ctx, optee, arg);
	}
}

/**
 * optee_handle_rpc() - handle RPC from secure world
 * @ctx:	context doing the RPC
 * @param:	value of registers for the RPC
 * @call_ctx:	call context. Preserved during one OP-TEE invocation
 *
 * Result of RPC is written back into @param.
 */
static void optee_handle_rpc(struct tee_context *ctx,
			     struct optee_msg_arg *rpc_arg,
			     struct optee_rpc_param *param,
			     struct optee_call_ctx *call_ctx)
{
	struct tee_device *teedev = ctx->teedev;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&teedev->dev);
	struct optee_msg_arg *arg;
	struct tee_shm *shm;
	phys_addr_t pa;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	switch (OPTEE_SMC_RETURN_GET_RPC_FUNC(param->a0)) {
	case OPTEE_SMC_RPC_FUNC_ALLOC:
		shm = tee_shm_alloc_priv_buf(optee->ctx, param->a1);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
		if (!IS_ERR(shm) && !tee_shm_get_pa(shm, 0, &pa)) {
			reg_pair_from_64(&param->a1, &param->a2, pa);
            //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			reg_pair_from_64(&param->a4, &param->a5,
					 (unsigned long)shm);
		} else {
			param->a1 = 0;
			param->a2 = 0;
			param->a4 = 0;
			param->a5 = 0;
		}
		/* kmemleak_not_leak(shm); */
		break;
	case OPTEE_SMC_RPC_FUNC_FREE:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		shm = reg_pair_to_ptr(param->a1, param->a2);
		tee_shm_free(shm);
		break;
	case OPTEE_SMC_RPC_FUNC_FOREIGN_INTR:
		/*
		 * A foreign interrupt was raised while secure world was
		 * executing, since they are handled in Linux a dummy RPC is
		 * performed to let Linux take the interrupt through the normal
		 * vector.
		 */
		break;
	case OPTEE_SMC_RPC_FUNC_CMD:
        //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
		if (rpc_arg) {
			arg = rpc_arg;
		} else {
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			shm = reg_pair_to_ptr(param->a1, param->a2);
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			arg = (struct optee_msg_arg *)tee_shm_get_va(shm, 0);
			if (IS_ERR(arg)) {
				osal_pr_err("[%s:%d] %s: tee_shm_get_va %p failed\n",
				       __func__, __LINE__, __func__, shm);
				break;
			}
		}

        //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		handle_rpc_func_cmd(ctx, optee, arg, call_ctx);
		break;
	default:
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		osal_pr_warn("[%s:%d] Unknown RPC func 0x%x\n",
            __func__, __LINE__, (u32)OPTEE_SMC_RETURN_GET_RPC_FUNC(param->a0));
		break;
	}

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param->a0 = OPTEE_SMC_CALL_RETURN_FROM_RPC;
}

/**
 * optee_smc_do_call_with_arg() - Do an SMC to OP-TEE in secure world
 * @ctx:	calling context
 * @shm:	shared memory holding the message to pass to secure world
 * @offs:	offset of the message in @shm
 *
 * Does and SMC to OP-TEE in secure world and handles eventual resulting
 * Remote Procedure Calls (RPC) from OP-TEE.
 *
 * Returns return code from secure world, 0 is OK
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int optee_smc_do_call_with_arg(struct tee_context *ctx,
				      struct tee_shm *shm, u_int offs)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
    struct optee_call_waiter w;
	struct optee_rpc_param param = { };
	struct optee_call_ctx call_ctx = { };
	struct optee_msg_arg *rpc_arg = NULL;
	int rc;

	if (optee->rpc_param_count) {
		struct optee_msg_arg *arg;
		unsigned int rpc_arg_offs;

        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		arg = tee_shm_get_va(shm, offs);
		if (IS_ERR(arg))
			return (int)PTR_ERR(arg);

		rpc_arg_offs = (unsigned int)OPTEE_MSG_GET_ARG_SIZE(arg->num_params);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_04
		rpc_arg = (struct optee_msg_arg *)tee_shm_get_va(shm, (size_t)(offs + rpc_arg_offs));
		if (IS_ERR(rpc_arg))
			return (int)PTR_ERR(rpc_arg);
	}

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if  (rpc_arg && tee_shm_is_dynamic(shm)) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		param.a0 = OPTEE_SMC_CALL_WITH_REGD_ARG;
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		reg_pair_from_64(&param.a1, &param.a2, (u_long)shm);
		param.a3 = offs;
	} else {
		phys_addr_t parg;

		rc = tee_shm_get_pa(shm, offs, &parg);
		if (rc)
			return rc;

        //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
		if (rpc_arg)
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			param.a0 = OPTEE_SMC_CALL_WITH_RPC_ARG;
		else
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			param.a0 = OPTEE_SMC_CALL_WITH_ARG;
		reg_pair_from_64(&param.a1, &param.a2, parg);
	}
	/* Initialize waiter */
    optee_cq_wait_init(&optee->call_queue, &w);
	while (true) {
		struct arm_smccc_res res;
#ifdef CONFIG_HB_WATCHDOG
		atomic_notifier_call_chain(&security_notifier_watchdog,
					   SECURITY_PAUSE_WDT, NULL);
#endif
		/* trace_optee_invoke_fn_begin(&param); */
		optee->smc.invoke_fn(param.a0, param.a1, param.a2, param.a3,
				     param.a4, param.a5, param.a6, param.a7,
				     &res);
		/* trace_optee_invoke_fn_end(&param, &res); */
#ifdef CONFIG_HB_WATCHDOG
		atomic_notifier_call_chain(&security_notifier_watchdog,
					   SECURITY_PROCEED_WDT, NULL);
#endif
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res.a0 == OPTEE_SMC_RETURN_ETHREAD_LIMIT) {
			/*
			 * Out of threads in secure world, wait for a thread
			 * become available.
			 */
            optee_cq_wait_for_completion(&optee->call_queue, &w);
		} else if (OPTEE_SMC_RETURN_IS_RPC((u32)(res.a0))) {
            /* TODO */
			/* cond_resched(); */
			param.a0 = (u32)(res.a0);
			param.a1 = (u32)(res.a1);
			param.a2 = (u32)(res.a2);
			param.a3 = (u32)(res.a3);
            //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			optee_handle_rpc(ctx, rpc_arg, &param, &call_ctx);
		} else {
			rc = (int)(res.a0);
			break;
		}
	}

	optee_rpc_finalize_call(&call_ctx);
	/*
	 * We're done with our thread in secure world, if there's any
	 * thread waiters wake up one.
	 */
    optee_cq_wait_final(&optee->call_queue, &w);

	return rc;
}

static optee_invoke_fn *get_invoke_func(struct device *dev)
{
    const char *method;

	osal_pr_info("[%s:%d] probing for conduit method.\n", __func__, __LINE__);

	if (of_property_read_string(dev->of_node, "method", &method)) {
		osal_pr_warn("[%s:%d] missing \"method\" property\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return (optee_invoke_fn *)ERR_PTR(-ENXIO);
	}

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (!strcmp("hvc", method))
		return optee_smccc_hvc;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	else if (!strcmp("smc", method))
		return optee_smccc_smc;
    else
        // do nothing
	osal_pr_warn("[%s:%d] invalid \"method\" property: %s\n", __func__, __LINE__, method);
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	return (optee_invoke_fn *)ERR_PTR(-EINVAL);

}

/**
 * tee_device_alloc() - Allocate a new struct tee_device instance
 * @teedesc:	Descriptor for this driver
 * @dev:	Parent device for this device
 * @pool:	Shared memory pool, NULL if not used
 * @driver_data: Private driver data for this device
 *
 * Allocates a new struct tee_device instance. The device is
 * removed by tee_device_unregister().
 *
 * @returns a pointer to a 'struct tee_device' or an ERR_PTR on failure
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct tee_device *tee_device_alloc(const struct tee_desc *teedesc,
				    struct device *dev,
				    struct tee_shm_pool *pool,
				    void *driver_data)
{
	struct tee_device *teedev;
	void *ret;
	int max_id;
	int offs = 0;
	int tmp = 0;

    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (!teedesc || !teedesc->name || !teedesc->ops ||
        //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	    !teedesc->ops->get_version || !teedesc->ops->open ||
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
        //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	    !teedesc->ops->release || !pool)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	teedev = osal_kzalloc(sizeof(*teedev), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!teedev) {
		ret = ERR_PTR(-ENOMEM);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	max_id = TEE_NUM_DEVICES / 2;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (teedesc->flags & TEE_DESC_PRIVILEGED) {
		offs = TEE_NUM_DEVICES / 2;
		max_id = TEE_NUM_DEVICES;
	}

	osal_spin_lock(&driver_lock);
	teedev->id = (int)osal_find_next_zero_bit(dev_mask, (unsigned long)max_id, (unsigned long)offs);
	if (teedev->id < max_id)
		osal_set_bit((uint32_t)teedev->id, dev_mask);
	spin_unlock(&driver_lock);

	if (teedev->id >= max_id) {
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		ret = ERR_PTR(-ENOMEM);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	tmp = snprintf(teedev->name, sizeof(teedev->name), "tee%s%d",
		 teedesc->flags & TEE_DESC_PRIVILEGED ? "priv" : "",
		 teedev->id - offs);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (tmp < 0 || tmp > sizeof(teedev->name)) {
		osal_pr_err("[%s:%d] tee alloc failed.\n", __func__, __LINE__);
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		ret = ERR_PTR(-ENOMEM);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/* teedev->dev.class = tee_class;
	 * teedev->dev.release = tee_release_device;
	 * teedev->dev.parent = dev; */

	/* teedev->dev.devt = MKDEV(MAJOR(tee_devt), teedev->id); */

	/* rc = dev_set_name(&teedev->dev, "%s", teedev->name);
	 * if (rc) {
	 *     ret = ERR_PTR(rc);
	 *     goto err_devt;
	 * } */

	/* cdev_init(&teedev->tcdev, NULL); */
	/* teedev->tcdev.owner = teedesc->owner; */

	dev_set_drvdata(&teedev->dev, driver_data);
	/* device_initialize(&teedev->dev); */

	/* 1 as tee_device_unregister() does one final tee_device_put() */
	teedev->num_users = 1;
    osal_complete_init(&teedev->c_no_users);
	osal_mutex_init(&teedev->mutex);
    idr_init(&teedev->idr);

	teedev->desc = teedesc;
	teedev->pool = pool;

	return teedev;
/* err_devt: */
	/* unregister_chrdev_region(teedev->dev.devt, 1); */
err:
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_pr_err("[%s:%d] could not register %s driver\n",
           __func__, __LINE__,
	       teedesc->flags & TEE_DESC_PRIVILEGED ? "privileged" : "client");
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (teedev && teedev->id < TEE_NUM_DEVICES) {
		osal_spin_lock(&driver_lock);
		osal_clear_bit((uint32_t)teedev->id, dev_mask);
		osal_spin_unlock(&driver_lock);
	}
	osal_kfree(teedev);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return ret;
}

static int simple_call_with_arg(struct tee_context *ctx, u32 cmd)
{
	struct optee_shm_arg_entry *entry = NULL;
	struct optee_msg_arg *msg_arg;
	struct tee_shm *shm = NULL;
	u_int offs = 0;

	msg_arg = optee_get_msg_arg(ctx, 0, &entry, &shm, &offs);
	if (IS_ERR(msg_arg))
		return (int)PTR_ERR(msg_arg);

	msg_arg->cmd = cmd;
	optee_smc_do_call_with_arg(ctx, shm, offs);

	optee_free_msg_arg(ctx, entry, offs);
	return 0;
}

static int optee_smc_do_bottom_half(struct tee_context *ctx)
{
	return simple_call_with_arg(ctx, OPTEE_MSG_CMD_DO_BOTTOM_HALF);
}

/*
 * 5. Asynchronous notification
 */

static u32 get_async_notif_value(optee_invoke_fn *invoke_fn, bool *value_valid,
				 bool *value_pending)
{
	struct arm_smccc_res res;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	invoke_fn(OPTEE_SMC_GET_ASYNC_NOTIF_VALUE, 0, 0, 0, 0, 0, 0, 0, &res);

	if (res.a0) {
		*value_valid = false;
		return 0;
	}
    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	*value_valid = (bool)(res.a2 & OPTEE_SMC_ASYNC_NOTIF_VALUE_VALID);
    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	*value_pending = (bool)(res.a2 & OPTEE_SMC_ASYNC_NOTIF_VALUE_PENDING);
	return (u32)(res.a1);
}


static irqreturn_t notif_irq_thread_fn(int irq, void *dev_id)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = dev_id;

	optee_smc_do_bottom_half(optee->ctx);

    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	return (irqreturn_t)IRQ_HANDLED;
}

static irqreturn_t notif_irq_handler(int irq, void *dev_id)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = dev_id;
	bool do_bottom_half = false;
	bool value_valid;
	bool value_pending;
	u32 value;

	do {
		value = get_async_notif_value(optee->smc.invoke_fn,
					      &value_valid, &value_pending);
		if (!value_valid)
			break;

        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (value == OPTEE_SMC_ASYNC_NOTIF_VALUE_DO_BOTTOM_HALF)
			do_bottom_half = true;
		else
			optee_notif_send(optee, value);
	} while (value_pending);

	if (do_bottom_half)
        return notif_irq_thread_fn(irq, dev_id);
    //coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	return (irqreturn_t)IRQ_HANDLED;
}

static int optee_smc_notif_init_irq(struct optee_r *optee, u_int irq)
{
    int rc;

    rc = devm_request_irq(NULL, irq, notif_irq_handler,
                    0, "optee_notification", (void *)optee);
    if (rc)
        return rc;

    optee->smc.notif_irq = irq;

    return 0;
}

/**
 * tee_device_unregister() - Removes a TEE device
 * @teedev: Device to unregister
 *
 * This function should be called to remove the @teedev even if
 * tee_device_register() hasn't been called yet. Does nothing if
 * @teedev is NULL.
 */
/* #define LONG_MAX	((long)(~0UL>>1)) */
#define	MAX_SCHEDULE_TIMEOUT		LONG_MAX
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void tee_device_unregister(struct tee_device *teedev)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (!teedev)
        return;

    /* if (teedev->flags & TEE_DEVICE_FLAG_REGISTERED)
     *     cdev_device_del(&teedev->tcdev, &teedev->dev); */

    tee_device_put(teedev);
    osal_complete_wait_interruptible_timeout(&teedev->c_no_users, (uint32_t)MAX_SCHEDULE_TIMEOUT);
    /* osal_wait_for_completion(&teedev->c_no_users); */

    /*
     * No need to take a mutex any longer now since teedev->desc was
     * set to NULL before teedev->c_no_users was completed.
     */

    teedev->pool = NULL;

    /* put_device(&teedev->dev); */
	osal_kfree(teedev);
}

static const struct tee_driver_ops clnt_optee_ops = {
	.get_version = optee_get_version,
	.open = optee_smc_open,
	.release = optee_release,
	.open_session = optee_open_session,
	.close_session = optee_close_session,
	.invoke_func = optee_invoke_func,
	.cancel_req = optee_cancel_req,
    .shm_register = optee_shm_register,
    .shm_unregister = optee_shm_unregister,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct tee_desc optee_clnt_desc = {
    .name = "optee-clnt",
    .ops = &clnt_optee_ops,
    .owner = NULL,
    .flags = 0,
};

static const struct tee_driver_ops supp_optee_ops = {
    .get_version = optee_get_version,
    .open = optee_smc_open,
    .release = optee_release_supp,
    .supp_recv = optee_supp_recv,
    .supp_send = optee_supp_send,
    .shm_register = optee_shm_register_supp,
    .shm_unregister = optee_shm_unregister_supp,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct tee_desc optee_supp_desc = {
    .name = "optee-supp",
    .ops = &supp_optee_ops,
    .owner = NULL,
    .flags = TEE_DESC_PRIVILEGED,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct optee_ops optee_ops_r = {
    .do_call_with_arg = optee_smc_do_call_with_arg,
    .to_msg_param = optee_to_msg_param,
    .from_msg_param = optee_from_msg_param,
};

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_CALLS:SUPPRESS], ## violation reason SYSSW_V_HIS_CALLS_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int optee_probe(struct platform_device *pdev)
{
	optee_invoke_fn *invoke_fn = NULL;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	struct tee_shm_pool *pool = ERR_PTR(-EINVAL);
	struct optee_r *optee = NULL;
	void *memremaped_shm = NULL;
    unsigned int rpc_param_count = 0;
    struct tee_device *teedev = NULL;
    struct tee_context *ctx = NULL;
    u32 max_notif_value = 0;
    u32 arg_cache_flags = 0;
	u32 sec_caps = 0;
	int rc = -1;

	invoke_fn = get_invoke_func(&pdev->dev);
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	if (IS_ERR((void *)invoke_fn))
	    return (int)PTR_ERR((optee_invoke_fn *)invoke_fn);

	if (!optee_msg_api_uid_is_optee_api(invoke_fn)) {
		osal_pr_warn("[%s:%d] api uid mismatch\n", __func__, __LINE__);
		return -EINVAL;
	}

    optee_msg_get_os_revision(invoke_fn);

	if (!optee_msg_api_revision_is_compatible(invoke_fn)) {
		osal_pr_warn("[%s:%d] api revision mismatch\n", __func__, __LINE__);
		return -EINVAL;
	}

	if (!optee_msg_exchange_capabilities(invoke_fn, &sec_caps,
                &max_notif_value,
                &rpc_param_count)) {
		osal_pr_warn("[%s:%d] capabilities mismatch\n", __func__, __LINE__);
		return -EINVAL;
	}

    /*
	 * Try to use dynamic shared memory if possible
	 */
	if (sec_caps & OPTEE_SMC_SEC_CAP_DYNAMIC_SHM) {
		/*
		 * If we have OPTEE_SMC_SEC_CAP_RPC_ARG we can ask
		 * optee_get_msg_arg() to pre-register (by having
		 * OPTEE_SHM_ARG_ALLOC_PRIV cleared) the page used to pass
		 * an argument struct.
		 *
		 * With the page is pre-registered we can use a non-zero
		 * offset for argument struct, this is indicated with
		 * OPTEE_SHM_ARG_SHARED.
		 *
		 * This means that optee_smc_do_call_with_arg() will use
		 * OPTEE_SMC_CALL_WITH_REGD_ARG for pre-registered pages.
		 */

		if (sec_caps & OPTEE_SMC_SEC_CAP_RPC_ARG)
            arg_cache_flags = (u32)OPTEE_SHM_ARG_SHARED;
        else
            arg_cache_flags = (u32)OPTEE_SHM_ARG_ALLOC_PRIV;
		pool = optee_shm_pool_alloc_pages();
	    osal_pr_info("[%s:%d] alloc dynamic shared memory\n", __func__, __LINE__);
	}

    /*
	 * If dynamic shared memory is not available or failed - try static one
	 */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (IS_ERR(pool) && (sec_caps & OPTEE_SMC_SEC_CAP_HAVE_RESERVED_SHM)) {
		/*
		 * The static memory pool can use non-zero page offsets so
		 * let optee_get_msg_arg() know that with OPTEE_SHM_ARG_SHARED.
		 *
		 * optee_get_msg_arg() should not pre-register the
		 * allocated page used to pass an argument struct, this is
		 * indicated with OPTEE_SHM_ARG_ALLOC_PRIV.
		 *
		 * This means that optee_smc_do_call_with_arg() will use
		 * OPTEE_SMC_CALL_WITH_ARG if rpc_param_count is 0, else
		 * OPTEE_SMC_CALL_WITH_RPC_ARG.
		 */
		arg_cache_flags = (u32)(OPTEE_SHM_ARG_SHARED |
                  OPTEE_SHM_ARG_ALLOC_PRIV);
		pool = qnx_optee_config_shm_memremap(invoke_fn, &memremaped_shm);
	}

	if (IS_ERR(pool)) {
		osal_pr_err("[%s:%d] config shm failed!\n", __func__, __LINE__);
		return (int)PTR_ERR(pool);
	}

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    optee = osal_kzalloc(sizeof(*optee), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!optee) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.07_01
		optee = ERR_PTR(-ENOMEM);
		osal_pr_err("[%s:%d] optee calloc failed!", __func__, __LINE__);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_pool;
	}

    optee->ops = &optee_ops_r;
	optee->smc.invoke_fn = invoke_fn;
    optee->smc.sec_caps = sec_caps;
    optee->rpc_param_count = rpc_param_count;

    osal_spin_init(&driver_lock);
    teedev  = tee_device_alloc(&optee_clnt_desc, NULL, pool, optee);
    if (IS_ERR(teedev)) {
        rc = (int)PTR_ERR(teedev);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err_free_optee;
    }
    optee->teedev = teedev;

    teedev  = tee_device_alloc(&optee_supp_desc, NULL, pool, optee);
    if (IS_ERR(teedev)) {
        rc = (int)PTR_ERR(teedev);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err_unreg_teedev;
    }
    optee->supp_teedev = teedev;

    osal_mutex_init(&optee->call_queue.mutex);
    osal_list_head_init(&optee->call_queue.waiters);
    optee_supp_init(&optee->supp);
	optee->smc.memremaped_shm = memremaped_shm;
	optee->pool = pool;
    optee_shm_arg_cache_init(optee, arg_cache_flags);

    platform_set_drvdata(pdev, optee);
    ctx = teedev_open(optee->teedev);
    if (IS_ERR(ctx)) {
        rc = (int)PTR_ERR(ctx);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err_supp_uninit;
    }
    optee->ctx = ctx;

    rc = optee_notif_init(optee, max_notif_value);
    if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err_close_ctx;

    if (sec_caps & OPTEE_SMC_SEC_CAP_ASYNC_NOTIF) {
		unsigned int irq;
        /**
         *     add irq support
         */
        rc = platform_get_irq(pdev, 0);
		if (rc < 0) {
			osal_pr_err("[%s:%d] platform_get_irq: ret %d\n", __func__, __LINE__, rc);
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_notif_uninit;
		}
		irq = (unsigned int)rc;

        rc = optee_smc_notif_init_irq(optee, irq);
        if (rc) {
            devm_free_irq(NULL, 0, (void *)optee);
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
            goto err_notif_uninit;
        }

        enable_async_notif(optee->smc.invoke_fn);
        osal_pr_info("[%s:%d] Asynchronous notifications enabled\n", __func__, __LINE__);
    }

    /*
     * Ensure that there are no pre-existing shm objects before enabling
     * the shm cache so that there's no chance of receiving an invalid
     * address during shutdown. This could occur, for example, if we're
     * kexec booting from an older kernel that did not properly cleanup the
     * shm cache.
     */
    optee_disable_unmapped_shm_cache(optee);

    /*
     * Only enable the shm cache in case we're not able to pass the RPC
     * arg struct right after the normal arg struct.
     */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    if (!optee->rpc_param_count)
        optee_enable_shm_cache(optee);

    if (optee->smc.sec_caps & OPTEE_SMC_SEC_CAP_DYNAMIC_SHM)
        osal_pr_info("[%s:%d] dynamic shared memory is enabled", __func__, __LINE__);

    /* rc = optee_enumerate_devices(PTA_CMD_GET_DEVICES);
     * if (rc)
     *     goto err_disable_shm_cache; */

	optee_g = optee;
	osal_pr_info("[%s:%d] initialized driver\n", __func__, __LINE__);
	return 0;
err_notif_uninit:
    optee_notif_uninit(optee);
err_close_ctx:
    teedev_close_context(ctx);
err_supp_uninit:
    optee_shm_arg_cache_uninit(optee);
    optee_supp_uninit(&optee->supp);
    osal_mutex_destroy(&optee->call_queue.mutex);
    tee_device_unregister(optee->supp_teedev);
err_unreg_teedev:
    tee_device_unregister(optee->teedev);
err_free_optee:
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (optee)
		osal_kfree(optee);
err_free_pool:
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (pool)
		tee_shm_pool_free(pool);
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (memremaped_shm)
		munmap(memremaped_shm, 0xff);
	return rc;
}
