#include <tee_types.h>
#include <linux/uuid.h>
/* #include <linux/err.h> */
#include <tee_drv.h>
#include "optee_smc.h"
#include "optee_private.h"
#include "tee_private.h"
#include <unistd.h>
#include <sys/mman.h>
/* #include <linux/type_cfg.h> */

 #define MAX_ARG_PARAM_COUNT 6

 /*
  * How much memory we allocate for each entry. This doesn't have to be a
  * single page, but it makes sense to keep at least keep it as multiples of
  * the page size.                                                                                               21  */
 #define SHM_ENTRY_SIZE      PAGE_SIZE

 /*
  * We need to have a compile time constant to be able to determine the
  * maximum needed size of the bit field.
  */
 #define MIN_ARG_SIZE        OPTEE_MSG_GET_ARG_SIZE(MAX_ARG_PARAM_COUNT)
 #define MAX_ARG_COUNT_PER_ENTRY (SHM_ENTRY_SIZE / MIN_ARG_SIZE)

 /*
  * Shared memory for argument structs are cached here. The number of
  * arguments structs that can fit is determined at runtime depending on the
  * needed RPC parameter count reported by secure world
  * (optee->rpc_param_count).
  */
 struct optee_shm_arg_entry {
     struct list_head list_node;
     struct tee_shm *shm;
     DECLARE_BITMAP(map, MAX_ARG_COUNT_PER_ENTRY);
 };

void optee_cq_wait_init(struct optee_call_queue *cq,
			struct optee_call_waiter *w)
{
	/*
	 * We're preparing to make a call to secure world. In case we can't
	 * allocate a thread in secure world we'll end up waiting in
	 * optee_cq_wait_for_completion().
	 *
	 * Normally if there's no contention in secure world the call will
	 * complete and we can cleanup directly with optee_cq_wait_final().
	 */
	osal_mutex_lock(&cq->mutex);

	/*
	 * We add ourselves to the queue, but we don't wait. This
	 * guarantees that we don't lose a completion if secure world
	 * returns busy and another thread just exited and try to complete
	 * someone.
	 */
	osal_complete_init(&w->c);
	osal_list_add_tail(&w->list_node, &cq->waiters);

	osal_mutex_unlock(&cq->mutex);
}

void optee_cq_wait_for_completion(struct optee_call_queue *cq,
				  struct optee_call_waiter *w)
{
	/*
	 * wait_for_completion but allow hibernation/suspend
	 * to freeze the waiting task
	 */
	/* while (osal_complete_wait_interruptible(&w->c))
     *     try_to_freeze(); */
    osal_complete_wait_interruptible(&w->c);

	osal_mutex_lock(&cq->mutex);

	/* Move to end of list to get out of the way for other waiters */
	osal_list_del(&w->list_node);
	osal_complete_reinit(&w->c);
	osal_list_add_tail(&w->list_node, &cq->waiters);

	osal_mutex_unlock(&cq->mutex);
}

/**
 *	completion_done - Test to see if a completion has any waiters
 *	@x:	completion structure
 *
 *	Return: 0 if there are waiters (wait_for_completion() in progress)
 *		 1 if there are no waiters.
 *
 *	Note, this will always return true if complete_all() was called on @X.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
bool completion_done(osal_complete_t *x)
{
	/* unsigned long flags; */

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (!(x->done))
		return false;

	/*
	 * If ->done, we need to wait for complete() to release ->wait.lock
	 * otherwise we can end up freeing the completion before complete()
	 * is done referencing it.
	 */
	/* osal_raw_spin_lock_irqsave(&x->wait.lock, flags); */
	/* osal_raw_spin_unlock_irqrestore(&x->wait.lock, flags); */
	return true;
}

static void optee_cq_complete_one(struct optee_call_queue *cq)
{
	struct optee_call_waiter *w;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	osal_list_for_each_entry(w, &cq->waiters, list_node) {
		if (!completion_done(&w->c)) {
            osal_complete(&w->c);
            break;
		}
	}
}

void optee_cq_wait_final(struct optee_call_queue *cq,
			 struct optee_call_waiter *w)
{
	/*
	 * We're done with the call to secure world. The thread in secure
	 * world that was used for this call is now available for some
	 * other task to use.
	 */
	osal_mutex_lock(&cq->mutex);

	/* Get out of the list */
	osal_list_del(&w->list_node);

	/* Wake up one eventual waiting task */
	optee_cq_complete_one(cq);

	/*
	 * If we're completed we've got a completion from another task that
	 * was just done with its call to secure world. Since yet another
	 * thread now is available in secure world wake up another eventual
	 * waiting task.
	 */
	if (completion_done(&w->c)) {
	    optee_cq_complete_one(cq);
    }

	osal_mutex_unlock(&cq->mutex);
}


/* Requires the filpstate mutex to be held */
static struct optee_session *find_session(struct optee_context_data *ctxdata,
					  u32 session_id)
{
	struct optee_session *sess;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	osal_list_for_each_entry(sess, &ctxdata->sess_list, list_node)
		if (sess->session_id == session_id)
			return sess;

	return NULL;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int tee_session_calc_client_uuid(uuid_t *uuid, u32 connection_method,
				const u8 connection_data[TEE_IOCTL_UUID_LEN])
{
    //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uuid_t uuid_null_r = {0};

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (connection_method == TEE_IOCTL_LOGIN_PUBLIC) {
		/* Nil UUID to be passed to TEE environment */
		uuid_copy(uuid, &uuid_null_r);
		return 0;
	} else {
		osal_pr_err("[%s:%d] Not support method, %d\n", __func__, __LINE__, connection_method);
		return -1;
	}
}

void optee_shm_arg_cache_init(struct optee_r *optee, u32 flags)
{
    osal_list_head_init(&optee->shm_arg_cache.shm_args);
    osal_mutex_init(&optee->shm_arg_cache.mutex);
    optee->shm_arg_cache.flags = flags;
}

void optee_shm_arg_cache_uninit(struct optee_r *optee)
{
    struct list_head *head = &optee->shm_arg_cache.shm_args;
    struct optee_shm_arg_entry *entry;

    osal_mutex_destroy(&optee->shm_arg_cache.mutex);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    while (!osal_list_empty(head)) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        entry = osal_list_first_entry(head, struct optee_shm_arg_entry,
                     list_node);
        osal_list_del(&entry->list_node);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (osal_find_first_bit(entry->map, MAX_ARG_COUNT_PER_ENTRY) !=
             MAX_ARG_COUNT_PER_ENTRY) {
            osal_pr_err("[%s:%d] Freeing non-free entry\n", __func__, __LINE__);
        }
        tee_shm_free(entry->shm);
        //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
        free(entry);
    }
}

size_t optee_msg_arg_size(size_t rpc_param_count)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	size_t sz = OPTEE_MSG_GET_ARG_SIZE(MAX_ARG_PARAM_COUNT);

	if (rpc_param_count)
		sz += OPTEE_MSG_GET_ARG_SIZE(rpc_param_count);

	return sz;
}


/**
 * optee_get_msg_arg() - Provide shared memory for argument struct
 * @ctx:	Caller TEE context
 * @num_params:	Number of parameter to store
 * @entry_ret:	Entry pointer, needed when freeing the buffer
 * @shm_ret:	Shared memory buffer
 * @offs_ret:	Offset of argument strut in shared memory buffer
 *
 * @returns a pointer to the argument struct in memory, else an ERR_PTR
 */
struct optee_msg_arg *optee_get_msg_arg(struct tee_context *ctx,
					size_t num_params,
					struct optee_shm_arg_entry **entry_ret,
					struct tee_shm **shm_ret,
					u_int *offs_ret)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
	size_t sz = optee_msg_arg_size(optee->rpc_param_count);
	struct optee_shm_arg_entry *entry;
	struct optee_msg_arg *ma;
	size_t args_per_entry;
	u_long bit;
	u_int offs;
	void *res;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (num_params > MAX_ARG_PARAM_COUNT)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);

	if (optee->shm_arg_cache.flags & OPTEE_SHM_ARG_SHARED)
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		args_per_entry = SHM_ENTRY_SIZE / sz;
	else
		args_per_entry = 1;

	osal_mutex_lock(&optee->shm_arg_cache.mutex);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	osal_list_for_each_entry(entry, &optee->shm_arg_cache.shm_args, list_node) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        bit = osal_find_first_zero_bit(entry->map, MAX_ARG_COUNT_PER_ENTRY);
        if (bit < args_per_entry)
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
            goto have_entry;
	}

	/*
	 * No entry was found, let's allocate a new.
	 */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	entry = osal_kzalloc(sizeof(*entry), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!entry) {
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		res = ERR_PTR(-ENOMEM);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	if (optee->shm_arg_cache.flags & OPTEE_SHM_ARG_ALLOC_PRIV)
		res = tee_shm_alloc_priv_buf(ctx, SHM_ENTRY_SIZE);
	else
		res = tee_shm_alloc_kernel_buf(ctx, SHM_ENTRY_SIZE);

	if (IS_ERR(res)) {
		osal_kfree(entry);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	entry->shm = res;
	osal_list_add(&entry->list_node, &optee->shm_arg_cache.shm_args);
	bit = 0;

have_entry:
	offs = (u_int)(bit * sz);
	res = tee_shm_get_va(entry->shm, offs);
	if (IS_ERR(res))
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ma = res;
	osal_set_bit((uint32_t)bit, entry->map);
	memset(ma, 0, sz);
	ma->num_params = (u32)num_params;
	*entry_ret = entry;
	*shm_ret = entry->shm;
	*offs_ret = offs;
out:
	osal_mutex_unlock(&optee->shm_arg_cache.mutex);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return res;
}

/**
 * optee_free_msg_arg() - Free previsouly obtained shared memory
 * @ctx:	Caller TEE context
 * @entry:	Pointer returned when the shared memory was obtained
 * @offs:	Offset of shared memory buffer to free
 *
 * This function frees the shared memory obtained with optee_get_msg_arg().
 */
void optee_free_msg_arg(struct tee_context *ctx,
			struct optee_shm_arg_entry *entry, u_int offs)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
	size_t sz = optee_msg_arg_size(optee->rpc_param_count);
	u_long bit;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (offs > SHM_ENTRY_SIZE || offs % sz) {
		osal_pr_err("[%s:%d] Invalid offs %u\n", __func__, __LINE__, offs);
		return;
	}
	bit = offs / sz;

	osal_mutex_lock(&optee->shm_arg_cache.mutex);

	if (!osal_test_bit((uint32_t)bit, entry->map))
		osal_pr_err("[%s:%d] Bit pos %lu is already free\n", __func__, __LINE__, bit);
	osal_clear_bit((uint32_t)bit, entry->map);

	osal_mutex_unlock(&optee->shm_arg_cache.mutex);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int optee_open_session(struct tee_context *ctx,
		       struct tee_ioctl_open_session_arg *arg,
		       struct tee_param *param)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
	struct optee_context_data *ctxdata = ctx->data;
	struct optee_shm_arg_entry *entry = NULL;
	struct tee_shm *shm;
	struct optee_msg_arg *msg_arg;
	struct optee_session *sess = NULL;
	uuid_t client_uuid;
	u_int offs = 0;
	int rc;

	/* +2 for the meta parameters added below */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_04
	msg_arg = optee_get_msg_arg(ctx, (size_t)(arg->num_params + 2),
				    &entry, &shm, &offs);
	if (IS_ERR(msg_arg))
		return (int)(PTR_ERR(msg_arg));

	msg_arg->cmd = OPTEE_MSG_CMD_OPEN_SESSION;
	msg_arg->cancel_id = arg->cancel_id;

	/*
	 * Initialize and add the meta parameters needed when opening a
	 * session.
	 */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	msg_arg->params[0].attr = OPTEE_MSG_ATTR_TYPE_VALUE_INPUT |
				  OPTEE_MSG_ATTR_META;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	msg_arg->params[1].attr = OPTEE_MSG_ATTR_TYPE_VALUE_INPUT |
				  OPTEE_MSG_ATTR_META;
    //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	memcpy(&msg_arg->params[0].u.value, arg->uuid, sizeof(arg->uuid));
	msg_arg->params[1].u.value.c = arg->clnt_login;

	rc = tee_session_calc_client_uuid(&client_uuid, arg->clnt_login,
					  arg->clnt_uuid);
	if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	export_uuid(msg_arg->params[1].u.octets, &client_uuid);

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	rc = optee->ops->to_msg_param(optee, msg_arg->params + 2,
				      arg->num_params, param);
	if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = osal_kzalloc(sizeof(*sess), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!sess) {
		rc = -ENOMEM;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

    //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	if (optee->ops->do_call_with_arg(ctx, shm, offs)) {
		msg_arg->ret = TEEC_ERROR_COMMUNICATION;
		msg_arg->ret_origin = TEEC_ORIGIN_COMMS;
	}

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (msg_arg->ret == TEEC_SUCCESS) {
		/* A new session has been created, add it to the list. */
		sess->session_id = msg_arg->session;
		osal_mutex_lock(&ctxdata->mutex);
		osal_list_add(&sess->list_node, &ctxdata->sess_list);
		osal_mutex_unlock(&ctxdata->mutex);
	} else {
		osal_kfree(sess);
	}

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (optee->ops->from_msg_param(optee, param, arg->num_params,
				       msg_arg->params + 2)) {
		arg->ret = TEEC_ERROR_COMMUNICATION;
		arg->ret_origin = TEEC_ORIGIN_COMMS;
		/* Close session again to avoid leakage */
		optee_close_session(ctx, msg_arg->session);
	} else {
		arg->session = msg_arg->session;
		arg->ret = msg_arg->ret;
		arg->ret_origin = msg_arg->ret_origin;
	}
out:
	optee_free_msg_arg(ctx, entry, offs);

	return rc;
}

int optee_close_session_helper(struct tee_context *ctx, u32 session)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
    struct optee_shm_arg_entry *entry = NULL;
    struct optee_msg_arg *msg_arg;
    struct tee_shm *shm = NULL;
    u_int offs = 0;

    msg_arg = optee_get_msg_arg(ctx, 0, &entry, &shm, &offs);
    if (IS_ERR(msg_arg))
        return (int)(PTR_ERR(msg_arg));

    msg_arg->cmd = OPTEE_MSG_CMD_CLOSE_SESSION;
    msg_arg->session = session;
    optee->ops->do_call_with_arg(ctx, shm, offs);

    optee_free_msg_arg(ctx, entry, offs);

    return 0;
}

int optee_close_session(struct tee_context *ctx, u32 session)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_context_data *ctxdata = ctx->data;
	struct optee_session *sess;

	/* Check that the session is valid and remove it from the list */
	osal_mutex_lock(&ctxdata->mutex);
	sess = find_session(ctxdata, session);
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (sess)
		osal_list_del(&sess->list_node);
	osal_mutex_unlock(&ctxdata->mutex);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!sess)
		return -EINVAL;
	osal_kfree(sess);

	return optee_close_session_helper(ctx, session);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int optee_invoke_func(struct tee_context *ctx, struct tee_ioctl_invoke_arg *arg,
		      struct tee_param *param)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_context_data *ctxdata = ctx->data;
	struct optee_shm_arg_entry *entry = NULL;
	struct optee_msg_arg *msg_arg;
	struct optee_session *sess;
	struct tee_shm *shm = NULL;
	u_int offs = 0;
	int rc;

	/* Check that the session is valid */
	osal_mutex_lock(&ctxdata->mutex);
	sess = find_session(ctxdata, arg->session);
	osal_mutex_unlock(&ctxdata->mutex);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!sess)
		return -EINVAL;

	msg_arg = optee_get_msg_arg(ctx, arg->num_params,
				    &entry, &shm, &offs);
	if (IS_ERR(msg_arg))
		return (int)(PTR_ERR(msg_arg));
	msg_arg->cmd = OPTEE_MSG_CMD_INVOKE_COMMAND;
	msg_arg->func = arg->func;
	msg_arg->session = arg->session;
	msg_arg->cancel_id = arg->cancel_id;

	rc = optee->ops->to_msg_param(optee, msg_arg->params, arg->num_params,
				      param);
	if (rc)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

	if (optee->ops->do_call_with_arg(ctx, shm, offs)) {
		msg_arg->ret = TEEC_ERROR_COMMUNICATION;
		msg_arg->ret_origin = TEEC_ORIGIN_COMMS;
	}

	if (optee->ops->from_msg_param(optee, param, arg->num_params,
				       msg_arg->params)) {
		msg_arg->ret = TEEC_ERROR_COMMUNICATION;
		msg_arg->ret_origin = TEEC_ORIGIN_COMMS;
	}

	arg->ret = msg_arg->ret;
	arg->ret_origin = msg_arg->ret_origin;
out:
	optee_free_msg_arg(ctx, entry, offs);
	return rc;
}

int optee_cancel_req(struct tee_context *ctx, u32 cancel_id, u32 session)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_r *optee = (struct optee_r *)dev_get_drvdata(&ctx->teedev->dev);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct optee_context_data *ctxdata = ctx->data;
	struct optee_shm_arg_entry *entry = NULL;
	struct optee_msg_arg *msg_arg;
	struct optee_session *sess;
	struct tee_shm *shm = NULL;
	u_int offs = 0;

	/* Check that the session is valid */
	osal_mutex_lock(&ctxdata->mutex);
	sess = find_session(ctxdata, session);
	osal_mutex_unlock(&ctxdata->mutex);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!sess)
		return -EINVAL;

	msg_arg = optee_get_msg_arg(ctx, 0, &entry, &shm, &offs);
	if (IS_ERR(msg_arg))
		return (int)(PTR_ERR(msg_arg));

	msg_arg->cmd = OPTEE_MSG_CMD_CANCEL;
	msg_arg->session = session;
	msg_arg->cancel_id = cancel_id;
	optee->ops->do_call_with_arg(ctx, shm, offs);

	optee_free_msg_arg(ctx, entry, offs);
	return 0;
}
