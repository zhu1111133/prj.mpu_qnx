#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <poll.h>
#include <unistd.h>
#include <string.h>
#include <alloca.h>

#include "hb_powman_service.h"

static int32_t cmp_ids(int32_t pid_1, int32_t pid_2, char *name_1, char *name_2)
{
	int r = pid_1 - pid_2;
	if (r != 0)
		return r;

	return strcmp(name_1, name_2);
}

int32_t hb_powman_client_add(struct rb_root *client_tree, hb_powman_client_t *client)
{
	struct rb_node **new = &(client_tree->rb_node), *parent = NULL;

	while (*new != NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
		hb_powman_client_t *this = rb_entry(*new, hb_powman_client_t, node);
		int32_t cmp = cmp_ids(client->pid, this->pid, client->name, this->name);

		parent = *new;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (cmp < 0)
			new = &((*new)->rb_left);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		else if (cmp > 0)
			new = &((*new)->rb_right);
		else
			return -1;
	}

	rb_link_node(&client->node, parent, new);
	rb_insert_color(&client->node, client_tree);

	return 0;
}

hb_powman_client_t *hb_powman_client_search(struct rb_root *root, uint32_t pid, char *client_name)
{
	struct rb_node *node = root->rb_node;

	if (client_name == NULL) {
		return NULL;
	}

	while (node != NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
		hb_powman_client_t *this = rb_entry(node, hb_powman_client_t, node);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int32_t cmp = cmp_ids(pid, this->pid, client_name, this->name);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (cmp < 0)
			node = node->rb_left;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		else if (cmp > 0)
			node = node->rb_right;
		else
			return this;
	}

	return NULL;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
hb_powman_client_t *hb_powman_client_delete(struct rb_root *client_tree, uint32_t pid, char *client_name)
{
	hb_powman_client_t *client = NULL;

	client = hb_powman_client_search(client_tree, pid, client_name);
	if (client == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "failed to find client %d\n", pid);
		return NULL;
	}

	rb_erase(&client->node, client_tree);

	return client;
}

int32_t hb_powman_client_for_each(struct rb_root *client_tree, int32_t (*cb)(hb_powman_client_t *node, void *arg), void *arg)
{
    struct rb_node *next;
    int32_t ret;
    int32_t err = 0;

    for (next = rb_first(client_tree); next != NULL; next = rb_next(next)) {
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        hb_powman_client_t *this = rb_entry(next, hb_powman_client_t, node);

	if (strcmp(this->name, "hb_shutdown") == 0) {
		continue;
	}
        ret = cb(this, arg);
        if (ret != 0) {
		err = ret;
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "callback function return non-zero value for client %d %s with %d\n", this->pid, this->name, ret);
		continue;
	}
    }

    return err;
}

static int32_t hb_powman_count(struct rb_root *root)
{
	int32_t count = 0;
	struct rb_node *node;

	for (node = rb_first(root); node != NULL; node = rb_next(node))
		count++;

	return count;
}

static int32_t hb_powman_collect(struct rb_root *root, hb_powman_client_t **array, int32_t max)
{
	int32_t i = 0;
	struct rb_node *node;

	for (node = rb_first(root); node != NULL && i < max; node = rb_next(node)) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		array[i++] = rb_entry(node, hb_powman_client_t, node);
	}

	return i;
}

static int32_t hb_powman_cmp_priority(void *a, void *b)
{
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	hb_powman_client_t *pa = *(hb_powman_client_t **)a;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	hb_powman_client_t *pb = *(hb_powman_client_t **)b;

	return pb->priority - pa->priority;
}
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_powman_client_for_each_by_priority(struct rb_root *root, int32_t (*cb)(hb_powman_client_t *node, void *arg), void *arg)
{
	int32_t count;
	int32_t ret;
	int32_t err = 0;
	hb_powman_client_t **list;

	count = hb_powman_count(root);
	if (count == 0) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "client tree is empty.\n");
		return -1;
	}
	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	list = osal_kzalloc(count * sizeof(*list), OSAL_KMALLOC_ATOMIC);
	if (list == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "Failed to allocate memory for client list.\n");
		return -ENOMEM;
	}

	hb_powman_collect(root, list, count);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_21_9_violation:SUPPRESS], ## violation reason SYSSW_V_21.9_01
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	qsort(list, count, sizeof(*list), hb_powman_cmp_priority);

	for (int32_t i = 0; i < count; i++) {
		HB_PM_PRINTF(HB_POWMAN_LOG_DBG, " pid=%d, priority=%d\n", list[i]->pid, list[i]->priority);
		if (strcmp(list[i]->name, "hb_shutdown") == 0) {
			continue;
		}
		ret = cb(list[i], arg);
		if (ret != 0) {
			err = ret;
			HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "callback function return non-zero value for client %d %s with %d\n", list[i]->pid, list[i]->name, ret);
			continue;
		}
	}

	osal_kfree(list);

	return err;
}
