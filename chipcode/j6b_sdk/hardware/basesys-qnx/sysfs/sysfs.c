#include "osal.h"
#include "sysfs_api.h"
static int32_t qnx_sysfs_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    struct kobject *kobj = (struct kobject *)sys->priv;
    struct attribute_group **groups = kobj->groups;
    struct attribute_group *const *group;
    struct device_attribute *dev_attr;
    struct attribute *const *attr;

    for (group = groups; *group != NULL; group++) {
		for (attr = (*group)->attrs; *attr != NULL; attr++) {
			if(strcmp((*attr)->name, name) == 0) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
				dev_attr = container_of(*attr, struct device_attribute, attr);
				if (dev_attr->show != NULL )
					return (int32_t)dev_attr->show(kobj->dev, dev_attr, buf);
				else
					break;
			}
		}
	}
    return 0;
}


static int32_t qnx_sysfs_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct kobject *kobj = (struct kobject *)sys->priv;
    struct attribute_group **groups = kobj->groups;
    struct attribute_group **group;
    struct device_attribute *dev_attr;
    struct attribute *const *attr;


    for (group = groups; *group != NULL; group++) {
		for (attr = (*group)->attrs; *attr != NULL; attr++) {
			if(strcmp((*attr)->name, name) == 0) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
				dev_attr = container_of(*attr, struct device_attribute, attr);
				if (dev_attr->store != NULL)
					return (int32_t)dev_attr->store(kobj->dev, dev_attr, buf, len);
				else
					break;
			}
		}
	}

    return 0;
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
	sfs->self = NULL;
	sfs->priv = kobj;
	ret = os_sysfs_init(sfs);
	if (ret < 0) {
		//osal_err("[%s] init sysfs error %d\n", __func__, ret);
		return ret;
	}
	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static struct sysfs_node *sysfs_create_node(const struct attribute_group *grp)
{
	u32 i, size = 0;
	struct sysfs_node *node_param;
	struct attribute *const *attr;
	if (grp->attrs != NULL) {
		for (attr = grp->attrs; *attr != NULL; attr++)
			size ++;
	} else {
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	node_param = (struct sysfs_node*)osal_calloc((size_t)size+1UL, sizeof(struct sysfs_node));
	if (node_param == NULL) {
		return NULL;
	}
	for (i = 0, attr = grp->attrs; *attr != NULL;  i++,attr++) {
		if ((*attr)->name != NULL) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
			(node_param + i)->name = (*attr)->name;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
			(node_param + i)->isdir = 0;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
			(node_param + i)->func.show = qnx_sysfs_show;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
			(node_param + i)->func.store = qnx_sysfs_store;
		} else {
			osal_free((void *)node_param);
			return NULL;
		}
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
	(node_param + i)->name = NULL;
	return node_param;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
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

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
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
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		for (group = (struct attribute_group **)grps; *group != NULL; group++)
			size ++;
	} else {
		return -1;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	root_node = (struct sysfs_node*)osal_calloc((size_t)size + 1UL, sizeof(struct sysfs_node));
	if (root_node == NULL)
		return -ENOMEM;

	for (i = 0; i < size; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		group = ((struct attribute_group **)grps + i);
		if((*group)->name != NULL) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
			(root_node + i)->name = (*group)->name;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
			(root_node + i)->isdir = 1;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
			osal_list_head_init(&(root_node + i)->child_head);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
			(root_node + i)->child = sysfs_create_node((*group));
		}
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
	(root_node + size)->name = NULL;

	kobj->_sysfs_node = root_node;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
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
	if (groups == NULL)
		return;
	osal_free(kobj->_sysfs_node);
	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int sysfs_create_group(struct kobject *kobj,
		       const struct attribute_group *grp)
{
	s32 ret;
	struct sysfs *sfs = &kobj->sfs;
	struct sysfs_node *root_node;
	struct attribute_group **group;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	group = (struct attribute_group **)osal_calloc(2, sizeof(struct attribute_group *));
	if (group == NULL)
		return -1;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	*group = (struct attribute_group *)grp;
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	*(group + 1) = (struct attribute_group *)NULL;
	// is a dir
	if((*group)->name != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		root_node = (struct sysfs_node*)osal_calloc(2, sizeof(struct sysfs_node));
		if (root_node == NULL) {
			osal_free(group);
			return -1;
		}
		root_node->name = (*group)->name;
		root_node->isdir = 1;
		osal_list_head_init(&root_node->child_head);
		root_node->child = sysfs_create_node((*group));
		if (root_node->child == NULL) {
			osal_free(root_node);
			osal_free(group);
			return -1;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_02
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

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
void sysfs_remove_group(struct kobject *kobj,
			const struct attribute_group *grp)
{
	//todo, free dir child
	osal_free(kobj->groups);
	osal_free(kobj->_sysfs_node);
	return;
};
