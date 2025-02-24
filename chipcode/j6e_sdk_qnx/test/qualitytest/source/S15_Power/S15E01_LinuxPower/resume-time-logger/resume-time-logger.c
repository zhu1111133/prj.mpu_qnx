#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>
#include <linux/seq_file.h>
#include <asm/io.h>

#define PROC_FILENAME "resume_time_logger"

static uint64_t cntfrq = 0;
static uint64_t cntpct = 0;
static uint64_t time_us = 0;

static int resume_time_logger_show(struct seq_file *m, void *v)
{
	seq_printf(m, "cntfrq_el0: %llu\ncntpct_el0: %llu\ntime_us: %llu\n", cntfrq, cntpct, time_us);
	return 0;
}

static int resume_time_logger_open(struct inode *bl31_log_inode, struct file *resume_time_logger_file)
{
	return single_open(resume_time_logger_file, resume_time_logger_show, NULL);
}

static ssize_t resume_time_logger_write(struct file *filp, const char __user *buf, size_t count, loff_t *f_ops)
{
	asm volatile("mrs %0, cntfrq_el0" : "=r" (cntfrq));
	asm volatile("mrs %0, cntpct_el0" : "=r" (cntpct));
	time_us = cntpct * 1000000 / cntfrq;

	return (ssize_t)count;
}

static const struct proc_ops proc_fops = {
	.proc_open = resume_time_logger_open,
	.proc_read	= seq_read,
	.proc_write	= resume_time_logger_write,
};

static int __init resume_time_logger_init(void) {
	proc_create(PROC_FILENAME, 0, NULL, &proc_fops);
	pr_info("resume_time_logger module loaded\n");

	return 0;
}

static void __exit resume_time_logger_exit(void) {
	remove_proc_entry(PROC_FILENAME, NULL);
	pr_info("resume_time_logger module unloaded\n");
}

module_init(resume_time_logger_init);
module_exit(resume_time_logger_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Xin.Zhu <xin01.zhu@horizon.cc>");
MODULE_DESCRIPTION("A module to logger resume time");
