// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * PPS core file
 *
 * Copyright (C) 2005-2009   Rodolfo Giometti <giometti@linux.it>
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "hobot-pps.h"
#include "pps.h"
#include "pps_kernel.h"

#define no_llseek NULL
#define capable(CAP_SYS_TIME) 1


static int idr_alloc(int *idr)
{
	int id = 0;
	unsigned int *tmp = (unsigned int *)idr;
	for (id = 0; id < PPS_MAX_SOURCES; id++) {
		if ((*tmp & ((unsigned int)1 << (unsigned int)id)) == 0U) {
			*tmp |= ((unsigned int)1 << (unsigned int)id);
			return id;
		}
	}

	return -ENOSPC;
}

static void idr_remove(int *idr, int id)
{
	unsigned int *tmp = (unsigned int *)idr;
	*tmp &= ~((unsigned int)1 << (unsigned int)id);
}

/*
 * Char device methods
 */

static __poll_t pps_cdev_poll(struct file *pps_file, struct poll_table_struct *wait)
{
#if 0
	struct pps_device *pps = file->private_data;

	poll_wait(file, &pps->queue, wait);

	return EPOLLIN | EPOLLRDNORM;
#endif
    return 0;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int pps_cdev_pps_fetch(struct pps_device *pps, struct pps_fdata *fdata)
{
	unsigned int ev = pps->last_ev;
	int err = 0;

	/* Manage the timeout */
	if (0U != (fdata->timeout.flags & PPS_TIME_INVALID))
		err = osal_wait_event_interruptible((pps->queue),
				(ev != pps->last_ev));
	else {
		unsigned long ticks;

		pr_dbg("timeout %lld.%09d\n",
				(long long) fdata->timeout.sec,
				fdata->timeout.nsec);
		ticks = (unsigned long)fdata->timeout.sec * 1000UL;
		ticks += (unsigned long)fdata->timeout.nsec / (unsigned long)NSEC_PER_MSEC;

		if (ticks != 0UL) {
			int64_t tmp_err = osal_wait_event_interruptible_timeout(
					(pps->queue),
					(ev != pps->last_ev),
					((int64_t)ticks));
			err = (int)tmp_err;
			if (err == 0)
			    return -ETIMEDOUT;
		}
	}

	/* Check for pending signals */
	if (err == -ERESTARTSYS) {
		pr_dbg("pending signal caught\n");
		return -EINTR;
	}

	return 0;
}

static long pps_cdev_ioctl_kc_bind(struct pps_device *pps, void __user *uarg)
{
	struct pps_bind_args bind_args;

	pr_dbg("PPS_KC_BIND\n");

	/* Check the capabilities */
	if (0 == capable(CAP_SYS_TIME))
		return -EPERM;

	if (copy_from_user((void *)&bind_args, uarg,
				sizeof(struct pps_bind_args)) != 0)
		return -EFAULT;

	/* Check for supported capabilities */
	if (((unsigned int)bind_args.edge & ~(unsigned int)pps->info.mode) != 0U) {
		pr_err("unsupported capabilities (%x)\n",
				bind_args.edge);
		return -EINVAL;
	}

	/* Validate parameters roughly */
	if ((unsigned int)bind_args.tsformat != PPS_TSFMT_TSPEC ||
			((unsigned int)bind_args.edge & ~PPS_CAPTUREBOTH) != 0U ||
			bind_args.consumer != PPS_KC_HARDPPS) {
		pr_err("invalid kernel consumer bind"
				" parameters (%x)\n", bind_args.edge);
		return -EINVAL;
	}

	return 0;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static long pps_cdev_ioctl(struct file *pps_file,
		unsigned int cmd, unsigned long arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct pps_device *pps = pps_file->private_data;
	struct pps_kparams params;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	void __user *uarg = (void __user *) arg;
	int err;
	uint64_t flags;

	switch (cmd) {
	case PPS_GETPARAMS:
		pr_dbg("PPS_GETPARAMS\n");

		osal_spin_lock_irqsave(&pps->lock, &flags);

		/* Get the current parameters */
		params = pps->params;

		osal_spin_unlock_irqrestore(&pps->lock, &flags);

		(void)copy_to_user(uarg, (void *)&params, sizeof(struct pps_kparams));

		break;

	case PPS_SETPARAMS:
		pr_dbg("PPS_SETPARAMS\n");

		/* Check the capabilities */
		if (0 == capable(CAP_SYS_TIME))
			return -EPERM;

		(void)copy_from_user((void *)&params, uarg, sizeof(struct pps_kparams));

		if (0U == ((unsigned int)params.mode & (PPS_CAPTUREASSERT | PPS_CAPTURECLEAR))) {
			pr_dbg("capture mode unspecified (%x)\n",
								params.mode);
			return -EINVAL;
		}

		/* Check for supported capabilities */
		if (((unsigned int)params.mode & ~(unsigned int)(pps->info.mode)) != 0U) {
			pr_dbg("unsupported capabilities (%x)\n",
								params.mode);
			return -EINVAL;
		}

		osal_spin_lock_irqsave(&pps->lock, &flags);

		/* Save the new parameters */
		pps->params = params;

		/* Restore the read only parameters */
		if (((unsigned int)params.mode & (PPS_TSFMT_TSPEC | PPS_TSFMT_NTPFP)) == 0U) {
			/* section 3.3 of RFC 2783 interpreted */
			pr_dbg("time format unspecified (%x)\n",
								params.mode);
			unsigned int tmp_mode = (unsigned int)pps->params.mode | PPS_TSFMT_TSPEC;
			pps->params.mode = (int)tmp_mode;
		}
		if ((unsigned int)pps->info.mode & PPS_CANWAIT) {
			unsigned int tmp_pps_mode = (unsigned int)pps->params.mode | PPS_CANWAIT;
			pps->params.mode = (int)tmp_pps_mode;
		}
		pps->params.api_version = PPS_API_VERS;

		/*
		 * Clear unused fields of pps_kparams to avoid leaking
		 * uninitialized data of the PPS_SETPARAMS caller via
		 * PPS_GETPARAMS
		 */
		pps->params.assert_off_tu.flags = 0U;
		pps->params.clear_off_tu.flags = 0U;

		osal_spin_unlock_irqrestore(&pps->lock, &flags);

		break;

	case PPS_GETCAP:
		pr_dbg("PPS_GETCAP\n");

		(void)copy_to_user(uarg, (void *)(&pps->info.mode), sizeof(int));

		break;

	case PPS_FETCH: {
		struct pps_fdata fdata;

		pr_dbg("PPS_FETCH\n");

		(void)copy_from_user((void *)&fdata, uarg, sizeof(struct pps_fdata));

		err = pps_cdev_pps_fetch(pps, &fdata);
		if (err != 0)
			return err;

		/* Return the fetched timestamp */
		osal_spin_lock_irqsave(&pps->lock, &flags);

		fdata.info.assert_sequence = pps->assert_sequence;
		fdata.info.clear_sequence = pps->clear_sequence;
		fdata.info.assert_tu = pps->assert_tu;
		fdata.info.clear_tu = pps->clear_tu;
		fdata.info.current_mode = pps->current_mode;

		osal_spin_unlock_irqrestore(&pps->lock, &flags);

		(void)copy_to_user(uarg, (void *)&fdata, sizeof(struct pps_fdata));

		break;
	}
	case PPS_KC_BIND: {
		long ret = pps_cdev_ioctl_kc_bind(pps, uarg);
		if (ret != 0)
			return ret;

#if 0
		err = pps_kc_bind(pps, &bind_args);
		if (err < 0)
			return err;
#endif

		break;
	}
	default:
		return -ENOTTY;
	}

	return 0;
}

static long pps_cdev_compat_ioctl(struct file *pps_file,
		unsigned int cmd, unsigned long arg)
{
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	return pps_cdev_ioctl(pps_file, cmd, arg);
}

static int pps_cdev_open(struct inode *pps_inode, struct file *pps_file)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct pps_device *pps = container_of(pps_inode->i_cdev,
						struct pps_device, cdev);
	pps_file->private_data = pps;

	return 0;
}

static int pps_cdev_release(struct inode *pps_inode, struct file *pps_file)
{
	return 0;
}

/*
 * Char device stuff
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct file_operations pps_cdev_fops = {
	.owner		= THIS_MODULE,
	.llseek		= no_llseek,
	.poll		= pps_cdev_poll,
	.compat_ioctl	= pps_cdev_compat_ioctl,
	.unlocked_ioctl	= pps_cdev_ioctl,
	.open		= pps_cdev_open,
	.release	= pps_cdev_release,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int pps_register_cdev(struct pps_device *pps)
{
	int err;
	static int pps_idr;

	osal_mutex_lock(&pps->pps_idr_lock);
	/*
	 * Get new ID for the new PPS source.  After idr_alloc() calling
	 * the new source will be freely available into the kernel.
	 */
	err = idr_alloc(&pps_idr);
	if (err < 0) {
		if (err == -ENOSPC) {
			pr_err("%s: too many PPS sources in the system\n",
			       pps->info.name);
			err = -EBUSY;
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_unlock;
	}
	pps->id = (unsigned int)err;
	osal_mutex_unlock(&pps->pps_idr_lock);
	
	(void)snprintf(pps->name, sizeof(pps->name), "%s%d", "pps", pps->id);
	err =  qnx_drv_register_ops(&pps->cdev, pps->name, pps->id, &pps_cdev_fops);
    if (err != 0) {
        pr_err("Failed register char device pps");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto free_idr;
    }
    pr_dbg("source %s got cdev id:%d\n", pps->info.name, pps->id);

    return 0;

free_idr:
	osal_mutex_lock(&pps->pps_idr_lock);
	idr_remove(&pps_idr, (int)pps->id);
out_unlock:
	osal_mutex_unlock(&pps->pps_idr_lock);
	return err;
}

void pps_unregister_cdev(struct pps_device *pps)
{
	pr_dbg("unregistering pps%d\n", pps->id);
	pps->lookup_cookie = NULL;
	qnx_drv_unregister(&pps->cdev);
}
