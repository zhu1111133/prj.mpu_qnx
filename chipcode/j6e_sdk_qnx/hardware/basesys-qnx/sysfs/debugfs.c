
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

typedef unsigned int __bitwise fmode_t;
#define FMODE_LSEEK		(( fmode_t)0x4)
/* file can be accessed using pread */
#define FMODE_PREAD		(( fmode_t)0x8)
/* file can be accessed using pwrite */
#define FMODE_PWRITE		(( fmode_t)0x10)
int nonseekable_open(struct inode *inode, struct file *filp)
{
	filp->f_mode &= ~(FMODE_LSEEK | FMODE_PREAD | FMODE_PWRITE);
	return 0;
}

ssize_t simple_read_from_buffer(void __user *to, size_t count, loff_t *ppos,
				const void *from, size_t available)
{
	loff_t pos = *ppos;
	size_t ret;

	if (pos < 0)
		return -EINVAL;
	if (pos >= available || !count)
		return 0;
	if (count > available - pos)
		count = available - pos;
	ret = osal_copy_to_app(to, from + pos, count);
	if (ret == count)
		return -EFAULT;
	count -= ret;
	*ppos = pos + count;
	return count;
}

int simple_open(struct inode *inode, struct file *file)
{
	if (inode->i_private)
		file->private_data = inode->i_private;
	return 0;
}

int simple_attr_open(struct inode *inode, struct file *file,
		     int (*get)(void *, u64 *), int (*set)(void *, u64),
		     const char *fmt)
{
	struct simple_attr *attr;

	attr = osal_kzalloc(sizeof(*attr), OSAL_KMALLOC_KERNEL);
	if (!attr)
		return -ENOMEM;

	attr->get = get;
	attr->set = set;
	attr->data = inode->i_private;
	attr->fmt = fmt;
	osal_mutex_init(&attr->mutex);

	file->private_data = attr;

	return nonseekable_open(inode, file);
}

int simple_attr_release(struct inode *inode, struct file *file)
{
	osal_kfree(file->private_data);
	return 0;
}

ssize_t simple_attr_read(struct file *file, char __user *buf,
			 size_t len, loff_t *ppos)
{
	struct simple_attr *attr;
	size_t size;
	ssize_t ret;

	attr = file->private_data;

	if (!attr->get)
		return -EACCES;

	osal_mutex_lock(&attr->mutex);

	if (*ppos && attr->get_buf[0]) {
		/* continued read */
		size = strlen(attr->get_buf);
	} else {
		/* first read */
		u64 val;
		ret = attr->get(attr->data, &val);
		if (ret)
			goto out;

		size = snprintf(attr->get_buf, sizeof(attr->get_buf),
				 attr->fmt, (unsigned long long)val);
	}

	ret = simple_read_from_buffer(buf, len, ppos, attr->get_buf, size);
out:
	osal_mutex_unlock(&attr->mutex);
	return ret;
}

static ssize_t simple_attr_write_xsigned(struct file *file, const char __user *buf,
			  size_t len, loff_t *ppos, bool is_signed)
{
	struct simple_attr *attr;
	unsigned long long val;
	size_t size;
	ssize_t ret;

	attr = file->private_data;
	if (!attr->set)
		return -EACCES;

	osal_mutex_lock(&attr->mutex);

	ret = -EFAULT;
	size = min(sizeof(attr->set_buf) - 1, len);
	if (osal_copy_from_app(attr->set_buf, buf, size))
		goto out;

	attr->set_buf[size] = '\0';
	if (is_signed)
		ret = kstrtoll(attr->set_buf, 0, (long long *)&val);
	else
		ret = kstrtoull(attr->set_buf, 0, &val);
	if (ret)
		goto out;
	ret = attr->set(attr->data, val);
	if (ret == 0)
		ret = len; /* on success, claim we got the whole input */
out:
	osal_mutex_unlock(&attr->mutex);
	return ret;
}


ssize_t simple_attr_write(struct file *file, const char __user *buf,
			  size_t len, loff_t *ppos)
{
	return simple_attr_write_xsigned(file, buf, len, ppos, false);
}


ssize_t simple_attr_write_signed(struct file *file, const char __user *buf,
			  size_t len, loff_t *ppos)
{
	return simple_attr_write_xsigned(file, buf, len, ppos, true);
}

static int32_t osal_debugfs_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct dentry *root = (struct dentry *)sys->priv;
	struct dentry *tmp, *entry;
	int32_t ret = 0;
	loff_t ppos = 0;

	osal_spin_lock(&root->d_lock);
	osal_list_for_each_entry_safe(entry, tmp, &root->child, list) {
		if(strcmp(entry->name, name) == 0) {
			entry->inode.i_private = entry->priv_data;
			entry->ops->open(&entry->inode, &entry->file);
			if (entry->ops->read)
				ret = entry->ops->read(&entry->file, buf, len, &ppos);
			if (entry->ops->release)
				entry->ops->release(&entry->inode, &entry->file);
			break;
		}
	}
	osal_spin_unlock(&root->d_lock);

	return ret;
}


static int32_t osal_debugfs_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct dentry *root = (struct dentry *)sys->priv;
	struct dentry *tmp, *entry;
	loff_t ppos = 0;

	osal_spin_lock(&root->d_lock);
	osal_list_for_each_entry_safe(entry, tmp, &root->child, list) {
		if(strcmp(entry->name, name) == 0) {
			entry->inode.i_private = entry->priv_data;
			entry->ops->open(&entry->inode, &entry->file);
			if (entry->ops->write)
				entry->ops->write(&entry->file, buf, len, &ppos);
			if (entry->ops->release)
				entry->ops->release(&entry->inode, &entry->file);
		}
	}
	osal_spin_unlock(&root->d_lock);

	return 0;
}
struct dentry *debugfs_create_dir(const char *name, struct dentry *parent)
{
	struct sysfs *sys_fs;
	struct dentry *entry;
	int32_t ret;

	entry = osal_kzalloc(sizeof(struct dentry), OSAL_KMALLOC_KERNEL);
	if (entry == NULL)
		return NULL;

	sys_fs = &entry->sys_fs;
	if (parent) {
		ret = snprintf(sys_fs->path, sizeof(sys_fs->path), "%s/%s", parent->sys_fs.path, name);
	} else {
		ret = snprintf(sys_fs->path, sizeof(sys_fs->path), "/sys/kernel/debug/%s", name);
	}
	if (ret <= 0)
		return NULL;
	entry->child_cnt = 0;
	strncpy(entry->name, name, sizeof(entry->name) - 1);

	sys_fs->nbytes = MAX_DEBUGFS_DATA_SIZE;
	sys_fs->isparam = 0;
	sys_fs->exit = 0;
	sys_fs->root = entry->node;
	sys_fs->priv = entry;

	osal_spin_init(&entry->d_lock);
	osal_list_head_init(&entry->child);
	osal_list_head_init(&entry->list);

	if (parent) {
		entry->d_parent = parent;
		osal_spin_lock(&parent->d_lock);
		osal_list_add(&entry->list, &parent->child);
		osal_spin_unlock(&parent->d_lock);
	}

	return entry;
}

struct dentry *debugfs_create_file(const char *name, umode_t mode,
				   struct dentry *parent, void *data,
				   const struct file_operations *fops)
{
	struct sysfs *sys_fs;
	struct dentry *entry;
	int32_t ret;

	if (parent == NULL) {
		return NULL;
	}

	entry = osal_kzalloc(sizeof(struct dentry), OSAL_KMALLOC_KERNEL);
	if (entry == NULL)
		return NULL;

	sys_fs = &parent->sys_fs;

	if (parent->child_cnt != 0) {
		os_sysfs_exit(sys_fs);
	}

	strncpy(entry->name, name, sizeof(entry->name) - 1);
	entry->child_cnt = 0;

	parent->node[parent->child_cnt].name = entry->name;
	parent->node[parent->child_cnt].isdir = 0;
	parent->node[parent->child_cnt].func.show = osal_debugfs_show;
	parent->node[parent->child_cnt].func.store = osal_debugfs_store;

	sys_fs->nbytes = MAX_DEBUGFS_DATA_SIZE;
	sys_fs->isparam = 0;
	sys_fs->exit = 0;
	sys_fs->root = parent->node;
	sys_fs->priv = parent;

	ret = os_sysfs_init(sys_fs);
	if (ret < 0) {
		osal_kfree(entry);
		return NULL;
	}

	entry->priv_data = data;
	entry->ops = fops;

	osal_spin_init(&entry->d_lock);
	osal_list_head_init(&entry->child);
	osal_list_head_init(&entry->list);

	if (parent) {
		entry->d_parent = parent;
		osal_spin_lock(&parent->d_lock);
		osal_list_add(&entry->list, &parent->child);
		parent->child_cnt++;
		osal_spin_unlock(&parent->d_lock);
	}

	return entry;
}

void debugfs_remove(struct dentry *dentry)
{
	struct dentry *d_child, *temp;
	if (dentry == NULL)
		return;

	osal_spin_lock(&dentry->d_lock);
	osal_list_for_each_entry_safe(d_child, temp, &dentry->child, list) {
		osal_list_del(&d_child->list);
		os_sysfs_exit(&d_child->sys_fs);
		osal_kfree(d_child);
	}
	osal_spin_unlock(&dentry->d_lock);

	osal_kfree(dentry);
}
