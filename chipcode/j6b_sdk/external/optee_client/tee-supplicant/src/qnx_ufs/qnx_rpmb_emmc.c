// #define DEBUGLEVEL TRACE_DEBUG
#include <dirent.h>
#include <fcntl.h>
#include <linux/types.h>
#include <netinet/in.h>
#include <pthread.h>
#include <rpmb.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <tee_client_api.h>
#include <teec_trace.h>
#include <tee_supplicant.h>
#include <unistd.h>
#include <errno.h>
#include <sys/dispatch.h>

#include <hw/dcmd_sim_sdmmc.h>
#include <qnx_rpmb_emmc.h>
#include <sys/rpmb.h>
#include <inttypes.h>
#include <gulliver.h>
#include <sys/types.h>
#include <unistd.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>

/* #define RPMB_DEBUG */

/*
 * Request and response definitions must be in sync with the secure side
 */
/* Request */
struct rpmb_req {
	uint16_t cmd;
#define RPMB_CMD_DATA_REQ	0x00
#define RPMB_CMD_GET_DEV_INFO	0x01
	uint16_t dev_id;
	uint16_t block_count;
	/* Optional data frames (rpmb_data_frame) follow */
};
#define RPMB_REQ_DATA(req) ((void *)((struct rpmb_req *)(req) + 1))

#define RPMB_CID_SZ 16
#define RPMB_HD_NUMBER 3

/* Response to device info request */
struct rpmb_dev_info {
	uint8_t cid[RPMB_CID_SZ];
	uint8_t rpmb_size_mult;	/* EXT CSD-slice 168: RPMB Size */
	uint8_t rel_wr_sec_c;	/* EXT CSD-slice 222: Reliable Write Sector */
				/*				Count */
	uint8_t ret_code;
#define RPMB_CMD_GET_DEV_INFO_RET_OK	 0x00
#define RPMB_CMD_GET_DEV_INFO_RET_ERROR  0x01
};

/*
 * This structure is shared with OP-TEE and the UFS BSG ioctl layer.
 * It is the "data frame for RPMB access" defined by JEDEC, minus the
 * start and stop bits.
 */
struct rpmb_data_frame {
	uint8_t stuff_bytes[196];
	uint8_t key_mac[32];
	uint8_t data[256];
	uint8_t nonce[16];
	uint32_t write_counter;
	uint16_t address;
	uint16_t block_count;
	uint16_t op_result;
#define RPMB_RESULT_OK				0x00
#define RPMB_RESULT_GENERAL_FAILURE		0x01
#define RPMB_RESULT_AUTH_FAILURE		0x02
#define RPMB_RESULT_ADDRESS_FAILURE		0x04
#define RPMB_RESULT_AUTH_KEY_NOT_PROGRAMMED	0x07
	uint16_t msg_type;
#define RPMB_MSG_TYPE_REQ_AUTH_KEY_PROGRAM		0x0001
#define RPMB_MSG_TYPE_REQ_WRITE_COUNTER_VAL_READ	0x0002
#define RPMB_MSG_TYPE_REQ_AUTH_DATA_WRITE		0x0003
#define RPMB_MSG_TYPE_REQ_AUTH_DATA_READ		0x0004
#define RPMB_MSG_TYPE_REQ_RESULT_READ			0x0005
#define RPMB_MSG_TYPE_REQ_SEC_WP_CONF_WRITE		0x0006
#define RPMB_MSG_TYPE_REQ_SEC_WP_CONF_READ		0x0007
#define RPMB_MSG_TYPE_RESP_AUTH_KEY_PROGRAM		0x0100
#define RPMB_MSG_TYPE_RESP_WRITE_COUNTER_VAL_READ	0x0200
#define RPMB_MSG_TYPE_RESP_AUTH_DATA_WRITE		0x0300
#define RPMB_MSG_TYPE_RESP_AUTH_DATA_READ		0x0400
#define RPMB_MSG_TYPE_RESP_SEC_WP_CONF_WRITE	0x0600
#define RPMB_MSG_TYPE_RESP_SEC_WP_CONF_READ		0x0700
};

static const char *rsltmsg[8] =
{
	"Operation OK",
	"General failure",
	"Authentication failure",
	"Counter failure",
	"Address failure",
	"Write failure",
	"Read failure",
	"Authentication Key not yet programmed",
};
#define KEY_NOT_YET_ERROR 0x7

static int rpmb_send_request(int fd, uint32_t flags, void *data, int blks)
{
	int status;
	iov_t iov[2];
	RPMB_CMDHDR cmd;

	memset(&cmd, 0, sizeof(cmd));
	cmd.flags = flags;
	cmd.nframes = blks;

	SETIOV(&iov[0], &cmd, sizeof(cmd));
	SETIOV(&iov[1], data, blks * RPMB_FRAME_SIZE);

	status = devctlv(fd, DCMD_RPMB_CMD, 2, 2, iov, iov, NULL);
	if (status) {
		EMSG("devctl DCMD_RPMB_CMD failed %s[%d]", strerror(status), status);
	}

	return (status);
}

static int rpmb_result(rpmb_frame_jedec_t *frame, uint16_t cmd, void *nonce)
{
	if (frame->req_resp != cmd) {
		EMSG("response code[%x] mismatch! %x expected", frame->req_resp, cmd);
		return EIO;
	}

	uint16_t result = ENDIAN_BE16(frame->result);
	uint16_t r = result & (RPMB_ERR_COUNTER_EXPIRED | 0x07);

	if (r != result) {
		EMSG("invalid RPMB operation result[%x]", frame->result);
		return EIO;
	}

	if (r & RPMB_ERR_COUNTER_EXPIRED) {
		EMSG("Write Counter expired");
	}

	if ((r & 0x07) != RPMB_ERR_OK) {
		EMSG("RPMB operation result: %s", rsltmsg[r & 0x07]);
		if (KEY_NOT_YET_ERROR == (r & 0x07)) {
			return EOK;
		} else {
			return EIO;
		}
	}

	if (nonce != NULL) {
		if (memcmp(frame->nonce, nonce, RPMB_NONCE_SIZE)) {
			EMSG("RPMB NONCE mismatch!");
			return EIO;
		}
	}

	return EOK;
}


/* Open and/or return file descriptor to RPMB partition of device dev_id */
static int emmc_rpmb_fd(uint16_t dev_id)
{
	int fd;
	char path[PATH_MAX] = { 0 };

	DMSG("dev_id = %u", dev_id);
	snprintf(path, sizeof(path), "/dev/hd%u", dev_id);

	fd = open(path, O_RDWR | O_SYNC);
	if (fd < 0) {
		EMSG("Could not open %s (%s)", path, strerror(errno));
		return -1;
	}

	return fd;
}

/* Size of CID printed in hexadecimal */
#define CID_STR_SZ (2 * RPMB_CID_SZ)

/* 字节序转换 emmc默认是大端字节序 */
static void cid_be_to_le(uint8_t cid[16], uint8_t cid_le[16]) {
	for (int i = 0; i < 4; i++) {
		cid_le[i*4 + 0] = cid[i*4 + 3];
		cid_le[i*4 + 1] = cid[i*4 + 2];
		cid_le[i*4 + 2] = cid[i*4 + 1];
		cid_le[i*4 + 3] = cid[i*4 + 0];
	}
}

static TEEC_Result read_cid_str(uint16_t dev_id, char cid[CID_STR_SZ + 1])
{
	TEEC_Result res = TEEC_SUCCESS;
	int fd = 0;
	int rc = EOK;
	unsigned char desc[SDMMC_REG_SIZE_CID] = {0};
	int i = 0;
	uint8_t buffer[sizeof(SDMMC_CARD_REGISTER) + SDMMC_REG_SIZE_CID];
	SDMMC_CARD_REGISTER *emmc_desc = (SDMMC_CARD_REGISTER *)buffer;

	fd = emmc_rpmb_fd(dev_id);
	if (fd < 0) {
		EMSG("open /dev/hd%d failed", dev_id);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	emmc_desc->action = SDMMC_CR_ACTION_READ;
	emmc_desc->type = SDMMC_REG_TYPE_CID;
	emmc_desc->length = SDMMC_REG_SIZE_CID;

	rc = devctl(fd, DCMD_SDMMC_CARD_REGISTER, emmc_desc, sizeof(buffer), NULL);
	if (rc != EOK) {
		EMSG("rc %d devctl(DCMD_SDMMC_CARD_REGISTER) failed, err=%s\n", rc, strerror(rc));
		return rc;
	}
	cid_be_to_le(buffer + sizeof(SDMMC_CARD_REGISTER), desc);

	/* printf("desc:");
	 * for (int i = 0; i < SDMMC_REG_SIZE_CID; i++) {
	 *	 printf("0x%x ", desc[i]);
	 * }
	 * printf("\n"); */

	//给CID赋值:Serial Number
	for (i = 0; i < RPMB_CID_SZ; i++) {
		snprintf(&cid[i*2], 3, "%02x", desc[i]);
	}
	cid[CID_STR_SZ] = '\0';

	/* printf("cid:");
	 * for (int i = 0; i < CID_STR_SZ; i++) {
	 *	 printf("0x%x ", cid[i]);
	 * }
	 * printf("\n"); */

	close(fd);
	return res;
}

static int hexchar2int(char c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	return -1;
}

static int hexbyte2int(char *hex)
{
	int v1 = hexchar2int(hex[0]);
	int v2 = hexchar2int(hex[1]);

	if (v1 < 0 || v2 < 0)
		return -1;
	return 16 * v1 | v2;
}

/* Device Identification (CID) register is 16 bytes. It is read from sysfs. */
static TEEC_Result read_cid(uint16_t dev_id, uint8_t *cid)
{
	TEEC_Result res = TEEC_ERROR_GENERIC;
	char cid_str[CID_STR_SZ + 1] = { };
	int i = 0;
	int v = 0;

	res = read_cid_str(dev_id, cid_str);
	if (res)
		return res;

	for (i = 0; i < RPMB_CID_SZ; i++) {
		v = hexbyte2int(cid_str + 2 * i);
		if (v < 0) {
			EMSG("Invalid CID string: %s", cid_str);
			return TEEC_ERROR_NO_DATA;
		}
		cid[i] = v;
	}
	return TEEC_SUCCESS;
}

TEEC_Result read_size_mult(uint16_t dev_id, uint8_t *value)
{
	int fd, rc;
	uint8_t buffer[sizeof(SDMMC_CARD_REGISTER) + SDMMC_REG_SIZE_CSD];
	SDMMC_CARD_REGISTER *csd = (SDMMC_CARD_REGISTER *)buffer;
	uint8_t *csd_value;

	fd = emmc_rpmb_fd(dev_id);
	if (fd < 0) {
		EMSG("open /dev/hd%d failed", dev_id);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* 填写 CSD 读请求 */
	csd->action = SDMMC_CR_ACTION_READ;
	csd->type   = SDMMC_REG_TYPE_CSD;
	csd->length = SDMMC_REG_SIZE_CSD;

	rc = devctl(fd, DCMD_SDMMC_CARD_REGISTER, buffer, sizeof(buffer), NULL);
	if (rc != EOK) {
		fprintf(stderr, "devctl(READ CSD) failed rc=%d (%s)\n",
				rc, strerror(rc));
		close(fd);
		return TEEC_ERROR_GENERIC;
	}
	close(fd);

	/* 解析 CSD 按照大端字节序去解析的 C_SIZE_MULT [49:47] */
	csd_value = buffer + sizeof(SDMMC_CARD_REGISTER);
	*value = ((csd_value[9] & 0x03) << 1) |		// csd[9] bit1..0
			 ((csd_value[10] & 0x80) >> 7);		// csd[10] bit7

	return TEEC_SUCCESS;
}

static TEEC_Result read_rel_wr_sec_c(uint16_t dev_id, uint8_t *value)
{
	int fd, rc;
	uint8_t *ext_csd;
	uint8_t buffer[sizeof(SDMMC_CARD_REGISTER) + SDMMC_REG_SIZE_EXT_CSD_READ];
	SDMMC_CARD_REGISTER *csd = (SDMMC_CARD_REGISTER *)buffer;

	fd = emmc_rpmb_fd(dev_id);
	if (fd < 0) {
		EMSG("open /dev/hd%d failed", dev_id);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	/* 填写 CSD 读请求 */
	csd->action = SDMMC_CR_ACTION_READ;
	csd->type   = SDMMC_REG_TYPE_EXT_CSD;
	csd->length = SDMMC_REG_SIZE_EXT_CSD_READ;

	rc = devctl(fd, DCMD_SDMMC_CARD_REGISTER, buffer, sizeof(buffer), NULL);
	if (rc != EOK) {
		fprintf(stderr, "devctl(READ CSD) failed rc=%d (%s)\n",
				rc, strerror(rc));
		close(fd);
		return TEEC_ERROR_GENERIC;
	}

	ext_csd = buffer + sizeof(SDMMC_CARD_REGISTER);  // EXT_CSD 数据
	*value = ext_csd[222]; // Reliable Write Sector Count

	close(fd);
	return TEEC_SUCCESS;
}

static int rpmb_program_key(int fd, const uint8_t *key, struct rpmb_data_frame *rsp_frm)
{
	rpmb_frame_jedec_t *frame = calloc(RPMB_FRAME_SIZE, 1);

	if (frame == NULL) {
		EMSG("frame alloc failed!");
		return (ENOMEM);
	}

	// construct program key frame
	memcpy(frame->key_mac, key, RPMB_KEY_SIZE);
	frame->req_resp = ENDIAN_BE16(RPMB_PROGRAM_KEY);

	int status = rpmb_send_request(fd, RPMB_FLG_RL_WRITE, frame, 1);
	if (status == EOK) {
		// check result
		status = rpmb_result(frame, RPMB_PROGRAM_KEY, NULL);
	}

	memcpy(rsp_frm, frame, sizeof(rpmb_frame_jedec_t));

	free(frame);

	return (status);
}

#ifdef RPMB_DEBUG
static void hexdump(void *ptr, int size, int show_ascii, const char *name)
{
	int i = 0;
	int j = 0;
	uint8_t *byte_ptr = (uint8_t *)ptr;

	if (!ptr || !name)
		return;

	fprintf(stderr, "dump %s: \n", name);
	for (i = 0; i < size; i += 16) {
		fprintf(stderr, "%08x: ", i);
		for (j = 0; j < 16; j++) {
			if (i + j < size) {
				fprintf(stderr, "%02x ", byte_ptr[i + j]);
			} else {
				fprintf(stderr, "   ");
			}
		}
		if (show_ascii) {
			fprintf(stderr, "| ");
			for (j = 0; j < 16; j++) {
				if (i + j < size) {
					fprintf(stderr, "%c", byte_ptr[i + j]);
				} else {
					fprintf(stderr, " ");
				}
			}
			fprintf(stderr, " |");
		}
		fprintf(stderr, "\n");
	}
}
#endif

static int rpmb_write_data(int fd, struct rpmb_data_frame *req_frm,
			size_t req_nfrm, struct rpmb_data_frame *rsp_frm,
			size_t rsp_nfrm)
{
	int status, i, bcnt;
	uint16_t baddr;

	bcnt = req_nfrm;
	baddr = req_frm->address;

	rpmb_frame_jedec_t *frames = calloc(RPMB_FRAME_SIZE * bcnt, 1);
	if (frames == NULL) {
		EMSG("frame alloc failed!");
		return (ENOMEM);
	}

	for (i = 0; i < bcnt; i++) {
		memcpy(&frames[i], &req_frm[i], sizeof(rpmb_frame_jedec_t));
		frames[i].block_count = ENDIAN_BE16(bcnt);
		DMSG("req_nfrm: %ld msg_type:%d", req_nfrm, ntohs(req_frm[i].msg_type));
	}

	status = rpmb_send_request(fd, RPMB_FLG_RL_WRITE, frames, bcnt);
	if (status == EOK) {
		// check result
		if ((status = rpmb_result(frames, RPMB_WRITE_DATA, NULL)) == EOK) {
			if (frames->addr != baddr) {
				EMSG(" block address mismatch! expect %x: response %x.", baddr, ENDIAN_BE16(frames->addr));
				status = EIO;
			}
		}
	}

	memcpy(rsp_frm, frames, sizeof(rpmb_frame_jedec_t));

	free(frames);

	return (status);
}

static int rpmb_read_data(int fd, struct rpmb_data_frame *req_frm,
			size_t req_nfrm, struct rpmb_data_frame *rsp_frm,
			size_t rsp_nfrm, int msg_type)
{
	int status, i;
	int bcnt;

	bcnt = rsp_nfrm;

	rpmb_frame_jedec_t *frames = calloc(RPMB_FRAME_SIZE * bcnt, 1);
	if (frames == NULL) {
		EMSG("frame alloc failed");
		return (ENOMEM);
	}

	memcpy(frames, req_frm, sizeof(rpmb_frame_jedec_t));

	status = rpmb_send_request(fd, RPMB_FLG_READ, frames, bcnt);
	if (status == EOK) {
		// check result, result is in the last frame
		status = rpmb_result(&frames[bcnt - 1], msg_type, NULL);
		if (status == EOK) {
			for (i = 0; i < bcnt; i++) {
				memcpy(&rsp_frm[i], &frames[i], sizeof(rpmb_frame_jedec_t));
			}
		}
	}

	free(frames);

	return (status);
}


static uint32_t rpmb_data_req(int fd, struct rpmb_data_frame *req_frm,
				  size_t req_nfrm, struct rpmb_data_frame *rsp_frm,
				  size_t rsp_nfrm)
{
	size_t i = 0;
	uint16_t msg_type = ntohs(req_frm->msg_type);

	for (i = 1; i < req_nfrm; i++) {
		if (req_frm[i].msg_type != msg_type) {
			EMSG("All request frames shall be of the same type");
			return TEEC_ERROR_BAD_PARAMETERS;
		}
	}

	DMSG("Req: %zu frame(s) of type 0x%04x, addr:0x%x, len: %u, writecount: %u", req_nfrm, msg_type,
		 ntohs(req_frm->address), ntohs(req_frm->block_count), ntohl(req_frm->write_counter));
	DMSG("Rsp: %zu frame(s)", rsp_nfrm);

	switch(msg_type) {
	case RPMB_MSG_TYPE_REQ_AUTH_KEY_PROGRAM:
#ifdef RPMB_DEBUG
		hexdump(req_frm->key_mac, sizeof(req_frm->key_mac), 1, "key_mac");
#endif
		if (rpmb_program_key(fd, (const uint8_t *)req_frm->key_mac, rsp_frm) != EOK) {
			EMSG("program authentication key failed\n");
			break;
		}
		break;

	case RPMB_MSG_TYPE_REQ_AUTH_DATA_WRITE:
		if (rsp_nfrm != 1) {
			EMSG("Expected only one response frame");
			return TEEC_ERROR_BAD_PARAMETERS;
		}

		// write data to RPMB partition
		if (rpmb_write_data(fd, req_frm, req_nfrm, rsp_frm, rsp_nfrm) != EOK) {
			EMSG("failed write to block\n");
			break;
		}

		break;

	case RPMB_MSG_TYPE_REQ_WRITE_COUNTER_VAL_READ:
		if (rsp_nfrm != 1 || req_nfrm != 1) {
			EMSG("Expected only one response frame");
			return TEEC_ERROR_BAD_PARAMETERS;
		}

		if (rpmb_read_data(fd, req_frm, req_nfrm, rsp_frm, rsp_nfrm,
					RPMB_GET_WRITE_COUNTER) != EOK) {
			EMSG("failed read blocks from block\n");
			break;
		}
		break;

	case RPMB_MSG_TYPE_REQ_AUTH_DATA_READ:
		if (req_nfrm != 1) {
			EMSG("Expected only one request frame");
			return TEEC_ERROR_BAD_PARAMETERS;
		}

		if (rpmb_read_data(fd, req_frm, req_nfrm, rsp_frm, rsp_nfrm,
					RPMB_READ_DATA) != EOK) {
			EMSG("failed read blocks from block\n");
			break;
		}

		break;

	default:
		EMSG("Unsupported message type: %d", msg_type);
		return TEEC_ERROR_GENERIC;
	}

	return TEEC_SUCCESS;
}

static uint32_t rpmb_get_dev_info(uint16_t dev_id, struct rpmb_dev_info *info)
{
	TEEC_Result res = TEEC_SUCCESS;
	uint8_t rpmb_size_mult = 0;
	uint8_t rel_wr_sec_c = 0;

	res = read_cid(dev_id, info->cid);
	if (res != TEEC_SUCCESS)
		return res;
	for (int i = 0; i < RPMB_CID_SZ; i++) {
		DMSG("cid: %x", info->cid[i]);
	}

	res = read_size_mult(dev_id, &rpmb_size_mult);
	if (res != TEEC_SUCCESS)
		return res;
	info->rpmb_size_mult = rpmb_size_mult;
	DMSG("rpmb_size_mult: %x", rpmb_size_mult);

	res = read_rel_wr_sec_c(dev_id, &rel_wr_sec_c);
	if (res != TEEC_SUCCESS)
		return res;
	info->rel_wr_sec_c = rel_wr_sec_c;
	DMSG("rel_wr_sec_c: %x", rel_wr_sec_c);

	info->ret_code = RPMB_CMD_GET_DEV_INFO_RET_OK;

	return res;
}

/*
 * req is one struct rpmb_req followed by one or more struct rpmb_data_frame
 * rsp is either one struct rpmb_dev_info or one or more struct rpmb_data_frame
 */
uint32_t qnx_emmc_rpmb_process_request_unlocked(void *req, size_t req_size,
						  void *rsp, size_t rsp_size)
{
	struct rpmb_req *sreq = req;
	size_t req_nfrm = 0;
	size_t rsp_nfrm = 0;
	uint16_t dev_id = 0;
	uint32_t res = 0;
	int fd = 0;

	if (req_size < sizeof(*sreq))
		return TEEC_ERROR_BAD_PARAMETERS;

	dev_id = RPMB_HD_NUMBER;
	IMSG("RPMB device UFS is at /dev/hd%d\n", dev_id);

	switch (sreq->cmd) {
	case RPMB_CMD_DATA_REQ:
		req_nfrm = (req_size - sizeof(struct rpmb_req)) / 512;
		rsp_nfrm = rsp_size / 512;
		fd = emmc_rpmb_fd(dev_id);
		if (fd < 0)
			return TEEC_ERROR_BAD_PARAMETERS;
		res = rpmb_data_req(fd, RPMB_REQ_DATA(req), req_nfrm, rsp,
					rsp_nfrm);
		close(fd);
		break;

	case RPMB_CMD_GET_DEV_INFO:
		if (req_size != sizeof(struct rpmb_req) ||
			rsp_size != sizeof(struct rpmb_dev_info)) {
			EMSG("Invalid req/rsp size");
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		res = rpmb_get_dev_info(dev_id, (struct rpmb_dev_info *)rsp);
		break;

	default:
		EMSG("Unsupported RPMB command: %d", sreq->cmd);
		res = TEEC_ERROR_BAD_PARAMETERS;
		break;
	}

	return res;
}
