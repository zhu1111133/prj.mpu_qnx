#include "osal.h"
#include "qnx_cdev.h"

struct driver_context {
	struct qnx_cdev *cdev;
	iofunc_ocb_t ocb;
	struct file cfile;
	int32_t open_ret;
};

#define PATH_NAME_LEN 32

unsigned long misc_minors[MISC_MINOR_NUM];
osal_mutex_t misc_mtx;
bool is_lock_init = false;
static pthread_attr_t pthread_default_attr;
static osal_mutex_t default_attr_lock = PTHREAD_MUTEX_INITIALIZER;

static int32_t cdev_common_open(resmgr_context_t *ctp, io_open_t *msg,
			RESMGR_HANDLE_T *handle, void *extra)
{
	int32_t rc;
	struct driver_context *drv_ctx = NULL;
	iofunc_ocb_t *ocb;
	struct qnx_cdev *cdev = (struct qnx_cdev *)container_of(handle, struct qnx_cdev, iofunc_attr);

	drv_ctx = (struct driver_context *)calloc(1, sizeof(struct driver_context));
	if (drv_ctx == NULL) {
		osal_pr_err("%s calloc drv_ctx mem error\n", __func__);
		return ENOMEM;
	}
	drv_ctx->cdev = cdev;
	drv_ctx->cfile.f_flags = msg->connect.ioflag;
	drv_ctx->cfile.peer_pid = ctp->info.pid;
	drv_ctx->open_ret = -1;
	ocb = &drv_ctx->ocb;

	iofunc_attr_lock(&cdev->iofunc_attr);
	if ((rc = iofunc_open(ctp, msg, &cdev->iofunc_attr, 0, 0)) != EOK) {
		osal_pr_err("%s iofunc_open error, rc %d \n", __func__, rc);
		iofunc_attr_unlock (&cdev->iofunc_attr);
		goto attach_err;
	}
	rc = iofunc_ocb_attach(ctp, msg, ocb, handle, NULL);
	iofunc_attr_unlock(&cdev->iofunc_attr);
	if (rc != EOK) {
		osal_pr_err("%s Attach ocb Failed, rc %d !!\n", __func__, rc);
		goto attach_err;
	}
	ocb->reserved = (void *)drv_ctx;

	if (cdev->ops != NULL && cdev->ops->open != NULL) {
		drv_ctx->open_ret = cdev->ops->open(&cdev->inode, &drv_ctx->cfile);
		if (drv_ctx->open_ret < 0) {
			rc = -drv_ctx->open_ret;
			goto err;
		}
	}

	return EOK;
attach_err:
	free(drv_ctx);
err:
	return rc;
}

static int32_t cdev_common_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	int32_t rc = EOK;
	struct driver_context *drv_ctx = (struct driver_context *)ocb->reserved;
	struct qnx_cdev *cdev;

	if (drv_ctx == NULL) {
		return EOK;
	}

	cdev = drv_ctx->cdev;
	if (drv_ctx->open_ret == EOK) {
		if (cdev->ops != NULL && cdev->ops->release != NULL)
			rc = cdev->ops->release(&cdev->inode, &drv_ctx->cfile);
	}

	iofunc_attr_lock(&cdev->iofunc_attr);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock(&cdev->iofunc_attr);
	free(drv_ctx);
	return rc;
}

#define CALL_PRIVATE_IOCTL(func1, func2, ...) \
			((func1) ? func1(__VA_ARGS__) : ((func2) ? func2(__VA_ARGS__) : 0))

static int32_t cdev_common_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	int32_t rc = 0;
	uint16_t d_size = 0;
	struct driver_context *drv_ctx = (struct driver_context *)ocb->reserved;
	struct qnx_cdev *cdev = drv_ctx->cdev;
	uint8_t stack_buf[256] = {0};
	void *arg = NULL;

	rc = iofunc_devctl_default(ctp, msg, ocb);
	if (rc != _RESMGR_DEFAULT) {
		osal_pr_err("%s iofunc devctrl failed, rc %d \n", __func__, rc);
		return rc;
	}

	if (cdev != NULL && cdev->ops != NULL) {
		if (msg->i.nbytes > ctp->msg_max_size) {
			osal_pr_err("%s cdev(%s): iofunc data(size=%d) is larger than msg buffer(size=%ld)\n",
				__func__, cdev->name, msg->i.nbytes, ctp->msg_max_size);
			return ENOMEM;
		}

		if (cdev->unlocked_ioc != 0) {
			if (msg->i.nbytes >= 256) {
				arg = malloc(msg->i.nbytes);
				if (arg == NULL) {
					osal_pr_err("%s iofunc unlocked_ioctl alloc buf failed\n", __func__);
					return ENOMEM;
				}
			} else {
				arg = stack_buf;
			}
			memcpy(arg, (void *)_DEVCTL_DATA(msg->i), msg->i.nbytes);
			iofunc_attr_unlock(&cdev->iofunc_attr);
			rc = CALL_PRIVATE_IOCTL(cdev->ops->unlocked_ioctl, cdev->ops->compat_ioctl,
									&drv_ctx->cfile, msg->i.dcmd, (unsigned long)arg);
			iofunc_attr_lock(&cdev->iofunc_attr);
			memcpy((void *)_DEVCTL_DATA(msg->i), arg, msg->i.nbytes);
			if (arg != stack_buf)
				free(arg);
		} else {
			rc = CALL_PRIVATE_IOCTL(cdev->ops->unlocked_ioctl, cdev->ops->compat_ioctl,
									&drv_ctx->cfile, msg->i.dcmd, (unsigned long)_DEVCTL_DATA(msg->i));
		}
	}
	d_size = msg->i.nbytes;
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = rc;
	msg->o.nbytes = d_size;
	return (_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));

}

static int32_t cdev_common_msg(resmgr_context_t *ctp, io_msg_t *msg, RESMGR_OCB_T *ocb)
{
	int32_t ret = 0;
	ssize_t rc = 0;
	cdev_msg_t *io_msg;
	struct driver_context *drv_ctx = (struct driver_context *)ocb->reserved;
	struct qnx_cdev *cdev = drv_ctx->cdev;

	if (cdev == NULL) {
		return ENODEV;
	}

	io_msg = malloc(ctp->size);
	if ( io_msg == NULL) {
		return ENOMEM;
	}
	if ((ret = MsgRead(ctp->rcvid, io_msg, ctp->size, 0)) == -1) {
		osal_pr_err("%s cdev MsgRead failed, errno %d \n", __func__, errno);
		goto err;
	}

	if (cdev->unlocked_ioc != 0) {
		iofunc_attr_unlock(&cdev->iofunc_attr);
	}

	if (cdev->ops != NULL) {
		rc = CALL_PRIVATE_IOCTL(cdev->ops->unlocked_ioctl, cdev->ops->compat_ioctl,
								&drv_ctx->cfile, io_msg->dcmd, (unsigned long)io_msg->data);
	}
	if (cdev->unlocked_ioc != 0) {
		iofunc_attr_lock(&cdev->iofunc_attr);
	}

	io_msg->retval = rc;
	if ((ret = MsgReply(ctp->rcvid, 0, io_msg, ctp->size)) == -1) {
		osal_pr_err("%s cdev MsgReply failed, errno %d \n", __func__, errno);
		goto err;
	}

	ret = _RESMGR_NOREPLY;
err:
	free(io_msg);
	return ret;
}

static int32_t cdev_common_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	int32_t rc;
	int32_t nbytes;
	char *buf = NULL;
	char *tmp_buf = NULL;
	struct driver_context *drv_ctx = (struct driver_context *)ocb->reserved;
	struct qnx_cdev *cdev = drv_ctx->cdev;

	rc = iofunc_write_verify(ctp, msg, (iofunc_ocb_t*)ocb, NULL);
	if (rc != EOK) {
		return rc;
	}

	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
		return ENOSYS;

	nbytes = msg->i.nbytes;
	if (nbytes <= 0) {
		_IO_SET_WRITE_NBYTES(ctp, 0);
		return _RESMGR_NPARTS(0);
	}

	if ((sizeof(msg->i) + nbytes) > ctp->msg_max_size) {
		tmp_buf = malloc(nbytes);
		if (tmp_buf == NULL) {
			return ENOMEM;
		}

		rc = resmgr_msgread(ctp, tmp_buf, nbytes, sizeof(msg->i));
		if (rc < 0) {
			free(tmp_buf);
			return rc;
		}
		buf = tmp_buf;
	} else {
		buf = ((char *)msg) + sizeof(msg->i);
	}

	if (cdev != NULL && cdev->ops != NULL &&cdev->ops->write != NULL)
		rc = cdev->ops->write(&drv_ctx->cfile, buf, nbytes, (loff_t *)&ocb->offset);

	if (tmp_buf != NULL) {
		free(tmp_buf);
	}
	if (rc >= 0) {
		_IO_SET_WRITE_NBYTES(ctp, rc);
		return _RESMGR_NPARTS(0);
	} else {
		// return -1 with errno(-rc)
		return -rc;
	}
}

static int32_t cdev_common_read(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
	int32_t ret = 0;
	char *buf = NULL;
	int32_t nbytes = 0;
	ssize_t rc = 0;
	struct driver_context *drv_ctx = (struct driver_context *)ocb->reserved;
	struct qnx_cdev *cdev = drv_ctx->cdev;

	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK) {
		return ret;
	}

	/* check if message buffer is too short */
	nbytes = msg->i.nbytes;
	if (nbytes > ctp->msg_max_size) {
		nbytes = ctp->msg_max_size;
	}
	buf = (char *)msg;

	if (cdev != NULL && cdev->ops != NULL && cdev->ops->read != NULL)
		rc = cdev->ops->read(&drv_ctx->cfile, buf, nbytes, (loff_t *)&ocb->offset);
	if (rc >= 0) {
		_IO_SET_READ_NBYTES(ctp, rc);
		return _RESMGR_PTR(ctp, buf, rc);
	} else {
		return -rc;
	}
}

static int32_t cdev_common_poll(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
	struct driver_context *drv_ctx = (struct driver_context *)ocb->reserved;
	struct qnx_cdev *cdev = drv_ctx->cdev;
	int32_t rc = 0;
	struct poll_table_struct wait;
	wait.ctp = ctp;
	wait.msg = msg;

	if (cdev != NULL && cdev->ops != NULL && cdev->ops->poll != NULL)
		rc = cdev->ops->poll(&drv_ctx->cfile, &wait);

	return rc;
}

static int32_t cdev_common_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
	int rc;
	struct driver_context *drv_ctx = (struct driver_context *)ocb->reserved;
	struct qnx_cdev *cdev = drv_ctx->cdev;

	if (cdev != NULL && cdev->ops != NULL && cdev->ops->unblock != NULL) {
		rc = cdev->ops->unblock(&cdev->inode, &drv_ctx->cfile);
		if (rc != EOK)
			goto err;
	}

	if ((rc = iofunc_unblock_default(ctp, msg, ocb)) != _RESMGR_DEFAULT) {
		return rc;
	}
	return EOK;
err:
	return rc;
}

int32_t qnx_drv_register_ops_unlocked(struct qnx_cdev *cdev, const char *dev_name, dev_t dev,
				    const struct file_operations *fops)
{
	cdev->unlocked_ioc = 1;
	return qnx_drv_register_ops(cdev, dev_name, dev, fops);
}

int32_t qnx_drv_register_ops_locked(struct qnx_cdev *cdev, const char *dev_name, dev_t dev,
				    const struct file_operations *fops)
{
	cdev->unlocked_ioc = 0;
	return qnx_drv_register_ops(cdev, dev_name, dev, fops);
}

int32_t qnx_drv_register_ops(struct qnx_cdev *cdev, const char *dev_name, dev_t dev,
				    const struct file_operations *fops)
{
	int len = 0;
	cdev->ops = fops;
	cdev->inode.i_rdev = dev;
	cdev->inode.i_cdev = (void *)cdev;

	len = strlen(dev_name);
	if (len > 0) {
		cdev->name = calloc(1, len + 1);
		memcpy(cdev->name, dev_name, len);
	}
	return qnx_drv_register(cdev, dev_name);
}

static void init_default_attr(pthread_attr_t *attr)
{
	struct sched_param param;
	static uint32_t init_flag = 0;

	osal_mutex_lock(&default_attr_lock);
	if (init_flag == 0) {
		memset(&param, 0, sizeof(param));
		pthread_attr_init(attr);
		pthread_attr_setschedpolicy(attr, SCHED_FIFO);
		param.sched_priority = DEFAULT_DISPATCH_PRIORITY;
		pthread_attr_setschedparam(attr, &param);
		pthread_attr_setstacksize(attr, 64 * 1024);
		pthread_attr_setinheritsched(attr, PTHREAD_EXPLICIT_SCHED);
		init_flag = 1;
	}
	osal_mutex_unlock(&default_attr_lock);
}

static void *qnx_cdev_io_thread(void *data)
{
	struct qnx_cdev *cdev = (struct qnx_cdev *)data;
	dispatch_context_t *ctp;
	pthread_setname_np(0, cdev->name);
	ctp = dispatch_context_alloc(cdev->dpp);
	/* start the resource manager message loop */
	while(1) {
		if (dispatch_block(ctp) == NULL) {
			osal_pr_err("%s %s dispatch_block error\n", __func__, cdev->name);
			break;
		}
		dispatch_handler(ctp);
	}
	return NULL;
}

int32_t qnx_drv_register(struct qnx_cdev *cdev, const char *dev_name)
{
	int32_t rc = 0;
	char pathname[PATH_NAME_LEN];

	ThreadCtl(_NTO_TCTL_IO, 0);

	cdev->dpp = dispatch_create();
	if (cdev->dpp == NULL) {
		osal_pr_err("%s Unable to allocate dispatch handle\n", __func__);
		return -ENOMEM;
	}

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &cdev->connect_funcs,
					_RESMGR_IO_NFUNCS, &cdev->io_funcs);
	cdev->connect_funcs.open = cdev_common_open;
	cdev->io_funcs.read = cdev_common_read;
	cdev->io_funcs.write = cdev_common_write;
	cdev->io_funcs.devctl = cdev_common_devctl;
	cdev->io_funcs.msg = cdev_common_msg;
	cdev->io_funcs.notify = cdev_common_poll;
	cdev->io_funcs.close_ocb = cdev_common_close;
	if (cdev->ops != NULL && cdev->ops->unblock != NULL) {
		cdev->io_funcs.unblock = cdev_common_unblock;
	}

	iofunc_attr_init(&cdev->iofunc_attr, S_IFCHR | 0666, 0, 0);

	if (cdev->io_size >= DEFUALT_IO_SIZE && cdev->io_size <= MAX_IO_SIZE) {
		cdev->iofunc_attr.nbytes = cdev->io_size;
		cdev->resmgr_attr.msg_max_size = cdev->io_size;
	} else {
		cdev->iofunc_attr.nbytes = DEFUALT_IO_SIZE;
		cdev->resmgr_attr.msg_max_size = DEFUALT_IO_SIZE;
	}
	cdev->resmgr_attr.nparts_max = 1;

	rc = snprintf(pathname, PATH_NAME_LEN, "/dev/%s", dev_name);
	if (rc <= 0) {
		osal_pr_err("%s %s name create failed,\n", __func__, dev_name);
		return rc;
	}

	cdev->id = resmgr_attach(cdev->dpp, &cdev->resmgr_attr, pathname, _FTYPE_ANY, 0,
				&cdev->connect_funcs, &cdev->io_funcs, &cdev->iofunc_attr);
	if (cdev->id < 0) {
		dispatch_destroy(cdev->dpp);
		osal_pr_err("%s %s Unable to attach name (%d)\n", __func__, pathname, cdev->id);
		return -ENODEV;
	}

	if (cdev->single_thd) {
		init_default_attr(&pthread_default_attr);
		rc = pthread_create(&cdev->io_thd, &pthread_default_attr, qnx_cdev_io_thread, cdev);
		if (rc != 0) {
			osal_pr_err("%s failed to create io thread for %s \n", __func__, dev_name);
			return rc;
		}
	} else {
		cdev->pool_attr.handle = cdev->dpp;
		cdev->pool_attr.context_alloc = (void *) dispatch_context_alloc;
		cdev->pool_attr.block_func = (void *) dispatch_block;
		cdev->pool_attr.unblock_func = (void *) dispatch_unblock;
		cdev->pool_attr.handler_func = (void *) dispatch_handler;
		cdev->pool_attr.context_free = (void *) dispatch_context_free;
		cdev->pool_attr.error_func = NULL;

		if (cdev->pool_attr.attr == NULL) {
			init_default_attr(&pthread_default_attr);
			cdev->pool_attr.attr = &pthread_default_attr;
		}
		if (cdev->pool_attr.lo_water == 0U)
			cdev->pool_attr.lo_water = 1U;
		if (cdev->pool_attr.hi_water == 0U)
			cdev->pool_attr.hi_water = sysconf(_SC_NPROCESSORS_CONF);
		if (cdev->pool_attr.increment == 0U)
			cdev->pool_attr.increment = 1U;
		if (cdev->pool_attr.maximum == 0U)
			cdev->pool_attr.maximum = 50U;
		cdev->pool_attr.tid_name = cdev->name;

		if((cdev->tpp = thread_pool_create(&cdev->pool_attr,
					POOL_FLAG_CALL_BLOCK_ERRF | POOL_FLAG_CALL_HANDLE_ERRF)) == NULL ) {
			osal_pr_err( "Unable to initialize thread pool for %s .\n", dev_name);
			return -EFAULT;
		}
		thread_pool_start(cdev->tpp);
	}

	return 0;
}

int32_t qnx_drv_unregister(struct qnx_cdev *cdev)
{
	int32_t rc = 0;
	if (cdev == NULL)
		return rc;

	if (cdev->single_thd) {
		pthread_cancel(cdev->io_thd);
		pthread_join(cdev->io_thd, NULL);
	} else {
		thread_pool_destroy(cdev->tpp);
	}
	resmgr_detach(cdev->dpp, cdev->id, 0);
	dispatch_destroy(cdev->dpp);
	free(cdev->name);
	return rc;
}

#define PROCESS_IRQ_MAX 10
static osal_list_head_t g_irqhead = {&g_irqhead, &g_irqhead};
static osal_mutex_t g_irq_lock = PTHREAD_MUTEX_INITIALIZER;
struct comm_irq_param_s *find_irq_param(uint32_t irq)
{
	struct comm_irq_param_s *p = NULL;
	osal_mutex_lock(&g_irq_lock);
	osal_list_for_each_entry(p, &g_irqhead, list) {
		if (p->irq == irq) {
			osal_mutex_unlock(&g_irq_lock);
			return p;
		}
	}
	osal_mutex_unlock(&g_irq_lock);
	return NULL;
}

uint32_t irq_num_to_irq_id(uint32_t irq)
{
	struct comm_irq_param_s *irq_param = NULL;
	irq_param = find_irq_param(irq);
	if (irq_param == NULL) {
		osal_pr_err("find %d irq param failed\n", irq);
		return -1;
	}

	return irq_param->id;
}

uint32_t qnx_drv_enable_irq(uint32_t irq)
{
	struct comm_irq_param_s *irq_param = NULL;
	irq_param = find_irq_param(irq);
	if (irq_param == NULL) {
		osal_pr_err("find %d irq param failed\n", irq);
		return -ENODEV;
	}

	atomic_set(&irq_param->int_mask, 1U);
	if (irq_param->id != -1)
		InterruptUnmask(0, irq_param->id);
	return EOK;
}

uint32_t qnx_drv_disable_irq(uint32_t irq)
{
	struct comm_irq_param_s *irq_param = NULL;
	irq_param = find_irq_param(irq);
	if (irq_param == NULL) {
		osal_pr_err("find %d irq param failed\n", irq);
		return -ENODEV;
	}

	osal_mutex_lock(&irq_param->irq_mutex);
	atomic_set(&irq_param->int_mask, 0U);
	if (irq_param->id != -1)
		InterruptMask(0, irq_param->id);
	osal_mutex_unlock(&irq_param->irq_mutex);
	return EOK;
}

uint32_t qnx_drv_disable_irq_nosync(uint32_t irq)
{
	struct comm_irq_param_s *irq_param = NULL;
	irq_param = find_irq_param(irq);
	if (irq_param == NULL) {
		osal_pr_err("find %d irq param failed\n", irq);
		return -ENODEV;
	}

	atomic_set(&irq_param->int_mask, 0U);
	if (irq_param->id != -1)
		InterruptMask(0, irq_param->id);
	return EOK;
}

static void irq_thread_exit_signal_handler(int signum)
{
	pthread_exit(NULL);
}

static void *common_irq_thread(void *data)
{
	int ret;
	struct sigaction irq_sa;
	struct comm_irq_param_s *irq_param = data;

	char irq_name[PATH_NAME_LEN];

	osal_pr_dbg("register %s irq:%d\n", irq_param->name, irq_param->irq);
	ret = snprintf(irq_name, PATH_NAME_LEN, "irq-%s", irq_param->name);
	if (ret <= 0) {
		osal_pr_err("%s name create failed\n", irq_param->name);
	}
	pthread_setname_np(0, irq_name);

	memset(&irq_sa, 0, sizeof(irq_sa));
	irq_sa.sa_handler = irq_thread_exit_signal_handler;
	irq_sa.sa_flags = 0;
	if (sigaction(SIGUSR2, &irq_sa, NULL) == -1) {
		osal_pr_err("%s irq sa sigaction error %s\n", irq_param->name, strerror(errno));
		return NULL;
	}

	irq_param->id = InterruptAttachThread(irq_param->irq, _NTO_INTR_FLAGS_NO_UNMASK);
	if (irq_param->id == -1) {
		osal_pr_err("%s: Failed to InterruptAttachThread of irq:%d\n", irq_param->name, irq_param->irq);
		return NULL;
	}

	for (;;) {
		if (irq_param->running == false) {
			InterruptDetach(irq_param->id);
			return NULL;
		}
		int const rc = InterruptWait(_NTO_INTR_WAIT_FLAGS_UNMASK |
								_NTO_INTR_WAIT_FLAGS_FAST, NULL);
		if (rc == -1) {
			osal_pr_err("%s: InterruptWait error %s\n", irq_param->name, strerror(errno));
			break;
		}
		osal_mutex_lock(&irq_param->irq_mutex);
		if (irq_param->driver_isr != NULL && irq_param->int_mask == 1U)
			irq_param->driver_isr(irq_param->irq, irq_param->param);
		osal_mutex_unlock(&irq_param->irq_mutex);
	}

	return NULL;
}

int32_t qnx_drv_start_irqthread(uint32_t irq, const char *name, irq_handler_t driver_isr, void *data)
{
	int32_t ret = 0;
	struct sched_param parm;
	pthread_attr_t pattr;

	struct comm_irq_param_s *p = calloc(1, sizeof(struct comm_irq_param_s));
	if (p == NULL )
		return -ENOMEM;

	p->irq = irq;
	p->name = name;
	p->driver_isr = driver_isr;
	p->param = data;
	p->id = -1;
	p->running = true;
	osal_mutex_init(&p->irq_mutex);
	atomic_set(&p->int_mask, 1);

	ret = pthread_attr_init(&pattr);
	if (ret != 0) {
		osal_pr_err("failed to init pthread attr, ret %d\n", ret);
		free(p);
		return ret;
	}
	pthread_attr_setstacksize(&pattr, 32 * 1024);

	ret = pthread_create(&p->tid, &pattr, common_irq_thread, p);
	if (ret < 0) {
		osal_pr_err("Failed to create irq thread, ret:%d \n", ret);
		free(p);
		return ret;
	}
	osal_mutex_lock(&g_irq_lock);
	osal_list_add(&p->list, &g_irqhead);
	osal_mutex_unlock(&g_irq_lock);

	memset(&parm, 0, sizeof(parm));
	parm.sched_priority = DEFAULT_IRQ_PRIORITY;
	pthread_setschedparam(p->tid, SCHED_FIFO, &parm);

	return ret;
}

void qnx_drv_set_irq_priority(uint32_t irq, uint32_t priority)
{
	struct comm_irq_param_s *p = find_irq_param(irq);
	struct sched_param parm;

	if (p == NULL)
		return;
	memset(&parm, 0, sizeof(parm));
	parm.sched_priority = priority;
	pthread_setschedparam(p->tid, SCHED_FIFO, &parm);
}

void qnx_drv_stop_irqthread(uint32_t irq)
{
	void *retval;
	struct comm_irq_param_s *p = find_irq_param(irq);
	if (p == NULL)
		return;
	qnx_drv_disable_irq(irq);
	osal_mutex_lock(&g_irq_lock);
	osal_list_del(&p->list);
	osal_mutex_unlock(&g_irq_lock);
	p->running = false;
	pthread_kill(p->tid, SIGUSR2);
	pthread_cancel(p->tid);
	pthread_join(p->tid, &retval);
	free(p);
}
