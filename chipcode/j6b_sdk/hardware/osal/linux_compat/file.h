#ifndef _OSAL_LINUX_COMPAT_FILE_H
#define _OSAL_LINUX_COMPAT_FILE_H

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
typedef long long loff_t;
//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
typedef unsigned int dev_t;
#define __bitwise

struct inode {
	void			*i_private; 
	void			*i_cdev;
	dev_t			i_rdev;
};

typedef unsigned int __bitwise fmode_t;
struct file {
    void *private_data;
	uint32_t f_flags;
	loff_t			f_pos;
	fmode_t			f_mode;
	int32_t peer_pid;
	uint32_t private_flags;
};


#define MISC_MAJOR		10
#define MISC_DYNAMIC_MINOR	255

#define MINORBITS	20
#define MINORMASK	((1U << MINORBITS) - 1U)
#define MAJOR(dev)  ((unsigned int) ((dev) >> MINORBITS))
#define MINOR(dev)	((unsigned int) ((dev) & MINORMASK))
#define MKDEV(ma,mi)	(((ma) << MINORBITS) | (mi))
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline unsigned iminor(const struct inode *inode)
{
	return MINOR(inode->i_rdev);
}
struct class {
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint32_t unused;
};

#define class_create(...)		__builtin_return_address(0)
#define class_create_file(...)		0
#define class_register(...)		0
#define class_unregister(...)
#define class_remove_file(...)
#define class_destroy(...)

struct poll_table_struct {
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint32_t unused;
		void *ctp;
		void *msg;
};
//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
typedef long long loff_t;

typedef unsigned __bitwise __poll_t;

struct vm_area_struct {
	/* The first cache line has the info for VMA tree walking. */
	unsigned long vm_start;		/* Our start address within vm_mm. */
	unsigned long vm_end;		/* The first byte after our end address*/
    unsigned long vm_pgoff;
};

struct file_operations {
	struct module *owner;
	ssize_t (*read) (struct file *, char __user *, size_t, loff_t *);
	loff_t (*llseek) (struct file *, loff_t, int);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	ssize_t (*write) (struct file *, const char __user *, size_t, loff_t *);
	__poll_t (*poll) (struct file *, struct poll_table_struct *);
	int (*mmap) (struct file *, struct vm_area_struct *);
	int (*open) (struct inode *, struct file *);
	int (*release) (struct inode *, struct file *);
	long (*unlocked_ioctl) (struct file *, unsigned int, unsigned long);
	long (*compat_ioctl) (struct file *, unsigned int, unsigned long);
	int (*unblock) (struct inode *, struct file *);
};
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline loff_t noop_llseek(struct file *file, loff_t offset, int whence)
{
	return 0;
}

static inline int remap_vmalloc_range(struct vm_area_struct *vma, void *addr,
						unsigned long pgoff)
{
    return 0;
}

#define S_IRWXUGO	(S_IRWXU|S_IRWXG|S_IRWXO)
#define S_IALLUGO	(S_ISUID|S_ISGID|S_ISVTX|S_IRWXUGO)
#define S_IRUGO		(S_IRUSR|S_IRGRP|S_IROTH)
#define S_IWUGO		(S_IWUSR|S_IWGRP|S_IWOTH)
#define S_IXUGO		(S_IXUSR|S_IXGRP|S_IXOTH)
#endif
