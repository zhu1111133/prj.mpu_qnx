#include "osal.h"
#include "seq_file.h"

static void seq_vprintf(struct seq_file *m, const char *f, va_list args)
{
	int len;

	if (m->count < m->size) {
		len = vsnprintf(m->buf + m->count, m->size - m->count, f, args);
		if (m->count + len < m->size) {
			m->count += len;
			return;
		}
	}
	m->count = m->size;
}

void seq_printf(struct seq_file *m, const char *f, ...)
{
	va_list args;

	va_start(args, f);
	seq_vprintf(m, f, args);
	va_end(args);
}

static bool seq_has_overflowed(struct seq_file *m)
{
	return m->count == m->size;
}

static void *seq_buf_alloc(unsigned long size)
{
	if (size > MAX_RW_COUNT)
		return NULL;

	return osal_kzalloc(size, OSAL_KMALLOC_KERNEL);
}

static int traverse(struct seq_file *m, loff_t offset)
{
	loff_t pos = 0;
	int error = 0;
	void *p;

	m->index = 0;
	m->count = m->from = 0;
	if (!offset)
		offset = MAX_DEBUGFS_DATA_SIZE;

	if (!m->buf) {
		m->buf = seq_buf_alloc(m->size = MAX_DEBUGFS_DATA_SIZE);
		if (!m->buf)
			return -ENOMEM;
	}
	p = m->op->start(m, &m->index);
	while (p) {
		error = PTR_ERR(p);
		if (IS_ERR(p))
			break;
		error = m->op->show(m, p);
		if (error < 0)
			break;
		if (!!error == 0) {
			error = 0;
			m->count = 0;
		}
		if (seq_has_overflowed(m))
			goto Eoverflow;
		p = m->op->next(m, p, &m->index);
		if (pos + m->count > offset) {
			m->from = offset - pos;
			m->count -= m->from;
			break;
		}
		pos += m->count;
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
	m->buf = seq_buf_alloc(m->size <<= 1);
	return !m->buf ? -ENOMEM : -EAGAIN;
}

ssize_t seq_read(struct file *file, char __user *buf, size_t size, loff_t *ppos)
{
	struct seq_file *m = file->private_data;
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
		goto Done;
	} else {
		m->read_pos = *ppos;
	}

        memcpy(buf, m->buf, size);
        osal_kfree(m->buf);
        copied = size;

Done:
	osal_mutex_unlock(&m->lock);
	return copied;
};

loff_t seq_lseek(struct file *file, loff_t offset, int whence)
{
	return 0;
};

int single_release(struct inode *inode, struct file *file)
{
        struct seq_file *p = file->private_data;

         if (p) {
                if (p->op)
                        osal_kfree((void *)p->op);
                osal_kfree((void *)p);
        }

	return 0;
};

void *single_start(struct seq_file *p, loff_t *pos)
{
	return *pos ? NULL : SEQ_START_TOKEN;
}

void *single_next(struct seq_file *p, void *v, loff_t *pos)
{
	++*pos;
	return NULL;
}

static void single_stop(struct seq_file *p, void *v)
{
}

static int seq_open(struct file *file, const struct seq_operations *op)
{
	struct seq_file *p;

	p = osal_kzalloc(sizeof(struct seq_file), OSAL_KMALLOC_KERNEL);
	if (!p)
		return -ENOMEM;

	file->private_data = p;

	p->op = op;

	osal_mutex_init(&p->lock);

	// No refcounting: the lifetime of 'p' is constrained
	// to the lifetime of the file.
	p->file = file;

	return 0;
}

int single_open(struct file *file, int (*show)(struct seq_file *, void *),
		void *data)
{
	struct seq_operations *op = osal_kzalloc(sizeof(struct seq_operations), OSAL_KMALLOC_KERNEL);
	int res = -ENOMEM;

	if (op) {
		op->start = single_start;
		op->next = single_next;
		op->stop = single_stop;
		op->show = show;
		res = seq_open(file, op);
		if (!res)
			((struct seq_file *)file->private_data)->private = data;
		else
			osal_kfree(op);
	}
	return res;
};

static void seq_set_overflow(struct seq_file *m)
{
	m->count = m->size;
}

void seq_puts(struct seq_file *m, const char *s)
{
	int len = strlen(s);

	if (m->count + len >= m->size) {
		seq_set_overflow(m);
		return;
	}
	memcpy(m->buf + m->count, s, len);
	m->count += len;
}

void seq_putc(struct seq_file *m, char c)
{
	if (m->count >= m->size)
		return;

	m->buf[m->count++] = c;
}
