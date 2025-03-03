#include "sysfs_api.h"
#include "osal.h"


static const struct sysfs_node* os_sysfs_match(const struct sysfs_node *node, char *path)
{
	const struct sysfs_node *child, *match = NULL;
	char *sep;
	int32_t slen;

	sep = strchr(path, '/');
	if (!node->isdir || !sep) {
		/* node is file or path is last */
		if (strcmp(node->name, path) == 0)
			return node;
		else
			return NULL;
	}
	/* node is dir and path has dir */
	slen = sep - path;
	if ((strncmp(node->name, path, slen) != 0) || (node->name[slen] != '\0'))
		return NULL;

	child = node->child;
	while (child && child->name && !match) {
		match = os_sysfs_match(child, sep + 1);
		child++;
	};

	return match;
}

static const void* os_sysfs_find(struct sysfs *sys, char *path)
{
	if (!sys || !path)
		return NULL;

	if (sys->isparam) {
		const struct sysfs_param *pnode, *param = NULL;

		pnode = sys->param;
		while (pnode && pnode->name && !param) {
			if (strcmp(path, pnode->name) == 0) {
				param = pnode;
				break;
			}
			pnode++;
		}
		return param;
	} else {
		const struct sysfs_node *child, *match = NULL;
		child = sys->root;

		/* Only one node is it-self */
		if (sys->self) {
			return sys->self;
		}

		/* Static nodes */
		if (child) {
			while (child && child->name && !match) {
				match = os_sysfs_match(child, path);
				child++;
			};

			if (match)
				return match;
		}

		/* Dynamic nodes */
		osal_mutex_lock(&sys->lock);
		osal_list_for_each_entry(child, &sys->head, list) {
			match = os_sysfs_match(child, path);
			if (match) {
				break;
			}
		}
		osal_mutex_unlock(&sys->lock);

		return match;
	}
}

static int32_t os_sysfs_listdir(struct sysfs *sys, const struct sysfs_node *node, const char *name, char *buf)
{
	int32_t l = 0;

	if (node) {
		l += sprintf(&buf[l], "%s/\n", name);
		while (node->name) {
			l += sprintf(&buf[l], "  %c%c%c\t%s\n", (node->isdir) ? 'd' : 'f',
					(node->isdir) ? '-' : ((node->func.show) ? 'r' : '-'),
					(node->isdir) ? '-' : ((node->func.store) ? 'w' : '-'),
					node->name);
			node++;
		};
	}

	osal_mutex_lock(&sys->lock);
	osal_list_for_each_entry(node, &sys->head, list)	{
		l += sprintf(&buf[l], "  %c%c%c\t%s\n", (node->isdir) ? 'd' : 'f',
				(node->isdir) ? '-' : ((node->func.show) ? 'r' : '-'),
				(node->isdir) ? '-' : ((node->func.store) ? 'w' : '-'),
				node->name);
	}
	osal_mutex_unlock(&sys->lock);

	return l;
}

static int32_t os_sysfs_listparam(const struct sysfs_param *param, const char *name, char *buf)
{
	int32_t l = 0;

	if (!param)
		return 0;

	l += sprintf(&buf[l], "%s/\n", name);
	while (param->name) {
		l += sprintf(&buf[l], "  %c%c%c\t%s\n", (param->flag & SYSFS_PARAM_FLAG_TSTRING) ? 's' : 'n',
				(param->flag & SYSFS_PARAM_FLAG_OREAD) ? 'r' : '-',
				(param->flag & SYSFS_PARAM_FLAG_OWRITE) ? 'w' : '-',
				param->name);
		param++;
	};

	return l;
}

static int32_t os_param_show(const struct sysfs_param *param, char *buf, size_t nbytes)
{
	if (!param || (param->flag & SYSFS_PARAM_FLAG_OREAD) == 0)
		return -EACCES;
	if (!param->addr)
		return -EFAULT;

	if (param->flag & SYSFS_PARAM_FLAG_TSTRING)
		return sprintf(buf, "%s\n", (char *)param->addr);
	else
		return sprintf(buf, "%u\n", *((uint32_t *)param->addr));
}

static int32_t os_param_store(const struct sysfs_param *param, char *buf, uint32_t count)
{
	if (!param || (param->flag & SYSFS_PARAM_FLAG_OWRITE) == 0)
		return -EACCES;
	if (!param->addr)
		return -EFAULT;

	if (param->flag & SYSFS_PARAM_FLAG_TSTRING)
		strcpy(param->addr, buf);
	else
		*((uint32_t *)param->addr) = strtoul(buf, NULL, 0);

	return count;
}

static int32_t os_sysfs_open(resmgr_context_t *ctp, io_open_t *msg,
		RESMGR_HANDLE_T *handle, void *extra)
{
	struct sysfs *sys = (struct sysfs *)container_of(handle, struct sysfs, iofunc_attr);
	iofunc_ocb_t *ocb;
	struct sysfs_open_node *son;
	const void *node = NULL;
	int32_t ret;
	char *buf = NULL;

	node = os_sysfs_find(sys, ctp->msg->connect.path);
	if ((ctp->msg->connect.path[0] != '\0') && (node == NULL)) {
		return EINVAL;
	}

	son = (struct sysfs_open_node *)calloc (1, sizeof(struct sysfs_open_node));
	if (son == NULL) {
		return ENOMEM;
	}

	memset(son, 0, sizeof(*son));

	ocb = (iofunc_ocb_t *)calloc (1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		free(son);
		return ENOMEM;
	}

	memset(ocb, 0, sizeof(*ocb));

	ret = iofunc_ocb_attach(ctp, msg, ocb, handle, NULL);
	if (ret != 0) {
		free(son);
		free(ocb);
		return ret;
	}

	buf = malloc(ocb->attr->nbytes);
	if (!buf) {
		free(son);
		free(ocb);
		return ENOMEM;
	}

	son->sys = sys;
	son->node = node;
	son->buf = buf;
	ocb->reserved = (void *)son;

	return ret;
}

static int os_sysfs_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	struct sysfs_open_node *son = (struct sysfs_open_node *)ocb->reserved;

	iofunc_ocb_detach(ctp, ocb);
	free(ocb);
	free(son->buf);
	free(son);
	return 0;
}

static int32_t os_sysfs_read(resmgr_context_t *ctp, io_read_t *msg,
							 RESMGR_OCB_T *ocb)
{
	struct sysfs_open_node *son = (struct sysfs_open_node *)ocb->reserved;
	struct sysfs *sys = son->sys;
	char *buf = NULL;
	size_t nleft = 0;
	size_t nbytes = 0;
	int32_t nparts = 0;
	int32_t ret = 0;
	size_t read_buf_size = _IO_READ_GET_NBYTES(msg);

	if ((ret = iofunc_read_verify (ctp, msg, ocb, NULL)) != EOK) {
		return ret;
	}

	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
		return -ENOSYS;
	}

	nleft = ocb->attr->nbytes - ocb->offset;
	nbytes = min(read_buf_size, nleft);

	if (nbytes <= 0) {
		nparts = 0;
		nbytes = 0;
		goto exit;
	}

	if (son->data_size > 0) {
		nleft = son->data_size - ocb->offset;
		nbytes = min(read_buf_size, nleft);

		if (nbytes > 0) {
			nparts = 1;
			buf = son->buf + ocb->offset;
			ocb->offset += nbytes;
		} else {
			nparts = 0;
			nbytes = 0;
		}
	} else {
		buf = son->buf;

		if (son->node == NULL) {
			/* root node: list root sub */
			if (sys->isparam) {
				ret = os_sysfs_listparam(sys->param, sys->path, buf);
			} else if (sys->self) {
				if (sys->self->func.show)
					ret = sys->self->func.show(sys, sys->path, buf, ocb->attr->nbytes); 
			} else {
				ret = os_sysfs_listdir(sys, sys->root, sys->path, buf);
			}
		} else if (sys->isparam) {
			/* param node */
			const struct sysfs_param *param = (const struct sysfs_param *)son->node;

			ret = os_param_show(param, buf, ocb->attr->nbytes);
		} else {
			/* sysfs node */
			const struct sysfs_node *node = (const struct sysfs_node *)son->node;

			if (node->isdir != 0) {
				/* dir node: list dir sub */
				ret = os_sysfs_listdir(sys, node->child, node->name, buf);
			} else if (node->func.show) {
				/* file node: show func */
				ret = node->func.show(sys, node->name, buf, ocb->attr->nbytes);
			} else {
				ret = -EACCES;
			}
		}

		if (ret < 0) {
			nbytes = 0;
			nparts = 0;
			ocb->offset = 0;
		} else {
			son->data_size = ret;
			nbytes = min(ret, read_buf_size);
			nparts = 1;
			ocb->offset += nbytes;
		}

		if (msg->i.nbytes > 0)
			ocb->attr->flags |= IOFUNC_ATTR_ATIME;
	}

exit:
	if (nparts == 1)
		SETIOV(ctp->iov, buf, nbytes);

	_IO_SET_READ_NBYTES(ctp, nbytes);
	return (_RESMGR_NPARTS(nparts));
}

static int32_t os_sysfs_write(resmgr_context_t *ctp, io_write_t *msg,
							  iofunc_ocb_t *ocb)
{
	struct sysfs_open_node *son = (struct sysfs_open_node *)ocb->reserved;
	struct sysfs *sys = son->sys;
	char *buf;
	size_t nbytes;
	int32_t ret;

	if ((ret = iofunc_write_verify (ctp, msg, ocb, NULL)) != EOK) {
		return ret;
	}

	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
		return -ENOSYS;
	}

	nbytes = _IO_WRITE_GET_NBYTES(msg);

	if(nbytes > (size_t)ctp->info.srcmsglen - (size_t)ctp->offset - sizeof(io_write_t)) {
		return -EBADMSG;
	}

	buf = (char *)malloc(nbytes + 1);
	if (buf == NULL) {
		return -ENOMEM;
	}
	resmgr_msgread(ctp, buf, nbytes, sizeof(msg->i));
	buf[nbytes] = '\0';

	_IO_SET_WRITE_NBYTES(ctp, nbytes);
	if ((nbytes > 0) && (son->node != NULL)) {
		if (sys->isparam) {
			/* param node */
			const struct sysfs_param *param = (const struct sysfs_param *)son->node;

			ret = os_param_store(param, buf, nbytes);
		} else if (sys->self) {
			if (sys->self->func.store) {
				/* only file node with store support write */
				ret = sys->self->func.store(sys, sys->path, buf, nbytes);
			}
		} else {
			/* sysfs node */
			const struct sysfs_node *node = (const struct sysfs_node *)son->node;

			if (!node->isdir && node->func.store) {
				/* only file node with store support write */
				ret = node->func.store(sys, node->name, buf, nbytes);
			} else {
				ret = -EACCES;
			}
		}
	} else {
		ret = -EINVAL;
	}

	free(buf);
	if (ret < 0)
		return ret;

	if (nbytes > 0)
		ocb->attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;

	return (_RESMGR_NPARTS (0));
}

int32_t os_sysfs_create_file(struct sysfs *sys, struct sysfs_node *node)
{
	osal_list_head_t *list_head = NULL;

	if ((!sys) || (!node)) {
		return -EINVAL;
	}

	list_head = &sys->head;

	osal_mutex_lock(&sys->lock);
	osal_list_add_tail(&node->list, list_head);
	osal_mutex_unlock(&sys->lock);

	return 0;
}

int32_t os_sysfs_delete_file(struct sysfs *sys, char *name)
{
	osal_list_head_t *list_head = NULL;
	struct sysfs_node *tmp = NULL;
	struct sysfs_node *cur = NULL;
	const struct sysfs_node *match = NULL;

	if (!sys) {
		return -EINVAL;
	}

	list_head = &sys->head;

	osal_mutex_lock(&sys->lock);
	osal_list_for_each_entry_safe(cur, tmp, list_head, list) {
		match = os_sysfs_match(cur, name);
		if (match) {
			osal_list_del((osal_list_head_t *)&match->list);
			break;
		}
	}
	osal_mutex_unlock(&sys->lock);

	return 0;
}

void* os_sysfs_handle(void* arg)
{
	struct sysfs *sys = (struct sysfs *)arg;
	dispatch_context_t *ctp;

	if (!sys->isparam) {
		if (-1 == ThreadCtl(_NTO_TCTL_IO, 0)) {
			(void)osal_pr_err("[%s]: ThreadCtl failed: %s\n", __func__, strerror(errno));
			return NULL;
		}
	}

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &sys->conn_funcs,
			_RESMGR_IO_NFUNCS, &sys->io_funcs);

	sys->conn_funcs.open = os_sysfs_open;
	sys->io_funcs.read = os_sysfs_read;
	sys->io_funcs.write = os_sysfs_write;
	sys->io_funcs.close_ocb = os_sysfs_close;

	memset(&sys->resmgr_attr, 0, sizeof(sys->resmgr_attr));
	sys->resmgr_attr.nparts_max = 1;
	sys->resmgr_attr.msg_max_size = sys->nbytes;

	iofunc_attr_init(&sys->iofunc_attr, S_IFNAM | 0666, 0, 0);
	sys->iofunc_attr.nbytes = sys->nbytes;

	sys->dpp = dispatch_create();
	if (sys->dpp == NULL) {
		osal_pr_err("[%s] dispatch_create error: %s\n", __func__, strerror(errno));
		return NULL;
	}

	sys->resmgr_id = resmgr_attach(sys->dpp, &sys->resmgr_attr, sys->path,
			_FTYPE_ANY, _RESMGR_FLAG_DIR, &sys->conn_funcs, &sys->io_funcs,
			&sys->iofunc_attr);
	if (sys->resmgr_id == -1) {
		osal_pr_err("[%s] resmgr_attach %s error: %s\n", __func__, sys->path, strerror(errno));
		return NULL;
	}

	ctp = dispatch_context_alloc(sys->dpp);
	if (ctp == NULL) {
		osal_pr_err(" %s dispatch_context_alloc failed %s\n", sys->path, strerror(errno));
		return NULL;
	}

	sys->ctp = ctp;

	/* start the resource manager message loop */
	while(!sys->done || !(*sys->done)) {
		if (ctp == dispatch_block(ctp)) {
			dispatch_handler(ctp);
		} else if (errno != EFAULT) {
			osal_pr_err("[%s] block sysfs exit\n", __func__);
		}
	}

	return NULL;
}

int32_t os_sysfs_init(struct sysfs *sys)
{
	int32_t ret;

	if (sys == NULL) {
		return -EINVAL;
	}

	osal_mutex_init(&sys->lock);
	osal_list_head_init(&sys->head);

	ret = pthread_create(&sys->thd, 0, os_sysfs_handle, sys);
	if (ret < 0) {
		return ret;
	}

	return 0;
}

void os_sysfs_exit(struct sysfs *sys)
{
	int32_t done = 1;

	if (sys && (sys->thd >= 0)) {
		sys->done = &done;
		if (sys->ctp)
			dispatch_unblock(sys->ctp);
		pthread_join(sys->thd, NULL);

		if (sys->resmgr_id >= 0) {
			resmgr_detach(sys->dpp, sys->resmgr_id,  _RESMGR_DETACH_ALL);
			sys->resmgr_id = -1;
		}

		if (sys->dpp) {
			dispatch_destroy(sys->dpp);
			sys->dpp = NULL;
		}

		sys->done = NULL;
	}
}
