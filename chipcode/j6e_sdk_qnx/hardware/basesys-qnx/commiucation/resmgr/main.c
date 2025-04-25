// #include "osal.h"
#include "comm.h"
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>

static comm_device_t *comm_dev;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
extern char *__progname;

static ssize_t hobot_comm_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	int32_t nbytes = 0;
	uintptr_t *buf = NULL;
	struct qnx_cdev_comm *cdev;
	uint32_t ret = -1;

	comm_device_t *comm_dev = (comm_device_t *)ocb->reserved;
	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK)
	{
		COMM_SAFETY_LOGE(comm_dev, "Read verify failed ...\n");
		return ret;
	}
	COMM_SAFETY_LOGD(comm_dev, "Reading ...\n");

	nbytes = msg->i.nbytes;
	cdev = &comm_dev->cdev;

	nbytes = nbytes > comm_dev->size ? comm_dev->size : nbytes;
	buf = (uintptr_t *)msg;

	(void)pthread_mutex_lock(&comm_dev->lock);
	memcpy(buf, comm_dev->str, nbytes);
	(void)pthread_mutex_unlock(&comm_dev->lock);

	_IO_SET_READ_NBYTES(ctp, nbytes);

	COMM_SAFETY_LOGD(comm_dev, "Reading done ...\n");

	return _RESMGR_PTR(ctp, buf, nbytes);
}

static ssize_t hobot_comm_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	uint32_t nbytes = 0;
	char *buf = NULL;
	char *tmp_buf = NULL;
	uint32_t ret = -1;

	comm_device_t *comm_dev = (comm_device_t *)ocb->reserved;

	COMM_SAFETY_LOGE(comm_dev, "Not support write operation\n");
	return -EIO;

	/* Verify a client's write access to a resource */
	ret = iofunc_write_verify(ctp, msg, (iofunc_ocb_t *)ocb, NULL);
	if (ret != EOK)
	{
		COMM_SAFETY_LOGE(comm_dev, "Writing failed...\n");
		return ret;
	}
	COMM_SAFETY_LOGD(comm_dev, "Writing ...\n");

	nbytes = msg->i.nbytes;
	if (nbytes <= 0)
	{
		_IO_SET_WRITE_NBYTES(ctp, 0);
		return _RESMGR_NPARTS(0);
	}

	if ((sizeof(msg->i) + nbytes) > ctp->msg_max_size)
	{
		COMM_SAFETY_LOGI(comm_dev, "nbytes is too large, Cropping...\n");
		tmp_buf = malloc(nbytes);
		if (tmp_buf == NULL)
		{
			return -ENOMEM;
		}

		ret = resmgr_msgread(ctp, tmp_buf, nbytes, sizeof(msg->i));
		if (ret < 0)
		{
			free(tmp_buf);
			return ret;
		}
		buf = tmp_buf;
	}
	else
	{
		buf = ((uint8_t *)msg) + sizeof(msg->i);
	}

	(void)pthread_mutex_lock(&comm_dev->lock);
	memcpy(comm_dev->str, buf, nbytes);
	(void)pthread_mutex_unlock(&comm_dev->lock);

	if (tmp_buf != NULL)
	{
		free(tmp_buf);
	}
	if (nbytes > 0)
	{
		COMM_SAFETY_LOGD(comm_dev, "Writing done.\n");
		_IO_SET_WRITE_NBYTES(ctp, nbytes);
		return _RESMGR_NPARTS(0);
	}
	return -EIO;
}

static uint32_t hobot_comm_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	comm_device_t *comm_dev = NULL;
	qnx_cdev_t *cdev;
	iofunc_ocb_t *ocb;
	uint32_t ret = -1;

	comm_dev = (comm_device_t *)handle;
	cdev = &comm_dev->cdev;

	ocb = (iofunc_ocb_t *)calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL)
	{
		return -ENOMEM;
	}

	COMM_SAFETY_LOGD(comm_dev, "Device open ...\n");
	ocb->reserved = (void *)comm_dev;

	ret = iofunc_ocb_attach(ctp, msg, ocb, &cdev->hdr, NULL);
	if (ret != 0)
	{
		COMM_SAFETY_LOGE(comm_dev, "iofunc_ocb_attach error.\n");
		free(ocb);
		return ret;
	}

	return EOK;
}

static int32_t hobot_comm_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	comm_device_t *comm_dev = (comm_device_t *)ocb->reserved;

	COMM_SAFETY_LOGD(comm_dev, "Device close ...\n");
	iofunc_ocb_detach(ctp, ocb);
	free(ocb);
	return EOK;
}

uint32_t register_cdev(comm_device_t *comm_dev)
{
	uint32_t ret = -1;
	qnx_cdev_t *cdev;
	uint32_t device_id;
	char path_and_name[MAX_NAME_LEN] = {'\0'};

	if (-1 == ThreadCtl(_NTO_TCTL_IO, 0))
	{
		COMM_SAFETY_LOGE(comm_dev, "ThreadCtl failed: %s.\n", SLOG2_FA_STRING(strerror(errno)));
		return -EIO;
	}

	cdev = &comm_dev->cdev;

	cdev->dpp = dispatch_create();

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &cdev->co_funcs,
					 _RESMGR_IO_NFUNCS, &cdev->io_funcs);

	cdev->name = comm_dev->dev_name;

	cdev->co_funcs.open = hobot_comm_open;
	cdev->io_funcs.read = hobot_comm_read;
	cdev->io_funcs.write = hobot_comm_write;
	cdev->io_funcs.close_ocb = hobot_comm_close;

	if (name_attach(NULL, cdev->name, 0) == NULL)
	{
		COMM_SAFETY_LOGE(comm_dev, "device '%s' attach error!\n", SLOG2_FA_STRING(cdev->name));
		return -EIO;
	}

	iofunc_attr_init(&cdev->hdr, S_IFCHR | 0666, NULL, NULL);

	IOFUNC_NOTIFY_INIT(cdev->notify);
	memset(&cdev->rattr, 0, sizeof(cdev->rattr));
	cdev->rattr.msg_max_size = comm_dev->size; // max size of a message
	cdev->hdr.nbytes = MAX_MSG_SIZE;

	snprintf(path_and_name, sizeof(path_and_name), "/dev/%s", cdev->name);

	device_id = resmgr_attach(cdev->dpp, &cdev->rattr, path_and_name,
							  _FTYPE_ANY, 0, &cdev->co_funcs, &cdev->io_funcs, comm_dev);

	if (device_id == -1)
	{
		COMM_SAFETY_LOGE(comm_dev, "couldn't attach pathname, error: %s\n", SLOG2_FA_STRING(strerror(errno)));
		ret = dispatch_destroy(cdev->dpp);
		if (ret == -1)
		{
			COMM_SAFETY_LOGE(comm_dev, "Dispatch wasn't destroyed, bad dispatch handle.\n");
		}
		return -EINVAL;
	}
	cdev->id = device_id;

	cdev->ctp = dispatch_context_alloc(cdev->dpp);
	if (cdev->ctp == NULL)
	{
		COMM_SAFETY_LOGE(comm_dev, "Dev %s register failed!\n", SLOG2_FA_STRING(cdev->name));
		ret = resmgr_detach(cdev->dpp, device_id, 0);
		if (ret == -1)
		{
			COMM_SAFETY_LOGE(comm_dev, "Failed to remove pathname from the pathname space.\n");
		}
		ret = dispatch_destroy(cdev->dpp);
		if (ret == -1)
		{
			COMM_SAFETY_LOGE(comm_dev, "Dispatch wasn't destroyed, bad dispatch handle.\n");
		}
		return -EXIT_FAILURE;
	}
	COMM_SAFETY_LOGI(comm_dev, "Dev %s registered @%s with id %d\n", SLOG2_FA_STRING(cdev->name),
					 SLOG2_FA_STRING(path_and_name), SLOG2_FA_SIGNED(cdev->id));

	return EOK;
}

uint32_t comm_init()
{
	comm_dev = (comm_device_t *)malloc(sizeof(comm_device_t));
	if (comm_dev == NULL)
	{
		fprintf(stderr, "malloc comm_dev failed\n");
		return -ENOMEM;
	}

	comm_dev->comm_base = SHARE_MEM_BASE;
	comm_dev->dev_name = DEV_NAME;
	comm_dev->lock = lock;
	comm_dev->size = SHARE_MEM_LEN;
	comm_dev->str = (void *)mmap_device_io(comm_dev->size, comm_dev->comm_base);

	comm_dev->buffer_config.buffer_set_name = __progname;
	comm_dev->buffer_config.num_buffers = 2;
	comm_dev->buffer_config.verbosity_level = LOG_LEVEL;
	comm_dev->buffer_config.buffer_config[0].buffer_name = "high";
	comm_dev->buffer_config.buffer_config[0].num_pages = 1;
	comm_dev->buffer_config.buffer_config[1].buffer_name = "low";
	comm_dev->buffer_config.buffer_config[1].num_pages = 7;

	if (-1 == slog2_register(&comm_dev->buffer_config, comm_dev->buffer_handle, 0))
	{
		fprintf(stderr, "Error registering slogger2 buffer!\n");
		return -EPERM;
	}
	COMM_SAFETY_LOGI(comm_dev, "Init OK\n");

	return EOK;
}

int main(int argc, char *argv[])
{
	int ret = -1;

	if (comm_init() != 0)
	{
		fprintf(stderr, "init failed\n");
		return -EPERM;
	}

	if (register_cdev(comm_dev) != EOK)
	{
		COMM_SAFETY_LOGE(comm_dev, "regisiter cdev failed\n");
		return -EPERM;
	}

	while (1)
	{
		if (dispatch_block(comm_dev->cdev.ctp) == NULL)
		{
			break;
		}
		dispatch_handler(comm_dev->cdev.ctp);
	}

	pthread_mutex_destroy(&comm_dev->lock);
	munmap_device_io(comm_dev->str, comm_dev->size);
	free(comm_dev);

	return EOK;
}