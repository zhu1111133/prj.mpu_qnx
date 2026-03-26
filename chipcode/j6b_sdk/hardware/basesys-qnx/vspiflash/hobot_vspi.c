/**
 * @file hobot_vspi.c
 *
 * @NO{S21E08C05}
 * @ASIL{B}
 */

#define DEBUG
#define pr_fmt(fmt) "hobot_vspiflash: " fmt
#include <stdio.h>
#include <types.h>
#include <osal.h>
#include <sysfs.h>
#include <ipc_os.h>
#include <hb_ipc_interface.h>
#include "hobot_vspi.h"
#include "osal_log_ctx.h"

#define MTD_DEV_PTR (&mtd->dev)
#define SYSFS_BUF_LEN 4096
#define HBVSPI_SYSFS_NODE "/sys/class/vspiflash"

static int32_t mtd_device_register(struct mtd_info *mtd, struct mtd_partition *parts, int32_t nr_parts);
static int32_t mtd_device_unregister(struct mtd_info *mtd);
static void hb_vspi_ipc_cb(uint8_t *flash, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size);
static struct hb_vspi *hb_vspiflash = NULL;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct platform_device platform_device = {0};

/* default ipc configuration, can be modified by dts */
static struct ipc_pool_info ipc_cfg_pool = {
	.num_bufs = 1,
	.buf_size = HBVSPI_IPC_BUF_DATA_SIZE,
};
static struct ipc_channel_info ipc_cfg_channel = {
	.num_pools = 1,
	.pools = &ipc_cfg_pool,
	.recv_callback = hb_vspi_ipc_cb,
	.userdata = NULL,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ipc_instance_cfg ipc_cfg_instance = {
	.timeout = 2000,		/* ms, no effect when async */
	.trans_flags = 0,		/* async */
	.mbox_chan_idx = HBVSPI_IPC_INSTANCE,
	.custom_cfg = {
		.data_local_addr = 0,
		.data_remote_addr = 0,
		.data_size = 0,
		.ctrl_local_addr = 0,
		.ctrl_remote_addr = 0,
		.ctrl_size = 0,
		.num_chans = 1,
		.chans = &ipc_cfg_channel,
	},
};

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief re-initialize ipc config by dts
 *
 * @param[in] mtd: mtd device
 *
 * @retval =0: success
 * @retval <0: failed
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ipc_cfg_reinit(struct mtd_info *mtd)
{
	struct hb_vspi *vspi = hb_vspiflash;

	vspi->instance = HBVSPI_IPC_INSTANCE;
	ipc_cfg_channel.userdata = (uint8_t *)mtd;

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_vspi_ipc_cb_check_buf(struct mtd_info *mtd, uint8_t *buf, uint64_t size)
{
	struct hb_vspi *vspi = hb_vspiflash;
	struct hb_vspi_header *header = &vspi->header;
	uint32_t ipc_buf_len = (uint32_t)size;
	uint32_t header_len = vspi->header_len;
	uint32_t read_len = vspi->read_len;
	uint32_t buf_len_max = header_len + read_len;

	if (unlikely((ipc_buf_len < header_len) || (ipc_buf_len > buf_len_max))) {
		dev_err(MTD_DEV_PTR, "buf size err, size: %u, min: %u, max: %u\n", ipc_buf_len, header_len,
			buf_len_max);
		return -EINVAL;
	}

	memcpy((uint8_t *)header, buf, header_len);
	if (unlikely(header->magic != HBVSPI_MAGIC)) {
		dev_err(MTD_DEV_PTR, "ipc receive magic failed, magic: 0x%x, should: 0x%x\n", header->magic,
			HBVSPI_MAGIC);
		return -EINVAL;
	}
	if (unlikely(header->status < 0)) {
		dev_err(MTD_DEV_PTR, "operation on the peer end failed, ret: %d\n", header->status);
		return header->status;
	}
	if (unlikely((ipc_buf_len != (header->len + header_len)) && (ipc_buf_len != header_len))) {
		dev_err(MTD_DEV_PTR, "buf size err, size: %u, should: %u or %u\n", ipc_buf_len, header_len,
			header->len + header_len);
		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief ipc receives the data callback function and executes in the lower half of the interrupt
 *
 * @param[in] flash: mtd device
 * @param[in] instance: ipc instance
 * @param[in] chan_id: channel id
 * @param[in] buf: data buf
 * @param[in] size: data size
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void hb_vspi_ipc_cb(uint8_t *flash, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
	struct mtd_info *mtd = (struct mtd_info *)flash;
	struct hb_vspi *vspi = hb_vspiflash;
	struct hb_vspi_header *header = &vspi->header;
	uint32_t header_len = vspi->header_len;
	uint8_t *read_buf = vspi->read_buf;
	struct completion *recv_done = vspi->recv_done;

	if (unlikely(buf == NULL)) {
		dev_err(MTD_DEV_PTR, "buf is NULL, failed\n");
		header->status = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_recv_done;
	}

	if (unlikely(recv_done == NULL)) {
		dev_err(MTD_DEV_PTR, "abnormal callback, failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_release_buf;
	}

	header->status = hb_vspi_ipc_cb_check_buf(mtd, buf, size);
	if (header->status < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_release_buf;
	}

	if (read_buf != NULL)
		memcpy(read_buf, &buf[header_len], header->len);

	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dev_dbg(MTD_DEV_PTR, "done: ret: %d, datalen: %d, ipcaddr: %pK, ipcbuflen: %lu\n", header->status,
		header->len, buf, size);

err_release_buf:
	if (unlikely(hb_ipc_release_buf(vspi->instance, 0, buf) != 0))
		dev_err(MTD_DEV_PTR, "hb_ipc_release_buf failed\n");

err_recv_done:
	if (likely(recv_done != NULL))
		complete(recv_done);
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief wait for ipc to complete receiving data
 *
 * @param[in] mtd: mtd device
 *
 * @retval >0: success
 * @retval =0: timeout
 * @retval <0: failed
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_vspi_wait_recv(struct mtd_info *mtd)
{
	struct hb_vspi *vspi = hb_vspiflash;
	unsigned long timeout_ms = 0;
	int32_t ret = 0;

	do {
		ret = (int32_t)wait_for_completion_timeout(vspi->recv_done, msecs_to_jiffies(1000));
		if (ret > 0)
			break;
		timeout_ms += (unsigned long)1000;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	} while (timeout_ms < (unsigned long)HBVSPI_IPC_TIMEOUT_MS);

	return ret;
}

static void hb_vspi_ipc_header_init(struct hb_vspi_header *header, uint32_t header_len, uint32_t cmd,
				    uint32_t offset, uint32_t len)
{
	memset(header, 0, header_len);
	header->magic = HBVSPI_MAGIC;
	header->cmd = cmd;
	if (hb_vspiflash->secure_write_flag == 0) {
		header->flag = HBVSPI_WRITE_UNCHECK;
	}
	header->offset = offset;
	header->len = len;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_vspi_ipc_send_and_recv(struct mtd_info *mtd, uint8_t *ipc_buf, uint64_t ipc_buf_len)
{
	int32_t ret = 0;
	struct hb_vspi *vspi = hb_vspiflash;
	struct hb_vspi_header *header = &vspi->header;
	int32_t instance = vspi->instance;
	struct completion recv_done;
	init_completion(&recv_done);

	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dev_dbg(MTD_DEV_PTR, "send: cmd: %u, ipcaddr: %pK, ipcbuflen: %lu\n", header->cmd, ipc_buf,
		ipc_buf_len);

	vspi->recv_done = &recv_done;
	ret = hb_ipc_send(instance, 0, ipc_buf, ipc_buf_len);
	if (unlikely(ret < 0)) {
		dev_err(MTD_DEV_PTR, "hb_ipc_send failed, len: %lu, ret: %d\n", ipc_buf_len, ret);
		return ret;
	}

	ret = hb_vspi_wait_recv(mtd);
	vspi->recv_done = NULL;
	if (unlikely(ret <= 0)) {
		dev_err(MTD_DEV_PTR, "hb_vspi_wait_recv failed, ret: %d, timeout: %d ms\n", ret,
			HBVSPI_IPC_TIMEOUT_MS);
		return -ETIMEDOUT;
	}

	/* header was modified in hb_vspi_ipc_cb */
	if (unlikely(header->status < 0)) {
		dev_err(MTD_DEV_PTR, "ipc communication failed, ret: %d\n", ret);
		return header->status;
	}

	return (int32_t)header->len;
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief read data by IPC
 *
 * @param[in] mtd: mtd device
 * @param[in] cmd: nor flash operating command
 * @param[in] offset: flash offset
 * @param[in] len: data length
 * @param[in] buf: data buffer
 *
 * @retval >=0: length of the read flash
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_vspi_ipc_read(struct mtd_info *mtd, uint32_t cmd, uint32_t offset, uint32_t len,
				uint8_t *buf)
{
	int32_t ret = 0;
	struct hb_vspi *vspi = hb_vspiflash;
	struct hb_vspi_header *header = &vspi->header;
	uint32_t header_len = vspi->header_len;
	int32_t instance = vspi->instance;
	uint8_t *ipc_buf = NULL;
	uint64_t ipc_buf_len = 0;

	ipc_buf_len = header_len;
	vspi->read_buf = buf;
	vspi->read_len = len;

	ret = hb_ipc_acquire_buf(instance, 0, ipc_buf_len, &ipc_buf);
	if (unlikely(ret < 0)) {
		dev_err(MTD_DEV_PTR, "hb_ipc_acquire_buf failed, no enough memory, len: %lu, ret: %d\n",
			ipc_buf_len, ret);
		return ret;
	}

	hb_vspi_ipc_header_init(header, header_len, cmd, offset, len);
	memcpy(ipc_buf, (uint8_t *)header, header_len);

	return hb_vspi_ipc_send_and_recv(mtd, ipc_buf, ipc_buf_len);
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief write data by IPC
 *
 * @param[in] mtd: mtd device
 * @param[in] cmd: nor flash operating command
 * @param[in] offset: flash offset
 * @param[in] len: data length
 * @param[in] buf: data buffer
 *
 * @retval >=0: length of the write flash
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_vspi_ipc_write(struct mtd_info *mtd, uint32_t cmd, uint32_t offset, uint32_t len,
				 const uint8_t *buf)
{
	int32_t ret = 0;
	struct hb_vspi *vspi = hb_vspiflash;
	struct hb_vspi_header *header = &vspi->header;
	uint32_t header_len = vspi->header_len;
	int32_t instance = vspi->instance;
	uint8_t *ipc_buf = NULL;
	uint64_t ipc_buf_len = 0;

	ipc_buf_len = (uint64_t)header_len + (uint64_t)len;
	vspi->read_buf = NULL;
	vspi->read_len = 0;

	ret = hb_ipc_acquire_buf(instance, 0, ipc_buf_len, &ipc_buf);
	if (unlikely(ret < 0)) {
		dev_err(MTD_DEV_PTR, "hb_ipc_acquire_buf failed, no enough memory, len: %lu, ret: %d\n",
			ipc_buf_len, ret);
		return ret;
	}

	hb_vspi_ipc_header_init(header, header_len, cmd, offset, len);
	memcpy(ipc_buf, (uint8_t *)header, header_len);
	memcpy(&ipc_buf[header_len], buf, len);

	return hb_vspi_ipc_send_and_recv(mtd, ipc_buf, ipc_buf_len);
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief vspi reads flash interface, which is called by the mtd layer
 *
 * @param[in] mtd: mtd device
 * @param[in] from: flash offset
 * @param[in] len: data length
 * @param[out] retlen: actual length of success
 * @param[out] buf: read data buffer
 *
 * @retval >0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_vspi_read(struct mtd_info *mtd, loff_t from, size_t len, size_t *retlen, u_char *buf)
{
	int32_t ret = 0;
	struct hb_vspi *vspi = hb_vspiflash;
	osal_mutex_t *lock = &vspi->lock;

	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	dev_dbg(MTD_DEV_PTR, "read: offset: %lld, len: %ld\n", from, len);

	if ((uint32_t)from >= (mtd->size - HBVSPI_ORDER_PART_SIZE) || len > vspi->rw_len_max) {
		dev_err(MTD_DEV_PTR, "read:  offset: %lld(max: %lu), len: %ld(max: %u)\n", from,
			mtd->size - HBVSPI_ORDER_PART_SIZE, len, vspi->rw_len_max);
		return -EINVAL;
	}

	if (mutex_lock_interruptible(lock))
		return -EINTR;

	ret = hb_vspi_ipc_read(mtd, HBVSPI_CMD_READ, (uint32_t)from, (uint32_t)len, buf);
	if (unlikely(ret < 0)) {
		dev_err(MTD_DEV_PTR, "hb_vspi_ipc_read failed, ret: %d\n", ret);
		mutex_unlock(lock);
		return ret;
	}

	*retlen = len;
	mutex_unlock(lock);
	return 0;
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief vspi writes flash interface, which is called by the mtd layer
 *
 * @param[in] mtd: mtd device
 * @param[in] to: flash offset
 * @param[in] len: data length
 * @param[in] buf: write data buffer
 * @param[out] retlen: actual length of success
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_vspi_write(struct mtd_info *mtd, loff_t to, size_t len, size_t *retlen, const u_char *buf)
{
	int32_t ret = 0;
	struct hb_vspi *vspi = hb_vspiflash;
	osal_mutex_t *lock = &vspi->lock;

	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	dev_dbg(MTD_DEV_PTR, "write: offset: %lld, len: %ld\n", to, len);

	if (len > vspi->rw_len_max) {
		dev_err(MTD_DEV_PTR, "write: offset: %lld, len: %ld(max: %u)\n", to, len, vspi->rw_len_max);
		return -EINVAL;
	}

	if (mutex_lock_interruptible(lock))
		return -EINTR;

	ret = hb_vspi_ipc_write(mtd, HBVSPI_CMD_WRITE, (uint32_t)to, (uint32_t)len, buf);
	if (unlikely(ret < 0)) {
		dev_err(MTD_DEV_PTR, "hb_vspi_ipc_write failed, ret: %d\n", ret);
		mutex_unlock(lock);
		return ret;
	}

	*retlen = len;
	mutex_unlock(lock);
	return 0;
}

static int32_t hb_vspi_erase(struct mtd_info *mtd, struct erase_info *instr)
{
	return 0;
}

static int32_t hb_vspi_init_mtd_parts(struct mtd_info *mtd, int32_t nr_parts, struct hb_mtd_parttion *hbparts,
				      struct mtd_partition *parts)
{
	int32_t i = 0;
	int32_t j = 0;

	/* register all virtual partitions */
	for (; i < nr_parts; i++, j++) {
		if (hbparts[i].magic != HBVSPI_MAGIC) {
			pr_err("mtd partition magic err, magic: 0x%x, nr_parts: %d\n", hbparts[i].magic, i);
			return -EFAULT;
		}
		hbparts[i].name[HBVSPI_MAX_PART_NAME_LEN - 1] = (uint8_t)('\0');
		parts[j].name = (char *)hbparts[i].name;
		parts[j].size = (uint64_t)hbparts[i].len + HBVSPI_PART_SIGNATURE_EXTEND;
		parts[j].offset = hbparts[i].offset;
	}
	parts[j].name = HBVSPI_ORDER_PART_NAME;
	parts[j].size = HBVSPI_ORDER_PART_SIZE;
	parts[j].offset = hbparts[0].len;
	parts[0].name = mtd->name;

	return 0;
}

static int32_t hb_vspi_register_mtd(struct mtd_info *mtd, int32_t nr_parts, struct hb_mtd_parttion *hbparts,
				    struct mtd_partition *parts)
{
	int32_t ret = 0;
	uint64_t mtd_size_real = hbparts[0].len;
	uint64_t flashcmd_part_size = HBVSPI_ORDER_PART_SIZE;

	mtd->size = mtd_size_real + flashcmd_part_size;
	ret = mtd_device_register(mtd, NULL, 0);
	if (ret) {
		pr_err("mtd_device_register failed, ret: %d\n", ret);
		return ret;
	}

	ret = hb_vspi_init_mtd_parts(mtd, nr_parts, hbparts, parts);
	if (ret == 0) {
		ret = mtd_device_register(mtd, parts, nr_parts);
	}

	if (ret) {
		pr_err("hb_vspi_register_mtd failed, ret: %d, nr_parts: %d\n", ret, nr_parts);
		mtd_device_unregister(mtd);
	}
	return ret;
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief get the partition information, then initialize the mtd device
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_vspi_set_mtd_info(struct mtd_info *mtd)
{
	int32_t ret = 0;
	int32_t nr_parts = 0;
	int32_t nr_parts_last = 0;
	struct hb_vspi *vspi = hb_vspiflash;
	struct hb_mtd_parttion *hbparts = vspi->hbparts;
	struct mtd_partition *parts = vspi->parts;
	uint32_t hbparts_len = (uint32_t)sizeof(*hbparts) * (uint32_t)HBVSPI_MAX_NR_PARTS;

	ret = hb_vspi_ipc_read(mtd, HBVSPI_CMD_GETINFO, 0, hbparts_len, (uint8_t *)hbparts);
	if (ret < 0) {
		pr_err("hb_vspi_ipc_read mtd info failed, ret: %d\n", ret);
		return ret;
	}

	nr_parts = ret / (int32_t)sizeof(*hbparts);
	if (nr_parts < 1 || nr_parts > HBVSPI_MAX_NR_PARTS) {
		pr_err("mtd partition number get failed, nr_parts: %d(max: %d)\n", nr_parts,
		       HBVSPI_MAX_NR_PARTS);
		return -EFAULT;
	}
	if (hbparts[0].magic != HBVSPI_MAGIC) {
		pr_err("mtd partition magic err, magic: 0x%x, nr_parts: %d\n", hbparts[0].magic, 0);
		return -EFAULT;
	}
	if (hbparts[0].offset != 0U) {
		pr_err("mtd partition offset err, offset: %u, nr_parts: %d\n", hbparts[0].offset, 0);
		return -EFAULT;
	}
	nr_parts_last = nr_parts - 1;
	if (hbparts[0].len != (hbparts[nr_parts_last].len + hbparts[nr_parts_last].offset)) {
		pr_err("mtd partition length mismatch err, len: %u, end_len: %u\n", hbparts[0].len,
		       hbparts[nr_parts_last].len + hbparts[nr_parts_last].offset);
		return -EFAULT;
	}
	vspi->nr_parts = nr_parts;
	return hb_vspi_register_mtd(mtd, nr_parts, hbparts, parts);
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief de-initialize vspi, unregister mtd device and ipc
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hb_vspi_exit(void)
{
	if (hb_vspiflash != NULL) {
		if (hb_ipc_close_instance(hb_vspiflash->instance))
			pr_err("hb_ipc_close_instance failed\n");

		mtd_device_unregister(&hb_vspiflash->mtd);
		kfree(hb_vspiflash);
		hb_vspiflash = NULL;
	}
}

static void hb_vspi_init_mtd_info(struct mtd_info *mtd)
{
	mtd->name = "hb_vspiflash";
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01s
	mtd->type = MTD_NORFLASH;
	mtd->flags = MTD_CAP_NORFLASH;
	mtd->writesize = HBVSPI_WRITE_SIZE;
	mtd->erasesize = HBVSPI_ERASE_SIZE;
	mtd->owner = THIS_MODULE;
	mtd->_read = hb_vspi_read;
	mtd->_write = hb_vspi_write;
	mtd->_erase = hb_vspi_erase;
}

/**
 * @NO{S21E08C05}
 * @ASIL{B}
 * @brief initialize vspi, regiseter mtd device and ipc
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t __init hb_vspi_init(void)
{
	struct mtd_info *mtd = NULL;
	int32_t ret = 0;
	int32_t instance = 0;

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hb_vspiflash = kzalloc(sizeof(*hb_vspiflash), GFP_KERNEL);
	if (hb_vspiflash == NULL) {
		pr_err("kzalloc failed\n");
		return -ENOMEM;
	}

	mtd = &hb_vspiflash->mtd;
	mtd->priv = hb_vspiflash;
	hb_vspi_init_mtd_info(mtd);

	ret = ipc_cfg_reinit(mtd);
	if (ret) {
		pr_err("ipc_cfg_reinit failed, ret: %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free;
	}

	hb_vspiflash->secure_write_flag = 0;
	hb_vspiflash->header_len = (uint32_t)sizeof(struct hb_vspi_header);
	hb_vspiflash->rw_len_max = ipc_cfg_pool.buf_size - hb_vspiflash->header_len;
	instance = hb_vspiflash->instance;
	mutex_init(&hb_vspiflash->lock);

	ret = hb_ipc_open_instance(instance, &ipc_cfg_instance);
	if (ret) {
		pr_err("hb_ipc_open_instance failed, ret: %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free;
	}

	ret = hb_ipc_is_remote_ready(instance);
	if (ret) {
		pr_err("hb_ipc_is_remote_ready failed, ret: %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
	}

	ret = hb_vspi_set_mtd_info(mtd);
	if (ret) {
		pr_err("hb_vspi_set_mtd_info failed, ret: %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
	}

	return 0;

err_close:
	if (hb_ipc_close_instance(instance))
		pr_err("hb_ipc_close_instance failed\n");
err_free:
	kfree(hb_vspiflash);
	hb_vspiflash = NULL;
	return ret;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hb_vspi_fops_open(struct inode *inode, struct file *file)
{
	file->private_data = inode;

	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hb_vspi_fops_release(struct inode *inode, struct file *file)
{
	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t hb_vspi_fops_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct hb_vspi *vspi = hb_vspiflash;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct inode *inode = file->private_data;
	uint32_t part_num = inode->i_rdev;
	struct mtd_partition *part = &vspi->parts[part_num];
	loff_t offset = (loff_t)part->offset + *ppos;
	uint32_t size = (uint32_t)count;
	size_t retlen = 0;
	int32_t ret = 0;

	if (count + (size_t)*ppos > part->size)
		size = (uint32_t)part->size - (uint32_t)*ppos;
	if (size == 0U)
		return 0;

	ret = hb_vspi_write(&vspi->mtd, offset, size, &retlen, (const u_char *)buf);
	if (ret < 0)
		return ret;

	*ppos = *ppos + (loff_t)retlen;
	return (ssize_t)retlen;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t hb_vspi_fops_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct hb_vspi *vspi = hb_vspiflash;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct inode *inode = file->private_data;
	uint32_t part_num = inode->i_rdev;
	struct mtd_partition *part = &vspi->parts[part_num];
	loff_t offset = (loff_t)part->offset + *ppos;
	uint32_t size = (uint32_t)count;
	size_t retlen = 0;
	int32_t ret = 0;

	if (count + (size_t)*ppos > part->size)
		size = (uint32_t)part->size - (uint32_t)*ppos;
	if (size == 0U)
		return 0;

	ret = hb_vspi_read(&vspi->mtd, offset, size, &retlen, (u_char *)buf);
	if (ret < 0)
		return ret;

	*ppos = *ppos + (loff_t)retlen;
	return (ssize_t)retlen;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = hb_vspi_fops_open,
	.release = hb_vspi_fops_release,
	.read = hb_vspi_fops_read,
	.write = hb_vspi_fops_write,
};

static int32_t mtd_device_register(struct mtd_info *mtd, struct mtd_partition *parts, int32_t nr_parts)
{
	int32_t i = 0;
	int32_t ret = 0;
	char mtd_dev_name[32] = { 0 };

	if (parts == NULL || nr_parts == 0)
		return 0;

	/* nr_parts + 1 for flash_cmd partition */
	for (i = 0; i < nr_parts + 1; i++) {
		// coverity[cert_err33_c_violation:SUPPRESS]
		snprintf(mtd_dev_name, 32, "mtd%d", i);
		pr_dbg("%s: register %s device\n", __FUNCTION__, mtd_dev_name);
		if ((int32_t)parts[i].size < SZ_2M)
			parts[i].cdev.io_size = (int32_t)parts[i].size + SZ_2K;
		else
			parts[i].cdev.io_size = SZ_2M + SZ_2K;
		parts[i].cdev.single_thd = 1;
		ret = qnx_drv_register_ops(&parts[i].cdev, mtd_dev_name, (dev_t)i, &fops);
		if (ret != 0) {
			pr_err("failed register %s device\n", mtd_dev_name);
			return ret;
		}
	}
	return 0;
}

static int32_t mtd_device_unregister(struct mtd_info *mtd)
{
	return 0;
}

static ssize_t vspi_part_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct hb_vspi *vspi = hb_vspiflash;
	struct mtd_partition *parts = vspi->parts;
	int32_t nr_parts = vspi->nr_parts;
	int32_t len = 0;
	int32_t i = 0;

	if (buf == NULL || nr_parts <= 0)
		return 0;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	len += snprintf(buf + len, (size_t)SYSFS_BUF_LEN - (size_t)len, "dev:    size    offset    name\n");
	/* nr_parts + 1 for flash_cmd partition */
	for (i = 0; i < nr_parts + 1; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += snprintf(buf + len, (size_t)SYSFS_BUF_LEN - (size_t)len, "mtd%d: %08lx %08lx \"%s\"\n", i, parts[i].size,
				parts[i].offset, parts[i].name);
		if (len >= SYSFS_BUF_LEN)
			break;
	}

	return (ssize_t)len;
}

static ssize_t vspi_part_store(struct device *dev, struct device_attribute *attr, const char *buf,
			       size_t count)
{
	return (ssize_t)count;
}

static ssize_t vspi_secure_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	// coverity[cert_err33_c_violation:SUPPRESS]
	snprintf(buf, SYSFS_BUF_LEN, "%d\n", hb_vspiflash->secure_write_flag);

	return (ssize_t)strlen(buf);
}

static ssize_t vspi_secure_store(struct device *dev, struct device_attribute *attr, const char *buf,
				 size_t count)
{
	int32_t val = 0;
	if (buf == NULL)
		return 0;

	//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
	val = (int32_t)atoi(buf);
	if (val == 0 || val == 1)
		hb_vspiflash->secure_write_flag = val;

	return (ssize_t)count;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(part, 0660, vspi_part_show, vspi_part_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(secure, 0660, vspi_secure_show, vspi_secure_store);

static struct attribute *vspi_sysfs_attributes[] = {
	&dev_attr_part.attr,
	&dev_attr_secure.attr,
	NULL,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct attribute_group vspi_sysfs_group = {
	.attrs = vspi_sysfs_attributes,
};

static inline int32_t qnx_init_device_sysfs(struct platform_device *pdev, char *path)
{
	int32_t ret = 0;
	struct device *dev;
	struct kobject *kobj;

	dev = &pdev->dev;
	kobj = &dev->kobj;
	kobj->dev = dev;
	ret = snprintf(kobj->sfs.path, sizeof(kobj->sfs.path), path);

	return ret <= 0 ? -1 : 0;
}

static int32_t hb_vspi_sysfs(void)
{
	int32_t ret = 0;
	struct platform_device *pdev = &platform_device;
	struct device *dev = &pdev->dev;

	ret = qnx_init_device_sysfs(pdev, HBVSPI_SYSFS_NODE);
	if (ret) {
		pr_err("init_device_sysfs %s faild error: %d\n", HBVSPI_SYSFS_NODE, ret);
		return ret;
	}

	ret = sysfs_create_group(&dev->kobj, &vspi_sysfs_group);
	if (ret < 0) {
		pr_err("create vspi_sysfs_group failed\n");
		return ret;
	}

	return 0;
}

int32_t main(int32_t argc, char **argv)
{
	int32_t ret = 0;

	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);
	qnx_drv_register_device("ipc_instance11", NULL, hb_ipc_probe);

	if ((ret = hb_vspi_init()))
		return ret;

	if ((ret = hb_vspi_sysfs()))
		return ret;

	while (1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	hb_vspi_exit();
	return 0;
}
