#ifndef HB_POWMAN_SERVICE_H
#define HB_POWMAN_SERVICE_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <sys/types.h>
#include <osal.h>

#include "rbtree.h"
#include "osal_spinlock.h"
#include "hb_powman.h"

struct hb_powman_service_data {
	osal_spinlock_t lock;
	struct rb_root client_tree;
	int32_t chid;
};

typedef struct {
	struct rb_node node;
	int32_t coid;
	int32_t pid;
	int32_t priority;
	char name[NAME_MAX_LEN];
	hb_pm_state_t cur_state;
} hb_powman_client_t;

int32_t hb_powman_client_add(struct rb_root *client_tree, hb_powman_client_t *clent);
hb_powman_client_t *hb_powman_client_search(struct rb_root *client_tree, uint32_t pid, char *client_name);
int32_t hb_powman_client_for_each(struct rb_root *client_tree, int32_t (*cb)(hb_powman_client_t *node, void *arg), void *arg);
hb_powman_client_t *hb_powman_client_delete(struct rb_root *client_tree, uint32_t pid, char *client_name);
int32_t hb_powman_client_for_each_by_priority(struct rb_root *root, int32_t (*cb)(hb_powman_client_t *node, void *arg), void *arg);

#endif
