
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/mman.h>
#include <aarch64/inout.h>
#include <osal.h>

#include "../common/include/scmi_common.h"
#include "../common/include/scmi_protocol.h"

#ifdef __cplusplus
#define CPP_ASMLINKAGE		extern "C"
#else
#define CPP_ASMLINKAGE
#endif

#ifndef asmlinkage
#define asmlinkage CPP_ASMLINKAGE
#endif

struct arm_smccc_res {
	unsigned long a0;
	unsigned long a1;
	unsigned long a2;
	unsigned long a3;
};

struct arm_smccc_quirk {
	int	id;
	union {
		unsigned long a6;
	} state;
};

asmlinkage void __arm_smccc_smc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);
asmlinkage void __arm_smccc_hvc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);

#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)

struct scmi_smc {
	struct scmi_chan *cinfo;
	struct scmi_shm __iomem *shmem;
	/* Protect access to shmem area */
	osal_mutex_t shm_lock;
	uint32_t func_id;
};

static int scmi_smc_chan_setup(struct scmi_chan *cinfo, struct device *dev, bool tx)
{
	struct scmi_smc *scmi_smc;
	struct device_node *np;
	struct resource res;
	resource_size_t size;
	int32_t ret;
	uint32_t func_id;

	if (!tx)
		return -ENODEV;

	scmi_smc = calloc(1, sizeof(*scmi_smc));
	if (!scmi_smc)
		return -ENOMEM;

	np = of_parse_phandle(dev->of_node, "shmem", 0);
	if (!of_device_is_compatible(np, "arm,scmi-shmem")) {
		of_node_put(np);
		osal_pr_err("Faile to get scmi shmem\n");
		return -ENXIO;
	}

	ret = of_address_to_resource(np, 0, &res);
	of_node_put(np);
	if (ret) {
		osal_pr_err("failed to get scmi tx shared memory\n");
		return ret;
	}

	size = resource_size(&res);
	scmi_smc->shmem = osal_iomap(res.start, size);
	if (!scmi_smc->shmem) {
		osal_pr_err("%s, failed to remap scmi tx shmem\n", __func__);
		return -EADDRNOTAVAIL;
	}

	ret = of_property_read_u32(dev->of_node, "arm,smc-id", &func_id);
	if (ret < 0) {
		osal_pr_err("%s, failed to get smc func_id\n", __func__);
		return -EINVAL;
	}

	cinfo->poll_completion = true;

	scmi_smc->cinfo = cinfo;
	scmi_smc->func_id = func_id;
	osal_mutex_init(&scmi_smc->shm_lock);
	cinfo->trans_info = scmi_smc;

	return 0;
}

static int scmi_smc_chan_free(void *p)
{
	struct scmi_chan *cinfo = p;
	struct scmi_smc *scmi_smc = cinfo->trans_info;

	if (!scmi_smc)
		return 0;

	osal_iounmap(scmi_smc->shmem);

	cinfo->trans_info = NULL;
	free(scmi_smc);

	return 0;
}

static int scmi_smc_send_message(struct scmi_chan *cinfo,
			    struct scmi_xfer *xfer)
{
	struct scmi_smc *scmi_smc = cinfo->trans_info;
	struct arm_smccc_res res;
	int ret = 0;

	/*
	 * Channel will be released only once response has been
	 * surely fully retrieved, so after .mark_txdone()
	 */
	osal_mutex_lock(&scmi_smc->shm_lock);
	shm_tx_prepare(scmi_smc->shmem, xfer, cinfo);

	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_2);
	if(ret != EOK) {
		osal_pr_err("scmi_smc set io_level_2 failed, errno %d\n", errno);
		return ret;
	}

	arm_smccc_smc(scmi_smc->func_id, 0, 0, 0, 0, 0, 0, 0, &res);

	ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_NONE);

	/* Only SMCCC_RET_NOT_SUPPORTED is valid error code */
	if (res.a0) {
		osal_mutex_unlock(&scmi_smc->shm_lock);
		return -EOPNOTSUPP;
	}

	return 0;
}

static void scmi_smc_fetch_response(struct scmi_chan *cinfo,
			       struct scmi_xfer *xfer)
{
	struct scmi_smc *scmi_smc = cinfo->trans_info;

	shm_fetch_response(scmi_smc->shmem, xfer);
}

static void scmi_smc_mark_txdone(struct scmi_chan *cinfo, int ret,
			    struct scmi_xfer *__unused)
{
	struct scmi_smc *scmi_smc = cinfo->trans_info;

	osal_mutex_unlock(&scmi_smc->shm_lock);
}

static const struct scmi_xport_ops scmi_smc_ops = {
	.chan_setup = scmi_smc_chan_setup,
	.chan_free = scmi_smc_chan_free,
	.send_message = scmi_smc_send_message,
	.mark_txdone = scmi_smc_mark_txdone,
	.fetch_response = scmi_smc_fetch_response,
};

const struct scmi_xport_desc scmi_smc = {
	.ops = &scmi_smc_ops,
	.max_rx_timeout = 30,
	.max_msg = 20,
	.max_msg_size = SCMI_MAX_MSG_SIZE,
	.sync_cmds_completed_on_ret = true,
};
