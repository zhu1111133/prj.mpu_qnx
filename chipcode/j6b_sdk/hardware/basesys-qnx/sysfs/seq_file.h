#ifndef _SYSFS_SEQ_FILE_H
#define _SYSFS_SEQ_FILE_H
#include "osal.h"
#define SEQ_START_TOKEN ((void *)1)
#define MAX_RW_COUNT (INT_MAX & PAGE_MASK)

struct seq_operations;

struct seq_file {
	char *buf;
	size_t size;
	size_t from;
	size_t count;
	size_t pad_until;
	loff_t index;
	loff_t read_pos;
	osal_mutex_t lock;
	const struct seq_operations *op;
	int poll_event;
	const struct file *file_info;
	void *private;
};

struct seq_operations {
	void * (*start) (struct seq_file *m, loff_t *pos);
	void (*stop) (struct seq_file *m, void *v);
	void * (*next) (struct seq_file *m, void *v, loff_t *pos);
	int (*show) (struct seq_file *m, void *v);
};
void seq_printf(struct seq_file *m, const char *f, ...);
ssize_t seq_read(struct file *file, char __user *buf, size_t size, loff_t *ppos);
loff_t seq_lseek(struct file *file, loff_t offset, int whence);
int single_release(struct inode *inode, struct file *file);
void *single_start(struct seq_file *p, loff_t *pos);
void *single_next(struct seq_file *p, void *v, loff_t *pos);
int single_open(struct file *file, int (*show)(struct seq_file *, void *),
		void *data);
void seq_putc(struct seq_file *m, char c);
void seq_puts(struct seq_file *m, const char *s);
#endif