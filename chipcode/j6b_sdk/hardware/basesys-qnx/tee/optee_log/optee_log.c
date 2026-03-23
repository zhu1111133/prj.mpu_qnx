/*
 * Horizon Robotics
 *
 *  Copyright (C) 2021 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: honggen.lv<honggen.lv@horizon.ai>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include "./optee_log.h"

#include <sys/iofunc.h>
#include <sys/procmgr.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <devctl.h>
#include <fcntl.h>
#include <time.h>
#include <errno.h>
#include <sys/mman.h>

#include "./bitops.h"
#include "./os_adapt.h"

#define LOG_MODIFY_TIMEOUT  5000
#define OPTEE_LOG_DEV	"/dev/optee_log_dev"

#define OPTEE_LOG_DEV_AVAILABLE		0

#define LOG_HANDLE_SIZE sizeof(struct hobot_log_handle)

struct hobot_log_dev {
	struct hobot_log_handle *handle;
	unsigned long *status;
	unsigned long available;
	unsigned int buf_len;
	unsigned int map_size;
};

static struct hobot_log_dev g_log_dev = {NULL, NULL, 0, 0, 0};

static resmgr_connect_funcs_t connect_funcs;
static resmgr_io_funcs_t io_funcs;
static iofunc_attr_t attr;
static dispatch_t *dpp;

static void optee_smccc_smc(unsigned long a0, unsigned long a1,
                unsigned long a2, unsigned long a3,
                unsigned long a4, unsigned long a5,
                unsigned long a6, unsigned long a7,
                struct arm_smccc_res *res)
{
    arm_smccc_smc(a0, a1, a2, a3, a4, a5, a6, a7, res);
}

static int optee_log_handle_check(struct hobot_log_dev *dev)
{
	if(NULL == dev || NULL == dev->handle || 0 == dev->buf_len) {
		pr_err("optee log handle is hot inited \n");
		return -EINVAL;
	}

	if(dev->handle->rp >= dev->buf_len || dev->handle->wp >= dev->buf_len) {
		pr_err("optee log handle is invalid !\n");
		return -EINVAL;
	}

	return 0;
}

static int optee_get_log(struct hobot_log_dev *dev, char __user *buf, int len)
{
	int rp = 0, data_ops = 0, wp = 0, log_len = 0, ret = 0;
	char *ptr = buf;
	int offset = 0, blank_len = 0, after_len = 0, before_len = 0, i = 0;

	if(NULL == dev || NULL == dev->handle) {
		pr_err("optee dev not inited !\n");
		return -EINVAL;
	}

	rp = READ_ONCE(dev->handle->rp);
	wp = READ_ONCE(dev->handle->wp);
	if(!dev->buf_len || rp >= dev->buf_len || wp >= dev->buf_len) {
		pr_err("optee log handle invalid !\n");
		return -EINVAL;
	}

	if (rp + 1 == wp) {  ///< empty
		return 0;
	}

	if (rp < wp) {
		log_len = wp - rp - 1;
	} else {
		log_len = wp + dev->buf_len - rp - 1;
	}

	if (len > log_len) {
		len = log_len;
	}

	data_ops = rp + 1;
	if (data_ops >= dev->buf_len) {
		data_ops -= dev->buf_len;
	}

	offset = (data_ops % 8);  ///< addr 8bits align
	if(offset != 0) {
		while (((unsigned long)ptr % 8) != offset) {
			*ptr = ' ';
			ptr++;
			blank_len++;
		}
		if (len <= blank_len) {
			return len;
		}

		len = len - blank_len;
		before_len = (8 - offset > len) ? len: 8 - offset;

		for(i = 0; i < before_len; i++) {
			*ptr = dev->handle->log_buf[data_ops];
			data_ops += 1;
			ptr++;
		}

		if(len == before_len) {
			goto out;
		}

		if (data_ops >= dev->buf_len) {
			data_ops -= dev->buf_len;
		}

		len = len - before_len;
	}

	after_len = len % 8;
	len = len - after_len;
	if (len > 0) {
		if (data_ops + len >= dev->buf_len) {
			ret = copy_to_user(ptr, &dev->handle->log_buf[data_ops], dev->buf_len - data_ops);
			if (ret < 0) {
				pr_err("copy data to user failed \n");
				goto fail;
			}
			ret = copy_to_user(ptr + dev->buf_len - data_ops, &dev->handle->log_buf[0],  len + data_ops - dev->buf_len);
		} else {
			ret = copy_to_user(ptr, &dev->handle->log_buf[data_ops], len);
		}
		if (ret < 0) {
			pr_err("copy data to user failed \n");
			goto fail;
		}
		data_ops += len;
		if (data_ops >= dev->buf_len) {
			data_ops -= dev->buf_len;
		}
	}

	if(after_len) {
		for(i = 0; i < after_len; i++) {
			*ptr = dev->handle->log_buf[data_ops + i];
			ptr++;
		}
	}

	len += before_len + after_len;
out:
	if (rp + len >= dev->buf_len) {
		WRITE_ONCE(dev->handle->rp, rp + len - dev->buf_len);
	} else {
		WRITE_ONCE(dev->handle->rp, rp + len);
	}

	return len + blank_len;
fail:
	return ret;
}

static int optee_log_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	struct hobot_log_dev *dev = ocb->reserved;
	int ret = 0;
	int rp = 0, wp = 0, cnt = 1;
	unsigned int size = msg->i.nbytes;
	char *buf = NULL;
	int nparts = 0, nbytes = 0, nleft = 0;

	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK) {
		return ret;
	}

	if(optee_log_handle_check(dev)) {
		pr_err("optee dev not inited !\n");
		return -EINVAL;
	}

	rp = READ_ONCE(dev->handle->rp);
	wp = READ_ONCE(dev->handle->wp);

	if (rp + 1 == wp) {  ///< empty
		return 0;
	}

    if (test_and_set_bit(LOG_BUF_ACCESS, dev->status)) { ///< full, data is writting
        while (cnt < LOG_MODIFY_TIMEOUT) {
             if (!test_and_set_bit(LOG_BUF_ACCESS, dev->status)) {
                 break;
             }
             if (cnt > LOG_MODIFY_TIMEOUT) {
                 return -EINVAL;
             }
             usleep(cnt * 1000);
             cnt = cnt * 2;
         }
    }

	buf = (char *) malloc(size);
	if (NULL == buf) {
		clear_bit(LOG_BUF_ACCESS, dev->status);
		return -1;
	}
	memset(buf, 0, size);

	nleft = ocb->attr->nbytes - ocb->offset;
	nbytes = (msg->i.nbytes > nleft) ? nleft: msg->i.nbytes;

	ret = optee_get_log(dev, buf, nbytes);
	if (ret > 0) {
		SETIOV(ctp->iov, buf, ret);
		_IO_SET_READ_NBYTES(ctp, ret);
		nparts = 1;
	} else {
		_IO_SET_READ_NBYTES(ctp, 0);
		nparts = 0;
	}

    if (msg->i.nbytes > 0) {
		ocb->attr->flags |= IOFUNC_ATTR_ATIME;
	}

	free(buf);
	clear_bit(LOG_BUF_ACCESS, dev->status);
	return (_RESMGR_NPARTS(nparts));
}


static int optee_log_write(resmgr_context_t *ctp, io_write_t *msg,
					RESMGR_OCB_T *ocb)
{
	char data[12];
	uint32_t sync_time = 0;
	union {
		struct arm_smccc_res smccc;
		unsigned long status;
	} res;
	int status;

	memset(data, 0, 12);
	if ((status = iofunc_write_verify(ctp, msg, ocb, NULL)) != EOK) {
		return status;
	}

	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
		return -ENOSYS;
	}

	/* setup the number of bytes */
	_IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);

	if(msg->i.nbytes > 10) { ///< uint32_t data len in dec
		pr_err("input str too long !\n");
		return -EINVAL;
	}
	resmgr_msgread(ctp, data, msg->i.nbytes, sizeof(msg->i));
	data[msg->i.nbytes] = '\0';

	sync_time = strtoul(data, NULL, 10);
	optee_smccc_smc(HB_SIP_LOG_SYNC_TIME, sync_time, 0, 0, 0, 0, 0, 0, &res.smccc);
	if(res.status != 0) {
		pr_err("sync bl31 log time failed !\n");
		return -EINVAL;
	}

	if (msg->i.nbytes > 0) {
		ocb->attr->flags |= IOFUNC_ATTR_ATIME | IOFUNC_ATTR_CTIME;
	}

	return (_RESMGR_NPARTS(0));
}

static int optee_log_buf_init(struct hobot_log_dev *dev)
{
	union {
    	struct arm_smccc_res smccc;
    	struct optee_smc_get_log_config_result result;
	} res;
	int ret = 0;
	phys_addr_t paddr = 0;
	size_t size = 0;
	phys_addr_t begin = 0;
	phys_addr_t end = 0;

	if(NULL == dev) {
		pr_err("invalid dev, optee buf init failed!\n");
		return -EINVAL;
	}
	optee_smccc_smc(HB_SIP_LOG_CONFIG, 0, 0, 0, 0, 0, 0, 0, &res.smccc);
	if (res.result.status != 0) {
	    pr_err("hobot log service not available\n");
	    return -EINVAL;
	}

	dev->buf_len = res.result.size - LOG_HANDLE_SIZE;
	begin = roundup(res.result.start, PAGE_SIZE);
	end = rounddown(res.result.start + res.result.size, PAGE_SIZE);
	paddr = begin;
	size = end - begin;

	dev->map_size = size;

	printf("start: %lx, size: %lx, paddr: %lx, size: %lx\n", res.result.start, res.result.size, paddr, size);
	dev->handle = (struct hobot_log_handle *)mmap_device_io(size, paddr);
	if (NULL == dev->handle) {
	    pr_err("hobot log memory ioremap failed\n");
	    return -EINVAL;
	}

	dev->status = (unsigned long *)mmap_device_io(0x8, res.result.bl31_log_sync);
	if (NULL == dev->status) {
		pr_err("hobot log status remap failed !\n");
		ret = -EINVAL;
		goto free_log_handle;
	}

	printf("rp: %x, wp: %x, len: %x, bl31_log_sync: %lx, addr: %lx\n", dev->handle->rp,
		dev->handle->wp, dev->buf_len, res.result.bl31_log_sync, paddr);

	printf("optee dev init successfully !\n");

	return 0;
free_log_handle:
	munmap_device_io((_Uintptrt)dev->handle, size);
	return ret;
}

static void optee_log_buf_release(struct hobot_log_dev *dev)
{
	munmap_device_io((_Uintptrt)dev->status, 0x8);
	munmap_device_io((_Uintptrt)dev->handle, dev->map_size);
}

static int optee_log_open(resmgr_context_t *ctp, io_open_t *msg,
			RESMGR_HANDLE_T *handle, void *extra)
{
	iofunc_ocb_t *ocb = NULL;
	int ret;

	ThreadCtl(_NTO_TCTL_IO_PRIV, 0);
	if(test_and_set_bit(OPTEE_LOG_DEV_AVAILABLE, &g_log_dev.available)) {
		printf("dev is busy\n");
		return -EBUSY;
	}
	ocb = (iofunc_ocb_t *)os_mem_calloc(sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		pr_err("alloc ocb mem failed\n");
		return -ENOMEM;
	}

	ret = iofunc_ocb_attach(ctp, msg, ocb, &attr, NULL);
	if (ret != 0) {
		os_mem_free(ocb);
		pr_err("attach ocb failed\n");
		return ret;
	}

	ret = optee_log_buf_init(&g_log_dev);
	if(ret < 0) {
		goto init_buf_failed;
	}
	ocb->reserved = (void *)&g_log_dev;

	return 0;

init_buf_failed:
	os_mem_free(ocb);
	return ret;
}

static int optee_log_release(resmgr_context_t *ctp, void *reserved,
					RESMGR_OCB_T *ocb)
{
	struct hobot_log_dev *dev = ocb->reserved;

	optee_log_buf_release(dev);
	iofunc_ocb_detach(ctp, ocb);
	os_mem_free(ocb);
	clear_bit(OPTEE_LOG_DEV_AVAILABLE, &dev->available);
	return 0;
}

int optee_log_init(void)
{
	int id;
	resmgr_attr_t resmgr_attr;

	/* initialize resource manager attributes */
	memset(&resmgr_attr, 0, sizeof(resmgr_attr_t));
	resmgr_attr.nparts_max = 1;
	resmgr_attr.msg_max_size = 2048;

	/* attatch our device name */
	id = resmgr_attach(dpp, &resmgr_attr, OPTEE_LOG_DEV, _FTYPE_ANY, 0,
			&connect_funcs, &io_funcs, &attr);
	if (id == -1) {
		pr_err("failed to register misc device for log '%s'\n", OPTEE_LOG_DEV);
		return EXIT_FAILURE;
	}

	return 0;
}


int main(int argc, char **argv)
{
	/* declare variables we'll use */
	dispatch_context_t *ctp, *ctp_ret;
	int ret = 0;

	/* initialize dispatch interface */
	if ((dpp = dispatch_create()) == NULL) {
		pr_err("%s: unable to allocate dispatch handle\n", argv[0]);
		return EXIT_FAILURE;
	}

	/* initialize functions for handling messages */
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs,
			_RESMGR_IO_NFUNCS, &io_funcs);
	connect_funcs.open = optee_log_open;
	io_funcs.read = optee_log_read;
	io_funcs.write = optee_log_write;
	io_funcs.close_ocb = optee_log_release;

	/* initialize attribute structure used by the device */
	iofunc_attr_init(&attr, S_IFNAM | 0666, 0, 0);
	attr.nbytes = 1024;

	if ((ret = optee_log_init()))
		return ret;

	/* allocate a context structure */
	ctp = dispatch_context_alloc(dpp);

	/* start the resource manager message loop */
	while (1) {
		ctp_ret = dispatch_block(ctp);
		if (ctp_ret) {
			dispatch_handler(ctp);
		} else {
			pr_err("dispatch block failed: %s\n", strerror(errno));
			return EXIT_FAILURE;
		}
	}

	return EXIT_SUCCESS;
}
