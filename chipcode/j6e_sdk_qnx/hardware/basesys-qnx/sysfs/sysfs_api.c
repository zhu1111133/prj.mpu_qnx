#include "sysfs_api.h"
#include "osal.h"

//coverity[HIS_CYCLE:SUPPRESS],  ## violation reason SYSSW_V_HIS_CYCLE_01
//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS], ## violation reason SYSSW_V_17.2_01
static const struct sysfs_node* os_sysfs_match(const struct sysfs_node *node, char *path)
{
	const struct sysfs_node *child, *match = NULL;
	char *sep;
	int32_t slen;

	sep = strchr(path, (int)'/');
	if (node->isdir == 0 || sep == NULL) {
		/* node is file or path is last */
		if (strcmp(node->name, path) == 0)
			return node;
		else
			return NULL;
	}
	/* node is dir and path has dir */
	slen =(int32_t)(sep - path);
	if ((strncmp(node->name, path, (size_t)slen) != 0) || (node->name[slen] != '\0'))
		return NULL;

	child = node->child;
	while (child != NULL && child->name != NULL && match == NULL) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		match = os_sysfs_match(child, sep + 1);
		child++;
	};

	return match;
}

//coverity[HIS_CCM:SUPPRESS],  ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS],  ## violation reason SYSSW_V_HIS_VOCFY_06
static const void* os_sysfs_find(struct sysfs *sys, char *path)
{
	if (sys == NULL || path == NULL)
		return NULL;

	if (sys->isparam) {
		const struct sysfs_param *pnode, *param = NULL;

		pnode = sys->param;
		while (pnode != NULL && pnode->name != NULL && param == NULL) {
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
		if (sys->self != NULL) {
			return sys->self;
		}

		/* Static nodes */
		if (child != NULL) {
			while (child != NULL && child->name != NULL && match == NULL) {
				match = os_sysfs_match(child, path);
				child++;
			};

			if (match != NULL)
				return match;
		}

		/* Dynamic nodes */
		osal_mutex_lock(&sys->lock);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		osal_list_for_each_entry(child, &sys->head, list) {
			match = os_sysfs_match(child, path);
			if (match != NULL) {
				break;
			}
		}
		osal_mutex_unlock(&sys->lock);

		return match;
	}
}

//coverity[HIS_VOCF:SUPPRESS],  ## violation reason SYSSW_V_HIS_VOCFY_06
static int32_t os_sysfs_listdir(struct sysfs *sys, const struct sysfs_node *node, const char *name, char *buf)
{
	int32_t l = 0;

	if (node != NULL) {
		l += sprintf(&buf[l], "%s/\n", name);
		while (node->name != NULL) {
			l += sprintf(&buf[l], "  %c%c%c\t%s\n", (node->isdir) != 0 ? 'd' : 'f',
					(node->isdir)!= 0 ? '-' : ((node->func.show)!= NULL ? 'r' : '-'),
					(node->isdir) != 0 ? '-' : ((node->func.store) != NULL ? 'w' : '-'),
					node->name);
			node++;
		};
	}

	osal_mutex_lock(&sys->lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_list_for_each_entry(node, &sys->head, list)	{
		l += sprintf(&buf[l], "  %c%c%c\t%s\n", (node->isdir) != 0 ? 'd' : 'f',
				(node->isdir) != 0 ? '-' : ((node->func.show) != NULL ? 'r' : '-'),
				(node->isdir) != 0 ? '-' : ((node->func.store) != NULL ? 'w' : '-'),
				node->name);
	}
	osal_mutex_unlock(&sys->lock);

	return l;
}

static int32_t os_sysfs_listparam(const struct sysfs_param *param, const char *name, char *buf)
{
	int32_t l = 0;

	if (param == NULL)
		return 0;

	l += sprintf(&buf[l], "%s/\n", name);
	while (param->name != NULL) {
		l += sprintf(&buf[l], "  %c%c%c\t%s\n", (param->flag & SYSFS_PARAM_FLAG_TSTRING) != 0U ? 's' : 'n',
				(param->flag & SYSFS_PARAM_FLAG_OREAD) != 0U ? 'r' : '-',
				(param->flag & SYSFS_PARAM_FLAG_OWRITE) != 0U ? 'w' : '-',
				param->name);
		param++;
	};

	return l;
}

static int32_t os_param_show(const struct sysfs_param *param, char *buf, size_t nbytes)
{
	if (param == NULL || (param->flag & SYSFS_PARAM_FLAG_OREAD) == 0U)
		return -EACCES;
	if (param->addr == NULL)
		return -EFAULT;

	if (param->flag & SYSFS_PARAM_FLAG_TSTRING)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return sprintf(buf, "%s\n", (char *)param->addr);
	else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return sprintf(buf, "%u\n", *((uint32_t *)param->addr));
}

static int32_t os_param_store(const struct sysfs_param *param, char *buf, uint32_t count)
{
	if (param == NULL || (param->flag & SYSFS_PARAM_FLAG_OWRITE) == 0U)
		return -EACCES;
	if (param->addr == NULL)
		return -EFAULT;

	if (param->flag & SYSFS_PARAM_FLAG_TSTRING)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		strcpy(param->addr, buf);
	else
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS],  ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS],  ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS],  ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*((uint32_t *)param->addr) = (uint32_t)strtoul(buf, NULL, 0);

	return (int32_t)count;
}

static int32_t os_sysfs_open(resmgr_context_t *ctp, io_open_t *msg,
		RESMGR_HANDLE_T *handle, void *extra)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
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
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	son = (struct sysfs_open_node *)calloc (1, sizeof(struct sysfs_open_node));
	if (son == NULL) {
		return ENOMEM;
	}

	memset(son, 0, sizeof(*son));
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ocb = (iofunc_ocb_t *)calloc (1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(son);
		return ENOMEM;
	}

	memset(ocb, 0, sizeof(*ocb));

	ret = iofunc_ocb_attach(ctp, msg, ocb, handle, NULL);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(son);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ocb);
		return ret;
	}
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS],  ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	buf = malloc((size_t)ocb->attr->nbytes);
	if (buf == NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(son);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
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
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct sysfs_open_node *son = (struct sysfs_open_node *)ocb->reserved;

	iofunc_ocb_detach(ctp, ocb);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ocb);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(son->buf);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(son);
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t os_sysfs_read_info( RESMGR_OCB_T *ocb, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct sysfs_open_node *son = (struct sysfs_open_node *)ocb->reserved;
	struct sysfs *sys = son->sys;
	int32_t ret = 0;

	if (son->node == NULL) {
		/* root node: list root sub */
		if (sys->isparam != 0) {
			ret = os_sysfs_listparam(sys->param, sys->path, buf);
		} else if (sys->self != NULL) {
			if (sys->self->func.show != NULL)
				ret = (int32_t)sys->self->func.show(sys, sys->path, buf, ocb->attr->nbytes);
		} else {
			ret = os_sysfs_listdir(sys, sys->root, sys->path, buf);
		}
	} else if (sys->isparam) {
		/* param node */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		const struct sysfs_param *param = (const struct sysfs_param *)son->node;

		ret = os_param_show(param, buf, (size_t)ocb->attr->nbytes);
	} else {
		/* sysfs node */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		const struct sysfs_node *node = (const struct sysfs_node *)son->node;

		if (node->isdir != 0) {
			/* dir node: list dir sub */
			ret = os_sysfs_listdir(sys, node->child, node->name, buf);
		} else if (node->func.show != NULL) {
			/* file node: show func */
			ret = node->func.show(sys, node->name, buf, ocb->attr->nbytes);
		} else {
			ret = -EACCES;
		}
	}
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t os_sysfs_read(resmgr_context_t *ctp, io_read_t *msg,
							 RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct sysfs_open_node *son = (struct sysfs_open_node *)ocb->reserved;
	char *buf = NULL;
	size_t nleft = 0;
	size_t nbytes = 0;
	int32_t nparts = 0;
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	size_t read_buf_size = _IO_READ_GET_NBYTES(msg);

	if ((ret = iofunc_read_verify (ctp, msg, ocb, NULL)) != EOK) {
		return ret;
	}
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((msg->i.xtype & (uint32_t)_IO_XTYPE_MASK) != (uint32_t)_IO_XTYPE_NONE) {
		return -ENOSYS;
	}

	nleft = (size_t)ocb->attr->nbytes - (size_t)ocb->offset;
	nbytes = min(read_buf_size, nleft);

	if (nbytes <= 0U) {
		nparts = 0;
		nbytes = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}

	if (son->data_size > 0U) {
		nleft = son->data_size - (size_t)ocb->offset;
		nbytes = min(read_buf_size, nleft);

		if (nbytes > 0U) {
			nparts = 1;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			buf = son->buf + ocb->offset;
			ocb->offset += (off_t)nbytes;
		} else {
			nparts = 0;
			nbytes = 0;
		}
	} else {
		buf = son->buf;

       ret =  os_sysfs_read_info(ocb, buf);

		if (ret < 0) {
			nbytes = 0;
			nparts = 0;
			ocb->offset = 0;
		} else {
			son->data_size = (size_t)ret;
			nbytes =(size_t)min(ret, (int)read_buf_size);
			nparts = 1;
			ocb->offset += (off_t )nbytes;
		}

		if (msg->i.nbytes > 0U)
			ocb->attr->flags |= (uint32_t)IOFUNC_ATTR_ATIME;
	}

exit:
	if (nparts == 1)
		SETIOV(ctp->iov, buf, nbytes);

	_IO_SET_READ_NBYTES(ctp, (long)nbytes);
	return (_RESMGR_NPARTS(nparts));
}

static int32_t os_sysfs_write(resmgr_context_t *ctp, io_write_t *msg,
							  iofunc_ocb_t *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct sysfs_open_node *son = (struct sysfs_open_node *)ocb->reserved;
	struct sysfs *sys = son->sys;
	char *buf;
	size_t nbytes;
	int32_t ret;

	if ((ret = iofunc_write_verify (ctp, msg, ocb, NULL)) != EOK) {
		return ret;
	}

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
	if ((msg->i.xtype & (unsigned int)_IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
		return -ENOSYS;
	}

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	nbytes = _IO_WRITE_GET_NBYTES(msg);

	if(nbytes > (size_t)ctp->info.srcmsglen - (size_t)ctp->offset - sizeof(io_write_t)) {
		return -EBADMSG;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS],  ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	buf = (char *)malloc(nbytes + 1U);
	if (buf == NULL) {
		return -ENOMEM;
	}
	resmgr_msgread(ctp, buf, nbytes, sizeof(msg->i));
	buf[nbytes] = '\0';

	_IO_SET_WRITE_NBYTES(ctp, (long)nbytes);
	if ((nbytes > 0U) && (son->node != NULL)) {
		if (sys->isparam) {
			/* param node */
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			const struct sysfs_param *param = (const struct sysfs_param *)son->node;

			ret = os_param_store(param, buf, (uint32_t)nbytes);
		} else if (sys->self != NULL) {
			if (sys->self->func.store != NULL) {
				/* only file node with store support write */
				ret = sys->self->func.store(sys, sys->path, buf, nbytes);
			}
		} else {
			/* sysfs node */
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			const struct sysfs_node *node = (const struct sysfs_node *)son->node;

			if (node->isdir == 0 && node->func.store != NULL) {
				/* only file node with store support write */
				ret = node->func.store(sys, node->name, buf, nbytes);
			} else {
				ret = -EACCES;
			}
		}
	} else {
		ret = -EINVAL;
	}

    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(buf);
	if (ret < 0)
		return ret;

	if (nbytes > 0U)
		ocb->attr->flags |= (uint32_t)IOFUNC_ATTR_MTIME | (uint32_t)IOFUNC_ATTR_CTIME;

	return (_RESMGR_NPARTS (0));
}

int32_t os_sysfs_create_file(struct sysfs *sys, struct sysfs_node *node)
{
	osal_list_head_t *list_head_flag = NULL;

	if ((sys == NULL) || (node == NULL)) {
		return -EINVAL;
	}

	list_head_flag = &sys->head;

	osal_mutex_lock(&sys->lock);
	osal_list_add_tail(&node->list, list_head_flag);
	osal_mutex_unlock(&sys->lock);

	return 0;
}

int32_t os_sysfs_delete_file(struct sysfs *sys, char *name)
{
	osal_list_head_t *list_head_flag = NULL;
	struct sysfs_node *tmp = NULL;
	struct sysfs_node *cur = NULL;
	const struct sysfs_node *match = NULL;

	if (sys == NULL) {
		return -EINVAL;
	}

	list_head_flag = &sys->head;

	osal_mutex_lock(&sys->lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_list_for_each_entry_safe(cur, tmp, list_head_flag, list) {
		match = os_sysfs_match(cur, name);
		if (match != NULL) {
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS],  ## violation reason SYSSW_V_11.8_01
			osal_list_del((osal_list_head_t *)&match->list);
			break;
		}
	}
	osal_mutex_unlock(&sys->lock);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
void* os_sysfs_handle(void* arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct sysfs *sys = (struct sysfs *)arg;
	dispatch_context_t *ctp;
	size_t len;
	char th_name[_NTO_THREAD_NAME_MAX];

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_04
	len = snprintf(th_name, sizeof(th_name), "sysfs_%s", sys->path);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_04
	if (len == _NTO_THREAD_NAME_MAX) {
		osal_pr_warn("th_name is truncated!");
	}

	(void)pthread_setname_np(0, th_name);
	if (sys->isparam == 0) {
		if (-1 == ThreadCtl(_NTO_TCTL_IO, NULL)) {
			(void)osal_pr_err("[%s]: ThreadCtl failed: %s\n", __func__, strerror(errno));
			return NULL;
		}
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &sys->conn_funcs,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			_RESMGR_IO_NFUNCS, &sys->io_funcs);

	sys->conn_funcs.open = os_sysfs_open;
	sys->io_funcs.read = os_sysfs_read;
	sys->io_funcs.write = os_sysfs_write;
	sys->io_funcs.close_ocb = os_sysfs_close;

	memset(&sys->resmgr_attr, 0, sizeof(sys->resmgr_attr));
	sys->resmgr_attr.nparts_max = 1;
	sys->resmgr_attr.msg_max_size = (size_t)sys->nbytes;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	iofunc_attr_init(&sys->iofunc_attr, S_IFNAM | 0666, NULL, 0);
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
	while(sys->done == NULL || (*sys->done) == 0) {
		if (ctp == dispatch_block(ctp)) {
			dispatch_handler(ctp);
		} else if (errno != EFAULT) {
			osal_pr_err("[%s] block sysfs exit\n", __func__);
		}else {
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
	sys->done = NULL;

	ret = pthread_create(&sys->thd, NULL, os_sysfs_handle, sys);
	if (ret < 0) {
		return ret;
	}

	return 0;
}

void os_sysfs_exit(struct sysfs *sys)
{
	int32_t done = 1;

	if ((sys != NULL) && (sys->thd >= 0)) {
		sys->done = &done;
		if (sys->ctp != NULL)
			dispatch_unblock(sys->ctp);
		pthread_join(sys->thd, NULL);

		if (sys->resmgr_id >= 0) {
			resmgr_detach(sys->dpp, sys->resmgr_id,  _RESMGR_DETACH_ALL);
			sys->resmgr_id = -1;
		}

		if (sys->dpp != NULL) {
			dispatch_destroy(sys->dpp);
			sys->dpp = NULL;
		}

		sys->done = NULL;
	}
}
