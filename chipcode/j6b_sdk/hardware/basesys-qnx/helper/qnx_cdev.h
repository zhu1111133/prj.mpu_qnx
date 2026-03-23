
#ifndef QNX_CDEV_H
#define QNX_CDEV_H

#include "osal.h"
#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <atomic.h>

#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <devctl.h>
#include <fcntl.h>

struct file_operations;
typedef enum irqreturn irqreturn_t;
typedef irqreturn_t (*irq_handler_t)(int, void *);

#define DEFUALT_IO_SIZE 2048
#define MAX_IO_SIZE  (4*1024*1024)
#define MAX_MISC_DEVICE  128u
#define MISC_MINOR_NUM (MAX_MISC_DEVICE + BITS_PER_LONG - 1)/BITS_PER_LONG
#define DEFAULT_IRQ_PRIORITY   OSAL_THREAD_PRI_IRQ
#define DEFAULT_DISPATCH_PRIORITY  IOCTL_THREAD_PRI

typedef struct cdev_msg_s {
	struct _io_msg hdr;
	int32_t retval;
	int32_t dcmd;
	uint8_t data[0];
} cdev_msg_t;

struct comm_irq_param_s {
	struct list_head list;
	uint32_t irq;
	int32_t id;
	pthread_t tid;
	const char *name;
	irq_handler_t driver_isr;
	osal_mutex_t irq_mutex;
	volatile unsigned int_mask;
	bool running;
	void *param;
};

typedef struct qnx_cdev {
	char *name;
	int32_t minor;
	dispatch_t *dpp;
	resmgr_connect_funcs_t connect_funcs;
	resmgr_io_funcs_t io_funcs;
	resmgr_attr_t resmgr_attr;
	iofunc_attr_t iofunc_attr;
	int32_t io_size;
	int32_t id;
	int32_t single_thd;
	pthread_t io_thd;
	thread_pool_t *tpp;
	thread_pool_attr_t pool_attr;
	const struct file_operations *ops;
	pid_t pid;
	struct file file;
	struct inode inode;
	uint32_t unlocked_ioc;
} qnx_cdev_t;

extern void qnx_drv_set_irq_priority(uint32_t irq, uint32_t priority);
extern bool is_lock_init;
extern osal_mutex_t misc_mtx;
extern unsigned long misc_minors[MISC_MINOR_NUM];
extern int32_t qnx_drv_register_ops(struct qnx_cdev *cdev, const char *dev_name, dev_t dev,
				    const struct file_operations *fops);
extern int32_t qnx_drv_register(struct qnx_cdev *cdev, const char *dev_name);
extern int32_t qnx_drv_unregister(struct qnx_cdev *cdev);
extern int32_t qnx_drv_start_irqthread(uint32_t irq, const char *name, irq_handler_t driver_isr, void *data);
extern int32_t qnx_drv_register_ops_unlocked(struct qnx_cdev *cdev, const char *dev_name, dev_t dev,
				    const struct file_operations *fops);
extern int32_t qnx_drv_register_ops_locked(struct qnx_cdev *cdev, const char *dev_name, dev_t dev,
				    const struct file_operations *fops);
extern void qnx_drv_stop_irqthread(uint32_t irq);
extern struct comm_irq_param_s *find_irq_param(uint32_t irq);
extern uint32_t irq_num_to_irq_id(uint32_t irq);
#endif
