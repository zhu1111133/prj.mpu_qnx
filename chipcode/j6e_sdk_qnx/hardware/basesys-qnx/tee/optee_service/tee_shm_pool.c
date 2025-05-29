/*
 * Copyright (c) 2015, Linaro Limited
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */
#include <string.h>
#include <linux/genalloc.h>
#include <linux/align.h>
#include <malloc.h>
#include <tee_drv.h>
#include "tee_private.h"
#include "tee_shm_pool.h"

#define max_t(type, x, y) ({			\
	type __max1 = (x);			\
	type __max2 = (y);			\
	__max1 > __max2 ? __max1: __max2; })

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static int shm_id = 0;

static int pool_op_gen_alloc(struct tee_shm_pool *pool, struct tee_shm *shm,
			     size_t size, size_t align) __attribute__((unused));
static int pool_op_gen_alloc(struct tee_shm_pool *pool, struct tee_shm *shm,
			     size_t size, size_t align)
{
	unsigned long va;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct gen_pool *genpool = pool->private_data;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	size_t a = max_t(size_t, align, BIT(genpool->min_alloc_order));
	struct genpool_data_align data = { .align = (int)a };
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	size_t s = roundup(size, a);

	va = gen_pool_alloc_algo(genpool, s, gen_pool_first_fit_align, &data);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    if (!va)
	    return -ENOMEM;

    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	memset((void *)va, 0, s);
	shm->kaddr = (void *)va;
	shm->paddr = gen_pool_virt_to_phys(genpool, va);
	shm->size = s;
	/*
	 * This is from a static shared memory pool so no need to register
	 * each chunk, and no need to unregister later either.
	 */
	shm->flags &= (u32)(~TEE_SHM_DYNAMIC);
	return 0;
}

static int qnx_pool_op_gen_alloc(struct tee_shm_pool *pool, struct tee_shm *shm,
			     size_t size, size_t align) __attribute__((unused));
static int qnx_pool_op_gen_alloc(struct tee_shm_pool *pool, struct tee_shm *shm,
			     size_t size, size_t align)
{
	phys_addr_t pa;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct gen_pool *genpool = pool->private_data;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	size_t a = max_t(size_t, align, BIT(genpool->min_alloc_order));
	struct genpool_data_align data = { .align = (int)a };
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	size_t s = roundup(size, a);

	pa = gen_pool_alloc_algo(genpool, s, gen_pool_first_fit_align, &data);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    if (!pa)
	    return -ENOMEM;

	shm->kaddr = (void *)qnx_gen_pool_phys_to_virt((int)(pool->fd), s, pa);
	memset((void *)shm->kaddr, 0, s);
	shm->paddr = pa;
	shm->size = s;
    shm->fd = (int)(pool->fd);
	/*
	 * This is from a static shared memory pool so no need to register
	 * each chunk, and no need to unregister later either.
	 */
	shm->flags &= (u32)(~TEE_SHM_DYNAMIC);
	return 0;
}

static int qnx_pool_op_gen_alloc_share(struct tee_shm_pool *pool, struct tee_shm *shm,
			     size_t size, size_t align)
{
    int ret;
	phys_addr_t pa;
    unsigned long va;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct gen_pool *genpool = pool->private_data;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	size_t a = max_t(size_t, align, BIT(genpool->min_alloc_order));
	struct genpool_data_align data = { .align = (int)a };
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	size_t s = roundup(size, a);

	va = gen_pool_alloc_algo(genpool, s, gen_pool_first_fit_align, &data);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    if (!va)
	    return -ENOMEM;

	pa = gen_pool_virt_to_phys(genpool, va);
    if (-1 != shm->id) {
        snprintf(shm->shm_name, sizeof(shm->shm_name), "optee_shm_%d", shm_id++);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        shm->shm_fd = shm_open(shm->shm_name, O_RDWR | O_CREAT , 0600 );
        if (shm->shm_fd < 0) {
            ret = errno;
            osal_pr_err("[%s:%d] Fail to do shm_open.\n", __func__, __LINE__);
            return -ret;
        }
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ret = shm_ctl(shm->shm_fd, SHMCTL_REVOCABLE | SHMCTL_PHYS, (uint64_t)pa, s);
        if (ret < 0) {
            close(shm->shm_fd);
            osal_pr_err("[%s:%d] Fail to do shm_ctl.\n" , __func__, __LINE__);
            return -ret;
        }
        ret = shm_create_handle(shm->shm_fd, shm->pid, O_RDWR, &shm->shm_hd, 0);
        if (ret != 0) {
            close(shm->shm_fd);
            munmap(shm->kaddr, size);
            osal_pr_err("[%s:%d] Fail to do shm_create_handle\n, __func__, __LINE__");
            return -ret;
        }
    }

    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
    shm->kaddr = (void *)va;
    memset((void *)shm->kaddr, 0, s);
	shm->paddr = pa;
	shm->size = s;
    shm->fd = (int)(pool->fd);
	/*
	 * This is from a static shared memory pool so no need to register
	 * each chunk, and no need to unregister later either.
	 */
	shm->flags &= (u32)(~TEE_SHM_DYNAMIC);
	return 0;

#if 0
    shm->shm_fd = shm_open(SHM_ANON, O_RDWR | O_CREAT , 0600 );
    if (shm->shm_fd < 0) {
        ret = errno;
        osal_pr_err("[%s:%d] Fail to do shm_open.\n", __func__, __LINE__);
        return -ret;
	}
    ret = shm_ctl(shm->shm_fd, SHMCTL_REVOCABLE | SHMCTL_ANON | SHMCTL_TYMEM, (uint64_t)pool->fd, s);
    if (ret < 0) {
        close(shm->shm_fd);
        osal_pr_err("[%s:%d] Fail to do shm_ctl.\n", __func__, __LINE__);
        return -ret;
    }
    shm->kaddr = mmap(0, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED, shm->shm_fd, 0);
    if (shm->kaddr == MAP_FAILED) {
        close(shm->shm_fd);
        osal_pr_err("[%s:%d] Fail to do mmap.\n", __func__, __LINE__);
        return -EFAULT;
	}
	memset((void *)shm->kaddr, 0, s);
	ret = shm_create_handle(shm->shm_fd, shm->pid, O_RDWR, &shm->shm_hd, 0);
	if (ret != 0) {
		close(shm->shm_fd);
		munmap(shm->kaddr, size);
		osal_pr_err("[%s:%d] Fail to do shm_create_handle\n", __func__, __LINE__);
		return -ret;
	}

    mem_offset64(shm->kaddr, NOFD, 1, &pa, 0);
	shm->paddr = pa;
	shm->size = s;
    shm->fd = pool->fd;
	/*
	 * This is from a static shared memory pool so no need to register
	 * each chunk, and no need to unregister later either.
	 */
	shm->flags &= ~TEE_SHM_DYNAMIC;
	return 0;
#endif
}

static void pool_op_gen_free(struct tee_shm_pool *pool, struct tee_shm *shm) __attribute__((unused));
static void pool_op_gen_free(struct tee_shm_pool *pool, struct tee_shm *shm)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	gen_pool_free(pool->private_data, (unsigned long)shm->kaddr,
		      shm->size);
	shm->kaddr = NULL;
}

static void qnx_pool_op_gen_free(struct tee_shm_pool *pool, struct tee_shm *shm) __attribute__((unused));
static void qnx_pool_op_gen_free(struct tee_shm_pool *pool, struct tee_shm *shm)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	gen_pool_free(pool->private_data, (unsigned long)shm->paddr,
		      shm->size);
    munmap(shm->kaddr, shm->size);
	shm->kaddr = NULL;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void qnx_pool_op_gen_free_share(struct tee_shm_pool *pool, struct tee_shm *shm)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	gen_pool_free(pool->private_data, (unsigned long)shm->kaddr,
		      shm->size);
    #if 0
    if (shm_delete_handle(shm->shm_hd) != 0) {
        osal_pr_err("[%s:%d] Fail to do delete handle\n", __func__, __LINE__);
    }
    #endif
	if(shm_revoke(shm->shm_fd, -1) != 0) {
		osal_pr_err("[%s:%d] Fail to do shm_revoke.\n", __func__, __LINE__);
	}
    #if 0
    if (munmap(shm->kaddr, shm->size) != 0) {
        osal_pr_err("Fail to do munmap.\n");
    }
    #endif
    if(close(shm->shm_fd) != 0) {
		osal_pr_err("[%s:%d] Fail to do close.\n", __func__, __LINE__);
	}
    if (shm_unlink(shm->shm_name) != 0) {
        osal_pr_err("[%s:%d] Fail to do unlink share memory", __func__, __LINE__);
    }
	shm->kaddr = NULL;
}

static void pool_op_gen_destroy_pool(struct tee_shm_pool *pool)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	gen_pool_destroy(pool->private_data);
	osal_kfree(pool);
}

static const struct tee_shm_pool_ops pool_ops_generic = {
	.alloc = qnx_pool_op_gen_alloc_share,
	.free = qnx_pool_op_gen_free_share,
	.destroy_pool = pool_op_gen_destroy_pool,
};

struct tee_shm_pool *tee_shm_pool_alloc_res_mem(unsigned long vaddr,
						phys_addr_t paddr, size_t size,
						int min_alloc_order)
{
	const size_t page_mask = PAGE_SIZE - 1;
	struct tee_shm_pool *pool;
	int rc;

	/* Start and end must be page aligned */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (paddr & page_mask || size & page_mask)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pool = osal_kzalloc(sizeof(*pool), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (!pool)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOMEM);

	pool->private_data = gen_pool_create(min_alloc_order, -1);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!pool->private_data) {
		rc = -ENOMEM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rc = gen_pool_add_virt(pool->private_data, vaddr, paddr, size, -1);
	if (rc) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		gen_pool_destroy(pool->private_data);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	pool->ops = &pool_ops_generic;

	return pool;
err:
	osal_kfree(pool);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	return ERR_PTR(rc);
}

struct tee_shm_pool *qnx_tee_shm_pool_alloc_res_mem(int fd,
						unsigned long vaddr, phys_addr_t paddr,
                        size_t size, int min_alloc_order)
{
	const size_t page_mask = PAGE_SIZE - 1;
	struct tee_shm_pool *pool;
	int rc;

	/* Start and end must be page aligned */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (paddr & page_mask || size & page_mask)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pool = osal_kzalloc(sizeof(*pool), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!pool)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOMEM);

	pool->private_data = gen_pool_create(min_alloc_order, -1);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!pool->private_data) {
		rc = -ENOMEM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rc = qnx_gen_pool_add_virt(fd, pool->private_data, vaddr, paddr, size, -1);
	if (rc) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		gen_pool_destroy(pool->private_data);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	pool->ops = &pool_ops_generic;
	pool->fd = (uint32_t)fd;

	return pool;
err:
	osal_kfree(pool);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	return ERR_PTR(rc);
}

