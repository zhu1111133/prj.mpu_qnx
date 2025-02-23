#include "osal.h"
#include "sysfs_api.h"
static int32_t qnx_sysfs_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
    struct kobject *kobj = (struct kobject *)sys->priv;
    struct attribute_group **groups = kobj->groups;
    struct attribute_group *const *group;
    struct device_attribute *dev_attr;
    struct attribute *const *attr;

    for (group = groups; *group; group++) {
		for (attr = (*group)->attrs; *attr; attr++) {
			if(strcmp((*attr)->name, name) == 0) {
				dev_attr = container_of(*attr, struct device_attribute, attr);
				if (dev_attr->show)
					return dev_attr->show(kobj->dev, dev_attr, buf);
				else
					break;
			}
		}
	}
    return 0;
}


static int32_t qnx_sysfs_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
    s32 ret = 0;
    struct kobject *kobj = (struct kobject *)sys->priv;
    struct attribute_group **groups = kobj->groups;
    struct attribute_group **group;
    struct device_attribute *dev_attr;
    struct attribute *const *attr;


    for (group = groups; *group; group++) {
		for (attr = (*group)->attrs; *attr; attr++) {
			if(strcmp((*attr)->name, name) == 0) {
				dev_attr = container_of(*attr, struct device_attribute, attr);
				if (dev_attr->store)
					ret = dev_attr->store(kobj->dev, dev_attr, buf, len);
				break;
			}
		}
	}

    return ret < 0? ret:0;
}


static int internal_create_group(struct sysfs *sfs,
                struct kobject *kobj,
                struct sysfs_node *_sysfs_node)
{
	s32 ret = 0;

	if (sfs->nbytes < PAGE_SIZE)
		sfs->nbytes = PAGE_SIZE;
	sfs->isparam = 0;
	sfs->exit = 0;
	sfs->root = _sysfs_node;
	sfs->priv = kobj;
	ret = os_sysfs_init(sfs);
	if (ret < 0) {
		//osal_err("[%s] init sysfs error %d\n", __func__, ret);
		return ret;
	}
	return 0;
}
static struct sysfs_node *sysfs_create_node(const struct attribute_group *grp)
{
	u32 i, size = 0;
	struct sysfs_node *node_param;
	struct attribute *const *attr;
	if (grp->attrs != NULL) {
		for (attr = grp->attrs; *attr; attr++)
			size ++;
	} else {
		return NULL;
	}
	node_param = (struct sysfs_node*)osal_calloc(size+1, sizeof(struct sysfs_node));
	if (node_param == NULL) {
		return NULL;
	}
	for (i = 0, attr = grp->attrs; *attr;  i++,attr++) {
		if ((*attr)->name != NULL) {
			(node_param + i)->name = (*attr)->name;
			(node_param + i)->isdir = 0;
			(node_param + i)->func.show = qnx_sysfs_show;
			(node_param + i)->func.store = qnx_sysfs_store;
		} else {
			osal_free((void *)node_param);
			return NULL;
		}
	}
	(node_param + i)->name = NULL;
	return node_param;
}

int sysfs_create_file(struct kobject *kobj,
					const struct attribute *attr)
{
/* need implemtent dynamic sysfs add*/
#if 0
	struct attribute_group **groups;
	struct attribute_group *group;
	struct attribute **attrs;
	struct sysfs_node *root_node;
	struct sysfs *sfs = &kobj->sfs;
	int ret;
	groups = (struct attribute_group **)malloc(sizeof(struct attribute_group *));
	group = (struct attribute_group *)malloc(sizeof(struct attribute_group));
	attrs = (struct attribute **)malloc(sizeof(struct attribute *));
	(*groups) = group;
	(*attrs) = attr;
	group->attrs = attrs;
	root_node = sysfs_create_node(group);
	kobj->_sysfs_node = root_node;
	kobj->groups = groups;
	ret = internal_create_group(sfs, kobj, root_node);
	if (ret) {
		osal_free(root_node);
		ret = -1;
	}

	return ret;
#endif
	return 0;
}

void sysfs_remove_file(struct kobject *kobj,
					const struct attribute *attr)
{
#if 0
	osal_free((*(kobj->groups))->attrs);
	osal_free(*(kobj->groups));
	osal_free(kobj->groups);
	osal_free(kobj->_sysfs_node);
	return;
#endif
}

int sysfs_create_groups(struct kobject *kobj,
		       const struct attribute_group **grps)
{
	u32 i, size = 0;
	s32 ret;
	struct sysfs *sfs = &kobj->sfs;
	struct attribute_group **group;
	struct sysfs_node *root_node;
	/* count groups number */
	if (grps != NULL) {
		for (group = (struct attribute_group **)grps; *group; group++)
			size ++;
	} else {
		return -1;
	}
	root_node = (struct sysfs_node*)osal_calloc(size + 1, sizeof(struct sysfs_node));
	for (i = 0; i < size; i++) {
		group = ((struct attribute_group **)grps + i);
		if((*group)->name != NULL) {
			(root_node + i)->name = (*group)->name;
			(root_node + i)->isdir = 1;
			(root_node + i)->child = sysfs_create_node((*group));
		}
	}
	(root_node + size)->name = NULL;

	kobj->_sysfs_node = root_node;
	kobj->groups = (struct attribute_group **)grps;
	ret = internal_create_group(sfs, kobj, root_node);
	if (ret) {
		osal_free(root_node);
		ret = -1;
	}
	return ret;
}

void sysfs_remove_groups(struct kobject *kobj,
             const struct attribute_group **groups)
{
	if (!groups)
		return;
	osal_free(kobj->_sysfs_node);
	return;
}


int sysfs_create_group(struct kobject *kobj,
		       const struct attribute_group *grp)
{
	s32 ret;
	struct sysfs *sfs = &kobj->sfs;
	struct sysfs_node *root_node;
	struct attribute_group **group;

	group = (struct attribute_group **)osal_calloc(1, sizeof(struct attribute_group *));
	if (group == NULL)
		return -1;

	*group = (struct attribute_group *)grp;
	// is a dir
	if((*group)->name != NULL) {
		root_node = (struct sysfs_node*)osal_calloc(2, sizeof(struct sysfs_node));
		if (root_node == NULL) {
			osal_free(group);
			return -1;
		}
		root_node->name = (*group)->name;
		root_node->isdir = 1;
		root_node->child = sysfs_create_node((*group));
		if (root_node->child == NULL) {
			osal_free(root_node);
			osal_free(group);
			return -1;
		}
		(root_node + 1)->name = NULL;
	} else {
		root_node = sysfs_create_node((*group));
		if (root_node == NULL) {
			osal_free(group);
			return -1;
		}
	}
	kobj->_sysfs_node = root_node;
	kobj->groups = group;
	ret = internal_create_group(sfs, kobj, root_node);
	if (ret) {
		osal_free(root_node);
		ret = -1;
	}

	return ret;
};

void sysfs_remove_group(struct kobject *kobj,
			const struct attribute_group *grp)
{
	//todo, free dir child
	osal_free(kobj->groups);
	osal_free(kobj->_sysfs_node);
	return;
};
