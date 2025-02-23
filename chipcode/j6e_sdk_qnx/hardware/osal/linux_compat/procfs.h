#ifndef _OSAL_LINUX_COMPAT_PROCFS_H
#define _OSAL_LINUX_COMPAT_PROCFS_H

#include "./../../basesys-qnx/sysfs/sysfs_api.h"
#define PROC_NAME_MAX 64

struct proc_ops {
	unsigned int proc_flags;
	int	(*proc_open)(struct inode *, struct file *);
	ssize_t	(*proc_read)(struct file *, char __user *, size_t, loff_t *);
	ssize_t	(*proc_write)(struct file *, const char __user *, size_t, loff_t *);
	/* mandatory unless nonseekable_open() or equivalent is used */
	loff_t	(*proc_lseek)(struct file *, loff_t, int);
	int	(*proc_release)(struct inode *, struct file *);
};

struct proc_dir_entry {
	char name[PROC_NAME_MAX];
	struct inode inode;
	struct file file;
	void *data;
	osal_list_head_t child;
	struct proc_dir_entry *parent;
	osal_list_head_t list;
	osal_spinlock_t d_lock;
	const struct proc_ops *proc_ops;
	struct sysfs *sys_fs;
	struct sysfs_node sys_node;
};

struct proc_dir_entry *proc_create_data(const char *name, umode_t mode,
		struct proc_dir_entry *parent,
		const struct proc_ops *proc_ops, void *data);
struct proc_dir_entry *proc_create(const char *name, umode_t mode,
				   struct proc_dir_entry *parent,
				   const struct proc_ops *proc_ops);
struct proc_dir_entry *proc_mkdir(const char *name,
		struct proc_dir_entry *parent);
void proc_remove(struct proc_dir_entry *de);
void remove_proc_entry(const char *name, struct proc_dir_entry *parent);

static inline void *pde_data(const struct inode *inode)
{
	return inode->i_private;

}

#endif
