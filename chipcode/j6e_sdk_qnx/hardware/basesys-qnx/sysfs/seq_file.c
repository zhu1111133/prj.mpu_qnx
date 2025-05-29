#include "osal.h"
#include "seq_file.h"

//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS],  ## violation reason SYSSW_V_17.1_01
static void seq_vprintf(struct seq_file *m, const char *f, va_list args)
{
	int len;

	if (m->count < m->size) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len = vsnprintf(m->buf + m->count, m->size - m->count, f, args);
		if (m->count + (size_t)len < m->size) {
			m->count += (size_t)len;
			return;
		}
	}
	m->count = m->size;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
void seq_printf(struct seq_file *m, const char *f, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list args;
    //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(args, f);
	seq_vprintf(m, f, args);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(args);
}

static bool seq_has_overflowed(struct seq_file *m)
{
	return m->count == m->size;
}

static void *seq_buf_alloc(unsigned long size)
{
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (size > MAX_RW_COUNT)
		return NULL;

	return osal_kzalloc(size, OSAL_KMALLOC_KERNEL);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int traverse(struct seq_file *m, loff_t offset)
{
	loff_t pos = 0;
	int error = 0;
	void *p;

	m->index = 0;
	m->count = m->from = 0;
	if (offset == 0)
		offset = MAX_DEBUGFS_DATA_SIZE;

	if (m->buf == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		m->buf = seq_buf_alloc(m->size = MAX_DEBUGFS_DATA_SIZE);
		if (m->buf == NULL)
			return -ENOMEM;
	}
	p = m->op->start(m, &m->index);
	while (p != NULL) {
		error = (int)PTR_ERR(p);
		if (IS_ERR(p))
			break;
		error = m->op->show(m, p);
		if (error < 0)
			break;
		if (error == 0) {
			error = 0;
			m->count = 0;
		}
		if (seq_has_overflowed(m))
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto Eoverflow;
		p = m->op->next(m, p, &m->index);
		if (pos + (loff_t)m->count > offset) {
			m->from = (size_t)offset - (size_t)pos;
			m->count -= m->from;
			break;
		}
		pos += (loff_t)m->count;
		m->count = 0;
		if (pos == offset)
			break;
	}
	m->op->stop(m, p);
	return error;

Eoverflow:
	m->op->stop(m, p);
	osal_kfree(m->buf);
	m->count = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	m->buf = seq_buf_alloc(m->size <<= 1);
	return m->buf == NULL ? -ENOMEM : -EAGAIN;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
ssize_t seq_read(struct file *file_flag, char __user *buf, size_t size, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct seq_file *m = file_flag->private_data;
	size_t copied = 0;
	int err = 0;
	osal_mutex_lock(&m->lock);

	while ((err = traverse(m, *ppos)) == -EAGAIN)
		;
	if (err) {
		/* With prejudice... */
		m->read_pos = 0;
		m->index = 0;
		m->count = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto Done;
	} else {
		m->read_pos = *ppos;
	}

        memcpy(buf, m->buf, size);
        osal_kfree(m->buf);
        copied = size;

Done:
	osal_mutex_unlock(&m->lock);
	return (ssize_t)copied;
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
loff_t seq_lseek(struct file *file_flag, loff_t offset, int whence)
{
	return 0;
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int single_release(struct inode *inode_flag, struct file *file_flag)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
        struct seq_file *p = file_flag->private_data;

         if (p != NULL) {
                if (p->op != NULL)
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
                        osal_kfree((void *)p->op);
                osal_kfree((void *)p);
        }

	return 0;
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
void *single_start(struct seq_file *p, loff_t *pos)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	return *pos != 0L ? NULL : SEQ_START_TOKEN;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
void *single_next(struct seq_file *p, void *v, loff_t *pos)
{
	++*pos;
	return NULL;
}

static void single_stop(struct seq_file *p, void *v)
{
}

static int seq_open(struct file *file_flag, const struct seq_operations *op)
{
	struct seq_file *p;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p = osal_kzalloc(sizeof(struct seq_file), OSAL_KMALLOC_KERNEL);
	if (p == NULL)
		return -ENOMEM;

	file_flag->private_data = p;

	p->op = op;

	osal_mutex_init(&p->lock);

	// No refcounting: the lifetime of 'p' is constrained
	// to the lifetime of the file.
	p->file_info = file_flag;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
int single_open(struct file *file_flag, int (*show)(struct seq_file *, void *),
		void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct seq_operations *op = osal_kzalloc(sizeof(struct seq_operations), OSAL_KMALLOC_KERNEL);
	int res = -ENOMEM;

	if (op != NULL) {
		op->start = single_start;
		op->next = single_next;
		op->stop = single_stop;
		op->show = show;
		res = seq_open(file_flag, op);
		if (res == 0)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			((struct seq_file *)file_flag->private_data)->private = data;
		else
			osal_kfree(op);
	}
	return res;
};

static void seq_set_overflow(struct seq_file *m)
{
	m->count = m->size;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
void seq_puts(struct seq_file *m, const char *s)
{
	int len = (int)strlen(s);

	if (m->count + (size_t)len >= m->size) {
		seq_set_overflow(m);
		return;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_03
	memcpy(m->buf + m->count, s, (size_t)len);
	m->count += (size_t)len;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04
void seq_putc(struct seq_file *m, char c)
{
	if (m->count >= m->size)
		return;

	m->buf[m->count++] = c;
}
