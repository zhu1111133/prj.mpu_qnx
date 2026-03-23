
#include "osal.h"
#include "moduleparam.h"


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int32_t module_param_show_int(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct qnx_param **grp = (struct qnx_param **)sys->priv;
	struct qnx_param **attr;

	for (attr = grp; *attr != NULL; attr++) {
		if(strcmp((*attr)->name, name) == 0) {
			if ((*attr)->perm  & 0x100U)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			//coverity[cert_err33_c_violation:SUPPRESS]
				ret = snprintf(buf, PAGE_SIZE, "%d\n", *(int*)((*attr)->arg));
			else
				ret = snprintf(buf, PAGE_SIZE, "read %s: Permission denied\n", name);
			break;
		}
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int32_t module_param_store_int(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	s32 ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct qnx_param **grp = (struct qnx_param **)sys->priv;
	struct qnx_param **attr;

	for (attr = grp; *attr != NULL; attr++) {
		if(strcmp((*attr)->name, name) == 0) {
			if (((*attr)->perm  & 0x80U)){
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS],  ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS],  ## violation reason SYSSW_V_22.9_01
				*(int*)(*attr)->arg = (int)strtol(buf, NULL, 0);
				ret = 0;
			} else {
				ret = -1;
			}
			break;
		}
	}

	return ret < 0? ret:0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int32_t qnx_param_create_group(struct sysfs *sfs, struct qnx_param **grp, char *module_name)
{
	u32 i=0, size = 0;
	s32 ret;
	struct qnx_param **attr;
	struct sysfs_node* root_node;

	for (attr = (struct qnx_param **)grp; *attr != NULL; attr++) {
		size ++;
	}
	if (size == 0U)
		return -1;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	root_node = (struct sysfs_node*)osal_calloc((size_t)size + 1UL, sizeof(struct sysfs_node));
	if (root_node == NULL)
		return -1;

	for (i=0, attr = (struct qnx_param **)grp; *attr != NULL; i++, attr++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		(root_node + i)->name = (*attr)->name;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		(root_node + i)->isdir = 0;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		(root_node + i)->func.show = (*attr)->show;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		(root_node + i)->func.store = (*attr)->store;
	}

	(void)snprintf(sfs->path, sizeof(sfs->path), "/sys/module/%s/parameters/", module_name);
	sfs->nbytes = PAGE_SIZE;
	sfs->isparam = 0;
	sfs->exit = 0;
	sfs->root = root_node;
	sfs->priv = grp;
	sfs->self = NULL;
	ret = os_sysfs_init(sfs);
	if (ret < 0) {
		osal_free(root_node);
	}

	return ret;
};





