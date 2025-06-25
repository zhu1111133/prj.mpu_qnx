
#include "osal.h"
#include "debugfs.h"

struct simple_attr {
	int (*get)(void *, u64 *);
	int (*set)(void *, u64);
	char get_buf[24];	/* enough to store a u64 and "\n\0" */
	char set_buf[24];
	void *data;
	const char *fmt;	/* format for read operation */
	osal_mutex_t mutex;	/* protects access to these buffers */
};

//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_1
typedef unsigned int __bitwise fmode_t;
#define FMODE_LSEEK		(( fmode_t)0x4)
/* file can be accessed using pread */
#define FMODE_PREAD		(( fmode_t)0x8)
/* file can be accessed using pwrite */
#define FMODE_PWRITE		(( fmode_t)0x10)
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int nonseekable_open(struct inode *inode_flag, struct file *filp)
{
	filp->f_mode &= ~(FMODE_LSEEK | FMODE_PREAD | FMODE_PWRITE);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
ssize_t simple_read_from_buffer(void __user *to, size_t count, loff_t *ppos,
				const void *from, size_t available)
{
	loff_t pos = *ppos;
	size_t ret;

	if (pos < 0)
		return -EINVAL;
	if (pos >=(loff_t)available || count == 0u)
		return 0;
	if (count > available - (size_t)pos)
		count = available - (size_t)pos;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	ret = osal_copy_to_app(to, from + pos, count);
	if (ret == count)
		return -EFAULT;
	count -= ret;
	*ppos = pos + (loff_t)count;
	return (ssize_t)count;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int simple_open(struct inode *inode_flag, struct file *file_flag)
{
	if (inode_flag->i_private != NULL)
		file_flag->private_data = inode_flag->i_private;
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int simple_attr_open(struct inode *inode_flag, struct file *file_flag,
		     int (*get)(void *, u64 *), int (*set)(void *, u64),
		     const char *fmt)
{
	struct simple_attr *attr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03 
	attr = osal_kzalloc(sizeof(*attr), OSAL_KMALLOC_KERNEL);
	if (attr == NULL)
		return -ENOMEM;

	attr->get = get;
	attr->set = set;
	attr->data = inode_flag->i_private;
	attr->fmt = fmt;
	osal_mutex_init(&attr->mutex);

	file_flag->private_data = attr;

	return nonseekable_open(inode_flag, file_flag);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int simple_attr_release(struct inode *inode_flag, struct file *file_flag)
{
	osal_kfree(file_flag->private_data);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
ssize_t simple_attr_read(struct file *file_flag, char __user *buf,
			 size_t len, loff_t *ppos)
{
	struct simple_attr *attr;
	size_t size;
	ssize_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    attr = file_flag->private_data;

	if (attr->get == NULL)
		return -EACCES;

	osal_mutex_lock(&attr->mutex);

	if (*ppos != 0L && attr->get_buf[0] != (char)0) {
		/* continued read */
		size = strlen(attr->get_buf);
	} else {
		/* first read */
		u64 val;
		ret = attr->get(attr->data, &val);
		if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;

		size = (size_t)snprintf(attr->get_buf, sizeof(attr->get_buf),
				 attr->fmt, (unsigned long long)val);
	}

	ret = simple_read_from_buffer(buf, len, ppos, attr->get_buf, size);
out:
	osal_mutex_unlock(&attr->mutex);
	return ret;
}

static ssize_t simple_attr_write_xsigned(struct file *file_flag, const char __user *buf,
			  size_t len, loff_t *ppos, bool is_signed)
{
	struct simple_attr *attr;
	unsigned long long val;
	size_t size;
	ssize_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    attr = file_flag->private_data;
	if (attr->set == NULL)
		return -EACCES;

	osal_mutex_lock(&attr->mutex);

	ret = -EFAULT;
	size = min(sizeof(attr->set_buf) - 1U, len);
	if (osal_copy_from_app(attr->set_buf, buf, size))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

	attr->set_buf[size] = '\0';
	if (is_signed)
		ret = kstrtoll(attr->set_buf, 0, (long long *)&val);
	else
		ret = kstrtoull(attr->set_buf, 0, &val);
	if (ret)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	ret = attr->set(attr->data, val);
	if (ret == 0)
		ret = (ssize_t)len; /* on success, claim we got the whole input */
out:
	osal_mutex_unlock(&attr->mutex);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
ssize_t simple_attr_write(struct file *file_flag, const char __user *buf,
			  size_t len, loff_t *ppos)
{
	return simple_attr_write_xsigned(file_flag, buf, len, ppos, false);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[HIS_VOCF:SUPPRESS],  ## violation reason SYSSW_V_HIS_VOCFY_06
ssize_t simple_attr_write_signed(struct file *file_flag, const char __user *buf,
			  size_t len, loff_t *ppos)
{
	return simple_attr_write_xsigned(file_flag, buf, len, ppos, true);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_06
static int32_t osal_debugfs_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct dentry *root = (struct dentry *)sys->priv;
	struct dentry *tmp, *entry;
	int32_t ret = 0;
	loff_t ppos = 0;

	osal_spin_lock(&root->d_lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_list_for_each_entry_safe(entry, tmp, &root->child, list) {
		if(strcmp(entry->name, name) == 0) {
			entry->inode_info.i_private = entry->priv_data;
			entry->ops->open(&entry->inode_info, &entry->file_info);
			if (entry->ops->read != NULL)
				ret = (int32_t)entry->ops->read(&entry->file_info, buf, len, &ppos);
			if (entry->ops->release != NULL)
				entry->ops->release(&entry->inode_info, &entry->file_info);
			break;
		}
	}
	osal_spin_unlock(&root->d_lock);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS],  ## violation reason SYSSW_V_HIS_VOCFY_06
static int32_t osal_debugfs_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct dentry *root = (struct dentry *)sys->priv;
	struct dentry *tmp, *entry;
	loff_t ppos = 0;

	osal_spin_lock(&root->d_lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_list_for_each_entry_safe(entry, tmp, &root->child, list) {
		if(strcmp(entry->name, name) == 0) {
			entry->inode_info.i_private = entry->priv_data;
			entry->ops->open(&entry->inode_info, &entry->file_info);
			if (entry->ops->write != NULL)
				entry->ops->write(&entry->file_info, buf, len, &ppos);
			if (entry->ops->release != NULL)
				entry->ops->release(&entry->inode_info, &entry->file_info);
		}
	}
	osal_spin_unlock(&root->d_lock);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct dentry *debugfs_create_dir(const char *name, struct dentry *parent)
{
	struct sysfs *sys_fs = NULL;
	struct dentry *entry = NULL;
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	entry = osal_kzalloc(sizeof(struct dentry), OSAL_KMALLOC_KERNEL);
	if (entry == NULL)
		return NULL;

	sys_fs = &entry->sys_fs;
	if (parent != NULL) {
		ret = snprintf(sys_fs->path, sizeof(sys_fs->path), "%s/%s", parent->sys_fs.path, name);
	} else {
		ret = snprintf(sys_fs->path, sizeof(sys_fs->path), "/sys/kernel/debug/%s", name);
	}
	if (ret <= 0) {
		osal_kfree(entry);
		return NULL;
	}
	entry->child_cnt = 0;
	entry->is_dir = true;
	strncpy(entry->name, name, sizeof(entry->name) - 1U);

	sys_fs->self = NULL;
	sys_fs->nbytes = MAX_DEBUGFS_DATA_SIZE;
	sys_fs->isparam = 0;
	sys_fs->exit = 0;
	sys_fs->root = NULL;
	sys_fs->priv = entry;

	osal_spin_init(&entry->d_lock);
	osal_list_head_init(&entry->child);
	osal_list_head_init(&entry->list);

	ret = os_sysfs_init(sys_fs);
	if (ret < 0) {
		osal_kfree(entry);
		return NULL;
	}

	if (parent != NULL) {
		entry->d_parent = parent;
		osal_spin_lock(&parent->d_lock);
		osal_list_add(&entry->list, &parent->child);
		osal_spin_unlock(&parent->d_lock);
	}

	return entry;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct dentry *debugfs_create_file(const char *name, umode_t mode,
				   struct dentry *parent, void *data,
				   const struct file_operations *fops)
{
	struct sysfs *sys_fs = NULL;
	struct dentry *entry = NULL;
	int32_t ret = 0;

	if (parent == NULL) {
		return NULL;
	}

	if (parent->child_cnt > (uint32_t)MAX_DEBUGFS_CHILED_NODE - 2U) {
		osal_pr_err("%s: %s exceed max node num %d\n", __func__,
				parent->sys_fs.path, MAX_DEBUGFS_CHILED_NODE - 1);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	entry = osal_kzalloc(sizeof(struct dentry), OSAL_KMALLOC_KERNEL);
	if (entry == NULL)
		return NULL;

	sys_fs = &parent->sys_fs;

	strncpy(entry->name, name, sizeof(entry->name) - 1U);
	entry->child_cnt = 0;
	entry->is_dir = false;

	entry->node.name = entry->name;
	entry->node.isdir = 0;
	entry->node.func.show = osal_debugfs_show;
	entry->node.func.store = osal_debugfs_store;

	ret = os_sysfs_create_file(sys_fs, &entry->node);
	if (ret != 0) {
		osal_pr_err("%s: create debugfs node %s error\n", __func__, entry->name);
		osal_kfree(entry);
		return NULL;
	}

	entry->priv_data = data;
	entry->ops = fops;

	osal_spin_init(&entry->d_lock);
	osal_list_head_init(&entry->child);
	osal_list_head_init(&entry->list);

	entry->d_parent = parent;
	osal_spin_lock(&parent->d_lock);
	osal_list_add(&entry->list, &parent->child);
	parent->child_cnt++;
	osal_spin_unlock(&parent->d_lock);

	return entry;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void debugfs_remove(struct dentry *dentry_flag)
{
	struct dentry *d_child = NULL;
	struct dentry *d_parent = NULL;
	struct dentry *temp = NULL;
	int32_t ret = 0;

	if (dentry_flag == NULL)
		return;

	if (dentry_flag->is_dir) {
		osal_spin_lock(&dentry_flag->d_lock);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		osal_list_for_each_entry_safe(d_child, temp, &dentry_flag->child, list) {
			osal_list_del(&d_child->list);
			dentry_flag->child_cnt--;
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
			ret = os_sysfs_delete_file(&dentry_flag->sys_fs, &d_child->node);
			if (ret != 0) {
				osal_pr_err("%s: delete debugfs node %s error\n", __func__, d_child->name);
				return;
			}

			osal_kfree(d_child);
		}
		osal_spin_unlock(&dentry_flag->d_lock);

		os_sysfs_exit(&dentry_flag->sys_fs);
	} else {
		d_parent = dentry_flag->d_parent;
		if (d_parent != NULL) {
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
			ret = os_sysfs_delete_file(&d_parent->sys_fs, &dentry_flag->node);
			if (ret != 0) {
				osal_pr_err("%s: delete debugfs node %s error\n", __func__, dentry_flag->name);
				return;
			}

			osal_spin_lock(&d_parent->d_lock);
			osal_list_del(&dentry_flag->list);
			d_parent->child_cnt--;
			osal_spin_unlock(&d_parent->d_lock);
		} else {
			osal_pr_err("%s: debugfs node %s d_parent is null\n", __func__, dentry_flag->name);
		}
	}

	osal_kfree(dentry_flag);
}
