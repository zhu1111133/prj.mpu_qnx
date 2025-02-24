// #define DEBUGLEVEL TRACE_DEBUG
#include <dirent.h>
#include <fcntl.h>
#include <linux/types.h>
#include <linux/bsg.h>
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
#include <rpmb_ufs.h>
#include <scsi/sg.h>

#define RPMB_DEBUG
#define SENSE_BUFF_LEN			18
#define SEC_SPEC_OFFSET 		2
#define SEC_TRANS_LEN_OFFSET 	6
#define SEC_PROTOCOL_CMD_SIZE	12
#define SEC_PROTOCOL_UFS		0xEC
#define SEC_SPECIFIC_UFS_RPMB	0x0001
#define SECOND_BYTE_MASK 		0xFF00
#define SECURITY_PROTOCOL_IN  	0xa2
#define SECURITY_PROTOCOL_OUT 	0xb5
#define MAX_RETRY 				3

/*
 * Request and response definitions must be in sync with the secure side
 */
/* Request */
struct rpmb_req {
	uint16_t cmd;
#define RPMB_CMD_DATA_REQ      0x00
#define RPMB_CMD_GET_DEV_INFO  0x01
	uint16_t dev_id;
	uint16_t block_count;
	/* Optional data frames (rpmb_data_frame) follow */
};
#define RPMB_REQ_DATA(req) ((void *)((struct rpmb_req *)(req) + 1))

#define RPMB_CID_SZ 16

/* Response to device info request */
struct rpmb_dev_info {
	uint8_t cid[RPMB_CID_SZ];
	uint8_t rpmb_size_mult;	/* EXT CSD-slice 168: RPMB Size */
	uint8_t rel_wr_sec_c;	/* EXT CSD-slice 222: Reliable Write Sector */
				/*                    Count */
	uint8_t ret_code;
#define RPMB_CMD_GET_DEV_INFO_RET_OK     0x00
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


/* Open and/or return file descriptor to RPMB partition of device dev_id */
static int ufs_rpmb_fd(uint16_t dev_id)
{
	static int id;
	static int fd = -1;
	char path[PATH_MAX] = { 0 };

	DMSG("dev_id = %u", dev_id);
	if (fd < 0) {
		snprintf(path, sizeof(path), "/dev/bsg/%u:0:0:49476", dev_id);

		fd = open(path, O_RDWR | O_SYNC);
		if (fd < 0) {
			EMSG("Could not open %s (%s)", path, strerror(errno));
			return -1;
		}
		id = dev_id;
	}
	if (id != dev_id) {
		EMSG("Only one UFS device is supported");
		return -1;
	}
	return fd;
}

/*
 * Read @n bytes from @fd, takes care of short reads and EINTR.
 * Adapted from “Advanced Programming In the UNIX Environment” by W. Richard
 * Stevens and Stephen A. Rago, 2013, 3rd Edition, Addison-Wesley
 * (EINTR handling was added)
 */
static ssize_t readn(int fd, void *ptr, size_t n)
{
	size_t nleft = n;
	ssize_t nread = 0;
	uint8_t *p = ptr;

	while (nleft > 0) {
		if ((nread = read(fd, p, nleft)) < 0) {
			if (errno == EINTR)
				continue;
			if (nleft == n)
				return -1; /* error, nothing read, return -1 */
			else
				break; /* error, return amount read so far */
		} else if (nread == 0) {
			break; /* EOF */
		}
		nleft -= nread;
		p += nread;
	}
	return n - nleft; /* return >= 0 */
}

/* Size of CID printed in hexadecimal */
#define CID_STR_SZ (2 * RPMB_CID_SZ)

static TEEC_Result read_cid_str(uint16_t dev_id, char cid[CID_STR_SZ + 1])
{
	TEEC_Result res = TEEC_ERROR_GENERIC;
	char path[128] = { 0 };
	int fd = 0;
	int st = 0;

	snprintf(path, sizeof(path),
		 "/sys/devices/platform/soc/%s/string_descriptors/serial_number", supplicant_params.rpmb_cid);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return TEEC_ERROR_ITEM_NOT_FOUND;
	st = readn(fd, cid, CID_STR_SZ);
	if (st == 0) {
		EMSG("Read UFS%u CID error", dev_id);
		if (errno)
			EMSG("%s", strerror(errno));
		res = TEEC_ERROR_NO_DATA;
		goto out;
	}
	res = TEEC_SUCCESS;
out:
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
		return 0;
	return 16 * v1 + v2;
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

static TEEC_Result read_ufs_sysfs_hex(uint16_t dev_id, char *file, uint32_t *value)
{
	TEEC_Result status = TEEC_SUCCESS;
	char buf[255] = { 0 };
	char *endp = buf;
	int fd = 0;
	int ret = 0;

	fd = open(file, O_RDONLY);
	if (fd < 0) {
		EMSG("Could not open %s(UFS%u) (%s)", file, dev_id, strerror(errno));
		return TEEC_ERROR_ITEM_NOT_FOUND;
	}

	ret = readn(fd, buf, sizeof(buf));
	if (ret < 0) {
		EMSG("Read error (%s)", strerror(errno));
		status = TEEC_ERROR_NO_DATA;
		goto out;
	}

	errno = 0;
	*value = strtol(buf, &endp, 16);
	if (errno || endp == buf)
		status = TEEC_ERROR_GENERIC;

out:
	close(fd);
	return status;
}

static TEEC_Result read_size_mult(uint16_t dev_id, uint8_t *value)
{
	TEEC_Result status = TEEC_SUCCESS;
	char file[256] = { 0 };
	uint32_t raw_value = 0;

	snprintf(
		file, sizeof(file),
		"/sys/bus/scsi/devices/%u:0:0:49476/unit_descriptor/logical_block_count",
		dev_id);
	status = read_ufs_sysfs_hex(dev_id, file, &raw_value);
	/* value = raw_value * 256/1024/128, raw_value unit is 256 bytes, value unit is 128 KB */
	*value = raw_value >> 9;
	return status;
}

static TEEC_Result read_rel_wr_sec_c(uint16_t dev_id, uint8_t *value)
{
	TEEC_Result status = TEEC_SUCCESS;
	char file[256] = { 0 };
	uint32_t raw_value = 0;

	snprintf(
		file, sizeof(file),
		"/sys/devices/platform/soc/%s/geometry_descriptor/rpmb_rw_size",
		supplicant_params.rpmb_cid);
	status = read_ufs_sysfs_hex(dev_id, file, &raw_value);
	*value = raw_value;
	return status;
}

/*
 * - If --rpmb-cid is given, find the UFS RPMB device number with the specified
 * name, cache the number, copy it to @ndev_id and return true. If not found
 * return false.
 * - If --rpmb-cid is not given, copy @dev_id to @ndev_id and return true.
 */
static bool remap_rpmb_dev_id(uint16_t dev_id, uint16_t *ndev_id)
{
	static bool found = false;
	static bool err = false;
	static uint16_t id = 0;
	char path[64] = { 0 };
	struct dirent *dent = NULL;
	DIR *dir = NULL;
	int num = 0;

	if (err || found)
		goto out;

	DMSG("sreq->dev_id = %u", dev_id);
	snprintf(path, sizeof(path), "/sys/devices/platform/soc/%s", supplicant_params.rpmb_cid);

	dir = opendir(path);
	if (!dir) {
		EMSG("Could not open /sys/devices/platform/soc (%s)",
		     strerror(errno));
		err = true;
		goto out;
	}

	while ((dent = readdir(dir))) {
		if (sscanf(dent->d_name, "host%d", &num) != 1)
            continue;
		if (num > UINT16_MAX) {
			EMSG("Too many UFS devices");
			err = true;
			break;
		}
		id = (uint16_t)num;
		IMSG("RPMB device %s is at /dev/bsg/%u:0:0:49476", supplicant_params.rpmb_cid, id);
		found = true;
		break;
	}

	closedir(dir);

	if (!found)
		err = true;
out:
	if (found)
		*ndev_id = id;
	return found;
}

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

/**
 * send_scsi_cmd - Utility function for SCSI command sending
 * @fd: bsg driver file descriptor
 * @cdb: pointer to SCSI cmd cdb buffer
 * @buf: pointer to the SCSI cmd data buffer
 * @cmd_len: SCSI command length
 * @byte_cnt: SCSI data length
 * @dir: The cmd direction
 *
 **/
static int send_scsi_cmd(int fd, const uint8_t *cdb, void *buf, uint8_t cmd_len, uint32_t byte_cnt, int dir)
{
	int ret;
	void *sg_struct;
	struct sg_io_v4 io_hdr_v4 = { 0 };
	uint8_t sense_buffer[SENSE_BUFF_LEN] = { 0 };

	if ((byte_cnt && buf == NULL) || cdb == NULL) {
		EMSG("send_scsi_cmd: wrong parameters");
		return -EINVAL;
	}

	io_hdr_v4.guard = 'Q';
	io_hdr_v4.protocol = BSG_PROTOCOL_SCSI;
	io_hdr_v4.subprotocol = BSG_SUB_PROTOCOL_SCSI_CMD;
	io_hdr_v4.response = (uint64_t)sense_buffer;
	io_hdr_v4.max_response_len = SENSE_BUFF_LEN;
	io_hdr_v4.request_len = cmd_len;
	if (dir == SG_DXFER_FROM_DEV) {
		io_hdr_v4.din_xfer_len = (uint32_t)byte_cnt;
		io_hdr_v4.din_xferp = (uint64_t)buf;
	} else {
		io_hdr_v4.dout_xfer_len = (uint32_t)byte_cnt;
		io_hdr_v4.dout_xferp = (uint64_t)buf;
	}
		io_hdr_v4.request = (uint64_t)cdb;
	sg_struct = &io_hdr_v4;

	DMSG("Start : %s cmd = %x len %d", __func__, cdb[0], byte_cnt);

	while (((ret = ioctl(fd, SG_IO, sg_struct)) < 0) &&
		((errno == EINTR) || (errno == EAGAIN)));
	if (io_hdr_v4.info != 0) {
		if (sense_buffer[2] == 0x06 && sense_buffer[12] == 0x29 && sense_buffer[13] == 0x00)
			return 0;
		EMSG("Command fail with status %x, senseKey 0x%02x, asc 0x%02x, ascq 0x%02x",
				io_hdr_v4.info,
				sense_buffer[2],
				sense_buffer[12],
				sense_buffer[13]);
		ret = -EINVAL;
	}

	return ret;
}

static int scsi_security_in(int fd, struct rpmb_data_frame *frame, uint32_t cnt, uint8_t region)
{
	int ret;
	uint32_t trans_len = cnt * sizeof(struct rpmb_data_frame);
	uint16_t sec_spec = (region << 8) | SEC_SPECIFIC_UFS_RPMB;
	uint8_t sec_in_cmd[SEC_PROTOCOL_CMD_SIZE] = {
			SECURITY_PROTOCOL_IN, SEC_PROTOCOL_UFS,
			0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

	if (fd < 0 || frame == NULL || cnt <= 0) {
		EMSG("scsi sec_in cmd: wrong parameters");
		return -EINVAL;
	}

	*(uint16_t *)(sec_in_cmd + SEC_SPEC_OFFSET) = htobe16(sec_spec);
	*(uint32_t *)(sec_in_cmd + SEC_TRANS_LEN_OFFSET) = htobe32(trans_len);
	ret = send_scsi_cmd(fd, sec_in_cmd, frame, SEC_PROTOCOL_CMD_SIZE,
		trans_len, SG_DXFER_FROM_DEV);

	return ret;
}

static int scsi_security_out(int fd, struct rpmb_data_frame *frame_in, uint32_t cnt, uint8_t region)
{
	int ret;
	uint32_t trans_len = cnt * sizeof(struct rpmb_data_frame);
	uint16_t sec_spec = (region << 8) | SEC_SPECIFIC_UFS_RPMB;
	uint8_t sec_out_cmd[SEC_PROTOCOL_CMD_SIZE] = {
			SECURITY_PROTOCOL_OUT, SEC_PROTOCOL_UFS,
			0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

	if (fd < 0 || frame_in == NULL || cnt <= 0) {
		EMSG("scsi sec_out cmd: wrong parameters");
		return -EINVAL;
	}

	*(uint16_t *)(sec_out_cmd + SEC_SPEC_OFFSET) = htobe16(sec_spec);
	*(uint32_t *)(sec_out_cmd + SEC_TRANS_LEN_OFFSET) = htobe32(trans_len);
	ret = send_scsi_cmd(fd, sec_out_cmd, frame_in, SEC_PROTOCOL_CMD_SIZE, 
		trans_len, SG_DXFER_TO_DEV);

	return ret;
}

#define MAX_FRM_NUM 64
static struct rpmb_data_frame gframe_in[MAX_FRM_NUM] = { 0 };
static struct rpmb_data_frame gframe_out[MAX_FRM_NUM] = { 0 };

static int do_rpmb_op(int fd, struct rpmb_data_frame *frame_in, uint32_t in_cnt,
		struct rpmb_data_frame *frame_out, uint32_t out_cnt, uint8_t region)
{
	int ret = 0;
	uint16_t msg_type = 0;
	int retry = 0;
	int retry_max = 1;

	if (!frame_in || !frame_out || !in_cnt || !out_cnt || in_cnt > MAX_FRM_NUM || out_cnt > MAX_FRM_NUM) {
		EMSG("Wrong rpmb parameters, in_cnt: %u, out_cnt: %u", in_cnt, out_cnt);
		return -EINVAL;
	}

do_retry:
	memcpy(gframe_in, frame_in, sizeof(struct rpmb_data_frame) * in_cnt);
	memcpy(gframe_out, frame_out, sizeof(struct rpmb_data_frame) * out_cnt);

	// fprintf(stderr, "dump 0x%x: \n", ntohs(frame_in->msg_type));
	// hexdump(gframe_in, sizeof(struct rpmb_data_frame), 0, "req_frm");
	ret = scsi_security_out(fd, gframe_in, in_cnt, region);
	if (ret) {
		EMSG("SO 1st RPMB cmd failed");
		return ret;
	}

	msg_type = be16toh(gframe_in->msg_type & SECOND_BYTE_MASK);
	if ((msg_type == RPMB_MSG_TYPE_REQ_AUTH_DATA_WRITE) ||
	    (msg_type == RPMB_MSG_TYPE_REQ_AUTH_KEY_PROGRAM) ||
	    (msg_type == RPMB_MSG_TYPE_REQ_SEC_WP_CONF_WRITE)) {
		memset(&gframe_in[0], 0, sizeof(gframe_in[0]));
		msg_type = (msg_type & SECOND_BYTE_MASK) | RPMB_MSG_TYPE_REQ_RESULT_READ;
		gframe_in[0].msg_type = htobe16(msg_type);
		ret = scsi_security_out(fd, &gframe_in[0], 1, region);
		if (ret) {
			EMSG("SO 2nd RPMB cmd failed");
			return ret;
		}
	}

	// hexdump(gframe_out, sizeof(struct rpmb_data_frame), 0, "gframe_out");
	ret = scsi_security_in(fd, gframe_out, out_cnt, region);
	if (ret) {
		EMSG("SI RPMB cmd failed");
		return ret;
	}

	if (ntohs(gframe_out->op_result) == RPMB_RESULT_GENERAL_FAILURE && retry++ <= retry_max) {
		DMSG("retry rpmb op");
		goto do_retry;
	}

	memcpy(frame_in, gframe_in, sizeof(struct rpmb_data_frame) * in_cnt);
	memcpy(frame_out, gframe_out, sizeof(struct rpmb_data_frame) * out_cnt);

	return TEEC_SUCCESS;
}

static void do_read_counter(int fd)
{
	int ret = 0;
	struct rpmb_data_frame frame_in = { 0 };
	struct rpmb_data_frame frame_out = { 0 };

	DMSG("Start : %s", __func__);
	frame_in.msg_type = htobe16(RPMB_MSG_TYPE_REQ_WRITE_COUNTER_VAL_READ);
	ret = do_rpmb_op(fd, &frame_in, 1, &frame_out, 1, 0);
	if (!ret) {
		if (frame_out.op_result != 0) {
			DMSG("Unsupported RPMB Operation Error %x", ntohs(frame_out.op_result));
		} else {
			DMSG("RPMB write counter = %u\n", be32toh(frame_out.write_counter));
		}
	}
}

static __attribute__((unused)) void do_read_value(int fd)
{
	int ret = 0;
	struct rpmb_data_frame frame_in = { 0 };
	struct rpmb_data_frame frame_out = { 0 };

	DMSG("Start : %s", __func__);
	frame_in.msg_type = htobe16(RPMB_MSG_TYPE_REQ_AUTH_DATA_READ);
	frame_in.address = htobe16(0);
	frame_in.block_count = htobe16(1);
	ret = do_rpmb_op(fd, &frame_in, 1, &frame_out, 1, 0);
	if (!ret) {
		if (frame_out.op_result != 0) {
			DMSG("Unsupported RPMB Operation Error %x", ntohs(frame_out.op_result));
		}
	}
}

static uint32_t rpmb_data_req(int fd, struct rpmb_data_frame *req_frm,
			      size_t req_nfrm, struct rpmb_data_frame *rsp_frm,
			      size_t rsp_nfrm)
{
	int st = 0;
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
#if __GNUC__ > 6
		__attribute__((fallthrough));
#endif
#endif

	case RPMB_MSG_TYPE_REQ_AUTH_DATA_WRITE:
		if (rsp_nfrm != 1) {
			EMSG("Expected only one response frame");
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		break;

	case RPMB_MSG_TYPE_REQ_WRITE_COUNTER_VAL_READ:
		if (rsp_nfrm != 1 || req_nfrm != 1) {
			EMSG("Expected only one response frame");
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		break;

	case RPMB_MSG_TYPE_REQ_AUTH_DATA_READ:
		if (req_nfrm != 1) {
			EMSG("Expected only one request frame");
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		req_frm->block_count = htobe16(rsp_nfrm);
		break;

	default:
		EMSG("Unsupported message type: %d", msg_type);
		return TEEC_ERROR_GENERIC;
	}

	st = do_rpmb_op(fd, req_frm, req_nfrm, rsp_frm, rsp_nfrm, 0);
	if (st < 0)
		return TEEC_ERROR_GENERIC;

	/* Check RPMB response, optee-os handle it */
	if (rsp_frm->op_result != RPMB_RESULT_OK) {
		EMSG("Unsupported RPMB Operation Error %x", ntohs(rsp_frm->op_result));
	}

	return TEEC_SUCCESS;
}

static uint32_t rpmb_get_dev_info(uint16_t dev_id, struct rpmb_dev_info *info)
{
	TEEC_Result res = TEEC_SUCCESS;
	uint8_t rpmb_size_mult = 0;
	uint8_t rel_wr_sec_c = 0;
	int fd = 0;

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
	if (rel_wr_sec_c > MAX_FRM_NUM)
		rel_wr_sec_c = MAX_FRM_NUM;
	info->rel_wr_sec_c = rel_wr_sec_c;
	DMSG("rel_wr_sec_c: %x", rel_wr_sec_c);

	info->ret_code = RPMB_CMD_GET_DEV_INFO_RET_OK;

	fd = ufs_rpmb_fd(dev_id);
	if (fd < 0)
		return TEEC_ERROR_BAD_PARAMETERS;
	do_read_counter(fd);

	return res;
}

/*
 * req is one struct rpmb_req followed by one or more struct rpmb_data_frame
 * rsp is either one struct rpmb_dev_info or one or more struct rpmb_data_frame
 */
uint32_t ufs_rpmb_process_request_unlocked(void *req, size_t req_size,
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

	if (!remap_rpmb_dev_id(sreq->dev_id, &dev_id))
		return TEEC_ERROR_ITEM_NOT_FOUND;

	switch (sreq->cmd) {
	case RPMB_CMD_DATA_REQ:
		req_nfrm = (req_size - sizeof(struct rpmb_req)) / 512;
		rsp_nfrm = rsp_size / 512;
		fd = ufs_rpmb_fd(dev_id);
		if (fd < 0)
			return TEEC_ERROR_BAD_PARAMETERS;
		res = rpmb_data_req(fd, RPMB_REQ_DATA(req), req_nfrm, rsp,
				    rsp_nfrm);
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
