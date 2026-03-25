#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <errno.h>
#include <linux/align.h>

#include <tee_types.h>
#include "tee_drv.h"
#include "optee_private.h"
#include "tee_private.h"
#include "linux/idr.h"

static void tee_shm_release(struct tee_device *teedev, struct tee_shm *shm)
{
	if (shm->flags & TEE_SHM_POOL) {
        teedev->pool->ops->free(teedev->pool, shm);
	} else if (shm->flags & TEE_SHM_DYNAMIC) {
		int rc = teedev->desc->ops->shm_unregister(shm->ctx, shm);

		/* if (rc) */
			/* dev_err(teedev->dev.parent, */
				/* "unregister shm %p failed: %d", shm, rc); */
		/* release_registered_pages(shm); */
        if (rc)
            osal_pr_err("[%s:%d] unregister shm %p failed: %d", __func__, __LINE__, shm, rc);
    } else {
        // do nothing
    }

	/* teedev_ctx_put(shm->ctx); */

	osal_kfree(shm);

	tee_device_put(teedev);
}

/**
 * tee_shm_get_fd() - Increase reference count and return file descriptor
 * @shm:	Shared memory handle
 * @returns user space file descriptor to shared memory
 */
int tee_shm_get_fd(struct tee_shm *shm)
{
	if (shm->id < 0)
		return -EINVAL;

	refcount_inc(&shm->refcount);

    return (int)(shm->shm_hd);
}

/**
 * tee_shm_free() - Free shared memory
 * @shm:	Handle to shared memory to free
 */
void tee_shm_free(struct tee_shm *shm)
{
	tee_shm_put(shm);
}

/**
 * tee_shm_get_pa() - Get physical address of a shared memory plus an offset
 * @shm:	Shared memory handle
 * @offs:	Offset from start of this shared memory
 * @pa:		Physical address to return
 * @returns 0 if offs is within the bounds of this shared memory, else an
 *	error code.
 */

int tee_shm_get_pa(struct tee_shm *shm, size_t offs, phys_addr_t *pa)
{
	if (offs >= shm->size)
		return -EINVAL;
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (pa)
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		*pa = shm->paddr + offs;
	return 0;
}


/**
 * tee_shm_get_va() - Get virtual address of a shared memory plus an offset
 * @shm:	Shared memory handle
 * @offs:	Offset from start of this shared memory
 * @returns virtual address of the shared memory + offs if offs is within
 *	the bounds of this shared memory, else an ERR_PTR
 */
void *tee_shm_get_va(struct tee_shm *shm, size_t offs)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!shm->kaddr)
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	if (offs >= shm->size)
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return (char *)shm->kaddr + offs;
}

static struct tee_shm *shm_alloc_helper(struct tee_context *ctx, size_t size,
					size_t align, u32 flags, int id)
{
	struct tee_device *teedev = ctx->teedev;
	struct tee_shm *shm;
	void *ret;
	int rc;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (!tee_device_get(teedev))
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);

    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (!teedev->pool) {
		/* teedev has been detached from driver */
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		ret = ERR_PTR(-EINVAL);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_dev_put;
	}

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	shm = osal_kzalloc(sizeof(*shm), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!shm) {
		ret = ERR_PTR(-ENOMEM);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_dev_put;
	}

    refcount_set(&shm->refcount, 1);
	shm->flags = flags;
	shm->id = id;
    shm->pid = ctx->peer_pid;

	/*
	 * We're assigning this as it is needed if the shm is to be
	 * registered. If this function returns OK then the caller expected
	 * to call teedev_ctx_get() or clear shm->ctx in case it's not
	 * needed any longer.
	 */
	shm->ctx = ctx;

    rc = teedev->pool->ops->alloc(teedev->pool, shm, size, align);
	if (rc) {
		ret = ERR_PTR(rc);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_kfree;
	}

	/* teedev_ctx_get(ctx); */
	return shm;
err_kfree:
	osal_kfree(shm);
err_dev_put:
	tee_device_put(teedev);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return ret;
}

/**
 * tee_shm_alloc_user_buf() - Allocate shared memory for user space
 * @ctx:	Context that allocates the shared memory
 * @size:	Requested size of shared memory
 *
 * Memory allocated as user space shared memory is automatically freed when
 * the TEE file pointer is closed. The primary usage of this function is
 * when the TEE driver doesn't support registering ordinary user space
 * memory.
 *
 * @returns a pointer to 'struct tee_shm'
 */
struct tee_shm *tee_shm_alloc_user_buf(struct tee_context *ctx, size_t size)
{
	u32 flags = (u32)(TEE_SHM_DYNAMIC | TEE_SHM_POOL);
	struct tee_device *teedev = ctx->teedev;
	struct tee_shm *shm;
	void *ret;
	int id = 0;

	osal_mutex_lock(&teedev->mutex);
    /* id = idr_alloc(&teedev->idr, NULL, 1, 0, 0); */
	if (idr_pre_get(&teedev->idr, 0) == 0) {
		osal_pr_err("[%s:%d] Fail to do get alloc idr.\n", __func__, __LINE__);
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-ENOMEM);
	}

    if (idr_get_new_above(&teedev->idr, NULL, 1, &id) != 0) {
        osal_pr_err("[%s:%d] get alloc idr failed\n", __func__, __LINE__);
    }
	osal_mutex_unlock(&teedev->mutex);
	if (id < 0)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(id);

	shm = shm_alloc_helper(ctx, size, PAGE_SIZE, flags, id);
	if (IS_ERR(shm)) {
		osal_mutex_lock(&teedev->mutex);
        idr_remove(&teedev->idr, id);
		osal_mutex_unlock(&teedev->mutex);
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-ENOMEM);
	}

	osal_mutex_lock(&teedev->mutex);
    ret = idr_replace(&teedev->idr, shm, id);
	osal_mutex_unlock(&teedev->mutex);
	if (IS_ERR(ret)) {
		tee_shm_free(shm);
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-ENOMEM);
	}

	return shm;
}

/**
 * tee_shm_alloc_kernel_buf() - Allocate shared memory for kernel buffer
 * @ctx:	Context that allocates the shared memory
 * @size:	Requested size of shared memory
 *
 * The returned memory registered in secure world and is suitable to be
 * passed as a memory buffer in parameter argument to
 * tee_client_invoke_func(). The memory allocated is later freed with a
 * call to tee_shm_free().
 *
 * @returns a pointer to 'struct tee_shm'
 */
struct tee_shm *tee_shm_alloc_kernel_buf(struct tee_context *ctx, size_t size)
{
	u32 flags = (u32)(TEE_SHM_DYNAMIC | TEE_SHM_POOL);

	return shm_alloc_helper(ctx, size, PAGE_SIZE, flags, -1);
}

/**
 * tee_shm_alloc_priv_buf() - Allocate shared memory for a privately shared
 *			      kernel buffer
 * @ctx:	Context that allocates the shared memory
 * @size:	Requested size of shared memory
 *
 * This function returns similar shared memory as
 * tee_shm_alloc_kernel_buf(), but with the difference that the memory
 * might not be registered in secure world in case the driver supports
 * passing memory not registered in advance.
 *
 * This function should normally only be used internally in the TEE
 * drivers.
 *
 * @returns a pointer to 'struct tee_shm'
 */
struct tee_shm *tee_shm_alloc_priv_buf(struct tee_context *ctx, size_t size)
{
	u32 flags = (u32)(TEE_SHM_PRIV | TEE_SHM_POOL);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return shm_alloc_helper(ctx, size, sizeof(long) * 2, flags, -1);
}

static struct tee_shm *
register_shm_helper(struct tee_context *ctx, unsigned long addr,
		    size_t length, u32 flags, int id)
{
	struct tee_device *teedev = ctx->teedev;
	struct tee_shm *shm;
	unsigned long start;
	/* size_t num_pages; */
	void *ret;
	int rc;

    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!tee_device_get(teedev))
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!teedev->desc->ops->shm_register ||
	    !teedev->desc->ops->shm_unregister) {
		/* ret = ERR_PTR(-ENOTSUPP); */
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        ret = ERR_PTR(-EFAULT);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_dev_put;
	}

    teedev_ctx_get(ctx);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	shm = osal_kzalloc(sizeof(*shm), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!shm) {
		ret = ERR_PTR(-ENOMEM);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_ctx_put;
	}

    refcount_set(&shm->refcount, 1);
	shm->flags = flags;
	shm->ctx = ctx;
	shm->id = id;
	/* addr = untagged_addr(addr); */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    start = rounddown(addr, PAGE_SIZE);
	shm->offset = (unsigned int)(addr - start);
	shm->size = length;
    /* num_pages = (roundup(addr + length, PAGE_SIZE) - start) / PAGE_SIZE;
	 * shm->pages = osal_calloc(num_pages, sizeof(*shm->pages));
	 * if (!shm->pages) {
	 *     ret = ERR_PTR(-ENOMEM);
	 *     goto err_free_shm;
	 * } */

	/* if (flags & TEE_SHM_USER_MAPPED)
	 *     rc = pin_user_pages_fast(start, num_pages, FOLL_WRITE,
	 *                  shm->pages);
	 * else
	 *     rc = shm_get_kernel_pages(start, num_pages, shm->pages);
	 * if (rc > 0)
	 *     shm->num_pages = rc;
	 * if (rc != num_pages) {
	 *     if (rc >= 0)
	 *         rc = -ENOMEM;
	 *     ret = ERR_PTR(rc);
	 *     goto err_put_shm_pages;
	 * } */

	rc = teedev->desc->ops->shm_register(ctx, shm, shm->pages,
					     shm->num_pages, start);
	if (rc) {
		ret = ERR_PTR(rc);
		/* goto err_put_shm_pages; */
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err_free_shm;
	}

	return shm;
/* err_put_shm_pages:
 *     if (flags & TEE_SHM_USER_MAPPED)
 *         unpin_user_pages(shm->pages, shm->num_pages);
 *     else
 *         shm_put_kernel_pages(shm->pages, shm->num_pages);
 *     kfree(shm->pages); */
err_free_shm:
	osal_kfree(shm);
err_ctx_put:
	teedev_ctx_put(ctx);
err_dev_put:
	tee_device_put(teedev);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return ret;
}

/**
 * tee_shm_register_user_buf() - Register a userspace shared memory buffer
 * @ctx:	Context that registers the shared memory
 * @addr:	The userspace address of the shared buffer
 * @length:	Length of the shared buffer
 *
 * @returns a pointer to 'struct tee_shm'
 */
struct tee_shm *tee_shm_register_user_buf(struct tee_context *ctx,
					  unsigned long addr, size_t length)
{
	u32 flags = (u32)(TEE_SHM_USER_MAPPED | TEE_SHM_DYNAMIC);
	struct tee_device *teedev = ctx->teedev;
	struct tee_shm *shm;
	void *ret;
	int id = 0;

	/* if (!access_ok((void __user *)addr, length))
	 *     return ERR_PTR(-EFAULT); */

	osal_mutex_lock(&teedev->mutex);
	/* id = idr_alloc(&teedev->idr, NULL, 1, 0, GFP_KERNEL); */
	if (idr_pre_get(&teedev->idr, 0) == 0) {
		osal_pr_err("[%s:%d] Fail to do get register idr.\n", __func__, __LINE__);
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-ENOMEM);
	}
    if (idr_get_new_above(&teedev->idr, NULL, 1, &id) != 0) {
        osal_pr_err("[%s:%d] get regiseter idr failed\n", __func__, __LINE__);
    }
	osal_mutex_unlock(&teedev->mutex);
	if (id < 0)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(id);

	shm = register_shm_helper(ctx, addr, length, flags, id);
	if (IS_ERR(shm)) {
		osal_mutex_lock(&teedev->mutex);
        idr_remove(&teedev->idr, id);
		osal_mutex_unlock(&teedev->mutex);
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-ENOMEM);
	}

	osal_mutex_lock(&teedev->mutex);
    ret = idr_replace(&teedev->idr, shm, id);
	osal_mutex_unlock(&teedev->mutex);
	if (IS_ERR(ret)) {
		tee_shm_free(shm);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOMEM);
	}

	return shm;
}

/**
 * tee_shm_get_from_id() - Find shared memory object and increase reference
 * count
 * @ctx:	Context owning the shared memory
 * @id:		Id of shared memory object
 * @returns a pointer to 'struct tee_shm' on success or an ERR_PTR on failure
 */
struct tee_shm *tee_shm_get_from_id(struct tee_context *ctx, int id)
{
	struct tee_device *teedev;
	struct tee_shm *shm;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!ctx)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);

	teedev = ctx->teedev;
	osal_mutex_lock(&teedev->mutex);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    shm = idr_find(&teedev->idr, id);
	/*
	 * If the tee_shm was found in the IDR it must have a refcount
	 * larger than 0 due to the guarantee in tee_shm_put() below. So
	 * it's safe to use refcount_inc().
	 */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!shm || shm->ctx != ctx)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		shm = ERR_PTR(-EINVAL);
	else
        refcount_inc(&shm->refcount);
	    osal_mutex_unlock(&teedev->mutex);
	return shm;
}

/**
 * tee_shm_put() - Decrease reference count on a shared memory handle
 * @shm:	Shared memory handle
 */
void tee_shm_put(struct tee_shm *shm)
{
	struct tee_device *teedev = shm->ctx->teedev;
	bool do_release = false;

	osal_mutex_lock(&teedev->mutex);
	if (refcount_dec_and_test(&shm->refcount)) {
		/*
		 * refcount has reached 0, we must now remove it from the
		 * IDR before releasing the mutex. This will guarantee that
		 * the refcount_inc() in tee_shm_get_from_id() never starts
		 * from 0.
		 */
		if (shm->id >= 0)
		    idr_remove(&teedev->idr, shm->id);
		do_release = true;
	}
	osal_mutex_unlock(&teedev->mutex);

	if (do_release)
	    tee_shm_release(teedev, shm);
}


