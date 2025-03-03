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
#include <qnx_rpmb_ufs.h>
#include <scsi/sg.h>
#include "dcmd_sim_ufs.h"
#include <sys/dispatch.h>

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

#define UFS_DESC_SIZE 255

/* Open and/or return file descriptor to RPMB partition of device dev_id */
static int ufs_rpmb_fd(uint16_t dev_id)
{
	static int id;
	static int fd = -1;
	char path[PATH_MAX] = { 0 };

	DMSG("dev_id = %u", dev_id);
	if (fd < 0) {
		snprintf(path, sizeof(path), "/dev/hd%u", dev_id);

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

/* Size of CID printed in hexadecimal */
#define CID_STR_SZ (2 * RPMB_CID_SZ)

static int do_ufs_query(char * prog, int ufs_fd, uint8_t ufs_opcode, uint8_t idn, uint8_t index, void * data, size_t data_len)
{
    int rc = EOK;
    UFS_QUERY query = {0};
    iov_t iov[2];
    const int niov = sizeof(iov) / sizeof(iov[0]);

    query.opcode = ufs_opcode;
    query.idn = idn;
    query.index = index;
    query.desc_len = data_len;

    SETIOV(&iov[0], &query, sizeof(query));
    SETIOV(&iov[1], data, data_len);

    rc = devctlv(ufs_fd, DCMD_SIM_UFS_QUERY, niov, niov, iov, iov, NULL);
    if (rc != EOK) {
        EMSG("rc %d devctlv(DCMD_SIM_UFS_QUERY) failed, err=%s\n", rc, strerror(rc));
        return rc;
    }
    if (query.rsp != UFS_QUERY_RSP_SUCCESS) {
        EMSG("DCMD_SIM_UFS_QUERY failed, rsp=%d\n", query.rsp);
        return EINVAL;
    }

    return EOK;
}

size_t utf16s_to_utf8s(unsigned char *desc, char *utf8_str, size_t utf8_str_size) {
    wchar_t cid_desc[RPMB_CID_SZ + 1] = {0};
    int i = 0, j = 0;

    for (i = 0; i < CID_STR_SZ; i += 2) {
        cid_desc[j] = (wchar_t)(desc[i + 2] << 8 | desc[i + 3]);
        if (cid_desc[j] < 0x0020) {
            cid_desc[j] = 0x0020;
        } else if (cid_desc[j] > 0x007f) {
            cid_desc[j] = 0x0020;
        }
        j++;
    }
    cid_desc[RPMB_CID_SZ] = 0;

    /* printf("cid_desc:");
     * for (int i = 0; i < RPMB_CID_SZ; i++) {
     *     printf("0x%x ", cid_desc[i]);
     * }
     * printf("\n"); */

    size_t len = wcstombs(utf8_str, (const wchar_t *)cid_desc, utf8_str_size);
    if (len == (size_t)-1) {
        return -1;
    }
    return len;
}

static int char2int(char ch)
{

    int result = 0;

    if (ch >= '0' && ch <= '9') {
        result = ch - '0';
    } else if (ch >= 'a' && ch <= 'f') {
        result = ch - 'a' + 10;
    } else if (ch >= 'A' && ch <= 'F') {
        result = ch - 'A' + 10;
    } else {
        result = 0;
    }

    return result;
}

#define RPMB_DESC_SERIAL_NUM_OFFSET (0x34)
#define RPMB_IDN_SERIAL_NUM (0x5)
#define RPMB_INDEX_SERIAL_NUM (0x2)
static TEEC_Result read_cid_str(uint16_t dev_id, char cid[CID_STR_SZ + 1])
{
	TEEC_Result res = TEEC_SUCCESS;
	char path[128] = { 0 };
	int fd = 0;
    int rc = EOK;
    unsigned char desc[UFS_DESC_SIZE] = {0};
    char mbsbuffer[UFS_DESC_SIZE] = {0};
    int i = 0;

	snprintf(path, sizeof(path),
		 "/dev/hd%u", dev_id);
	fd = open(path, O_RDWR);
	if (fd < 0) {
	    res = TEEC_ERROR_ITEM_NOT_FOUND;
        return res;
    }
    rc = do_ufs_query("", fd, UFS_QUERY_OPCODE_READ_DESC, RPMB_IDN_SERIAL_NUM,
            RPMB_INDEX_SERIAL_NUM, desc, UFS_DESC_SIZE);
    if (rc != EOK) {
        EMSG("do_ufs_query failed\n");
        res = TEEC_ERROR_GENERIC;
        return res;
    }

    size_t mbsbufferlen = utf16s_to_utf8s(desc, mbsbuffer, sizeof(mbsbuffer));
    if (-1 == mbsbufferlen || (mbsbufferlen > CID_STR_SZ + 1)) {
        EMSG("utf16s_to_utf8s mbsbufferlen = %ld", mbsbufferlen);
        res = TEEC_ERROR_GENERIC;
        return res;
    }
    mbsbuffer[mbsbufferlen] = '\0';

    /* printf("mbsbufferlen = %ld\n", mbsbufferlen);
     * printf("mbsbuffer:");
     * for (int i = 0; i < mbsbufferlen; i++) {
     *     printf("0x%x ", mbsbuffer[i]);
     * }
     * printf("\nmbsbuffer:%s\n", mbsbuffer); */

    //给CID赋值:Serial Number
    /* memcpy(cid, desc + 2, CID_STR_SZ + 1); */

    //给CID赋值:Serial Number
    for (i = 0; i < CID_STR_SZ; i++) {
        if (i < RPMB_CID_SZ) {
            cid[i] = char2int(mbsbuffer[i]);
        } else {
            cid[i] = 0;
        }
    }
    cid[CID_STR_SZ] = '\0';

    /* printf("cid:");
     * for (int i = 0; i < CID_STR_SZ; i++) {
     *     printf("0x%x ", cid[i]);
     * }
     * printf("\n"); */

	close(fd);
	return res;
}

static int hexbyte2int(char *hex)
{
	int v1 = hex[0];
	int v2 = hex[1];

	if (v1 < 0 || v2 < 0)
		return -1;
	return v1 << 4 | v2;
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

#define RPMB_DESC_BLOCK_COUNT_OFFSET (0x0B)
#define RPMB_IDN_BLOCK_COUNT (0x2)
#define RPMB_INDEX_BLOCK_COUNT (0xC4)
static TEEC_Result read_size_mult(uint16_t dev_id, uint8_t *value)
{
    TEEC_Result status = TEEC_SUCCESS;
	char path[128] = { 0 };
	int fd = 0;
    int rc = EOK;
    unsigned char desc[UFS_DESC_SIZE] = {0};
    uint64_t raw_value = 0;

	snprintf(path, sizeof(path),
		 "/dev/hd%u", dev_id);
	fd = open(path, O_RDWR);
	if (fd < 0) {
		status = TEEC_ERROR_ITEM_NOT_FOUND;
        return status;
    }

    rc = do_ufs_query("", fd, UFS_QUERY_OPCODE_READ_DESC, RPMB_IDN_BLOCK_COUNT,
            RPMB_INDEX_BLOCK_COUNT, desc, UFS_DESC_SIZE);
    if (rc != EOK) {
        EMSG("<%s:%d>do_ufs_query failed\n", __func__, __LINE__);
        status = TEEC_ERROR_GENERIC;
        return status;
    }

    //给qLogicalBlockCount赋值
	/* value = raw_value * 256/1024/128, raw_value unit is 256 bytes, value unit is 128 KB */
    for (int i = 0; i < 8; i++) {
        raw_value |= ((uint64_t)desc[RPMB_DESC_BLOCK_COUNT_OFFSET + i]) << ((7 - i) * 8);
    }
    *value = raw_value >> 9;

	close(fd);
	return status;
}
#define RPMB_DESC_RW_SIZE_OFFSET (0x17)
#define RPMB_IDN_RW_SIZE (0x7)
#define RPMB_INDEX_RW_SIZE (0x0)
static TEEC_Result read_rel_wr_sec_c(uint16_t dev_id, uint8_t *value)
{
    TEEC_Result status = TEEC_SUCCESS;
	char path[128] = { 0 };
	int fd = 0;
    int rc = EOK;
    unsigned char desc[UFS_DESC_SIZE] = {0};

	snprintf(path, sizeof(path),
		 "/dev/hd%u", dev_id);
	fd = open(path, O_RDWR);
	if (fd < 0) {
		status = TEEC_ERROR_ITEM_NOT_FOUND;
        return status;
    }
    rc = do_ufs_query("", fd, UFS_QUERY_OPCODE_READ_DESC, RPMB_IDN_RW_SIZE,
            RPMB_INDEX_RW_SIZE, desc, UFS_DESC_SIZE);
    if (rc != EOK) {
        EMSG("<%s:%d>do_ufs_query failed\n", __func__, __LINE__);
        status = TEEC_ERROR_GENERIC;
        return status;
    }

    //给bRPMB_ReadWriteSize赋值
    *value = desc[RPMB_DESC_RW_SIZE_OFFSET];

	close(fd);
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
	/* *ndev_id = 4; */
    /* return true; */
	static bool found = false;
	static bool err = false;
	static uint16_t id = 0;
	char path[64] = { 0 };
	struct dirent *dent = NULL;
	DIR *dir = NULL;
	int num = 0;

	if (err || found)
		goto out;

	DMSG("sreq->dev_id = %u\n", dev_id);
	snprintf(path, sizeof(path), "/dev");

	dir = opendir(path);
	if (!dir) {
		EMSG("Could not open /dev");
		err = true;
		goto out;
	}

	while ((dent = readdir(dir))) {
        if (sscanf(dent->d_name, "hd%d", &num) != 1) {
            continue;
        }
		if (num > UINT16_MAX) {
			EMSG("Too many UFS devices");
			err = true;
			break;
		}
		id = (uint16_t)num;
		printf("RPMB device UFS is at /dev/hd%d\n", id);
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

typedef struct _scsi_sense {
	uchar_t		error;				// Error Code
	uchar_t		segment;			// Segment number
	uchar_t		sense;				// Sense key/flags
	uchar_t		info[4];			// Information (32bit big-endian value)
	uchar_t		asl;				// Additional Sense Length
	uchar_t		csinfo[4];			// Command-Specific Information
	uchar_t		asc;				// Additional Sense Code
	uchar_t		ascq;				// Additional Sense Code Qualifier
	uchar_t		fruc;				// Field Replaceable Unit Code
	uchar_t		sks;				// Sense Key Specific
	ushort_t	sks_data;			// Sense Key Specific Data (16bit big-endian)
	ushort_t	asb;				// Additional Sense uchar_ts (Max 256-18)
} SCSI_SENSE;

static int ufs_scsi_cmd(int ufs_fd, uint8_t *cdb, size32_t cdb_len, size32_t cam_flags,
        struct rpmb_data_frame *out_data, size32_t out_data_len) {
    CAM_PASS_THRU cpt;
    SCSI_SENSE scsi_sense_buf;
    iov_t iov[3];
    const int niov = sizeof(iov) / sizeof(iov[0]);

    memset(&scsi_sense_buf, 0, sizeof(scsi_sense_buf));
    memset(out_data, 0, sizeof(out_data_len));
    memset(&cpt, 0, sizeof(cpt));
    memset(&cpt.cam_cdb[0], 0, sizeof(cpt.cam_cdb));

    memcpy(&cpt.cam_cdb[0], cdb, cdb_len);

    cpt.cam_flags = cam_flags;
    cpt.cam_func_code = XPT_SCSI_IO;
    cpt.cam_target_id = 0;
    cpt.cam_target_lun = 0;
    cpt.cam_cdb_len = cdb_len;
    cpt.cam_dxfer_len = out_data_len;
    cpt.cam_timeout = 5000;
    cpt.cam_data_ptr = (paddr_t) sizeof(cpt) + sizeof( SCSI_SENSE );

    ThreadCtl(_NTO_TCTL_IO, NULL);

    SETIOV(&iov[0], &cpt, sizeof(cpt));
    SETIOV(&iov[1], &scsi_sense_buf, sizeof( SCSI_SENSE ));
    SETIOV(&iov[2], out_data, cpt.cam_dxfer_len);

    if( !cpt.cam_sense_ptr ) {
        cpt.cam_sense_ptr = sizeof( cpt);
        cpt.cam_sense_len = sizeof( SCSI_SENSE );
    }

    const int rc = devctlv(ufs_fd, DCMD_CAM_PASS_THRU, niov, niov, iov, iov, NULL);

    if (rc != EOK) {
        EMSG("rc %d devctlv(DCMD_CAM_PASS_THRU) failed, err=%s\n", rc, strerror(rc));
        return rc;
    }

    if ((cpt.cam_status != CAM_REQ_CMP) || cpt.cam_scsi_status) {
        EMSG("DCMD_CAM_PASS_THRU failed, cam_status=%d, cam_scsi_status=%d\n", cpt.cam_status, cpt.cam_scsi_status);
        return EINVAL;
    }

    // DMSG("DCMD_CAM_PASS_THRU success\n");

    return EOK;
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

    ret = ufs_scsi_cmd(fd, sec_in_cmd, sizeof(sec_in_cmd), CAM_DIR_IN, frame, trans_len);
    if (ret != EOK) {
        EMSG("<%s:%d>CAM_DIR_IN failed\n", __func__, __LINE__);
        return -1;
    }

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

    ret = ufs_scsi_cmd(fd, sec_out_cmd, sizeof(sec_out_cmd), CAM_DIR_OUT, frame_in, trans_len);
    if (ret != EOK) {
        EMSG("<%s:%d>CAM_DIR_OUT failed\n", __func__, __LINE__);
        return -1;
    }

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

	if (!frame_in || !frame_out || !in_cnt || !out_cnt || in_cnt > MAX_FRM_NUM || out_cnt > MAX_FRM_NUM) {
		EMSG("Wrong rpmb parameters, in_cnt: %u, out_cnt: %u", in_cnt, out_cnt);
		return -EINVAL;
	}

	memcpy(gframe_in, frame_in, sizeof(struct rpmb_data_frame) * in_cnt);
	memcpy(gframe_out, frame_out, sizeof(struct rpmb_data_frame) * out_cnt);

	/* fprintf(stderr, "dump 0x%x: \n", ntohs(frame_in->msg_type)); */
	/* hexdump(gframe_in, sizeof(struct rpmb_data_frame), 0, "req_frm"); */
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

	/* hexdump(gframe_out, sizeof(struct rpmb_data_frame), 0, "gframe_out"); */
	ret = scsi_security_in(fd, gframe_out, out_cnt, region);
	if (ret) {
		EMSG("SI RPMB cmd failed");
		return ret;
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
			DMSG("RPMB write counter = %u", be32toh(frame_out.write_counter));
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
uint32_t qnx_ufs_rpmb_process_request_unlocked(void *req, size_t req_size,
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
