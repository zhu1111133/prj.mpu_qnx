
#include "osal.h"
#include "moduleparam.h"



int32_t module_param_show_int(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	int32_t ret = 0;
	struct qnx_param **grp = (struct qnx_param **)sys->priv;
	struct qnx_param **attr;

	for (attr = grp; *attr; attr++) {
		if(strcmp((*attr)->name, name) == 0) {
			if ((*attr)->perm  & 0x100)
				ret = snprintf(buf, PAGE_SIZE, "%d\n", *(int*)((*attr)->arg));
			else
				ret = snprintf(buf, PAGE_SIZE, "read %s: Permission denied\n", name);
			break;
		}
	}
	return ret;
}


int32_t module_param_store_int(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	s32 ret = 0;
	struct qnx_param **grp = (struct qnx_param **)sys->priv;
	struct qnx_param **attr;

	for (attr = grp; *attr; attr++) {
		if(strcmp((*attr)->name, name) == 0) {
			if (((*attr)->perm  & 0x80)){
				*(int*)(*attr)->arg = strtol(buf, NULL, 0);
				ret = 0;
			} else {
				ret = -1;
			}
			break;
		}
	}

	return ret < 0? ret:0;
}


int32_t qnx_param_create_group(struct sysfs *sfs, struct qnx_param **grp, char *module_name)
{
	u32 i=0, size = 0;
	s32 ret;
	struct qnx_param **attr;
	struct sysfs_node* root_node;

	for (attr = (struct qnx_param **)grp; *attr; attr++) {
		size ++;
	}
	if (size == 0)
		return -1;

	root_node = (struct sysfs_node*)osal_calloc(size + 1, sizeof(struct sysfs_node));
	if (root_node == NULL)
		return -1;

	for (i=0, attr = (struct qnx_param **)grp; *attr; i++, attr++) {
		(root_node + i)->name = (*attr)->name;
		(root_node + i)->isdir = 0;
		(root_node + i)->func.show = (*attr)->show;
		(root_node + i)->func.store = (*attr)->store;
	}

	snprintf(sfs->path, sizeof(sfs->path), "/sys/module/%s/parameters/", module_name);
	sfs->nbytes = PAGE_SIZE;
	sfs->isparam = 0;
	sfs->exit = 0;
	sfs->root = root_node;
	sfs->priv = grp;
	ret = os_sysfs_init(sfs);
	if (ret < 0) {
		osal_free(root_node);
	}

	return ret;
};





