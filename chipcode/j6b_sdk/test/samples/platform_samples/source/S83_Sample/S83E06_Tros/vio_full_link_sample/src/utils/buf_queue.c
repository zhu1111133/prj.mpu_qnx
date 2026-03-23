/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "buf_queue.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define vio_test_pr_fmt(fmt)                                                   \
  "[VIO TEST UTIL QUE]:[%s][%d]" fmt, __func__, __LINE__

buf_trans_controler *buf_trans_controler_init(uint32_t id,
                                              VIO_DATA_TYPE_E buf_type,
                                              uint32_t buf_num) {
  buf_trans_controler *me = NULL;
  if (HB_VIO_DATA_TYPE_MAX < buf_type || buf_type < HB_VIO_IPU_DS0_DATA ||
      buf_num > QUEUE_DEPTH || buf_num == 0) {
    vio_test_dbg(
        "controler create failed. pipeline %u, buf type = %d buf_num %d\n", id,
        buf_type, buf_num);
    return NULL;
  }

  me = (buf_trans_controler *)malloc(sizeof(buf_trans_controler));
  if (me != NULL) {
    memset(me, 0, sizeof(buf_trans_controler));
    me->id = id;
    me->data_type = buf_type;
    me->queue_nodes = (queue_node_t *)malloc(sizeof(queue_node_t) * buf_num);

    if (me->queue_nodes == NULL) {
      vio_test_dbg("queue_nodes create failed id = %u, buf_type = %d \n",
                   me->id, me->data_type);
      free(me);
      return NULL;
    }
    me->node_num = buf_num;
    memset(me->queue_nodes, 0, sizeof(queue_node_t) * buf_num);
    pthread_mutex_init(&(me->lock), NULL);

    for (uint32_t i = 0; i < MAX_STATE; i++) {
      me->queued_count[i] = 0;
      INIT_LIST_HEAD(&(me->buf_queue[i]));
    }

    for (uint32_t i = 0; i < buf_num; i++) {
      ((queue_node_t *)(me->queue_nodes) + i)->node_id = i;
      push_queue(me, &(((queue_node_t *)(me->queue_nodes) + i)->node), FREE);
    }
  } else {
    vio_test_dbg("pipe %u controler create failed, malloc failed !!!\n", id);
    return NULL;
  }

  vio_test_dbg(
      "buf controler create done. pipeline_id %u, buf type  %d buf_num %d\n",
      me->id, buf_type, buf_num);
  return me;
}

void buf_trans_controler_deinit(buf_trans_controler *ctl) {
  if (ctl != NULL) {
    if (ctl->queue_nodes)
      free(ctl->queue_nodes);
    pthread_mutex_destroy(&ctl->lock);
    free(ctl);
    ctl = NULL;
  }
  return;
}

int push_queue(buf_trans_controler *ctl, queue_head *node,
               trans_state_e state) {
  if (ctl == NULL || node == NULL) {
    vio_test_dbg("buf_trans_controler was null");
    return -1;
  }

  if (((queue_node_t *)node)->state == state && (state != FREE)) {
    vio_test_list_del(node);
    ctl->queued_count[state]--;
  }

  ((queue_node_t *)node)->state = state;
  vio_test_list_add_tail(&(((queue_node_t *)node)->node),
                         &ctl->buf_queue[state]);
  ctl->queued_count[state]++;
  return 0;
}

queue_head *pop_queue(buf_trans_controler *ctl, trans_state_e state) {
  queue_head *node = NULL;
  if (ctl == NULL) {
    vio_test_dbg("buf_trans_controler was NULL !!!\n");
    return NULL;
  }
  if (state == MAX_STATE) {
    vio_test_dbg("trans state was MAX_STATE !!!\n");
    return NULL;
  }
  if (vio_test_list_empty(&ctl->buf_queue[state])) {
    // vio_test_dbg("buf_dequeue(type %d) There no item queued_count = %d\n",
    // ctl->data_type, ctl->queued_count[state]);
    return NULL;
  }

  node = list_first(&ctl->buf_queue[state]);
  if (node) {
    vio_test_list_del(node);
    ctl->queued_count[state]--;
    ((queue_node_t *)node)->state = MAX_STATE;
  }
  return node;
}

int trans_buf_queue(buf_trans_controler *ctl, queue_head *node,
                           trans_state_e state) {
  if (ctl == NULL || node == NULL) {
    vio_test_dbg("buf_trans_controler or node was NULL !!!");
    return -1;
  }

  trans_state_e trans_state = ((queue_node_t *)node)->state;

  if (trans_state == MAX_STATE || state == MAX_STATE) {
    vio_test_dbg(
        "trans state was MAX_STATE, wrong usage! not allow (deque -> trans).");
    return -1;
  }
  if (vio_test_list_empty(&ctl->buf_queue[trans_state])) {
    vio_test_dbg("trans_buffer There no item, queued_count = %d",
                 ctl->queued_count[state]);
    return 0;
  }
  vio_test_list_del(node);
  ctl->queued_count[trans_state]--;

  return push_queue(ctl, node, state);
}

int queue_flush_Alltofree(buf_trans_controler *ctl) {
  queue_head *node_pos, *node_next;
  int i;
  if (ctl == NULL) {
    vio_test_dbg("buf_trans_controler was null, failed.\n");
    return -1;
  }

  for (i = (int)READY; i < (int)MAX_STATE; i++) {
    list_for_each_safe(node_pos, node_next, &ctl->buf_queue[i])
        trans_buf_queue(ctl, node_pos, FREE);
  }

  if (ctl->queued_count[FREE] != ctl->node_num) {
    vio_test_dbg("node missing type(%d) orign alloced(%d) ==> now (%d)\n",
                 (int)ctl->data_type, ctl->node_num, ctl->queued_count[FREE]);
  }
  return 0;
}
