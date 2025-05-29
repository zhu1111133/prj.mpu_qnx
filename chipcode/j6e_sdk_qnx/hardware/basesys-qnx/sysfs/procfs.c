
#include <osal.h>
#include "../linux_compat/procfs.h"

#define PROCFS_ROOT_DIR "/proc"

//coverity[HIS_VOCF:SUPPRESS],  ## violation reason SYSSW_V_HIS_VOCFY_06
static int32_t osal_procfs_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct proc_dir_entry *root = (struct proc_dir_entry *)sys->priv;
	struct proc_dir_entry *tmp, *entry;
	int32_t ret = 0;
	loff_t ppos = 0;

	if ((sys->self != NULL) && strcmp(sys->self->name, root->name) == 0) {
		entry = root;
		entry->inode.i_private = entry->data;
		entry->proc_ops->proc_open(&entry->inode, &entry->file);
		ret = (int32_t)entry->proc_ops->proc_read(&entry->file, buf, len, &ppos);
		if (entry->proc_ops->proc_release != NULL )
			entry->proc_ops->proc_release(&entry->inode, &entry->file);

		return ret;
	}

	osal_spin_lock(&root->d_lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_list_for_each_entry_safe(entry, tmp, &root->child, list) {
		if(strcmp(entry->name, name) == 0) {
			entry->inode.i_private = entry->data;
			entry->proc_ops->proc_open(&entry->inode, &entry->file);
			ret = (int32_t)entry->proc_ops->proc_read(&entry->file, buf, len, &ppos);
			if (entry->proc_ops->proc_release != NULL)
				entry->proc_ops->proc_release(&entry->inode, &entry->file);
			break;
		}
	}
	osal_spin_unlock(&root->d_lock);

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_06
static int32_t osal_procfs_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct proc_dir_entry *root = (struct proc_dir_entry *)sys->priv;
	struct proc_dir_entry *tmp, *entry;
	loff_t ppos = 0;

	if ((sys->self != NULL) && strcmp(sys->self->name, root->name) == 0) {
		entry = root;
		entry->inode.i_private = entry->data;
		entry->proc_ops->proc_open(&entry->inode, &entry->file);
		entry->proc_ops->proc_write(&entry->file, buf, len, &ppos);
		if (entry->proc_ops->proc_release != NULL)
			entry->proc_ops->proc_release(&entry->inode, &entry->file);

		return 0;
	}

	osal_spin_lock(&root->d_lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_list_for_each_entry_safe(entry, tmp, &root->child, list) {
		if(strcmp(entry->name, name) == 0) {
			entry->inode.i_private = entry->data;
			entry->proc_ops->proc_open(&entry->inode, &entry->file);
			entry->proc_ops->proc_write(&entry->file, buf, len, &ppos);
			if (entry->proc_ops->proc_release !=NULL)
				entry->proc_ops->proc_release(&entry->inode, &entry->file);
			break;
		}
	}
	osal_spin_unlock(&root->d_lock);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct proc_dir_entry *proc_create_data(const char *name, umode_t mode,
		struct proc_dir_entry *parent,
		const struct proc_ops *proc_ops_flag, void *data)
{
	struct sysfs *sys_fs = NULL;
	struct sysfs_node *sys_node = NULL;
	struct proc_dir_entry *entry = NULL;
	int32_t ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	entry = osal_malloc(sizeof(*entry));
	if (entry == NULL) {
		osal_pr_err("malloc error!\n");
		return NULL;
	}

	memset(entry, 0, sizeof(*entry));
	snprintf(entry->name, PROC_NAME_MAX, "%s", name);
	entry->proc_ops = proc_ops_flag;
	entry->data = data;

	sys_node = &entry->sys_node;
	sys_node->name = entry->name;
	sys_node->isdir = 0;
	sys_node->func.show = osal_procfs_show;
	sys_node->func.store = osal_procfs_store;

	if (parent == NULL) {
		osal_spin_init(&entry->d_lock);
		osal_list_head_init(&entry->child);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
        sys_fs = osal_malloc(sizeof(*sys_fs));
		if (sys_fs == NULL) {
			osal_pr_err("malloc error!\n");
			osal_free(entry);

			return NULL;
		}

		memset(sys_fs, 0, sizeof(*sys_fs));
		entry->sys_fs = sys_fs;

		snprintf(sys_fs->path, sizeof(sys_fs->path), "%s/%s", PROCFS_ROOT_DIR, name);

		sys_fs->self = sys_node;
		sys_fs->nbytes = PAGE_SIZE * 4;
		sys_fs->isparam = 0;
		sys_fs->exit = 0;
		sys_fs->root = NULL;
		sys_fs->priv = entry;

		ret = os_sysfs_init(sys_fs);
		if (ret < 0) {
			osal_free(sys_fs);
			osal_free(entry);
			return NULL;
		}
	} else {
		sys_fs = parent->sys_fs;

		ret = os_sysfs_create_file(sys_fs, sys_node);
		if (ret) {
			osal_free(entry);
			return NULL;
		}
		entry->parent = parent;

		osal_spin_lock(&parent->d_lock);
		osal_list_add(&entry->list, &parent->child);
		osal_spin_unlock(&parent->d_lock);
	}

	return entry;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
struct proc_dir_entry *proc_create(const char *name, umode_t mode,
				   struct proc_dir_entry *parent,
				   const struct proc_ops *proc_ops_flag)
{
	return proc_create_data(name, mode, parent, proc_ops_flag, NULL);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct proc_dir_entry *proc_mkdir(const char *name,
		struct proc_dir_entry *parent)
{
	struct sysfs *sys_fs = NULL;
	struct proc_dir_entry *entry = NULL;
	int32_t ret = 0;

	if (parent != NULL) {
		osal_pr_err("Only support mkdir on /proc dir\n");
		return NULL;
	}
    
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	entry = osal_malloc(sizeof(*entry));
	if (entry == NULL) {
		osal_pr_err("malloc error!\n");
		return NULL;
	}

	memset(entry, 0, sizeof(*entry));
	snprintf(entry->name, PROC_NAME_MAX, "%s", name);
	entry->proc_ops = NULL;

	osal_spin_init(&entry->d_lock);
	osal_list_head_init(&entry->child);

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	sys_fs = osal_malloc(sizeof(*sys_fs));
	if (sys_fs == NULL) {
		osal_pr_err("malloc error!\n");
		osal_free(entry);
		return NULL;
	}

	memset(sys_fs, 0, sizeof(*sys_fs));
	entry->sys_fs = sys_fs;
	snprintf(sys_fs->path, sizeof(sys_fs->path), "%s/%s", PROCFS_ROOT_DIR, entry->name);

	sys_fs->nbytes = PAGE_SIZE * 4;
	sys_fs->isparam = 0;
	sys_fs->exit = 0;
	sys_fs->root = NULL;
	sys_fs->priv = entry;
	sys_fs->self = NULL;

	ret = os_sysfs_init(sys_fs);
	if (ret < 0) {
		osal_free(sys_fs);
		osal_free(entry);
		return NULL;
	}

	return entry;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
void proc_remove(struct proc_dir_entry *de)
{
	struct proc_dir_entry *d_child, *temp;
	struct sysfs *sys_fs = NULL;

	if (de == NULL)
		return;

	sys_fs = de->sys_fs;

	osal_spin_lock(&de->d_lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_list_for_each_entry_safe(d_child, temp, &de->child, list) {
		os_sysfs_delete_file(sys_fs, d_child->name);
		osal_list_del(&d_child->list);
		osal_free(d_child);
	}
	osal_spin_unlock(&de->d_lock);

	os_sysfs_exit(sys_fs);
	osal_free(sys_fs);

	osal_free(de);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
void remove_proc_entry(const char *name, struct proc_dir_entry *parent)
{
	struct proc_dir_entry *de = NULL, *temp;

	if ((parent == NULL) || (parent->sys_fs) == NULL) {
		// Fixme: if parent is null, is to remove sysfs self node
		return;
	}
//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	os_sysfs_delete_file(parent->sys_fs, (char *)name);

	osal_spin_lock(&parent->d_lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_list_for_each_entry_safe(de, temp, &parent->child, list) {
		if(strcmp(de->name, name) == 0) {
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
			os_sysfs_delete_file(parent->sys_fs, (char *)name);
			osal_list_del(&de->list);
			osal_free(de);
			break;
		}
	}
	osal_spin_unlock(&parent->d_lock);
}
