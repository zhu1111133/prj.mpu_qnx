#include <optee_private.h>

#define NOTIFY_SIZE     64

struct notif_entry {
	struct list_head link;
	osal_complete_t c;
	u_int key;
};

static bool have_key(struct optee_r *optee, u_int key)
{
	struct notif_entry *entry;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	osal_list_for_each_entry(entry, &optee->notif.db, link)
		if (entry->key == key)
			return true;

	return false;
}

int optee_notif_wait(struct optee_r *optee, u_int key)
{
	uint64_t flags;
	struct notif_entry *entry;
	int rc = 0;

	if (key > optee->notif.max_key)
		return -EINVAL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	entry = osal_kmalloc(sizeof(*entry), OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!entry)
		return -ENOMEM;
    osal_complete_init(&entry->c);
	entry->key = key;

	osal_spin_lock_irqsave(&optee->notif.lock, &flags);

	/*
	 * If the bit is already set it means that the key has already
	 * been posted and we must not wait.
	 */
	if (osal_test_bit(key, optee->notif.bitmap)) {
		osal_clear_bit(key, optee->notif.bitmap);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	/*
	 * Check if someone is already waiting for this key. If there is
	 * it's a programming error.
	 */
	if (have_key(optee, key)) {
		rc = -EBUSY;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	osal_list_add_tail(&entry->link, &optee->notif.db);

	/*
	 * Unlock temporarily and wait for completion.
	 */
	osal_spin_unlock_irqrestore(&optee->notif.lock, &flags);
	/*
	 * wait_for_completion but allow hibernation/suspend
	 * to freeze the waiting task
	 */
	/* while (osal_complete_wait_interruptible(&entry->c))
     *     try_to_freeze(); */
    osal_complete_wait_interruptible(&entry->c);
	osal_spin_lock_irqsave(&optee->notif.lock, &flags);

	osal_list_del(&entry->link);
out:
	osal_spin_unlock_irqrestore(&optee->notif.lock, &flags);

	osal_kfree(entry);

	return rc;
}

int optee_notif_send(struct optee_r *optee, u_int key)
{
	uint64_t flags;
	struct notif_entry *entry;

	if (key > optee->notif.max_key)
		return -EINVAL;

	osal_spin_lock_irqsave(&optee->notif.lock, &flags);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	osal_list_for_each_entry(entry, &optee->notif.db, link)
		if (entry->key == key) {
            osal_complete(&entry->c);
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}

	/* Only set the bit in case there where nobody waiting */
	osal_set_bit(key, optee->notif.bitmap);
out:
	osal_spin_unlock_irqrestore(&optee->notif.lock, &flags);

	return 0;
}

/**
 * bitmap_zalloc - Allocate bitmap
 * @nbits: Number of bits
 */
static inline unsigned long *bitmap_zalloc(u_int nbits)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    return (unsigned long *)osal_calloc(1, BITS_TO_LONGS(nbits) * sizeof(unsigned long));
}

/**
 * bitmap_zalloc - Free bitmap
 * @nbits: Point of bitmap
 */
static inline void bitmap_free(unsigned long *bitmap)
{
    return osal_kfree((void *)bitmap);
}

int optee_notif_init(struct optee_r *optee, u_int max_key)
{
    osal_spin_init(&optee->notif.lock);
    osal_list_head_init(&optee->notif.db);
    optee->notif.bitmap = bitmap_zalloc(max_key);
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
    if (!optee->notif.bitmap)
        return -ENOMEM;

    optee->notif.max_key = max_key;

    return 0;
}

void optee_notif_uninit(struct optee_r *optee)
{
    bitmap_free(optee->notif.bitmap);
}
