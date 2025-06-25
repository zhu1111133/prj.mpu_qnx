/*
 * $QNXLicenseC:
 * Copyright 2016, QNX Software Systems.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <sys/sysmgr.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <devctl.h>
#include <sys/procmgr.h>
#include <sys/resource.h>

#include <errno.h>

#include <tee_types.h>
#include "osal.h"
#include "tee_private.h"
#include "tee_drv.h"
#include "optee_core.h"
#include "optee_private.h"
#include "optee_com.h"
#include "of_fdt.h"

#include "tee_supplicant.h"
#include "osal_log_ctx.h"

#define TEE_IOCTL_PARAM_SIZE(x) (sizeof(struct tee_param) * (x))

struct tee_context *teedev_open(struct tee_device *teedev)
{
    int rc;
    struct tee_context *ctx;

    if (!tee_device_get(teedev))
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        return ERR_PTR(-EINVAL);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    ctx = osal_kzalloc(sizeof(*ctx), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (!ctx) {
        rc = -ENOMEM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err;
    }

    kref_init(&ctx->refcount);
    ctx->teedev = teedev;
    rc = teedev->desc->ops->open(ctx);
    if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err;

    return ctx;
err:
    osal_kfree(ctx);
    tee_device_put(teedev);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
    return ERR_PTR(rc);
}

void teedev_ctx_get(struct tee_context *ctx)
{
	if (ctx->releasing)
		return;

    kref_get(&ctx->refcount);
}

static void teedev_ctx_release(struct kref_r *ref)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    struct tee_context *ctx = container_of(ref, struct tee_context,
                           refcount);
    ctx->releasing = true;
    ctx->teedev->desc->ops->release(ctx);
    osal_kfree(ctx);
}

void teedev_ctx_put(struct tee_context *ctx)
{
    if (ctx->releasing)
        return;

    kref_put(&ctx->refcount, teedev_ctx_release);
}


void teedev_close_context(struct tee_context *ctx)
{
	struct tee_device *teedev = ctx->teedev;

	teedev_ctx_put(ctx);
	tee_device_put(teedev);
}

static int tee_open(struct inode *inode_r, struct file *filp)
{
	struct tee_context *ctx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	ctx = teedev_open(container_of(inode_r->i_cdev, struct tee_device, tcdev));
	if (IS_ERR(ctx))
		return (int)PTR_ERR(ctx);

	/*
	 * Default user-space behaviour is to wait for tee-supplicant
	 * if not present for any requests in this context.
	 */
	ctx->supp_nowait = false;
	ctx->peer_pid = filp->peer_pid;
	filp->private_data = ctx;
	return 0;
}

/* static int tee_shm_release(struct tee_context *ctx)
 * {
 *     struct tee_shm *shm;
 *     //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
 *     shm = idr_find(&ctx->teedev->idr, ctx->shm_id);
 *     if (NULL == shm) {
 *         osal_pr_info("[%s:%d] Share mem is freed\n", __func__, __LINE__);
 *         return 0;
 *     }
 *     tee_shm_put(shm);
 *     ctx->shm_id = -1;
 *     return 0;
 *
 * } */

static int tee_release(struct inode *inode_r, struct file *filp)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    /* tee_shm_release(filp->private_data); */
	teedev_close_context(filp->private_data);
	return 0;
}

static int tee_ioctl_version(struct tee_context *ctx,
			     struct tee_ioctl_version_data __user *uvers)
{
	struct tee_ioctl_version_data vers;

	ctx->teedev->desc->ops->get_version(ctx->teedev, &vers);

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ctx->teedev->desc->flags & TEE_DESC_PRIVILEGED)
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
		vers.gen_caps |= (__u32)TEE_GEN_CAP_PRIVILEGED;

	if (osal_copy_to_app(uvers, &vers, sizeof(vers)))
		return -EFAULT;

	return 0;
}

static int tee_ioctl_shm_alloc(struct tee_context *ctx,
			       struct tee_ioctl_shm_alloc_data __user *udata)
{
	long ret;
	struct tee_ioctl_shm_alloc_data data;
	struct tee_shm *shm;

	if (osal_copy_from_app(&data, udata, sizeof(data)))
		return -EFAULT;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (0 == data.shm_free) {
        /* Currently no input flags are supported */
        if (data.flags)
            return -EINVAL;

        ctx->teedev->tcdev.pid = (int32_t)data.pid;
        shm = tee_shm_alloc_user_buf(ctx, data.size);
        if (IS_ERR(shm))
            return (int)PTR_ERR(shm);

        data.id = shm->id;
        data.size = shm->size;
        data.shm_hd = shm->shm_hd;
        /* ctx->shm_id = shm->id; */

        if (osal_copy_to_app(udata, &data, sizeof(data))) {
            ret = -EFAULT;
        } else {
            ret = tee_shm_get_fd(shm);
        }

        /*
         * When user space closes the file descriptor the shared memory
         * should be freed or if tee_shm_get_fd() failed then it will
         * be freed immediately.
         */
        tee_shm_put(shm);
        return (int)ret;
    } else {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        shm = idr_find(&ctx->teedev->idr, data.id);
        if (NULL == shm) {
            osal_pr_err("[%s:%d] Get shm failed\n", __func__, __LINE__);
		    return -EFAULT;
        }
        tee_shm_put(shm);
        /* ctx->shm_id = -1; */
        return 0;
    }
}

static int
tee_ioctl_shm_register(struct tee_context *ctx,
		       struct tee_ioctl_shm_register_data __user *udata)
{
	long ret;
	struct tee_ioctl_shm_register_data data;
	struct tee_shm *shm;

	if (osal_copy_from_app(&data, udata, sizeof(data)))
		return -EFAULT;

	/* Currently no input flags are supported */
	if (data.flags)
		return -EINVAL;

	shm = tee_shm_register_user_buf(ctx, data.addr, data.length);
	if (IS_ERR(shm))
		return (int)PTR_ERR(shm);

	data.id = shm->id;
	data.length = shm->size;

	if (osal_copy_to_app(udata, &data, sizeof(data)))
		ret = -EFAULT;
	else
		ret = tee_shm_get_fd(shm);
	/*
	 * When user space closes the file descriptor the shared memory
	 * should be freed or if tee_shm_get_fd() failed then it will
	 * be freed immediately.
	 */
	tee_shm_put(shm);
	return (int)ret;
}

static int params_from_user(struct tee_context *ctx, struct tee_param *params,
			    size_t num_params,
			    struct tee_ioctl_param __user *uparams)
{
	size_t n;

	for (n = 0; n < num_params; n++) {
		struct tee_shm *shm;
		struct tee_ioctl_param ip;

        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if (osal_copy_from_app(&ip, uparams + n, sizeof(ip)))
			return -EFAULT;

		/* All unused attribute bits has to be zero */
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ip.attr & ~TEE_IOCTL_PARAM_ATTR_MASK)
			return -EINVAL;

		params[n].attr = ip.attr;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		switch (ip.attr & TEE_IOCTL_PARAM_ATTR_TYPE_MASK) {
		case TEE_IOCTL_PARAM_ATTR_TYPE_NONE:
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_OUTPUT:
			break;
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INOUT:
			params[n].u.value.a = ip.a;
			params[n].u.value.b = ip.b;
			params[n].u.value.c = ip.c;
			break;
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_OUTPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INOUT:
			/*
			 * If a NULL pointer is passed to a TA in the TEE,
			 * the ip.c IOCTL parameters is set to TEE_MEMREF_NULL
			 * indicating a NULL memory reference.
			 */
			if (ip.c != TEE_MEMREF_NULL) {
				/*
				 * If we fail to get a pointer to a shared
				 * memory object (and increase the ref count)
				 * from an identifier we return an error. All
				 * pointers that has been added in params have
				 * an increased ref count. It's the callers
				 * responibility to do tee_shm_put() on all
				 * resolved pointers.
				 */
				shm = tee_shm_get_from_id(ctx, (int)(ip.c));
				if (IS_ERR(shm))
					return (int)PTR_ERR(shm);

				/*
				 * Ensure offset + size does not overflow
				 * offset and does not overflow the size of
				 * the referred shared memory object.
				 */
				if ((ip.a + ip.b) < ip.a ||
				    (ip.a + ip.b) > shm->size) {
					tee_shm_put(shm);
					return -EINVAL;
				}
			} else if (ctx->cap_memref_null) {
				/* Pass NULL pointer to OP-TEE */
				shm = NULL;
			} else {
				return -EINVAL;
			}

			params[n].u.memref.shm_offs = ip.a;
			params[n].u.memref.size = ip.b;
			params[n].u.memref.shm = shm;
			break;
		default:
			/* Unknown attribute */
			return -EINVAL;
		}
	}
	return 0;
}

static int params_to_user(struct tee_ioctl_param __user *uparams,
			  size_t num_params, struct tee_param *params)
{
	size_t n;

	for (n = 0; n < num_params; n++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        struct tee_ioctl_param __user *up = uparams + n;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		struct tee_param *p = params + n;

		switch (p->attr) {
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_OUTPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INOUT:
			/* if (put_user(p->u.value.a, &up->a) ||
			 *     put_user(p->u.value.b, &up->b) ||
			 *     put_user(p->u.value.c, &up->c))
			 *     return -EFAULT; */
            up->a = p->u.value.a;
            up->b = p->u.value.b;
            up->c = p->u.value.c;
			break;
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_OUTPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INOUT:
			/* if (put_user((u64)p->u.memref.size, &up->b))
			 *     return -EFAULT; */
            up->b = (u64)p->u.memref.size;
			break;
		default:
            //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;
		}
	}
	return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int tee_ioctl_open_session(struct tee_context *ctx,
				  struct tee_ioctl_buf_data_open_se __user *ubuf)
{
	int rc;
	size_t n;
	struct tee_ioctl_buf_data_open_se buf;
	struct tee_ioctl_open_session_arg __user *uarg;
    struct tee_ioctl_open_session_arg arg;
	struct tee_ioctl_param __user *uparams = NULL;
	struct tee_param *params = NULL;
	bool have_session = false;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!ctx->teedev->desc->ops->open_session)
		return -EINVAL;

	if (osal_copy_from_app(&buf, ubuf, sizeof(buf)))
		return -EFAULT;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (buf.buf_len > TEE_MAX_ARG_SIZE ||
	    buf.buf_len < sizeof(struct tee_ioctl_open_session_arg))
		return -EINVAL;

    /* uarg = u64_to_user_ptr(buf.buf_ptr); */
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
    uarg = u64_to_user_ptr(&buf.open_arg);
	if (osal_copy_from_app(&arg, uarg, sizeof(arg)))
		return -EFAULT;

	if (sizeof(arg) + TEE_IOCTL_PARAM_SIZE(arg.num_params) != buf.buf_len)
		return -EINVAL;

	if (arg.num_params) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		params = osal_calloc(arg.num_params, sizeof(struct tee_param));
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
        //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
		if (!params)
			return -ENOMEM;
		uparams = uarg->params;
		rc = params_from_user(ctx, params, arg.num_params, uparams);
		if (rc)
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
	}

	if (arg.clnt_login >= TEE_IOCTL_LOGIN_REE_KERNEL_MIN &&
	    arg.clnt_login <= TEE_IOCTL_LOGIN_REE_KERNEL_MAX) {
		osal_pr_debug("[%s:%d] login method not allowed for user-space client\n", __func__, __LINE__);
		rc = -EPERM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	rc = ctx->teedev->desc->ops->open_session(ctx, &arg, params);
	if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	have_session = true;

	/* if (put_user(arg.session, &uarg->session) ||
	 *     put_user(arg.ret, &uarg->ret) ||
	 *     put_user(arg.ret_origin, &uarg->ret_origin)) {
	 *     rc = -EFAULT;
	 *     goto out;
	 * } */
    uarg->session = arg.session;
    uarg->ret = arg.ret;
    uarg->ret_origin = arg.ret_origin;

	rc = params_to_user(uparams, arg.num_params, params);
	if (osal_copy_to_app(ubuf, &buf, sizeof(buf)))
		return -EFAULT;
out:
	/*
	 * If we've succeeded to open the session but failed to communicate
	 * it back to user space, close the session again to avoid leakage.
	 */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (rc && have_session && ctx->teedev->desc->ops->close_session)
		ctx->teedev->desc->ops->close_session(ctx, arg.session);

    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (params) {
		/* Decrease ref count for all valid shared memory pointers */
		for (n = 0; n < arg.num_params; n++)
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
            //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			if (tee_param_is_memref(params + n) &&
			    params[n].u.memref.shm)
				tee_shm_put(params[n].u.memref.shm);
		osal_free(params);
	}

	return rc;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int tee_ioctl_invoke(struct tee_context *ctx,
			    struct tee_ioctl_buf_data_invoke __user *ubuf)
{
	int rc;
	size_t n;
	struct tee_ioctl_buf_data_invoke buf;
	struct tee_ioctl_invoke_arg __user *uarg;
	struct tee_ioctl_invoke_arg arg;
	struct tee_ioctl_param __user *uparams = NULL;
	struct tee_param *params = NULL;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!ctx->teedev->desc->ops->invoke_func)
		return -EINVAL;

	if (osal_copy_from_app(&buf, ubuf, sizeof(buf)))
		return -EFAULT;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (buf.buf_len > TEE_MAX_ARG_SIZE ||
	    buf.buf_len < sizeof(struct tee_ioctl_invoke_arg))
		return -EINVAL;

    /* uarg = u64_to_user_ptr(buf.buf_ptr); */
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
    uarg = u64_to_user_ptr(&buf.invoke_arg);
	if (osal_copy_from_app(&arg, uarg, sizeof(arg)))
		return -EFAULT;

	if (sizeof(arg) + TEE_IOCTL_PARAM_SIZE(arg.num_params) != buf.buf_len)
		return -EINVAL;

	if (arg.num_params) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		params = osal_calloc(arg.num_params, sizeof(struct tee_param));
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
        //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
		if (!params)
			return -ENOMEM;
		uparams = uarg->params;
		rc = params_from_user(ctx, params, arg.num_params, uparams);
		if (rc)
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
	}

	rc = ctx->teedev->desc->ops->invoke_func(ctx, &arg, params);
	if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

	/* if (put_user(arg.ret, &uarg->ret) ||
	 *     put_user(arg.ret_origin, &uarg->ret_origin)) {
	 *     rc = -EFAULT;
	 *     goto out;
	 * } */
    uarg->ret = arg.ret;
    uarg->ret_origin = arg.ret_origin;

	rc = params_to_user(uparams, arg.num_params, params);

	if (osal_copy_to_app(ubuf, &buf, sizeof(buf)))
		return -EFAULT;
out:
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (params) {
		/* Decrease ref count for all valid shared memory pointers */
		for (n = 0; n < arg.num_params; n++)
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
            //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			if (tee_param_is_memref(params + n) &&
			    params[n].u.memref.shm)
				tee_shm_put(params[n].u.memref.shm);
		osal_free(params);
	}
	return rc;
}

static int tee_ioctl_cancel(struct tee_context *ctx,
			    struct tee_ioctl_cancel_arg __user *uarg)
{
	struct tee_ioctl_cancel_arg arg;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!ctx->teedev->desc->ops->cancel_req)
		return -EINVAL;

	if (osal_copy_from_app(&arg, uarg, sizeof(arg)))
		return -EFAULT;

	return ctx->teedev->desc->ops->cancel_req(ctx, arg.cancel_id,
						  arg.session);
}

static int
tee_ioctl_close_session(struct tee_context *ctx,
			struct tee_ioctl_close_session_arg __user *uarg)
{
	struct tee_ioctl_close_session_arg arg;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!ctx->teedev->desc->ops->close_session)
		return -EINVAL;

	if (osal_copy_from_app(&arg, uarg, sizeof(arg)))
		return -EFAULT;

	return ctx->teedev->desc->ops->close_session(ctx, arg.session);
}

static int params_to_supp(struct tee_context *ctx,
			  struct tee_ioctl_param __user *uparams,
			  size_t num_params, struct tee_param *params)
{
	size_t n;

	for (n = 0; n < num_params; n++) {
		struct tee_ioctl_param ip;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		struct tee_param *p = params + n;

		ip.attr = p->attr;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		switch (p->attr & TEE_IOCTL_PARAM_ATTR_TYPE_MASK) {
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INOUT:
			ip.a = p->u.value.a;
			ip.b = p->u.value.b;
			ip.c = p->u.value.c;
			break;
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_OUTPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INOUT:
			ip.b = p->u.memref.size;
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
            //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
			if (!p->u.memref.shm) {
				ip.a = 0;
				ip.c = (u64)-1; /* invalid shm id */
				break;
			}
			ip.a = p->u.memref.shm_offs;
			ip.c = (__u64)p->u.memref.shm->id;
			break;
		default:
			ip.a = 0;
			ip.b = 0;
			ip.c = 0;
			break;
		}

        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if (osal_copy_to_app(uparams + n, &ip, sizeof(ip)))
			return -EFAULT;
	}

	return 0;
}

static int tee_ioctl_supp_recv(struct tee_context *ctx,
			       struct tee_ioctl_buf_data_recv __user *ubuf)
{
	int rc;
	struct tee_ioctl_buf_data_recv buf;
	struct tee_iocl_supp_recv_arg __user *uarg;
	struct tee_param *params;
	u32 num_params;
	u32 func;

    /* iofunc_attr_unlock(&ctx->teedev->tcdev.iofunc_attr); */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!ctx->teedev->desc->ops->supp_recv)
		return -EINVAL;
    if (osal_copy_from_app(&buf, ubuf, sizeof(buf)))
		return -EFAULT;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (buf.buf_len > TEE_MAX_ARG_SIZE ||
	    buf.buf_len < sizeof(struct tee_iocl_supp_recv_arg))
		return -EINVAL;

    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	uarg = u64_to_user_ptr(&buf.recv);
    /* if (get_user(num_params, &uarg->num_params))
	 *     return -EFAULT; */
    num_params = uarg->num_params;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (sizeof(*uarg) + TEE_IOCTL_PARAM_SIZE(num_params) != buf.buf_len)
		return -EINVAL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	params = osal_calloc(num_params, sizeof(struct tee_param));
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (!params)
		return -ENOMEM;

	rc = params_from_user(ctx, params, num_params, uarg->params);
	if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

	rc = ctx->teedev->desc->ops->supp_recv(ctx, &func, &num_params, params);
	if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

	/* if (put_user(func, &uarg->func) ||
	 *     put_user(num_params, &uarg->num_params)) {
	 *     rc = -EFAULT;
	 *     goto out;
	 * } */
    uarg->func  = func;
    uarg->num_params = num_params;

	rc = params_to_supp(ctx, uarg->params, num_params, params);

	if (osal_copy_to_app(ubuf, &buf, sizeof(buf)))
		return -EFAULT;
out:
	osal_free(params);
    /* iofunc_attr_lock(&ctx->teedev->tcdev.iofunc_attr); */
	return rc;
}

static int params_from_supp(struct tee_param *params, size_t num_params,
			    struct tee_ioctl_param __user *uparams)
{
	size_t n;

	for (n = 0; n < num_params; n++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		struct tee_param *p = params + n;
		struct tee_ioctl_param ip;

        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if (osal_copy_from_app(&ip, uparams + n, sizeof(ip)))
			return -EFAULT;

		/* All unused attribute bits has to be zero */
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ip.attr & ~TEE_IOCTL_PARAM_ATTR_MASK)
			return -EINVAL;

		p->attr = ip.attr;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		switch (ip.attr & TEE_IOCTL_PARAM_ATTR_TYPE_MASK) {
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_OUTPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INOUT:
			/* Only out and in/out values can be updated */
			p->u.value.a = ip.a;
			p->u.value.b = ip.b;
			p->u.value.c = ip.c;
			break;
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_OUTPUT:
		case TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INOUT:
			/*
			 * Only the size of the memref can be updated.
			 * Since we don't have access to the original
			 * parameters here, only store the supplied size.
			 * The driver will copy the updated size into the
			 * original parameters.
			 */
			p->u.memref.shm = NULL;
			p->u.memref.shm_offs = 0;
			p->u.memref.size = ip.b;
			break;
		default:
			memset(&p->u, 0, sizeof(p->u));
			break;
		}
	}
	return 0;
}

static int tee_ioctl_supp_send(struct tee_context *ctx,
			       struct tee_ioctl_buf_data_send __user *ubuf)
{
	long rc;
	struct tee_ioctl_buf_data_send buf;
	struct tee_iocl_supp_send_arg __user *uarg;
	struct tee_param *params;
	u32 num_params;
	u32 ret;

    /* iofunc_attr_unlock(&ctx->teedev->tcdev.iofunc_attr); */
	/* Not valid for this driver */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!ctx->teedev->desc->ops->supp_send)
		return -EINVAL;

	if (osal_copy_from_app(&buf, ubuf, sizeof(buf)))
		return -EFAULT;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (buf.buf_len > TEE_MAX_ARG_SIZE ||
	    buf.buf_len < sizeof(struct tee_iocl_supp_send_arg))
		return -EINVAL;

	/* uarg = u64_to_user_ptr(buf.buf_ptr); */
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	uarg = u64_to_user_ptr(&buf.send);
    /* if (get_user(ret, &uarg->ret) ||
     *     get_user(num_params, &uarg->num_params))
     *     return -EFAULT; */
    ret = uarg->ret;
    num_params = uarg->num_params;

	if (sizeof(*uarg) + TEE_IOCTL_PARAM_SIZE(num_params) > buf.buf_len)
		return -EINVAL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	params = osal_calloc(num_params, sizeof(struct tee_param));
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!params)
		return -ENOMEM;

	rc = params_from_supp(params, num_params, uarg->params);
	if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

	rc = ctx->teedev->desc->ops->supp_send(ctx, ret, num_params, params);
out:
	osal_free(params);
    /* iofunc_attr_lock(&ctx->teedev->tcdev.iofunc_attr); */
	return (int)rc;
}

static long tee_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct tee_context *ctx = filp->private_data;
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	void __user *uarg = (void __user *)arg;

    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    ThreadCtl(_NTO_TCTL_IO_PRIV , 0);

	switch (cmd) {
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_VERSION:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_version(ctx, uarg);
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_SHM_ALLOC:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_shm_alloc(ctx, uarg);
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_SHM_REGISTER:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_shm_register(ctx, uarg);
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_OPEN_SESSION:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_open_session(ctx, uarg);
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_INVOKE:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_invoke(ctx, uarg);
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_CANCEL:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_cancel(ctx, uarg);
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_CLOSE_SESSION:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_close_session(ctx, uarg);
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_SUPPL_RECV:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_supp_recv(ctx, uarg);
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	case TEE_IOC_SUPPL_SEND:
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return tee_ioctl_supp_send(ctx, uarg);
	default:
		return -EINVAL;
	}
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct file_operations optee_iofunc_ops = {
	.owner = THIS_MODULE,
	.open = tee_open,
	.release = tee_release,
    .unlocked_ioctl = tee_ioctl,
};

void tee_device_put(struct tee_device *teedev)
{
    osal_mutex_lock(&teedev->mutex);
    /* Shouldn't put in this state */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (!teedev->desc) {
        teedev->num_users--;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
        if (!teedev->num_users) {
            teedev->desc = NULL;
            osal_complete(&teedev->c_no_users);
        }
    }
    osal_mutex_unlock(&teedev->mutex);
}

bool tee_device_get(struct tee_device *teedev)
{
    osal_mutex_lock(&teedev->mutex);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (!teedev->desc) {
        osal_mutex_unlock(&teedev->mutex);
        return false;
    }
    teedev->num_users++;
    osal_mutex_unlock(&teedev->mutex);
    return true;
}

static int QNX_priv_enable()
{
	int ret;
	ret = procmgr_ability(0, PROCMGR_AID_MEM_PHYS |PROCMGR_AID_IO | PROCMGR_AOP_ALLOW |
			PROCMGR_ADN_ROOT | PROCMGR_AID_EOL);
	if(ret != EOK) {
		osal_pr_err("[%s:%d] res not ok, res %d\n", __func__, __LINE__, ret);
		return ret;
	}
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	ret = ThreadCtl(_NTO_TCTL_IO_PRIV , 0);
	if(ret != EOK) {
		osal_pr_err("[%s:%d] res not ok, errno %d\n", __func__, __LINE__, errno);
		return ret;
	}
	return ret;
}

static void files_set_limit(void)
{
    struct rlimit lim;
    int x, euid = geteuid();

#if 0
    x = getrlimit(RLIMIT_NOFILE, &lim);
    if (x == 0) {
        osal_pr_err("Num fd's soft max: %d\n", lim.rlim_cur);
        printf("Num fd's hard max: %d\n", lim.rlim_max);
    } else {
        osal_pr_err("getrlimit failed (%s)!\n", strerror(errno));
        osal_pr_err("bailing out of test.\n");
        return;
    }
#endif

    /* test: max > hard */
    lim.rlim_cur = 10000;
    lim.rlim_max = 10000;
    x = setrlimit(RLIMIT_NOFILE, &lim);
    if (x != 0) {
        if (euid == 0) {
            osal_pr_err("[%s:%d] setting max > hard limit should have succeeded (euid "
             "is 0).  Err: %s\n", __func__, __LINE__, strerror(errno));
            errno = 0;
        }
    } else if (euid != 0) {
        osal_pr_err("[%s:%d] setting max > hard limit should have failed (euid "
            "is %d, not 0).\n", __func__, __LINE__, euid);
    } else {
        //do nothing
    }

    return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int main(int argc, char **argv)
{
    int ret;
	static struct optee_r *optee;
    struct platform_device *pdev;

    files_set_limit();

	if (QNX_priv_enable()) {
        osal_pr_err("[%s:%d] QNX_priv_enable failed!\n", __func__, __LINE__);
        return -EINVAL;
	}

    pdev = qnx_drv_register_device("optee", NULL, optee_probe);
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (pdev) {
		osal_pr_info("[%s:%d] pdev->name:%s, node_name:%s\n", __func__, __LINE__,
                pdev->name, pdev->dev.of_node->name);
	} else {
		osal_pr_err("[%s:%d] Can not find optee device\n", __func__, __LINE__);
        return EXIT_FAILURE;
	}

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    optee = (struct optee_r *)dev_get_drvdata(&pdev->dev);
	osal_pr_info("[%s:%d] optee_init success!\n", __func__, __LINE__);

    ret = qnx_drv_register_ops(&optee->teedev->tcdev, optee->teedev->name,
            0, &optee_iofunc_ops);
	if(ret != EOK) {
        qnx_drv_unregister(&optee->teedev->tcdev);
		osal_pr_err("[%s:%d] clnt dev init error, errno %d\n", __func__, __LINE__, errno);
		return ret;
	}

    ret = qnx_drv_register_ops_unlocked(&optee->supp_teedev->tcdev, optee->supp_teedev->name,
            1, &optee_iofunc_ops);
	if(ret != EOK) {
        qnx_drv_unregister(&optee->supp_teedev->tcdev);
		osal_pr_err("[%s:%d] supp dev init error, errno %d\n", __func__, __LINE__, errno);
		return ret;
	}
	osal_pr_info("[%s:%d] optee register success!\n", __func__, __LINE__);

    while(1) {
        osal_msleep(1000 * 10);
    }

#if 0
	osal_pr_info("[%s:%d] optee resource manager runing!\n", __func__, __LINE__);
	return EXIT_SUCCESS;
#endif
}
