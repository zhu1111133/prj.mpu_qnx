/**
 * @file platform_hbm.c
 *
 * @NO{S06E03C07}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <stdlib.h>
#include <stdio.h>
#include <tee_client_api.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <hb_mem_mgr.h>
#include "platform_hbm_pta.h"
#include "platform_hbm.h"
#include "logging.h"

#define HBM_NAME_MAX_LEN 128
#define HBM_ALIGN 65536u

// #define PLATFOR_HBM_DEBUG

enum load_status {
	LOAD_STA_UNKOWN = 0,
	LOAD_STA_SUCCUESS,
	LOAD_STA_VERIFY_PUBKEY_FAILED,
	LOAD_STA_VERIFY_CERTI_FAILED,
	LOAD_STA_VERIFY_HBM_FAILED,
	LOAD_STA_EFUSE_NOT_MATCH,
	LOAD_STA_UNIQUE_ID_NOT_MATCH,
	LOAD_STA_CUSTOMER_ID_NOT_MATCH,
	LOAD_STA_NO_SPACE_FOR_HBM,
	LOAD_STA_VERSION_NOT_MATCH,
	LOAD_STA_KEYSEL_NOT_MATCH,
};

struct efuse_info {
	uint32_t efuse_bank_num;
	uint32_t efuse_bank_type;
	uint32_t efuse_mask;
	uint32_t efuse_value;
};

struct hbm_info_img {
	uint32_t inst_offset;
	uint32_t inst_size;
	uint32_t par_offset;
	uint32_t par_size;
	uint32_t hbm_size;
	uint32_t hbm_sign_size;
	uint32_t hbm_inst_enc_size;
	uint32_t hbm_enc_type;
	uint32_t hbm_inst_hash_size;
	uint32_t hbm_hash_type;
};

struct bpu_certi_content {
	uint8_t    model_hash_all[32];
	uint8_t    model_hash_part[32];
	struct efuse_info   efuse_info_check[4];
	uint32_t   unique_id[4];
	uint32_t   unique_id_mask[4];
	struct hbm_info_img hbm;
	uint8_t    plaintext[64];
	uint8_t    ciphertext[64];
	uint32_t    version;
	uint32_t    customer_id;
	uint32_t    key_sel;
	uint8_t    reserved[172];
};

struct customer_pk_id {
	uint8_t pub_key[296];
	uint64_t magic;
	uint32_t customer_id;
	uint8_t reserved[204];
};

struct bpu_certi {
	struct customer_pk_id pk_id;
	uint8_t pk_id_sign[256];
	struct bpu_certi_content content;
	uint8_t certi_sign[256];
};

struct hbm_info {
	uint8_t	 model_hash[32];
	uint64_t hbm_start_addr;
	uint64_t inst_addr;
	uint32_t inst_size;
	uint64_t par_addr;
	uint32_t par_size;
	uint32_t file_size;
	uint32_t status;
};

/**
 * @struct optee_ctx
 * Define optee context struct.
 * @NO{S06E03C07}
 */
struct optee_ctx {
	TEEC_Context ctx; /**< Optee context */
	TEEC_Session sess; /**< Optee session */
};

/**
 * @NO{S06E03C07}
 * @ASIL{B}
 * @brief Build optee session
 *
 * @param[out] ctx: Optee context to be initialize
 *
 * @retval =0: success
 * @retval !=0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEEC_Result prepare_tee_session(struct optee_ctx *ctx)
{
	TEEC_UUID   uuid = HB_LOAD_HBM_UUID;
	uint32_t    origin;
	TEEC_Result res;

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &ctx->ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InitializeContext failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS]
		goto err;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&ctx->ctx, &ctx->sess, &uuid, TEEC_LOGIN_PUBLIC,
			       NULL, NULL, &origin);
	if (res != (TEEC_Result)TEEC_SUCCESS)
		pr_err("TEEC_Opensession failed with code 0x%x origin 0x%x\n",
		       res, origin);

err:
	return res;
}

/**
 * @NO{S06E03C07}
 * @ASIL{B}
 * @brief Terminate optee session
 *
 * @param[in] ctx: Optee context to be deinit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void terminate_tee_session(struct optee_ctx *ctx)
{
	TEEC_CloseSession(&ctx->sess);
	TEEC_FinalizeContext(&ctx->ctx);
}

/**
 * @NO{S06E03C07}
 * @ASIL{B}
 * @brief optee interface to load hbm to tee
 *
 * @param[inout] hbm: hbm_info struct
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violatiion reason SYSSW_V_HIS_VOCF_01
static int32_t platform_hbm_load_to_optee(struct hbm_info *hbm)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.params[0].tmpref.buffer = hbm;
	op.params[0].tmpref.size = sizeof(struct hbm_info);
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INOUT,
						(uint32_t)TEEC_NONE,
						(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	pr_info("Invoking TA_LOAD_HBM_CMD_LAUNCH\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_LOAD_HBM_CMD_LAUNCH, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS)
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	pr_info("%s %d: read value 0x%x\n", __func__, __LINE__,
		op.params[1].value.a);

	terminate_tee_session(&ctx);

err:
	return (int32_t)res;
}

static int32_t hbm_check_sign_size(char *hbm_name, uint32_t hbm_sign_size)
{
	struct stat statbuf;
	int32_t ret;

	// get hbm size
	ret = stat(hbm_name, &statbuf);
	if (ret < 0) {
		pr_err("%s get %s length failed", __func__, hbm_name);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	if ((uint32_t)statbuf.st_size != hbm_sign_size) {
		pr_err("%s file size is:0x%x, the size saved in certificate is: 0x%x\n",
				__func__, (uint32_t)statbuf.st_size, hbm_sign_size);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return ret;
}

static int32_t hbm_open_read_bpucert(char *hbm_name, struct bpu_certi *certi, size_t certi_len)
{
	int32_t fd;
	int32_t ret = -1;

	fd = open(hbm_name, O_RDONLY);
	if (fd < 0) {
		pr_err("open %s failed\n", hbm_name);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err1;
	}

	// read bpu certi
	ret = (int32_t)lseek(fd, -(int32_t)(HBM_ALIGN), SEEK_END);
	if (ret < 0) {
		pr_err("lseek %s failed, or this is a plaintext hbm with less than 64K\n",
				hbm_name);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	ret = (int32_t)read(fd, certi, certi_len);
	if ((ret != (int32_t)certi_len) || (certi->pk_id.magic != 0x4D42482D4E474953u)) {
		pr_err("read %s failed or signature hbm magic is wrong, "
				"this hbm maybe is not signature file\n", hbm_name);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	ret = hbm_check_sign_size(hbm_name, certi->content.hbm.hbm_sign_size);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_02
	goto err1;

err:
	close(fd);
	fd = -1;
err1:
	return fd;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violatiion reason SYSSW_V_HIS_VOCF_01
static int32_t hbm_read_hbm(int32_t fd, hb_mem_common_buf_t *com_buf, uint32_t hbm_size, uint64_t *hbm_addr_start_phy)
{
	uint64_t mod = 0;
	int32_t ret = -1;
	uint8_t *virt_addr;
	uint64_t phy_addr;

	/* address 64k algin */
	phy_addr = com_buf->phys_addr;
	virt_addr = com_buf->virt_addr;
	mod = phy_addr % HBM_ALIGN;
	if (mod != 0u) {
		phy_addr = phy_addr + HBM_ALIGN - mod;
		virt_addr = &virt_addr[HBM_ALIGN - mod];
	}

	// read hbm
	ret = (int32_t)lseek(fd, 0, SEEK_SET);
	if (ret < 0) {
		pr_err("%s fd:%d lseek SEEK_SET failed\n", __func__, fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}
	ret = (int32_t)read(fd, virt_addr, hbm_size);
	if (ret != (int32_t)hbm_size) {
		pr_err("%s fd:%d read whole hbm file faild\n", __func__, fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	hb_mem_flush_buf(com_buf->fd, 0, (uint64_t)hbm_size + HBM_ALIGN);

	pr_info("%s %d:hbm_addr_start_phy 0x%lx, size 0x%x, header 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x\n",
		__func__, __LINE__, phy_addr, hbm_size,
		virt_addr[0], virt_addr[1], virt_addr[2],
		virt_addr[3], virt_addr[4], virt_addr[5]);

	*hbm_addr_start_phy = phy_addr;
err:
	return ret;
}

static int32_t hbm_alloc(hb_mem_common_buf_t *com_buf, uint32_t hbm_size)
{
	int64_t flags = 0;
	int32_t ret = -1;

	// alloc hbm buffer
	ret = hb_mem_module_open();
	if (ret) {
		pr_err("hb_mem_module_open failed, ret:0x%x", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err2;
	}
	flags = (int64_t)((uint64_t)HB_MEM_USAGE_MAP_INITIALIZED |
			(uint64_t)HB_MEM_USAGE_CACHED |
			(uint64_t)HB_MEM_USAGE_PRIV_HEAP_RESERVED |
			(uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
	ret = hb_mem_alloc_com_buf((uint64_t)hbm_size + HBM_ALIGN, flags, com_buf);
	if (ret) {
		pr_err("hbmem_alloc_com_buf failed, ret:0x%x\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err1;
	}

err1:
	hb_mem_module_close();
err2:
	return ret;
}

static void hbm_free(hb_mem_common_buf_t *com_buf)
{
	hb_mem_free_buf(com_buf->fd);

	hb_mem_module_close();
}


/**
 * @NO{S06E03C07}
 * @ASIL{B}
 * @brief load hbm_name hbm, and return hbm info
 *
 * @param[out] platform_hbm: hbm info parased form hbm_name
 * @param[in] hbm_name: hbm file name
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violatiion reason SYSSW_V_HIS_VOCF_01
int32_t platform_hbm_info_get(platform_hbm_info_t *platform_hbm, char *hbm_name)
{
	int32_t fd;
	struct hbm_info hbm = { 0 };
	int32_t ret = -1;
	struct bpu_certi tmp_certi;
	struct bpu_certi_content *content = &tmp_certi.content;
	uint64_t hbm_addr_start_phy;
	uint32_t hbm_size;
	hb_mem_common_buf_t com_buf = { 0 };
	hb_mem_common_buf_t *com_buf_ptr = &com_buf;

	if (platform_hbm == NULL || hbm_name == NULL) {
		pr_err("%s:input parameter platform_hbm:%p or hbm_name:%p is null\n",
			__func__, platform_hbm, hbm_name);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err1;
	}

	// read bpu certi
	fd = hbm_open_read_bpucert(hbm_name, &tmp_certi, sizeof(struct bpu_certi));
	if (fd < 0) {
		pr_err("%s:read bpu certi %s failed\n", __func__, hbm_name);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err1;
	}
	hbm_size = content->hbm.hbm_sign_size;

	// alloc buffer
	ret = hbm_alloc(com_buf_ptr, hbm_size);
	if (ret < 0) {
		pr_err("%s:alloc hbm buffer size:%d failed\n", __func__, hbm_size);
		close(fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	// read hbm
	ret = hbm_read_hbm(fd, com_buf_ptr, hbm_size, &hbm_addr_start_phy);
	if (ret != (int32_t)hbm_size) {
		pr_err("%s read whole hbm file:%s faild\n", __func__, hbm_name);
		close(fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	hbm.hbm_start_addr = hbm_addr_start_phy;
	hbm.file_size = hbm_size;
	memcpy(hbm.model_hash, content->model_hash_all,
			sizeof(hbm.model_hash));

	ret = platform_hbm_load_to_optee(&hbm);
	if (ret != 0 || hbm.status != (uint32_t)LOAD_STA_SUCCUESS) {
		pr_err("%s BL31 load hbm failed, ret:%d, status:%d\n",
				__func__, ret, hbm.status);
		close(fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	platform_hbm->fd = fd;
	platform_hbm->offset = 0;
	platform_hbm->inst_addr = hbm.inst_addr;
	platform_hbm->par_addr = hbm.par_addr;

	pr_debug("%s fd:%d, offset:0x%x, instruct addr:0x%lx, parameter addr:0x%lx\n",
			__func__, platform_hbm->fd, platform_hbm->offset,
			platform_hbm->inst_addr, platform_hbm->par_addr);

err:
	hbm_free(com_buf_ptr);
err1:
	return ret;
}

/**
 * @NO{S06E03C07}
 * @ASIL{B}
 * @brief for compitible old interface.
 *
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t platform_get_hbm_number()
{
	/*for compitible*/
	return 1;
}

/**
 * @NO{S06E03C07}
 * @ASIL{B}
 * @brief  for compitible old interface.
 *
 * @param[in] index: not used
 * @param[in] hbm_name: not used
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
char *platform_get_hbm_name(unsigned int hbm_index, char *hbm_name)
{
	/*for compitible*/
	return NULL;
}

/**
 * @NO{S06E03C07}
 * @ASIL{B}
 * @brief pet hbm information
 *
 * @param[in] platform_hbm:platform hbm information
 *
 * @retval =0: success
 * @retval !=0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t platform_hbm_info_put(platform_hbm_info_t *platform_hbm)
{
	/*for compitible*/
	return 0;
}
