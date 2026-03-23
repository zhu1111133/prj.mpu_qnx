// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2019-2020, Linaro Limited
 */

#include <assert.h>
#include <string.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <util.h>
#include <mm/core_memprot.h>
#include "include/hb_hbm_parser.h"
#include "include/hb_hbm_firewall.h"
#include "include/hb_hbm_bpu_key.h"
#include "include/hb_hbm_decrypt.h"

#define STUB
#ifdef STUB

#define ALIGN(x, a) (((x) + (a)-1) & ~((a)-1))
#define ALIGN_DOWN(x, a) ((x) & ~((a)-1))
#define virt_to_phys(x) (x)

static uint64_t ddr_addr_start[4] = {0};
static uint64_t ddr_addr_end[4] = {0};

#endif


#define SZ_512M                   0x20000000
#define SZ_256M                   0x10000000
#define SZ_128M                   0x8000000
#define SZ_32K                    0x400
#define SZ_512K                   0x8000
#define SZ_64K                    0x10000
#define SZ_2M                     0x200000
#define SZ_1M                     0x100000

#define HB_CRYPTO_MODE_AES_CBC     1
#define HB_CRYPTO_MODE_HASH_SHA256 2
#define RSA_SIGN_SIZE   256


uint64_t current_par_addr = 0;
uint64_t current_inst_addr = 0;
static uint64_t par_end_addr = 0;
static uint64_t inst_end_addr = 0;
uint64_t par_region_start_addr = 0;
uint64_t inst_region_start_addr = 0;
//In order to align with 64K addr, we need first reserved 64K
uint64_t total_inst_size = 0x10000;
static uint32_t map_flag = 0;

#define	DDR_FW_ADDRESS_SHIFT (13)

#define DEBUG_TEST_J6 1

void set_bpu_model_start_addr(uint64_t addr)
{
	(void)addr;
	//mmio_write_32(REG_SECURITY_CTRL_REG_BPU_MODEL_START_ADDR, (uint32_t)(addr >> 13));
	IMSG("%s %d:Not Support Now\n", __func__, __LINE__);
}

void set_bpu_model_end_addr(uint64_t addr)
{
	(void)addr;
	//mmio_write_32(REG_SECURITY_CTRL_REG_BPU_MODEL_END_ADDR, (uint32_t)(addr >> 12));
	IMSG("%s %d:Not Support Now\n", __func__, __LINE__);
}

void get_ddr_size_and_start(__unused uint64_t *start, __unused uint64_t *size, __unused uint32_t *bank_num)
{
	IMSG("%s %d:Not Support Now\n", __func__, __LINE__);
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief map paddr to bpu addr
 *
 * @param[in] litemmu_bpu_base: bpu base map to litemmu
 * @param[in] paddr: bpu instruction/parameter load adddr
 * @param[in] iova: the address that bpu map start
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __unused bpu_litemmu_map(uintptr_t litemmu_bpu_base, uintptr_t paddr, uintptr_t iova)
{
	(void)litemmu_bpu_base;
	(void)paddr;
	(void)iova;
	IMSG("%s %d:Not Support Now\n", __func__, __LINE__);
	return;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief update current_par_addr and current_inst_addr addr
 *
 * @param[in] certi: bpu cert struct info
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated current_par_addr, current_inst_addr
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_update_bpu_ddr_hdr(struct bpu_certi *certi)
{
	/*1.get bpu ddr and map to optee*/
	/*2.set bpu addr to bpu litemmu*/
	/*3.check if space is enough*/
	(void)certi;
	IMSG("%s %d:Not Support Now\n", __func__, __LINE__);
    return TEE_SUCCESS;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief check material number in efuse is consist with certi
 *
 * @param[in] certi: bpu cert struct info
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
static int32_t hb_match_bpu_efuse(struct bpu_certi_content *certi)
{
	uint32_t res = 0;
	uint32_t i = 0;
	uint32_t value = 0;

	/* check efuse */
	//chip:1, bank:28
	for (i = 0; i < sizeof(certi->efuse_info_check) / sizeof(certi->efuse_info_check[0]); i++) {
		if ((certi->efuse_info_check[i].efuse_bank_num != 0 ) &&
				(certi->efuse_info_check[i].efuse_bank_type == 1)) {
			res = efuse_bank_read(certi->efuse_info_check[i].efuse_bank_type,
					certi->efuse_info_check[i].efuse_bank_num, &value);
			value &= certi->efuse_info_check[i].efuse_mask;
#if DEBUG_TEST_J6
			IMSG("bank type is :%d\n", certi->efuse_info_check[i].efuse_bank_type);
			IMSG("bank_num is :%d\n", certi->efuse_info_check[i].efuse_bank_num);
			IMSG("efuse_value is :0x%x\n", certi->efuse_info_check[i].efuse_value);
			IMSG("efuse mask is :0x%x\n", certi->efuse_info_check[i].efuse_mask);
			IMSG("value is: 0x%x\n", value);
#endif

			if (value != certi->efuse_info_check[i].efuse_value)
				return LOAD_STA_EFUSE_NOT_MATCH;
		}
	}

	return res;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief Fill in auth_info ​​according to type
 *
 * @param[out] auth_info: auth info struct
 * @param[in] type: fill type
 * @param[in] certi: bpu certi info
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_update_bpu_auth_info(bpu_auth_info_t * auth_info, enum update_type type,
                                    uint64_t hbm_start_addr, struct bpu_certi *certi)
{
	if (type == BPU_AUTH_PUBKEY) {
		auth_info->algo_hash = HB_CRYPTO_MODE_HASH_SHA256;
		auth_info->pubkey = (uint8_t *)bpu_rsa_pubkey;
		auth_info->verify_src_addr = (uint8_t *)&certi->pk_id;//key in certi
		auth_info->verify_src_size = sizeof(certi->pk_id);
		auth_info->signature_addr = certi->pk_id_sign;
	} else if (type == BPU_AUTH_CERTI) {
		auth_info->algo_hash = HB_CRYPTO_MODE_HASH_SHA256;
		auth_info->pubkey = (uint8_t *)certi->pk_id.pub_key;
		auth_info->verify_src_addr = (uint8_t *)&certi->content;
		auth_info->verify_src_size = sizeof(certi->content);
		auth_info->signature_addr = (uint8_t *)(certi->certi_sign);

	} else if (type == BPU_AUTH_IMG) {
		auth_info->algo_hash = HB_CRYPTO_MODE_HASH_SHA256;
		IMSG("%s %d:hbm_hash_type %d\n", __func__, __LINE__, certi->content.hbm.hbm_hash_type);
		if (certi->content.hbm.hbm_hash_type) {
			/*hash all hbm*/
			IMSG("hash all hbm, size %d, start addr 0x%lx\n", certi->content.hbm.hbm_size, hbm_start_addr);
			auth_info->hbm_size = certi->content.hbm.hbm_size;
			auth_info->hbm_start_addr = (uint8_t *)hbm_start_addr;
		} else {
			/*hash part instruction*/
			IMSG("hash part instruction, size %d, start addr 0x%lx, offset %d\n", certi->content.hbm.hbm_inst_hash_size, hbm_start_addr, certi->content.hbm.inst_offset);
			auth_info->hbm_size = certi->content.hbm.hbm_inst_hash_size;
			auth_info->hbm_start_addr = (uint8_t *)hbm_start_addr + certi->content.hbm.inst_offset;
		}
	} else if (type == BPU_AUTH_DEC) {
		auth_info->algo_aes = HB_CRYPTO_MODE_AES_CBC;
		auth_info->aes_iv = (uint8_t *)bpu_aes_iv;
		auth_info->aes_key = (uint8_t *)bpu_aes_key;
		/*Todo:inst_load_addr should set to bpu load addr*/
		/*auth_info->inst_load_addr = current_inst_addr - certi->content.hbm.inst_size;*/
		auth_info->inst_load_addr = (uint64_t)hbm_start_addr + certi->content.hbm.inst_offset;
		auth_info->inst_load_size = certi->content.hbm.inst_size;
		auth_info->inst_enc_data_addr = (uint64_t)hbm_start_addr + certi->content.hbm.inst_offset;

		auth_info->hbm_inst_enc_size = certi->content.hbm.hbm_inst_enc_size;
		auth_info->hbm_enc_type = certi->content.hbm.hbm_enc_type;

		/*Todo:par_load_addr should set to bpu load addr*/
		/*auth_info->par_load_addr = current_par_addr - certi->content.hbm.par_size;*/
		auth_info->par_load_addr = (uint64_t)hbm_start_addr + certi->content.hbm.par_offset;
		auth_info->par_load_size = certi->content.hbm.par_size;
		auth_info->par_enc_data_addr = (uint64_t)hbm_start_addr + certi->content.hbm.par_offset;

#if DEBUG_TEST
		IMSG("auth_info->inst_load_addr:0x%llx\n", auth_info->inst_load_addr);
		IMSG("auth_info->par_load_addr:0x%llx\n", auth_info->par_load_addr);
		IMSG("auth_info->inst_enc_data_addr:0x%llx\n", auth_info->inst_enc_data_addr);
		IMSG("auth_info->par_enc_data_addr:0x%llx\n", auth_info->par_enc_data_addr);
		IMSG("func:%s, line:%d\n", __func__, __LINE__);
		IMSG("par_size *****:%d\n", certi->content.hbm.par_size);
		IMSG("inst_size *****:%d\n", certi->content.hbm.inst_size);
#endif
	}
}


/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief dec and verify hbm, and set firewall
 *
 * @param[in out] hbm_info: hbm info struct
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
int bpu_hbm_parse(struct hbm_info *hbm_info)
{
	bpu_auth_info_t auth_info = {0};
	struct bpu_certi *certi = NULL;
	uint64_t hbm_start_addr = 0;
	int32_t ret = 0;
	int32_t ret1;
	uintptr_t phys = 0;
	uint32_t buflen = hbm_info->file_size;
	uint8_t* buf;

	phys = hbm_info->hbm_start_addr;
	buf = core_mmu_add_mapping(MEM_AREA_RAM_SEC, phys, buflen);
	if(buf == NULL) {
		EMSG("%s %d:mapping failed!\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	certi = (struct bpu_certi *)((uint64_t)buf + hbm_info->file_size - SZ_64K);
	hbm_start_addr = (uint64_t)(buf);
#if DEBUG_TEST_J6
	IMSG("certi addr is 0x%p\n", certi);
	IMSG("custom pk id magic is 0x%lx\n", certi->pk_id.magic);
#endif

	hb_update_bpu_auth_info(&auth_info, BPU_AUTH_PUBKEY, hbm_start_addr, certi);//need remove the third parameters-->hbm_cnt.
	ret = hb_verify_bpu_sign(&auth_info);
	if (ret != 0) {
		EMSG("verify bpu image public key failed\n");
		ret = LOAD_STA_VERIFY_PUBKEY_FAILED;
		goto out;
	}

	hb_update_bpu_auth_info(&auth_info, BPU_AUTH_CERTI, hbm_start_addr, certi);
	if (hb_verify_bpu_sign(&auth_info) != 0) {
		EMSG("auth bpu model certificate failed\n");
		ret = LOAD_STA_VERIFY_CERTI_FAILED;
		goto out;
	}

	//compare customer_id, must match
	if (certi->pk_id.customer_id == certi->content.customer_id) {
		//Now only support 1.
		if (certi->pk_id.customer_id != 1) {
			ret = LOAD_STA_CUSTOMER_ID_NOT_MATCH;
			goto out;
		}
	} else {
		ret = LOAD_STA_CUSTOMER_ID_NOT_MATCH;
		goto out;
	}

	//Now only support 0, use key from efuse.
	//In the future support key in secure storage.
	if (certi->content.key_sel != 0) {
		ret = LOAD_STA_KEYSEL_NOT_MATCH;
		goto out;
	}

	//Now only support 1.
	if (certi->content.version != 1) {
		ret = LOAD_STA_VERSION_NOT_MATCH;
		goto out;
	}

	/*compare efuse information, if not match, update load_flag value to ret*/
	ret = hb_match_bpu_efuse(&certi->content);
	if (ret != 0) {
		EMSG("this chip is forbidden to load bpu model\n");
		goto out;
	}

	/*update auth_info with hb_update_bpu_auth_info function to verify hbm*/
	hb_update_bpu_auth_info(&auth_info, BPU_AUTH_IMG, hbm_start_addr, certi);

	if (hb_verify_bpu_hbm(&auth_info) != 0) {
		EMSG("verify bpu image failed\n");
		ret = LOAD_STA_VERIFY_HBM_FAILED;
		goto out;
	}

	if (hb_update_bpu_ddr_hdr(certi) != 0) {
		ret = LOAD_STA_NO_SPACE_FOR_HBM;
		EMSG("update bpu ddr hdr failed\n");
		goto out;
	}

	hb_update_bpu_auth_info(&auth_info, BPU_AUTH_DEC, hbm_start_addr, certi);

	if ((ret = hb_decrypt_bpu_img(&auth_info)) != 0) {
		EMSG("decrypt bpu img failed\n");
		goto out;
	}

	//set bpu firewall
	set_bpu_protect(auth_info.inst_load_size);

	//change normal firewall range
	//use the last ddr instance firewall
	ret = set_normal_firewall(inst_end_addr,
			virt_to_phys(current_inst_addr - auth_info.inst_load_size));
	if (ret) {
		EMSG("set normal firewall failed\n");
		goto out;
    }

	current_par_addr  -= certi->content.hbm.par_size;
	current_inst_addr -= certi->content.hbm.inst_size;

	//need transfer to phys addr
	//litemmu map addr + offset
	hbm_info->inst_addr = BPU_MAP_INST_LOAD_ADDR + (virt_to_phys(current_inst_addr) - inst_end_addr);
	hbm_info->par_addr  = BPU_MAP_PAR_LOAD_ADDR + (virt_to_phys(current_par_addr) - par_end_addr);
	hbm_info->inst_size = certi->content.hbm.inst_size;
	hbm_info->par_size  = certi->content.hbm.par_size;

#if DEBUG_TEST
	IMSG("par_size:%d\n", certi->content.hbm.par_size);
	IMSG("inst_size:%d\n", certi->content.hbm.inst_size);
	IMSG("\n");
	IMSG("current_par_addr :0x%llx\n", current_par_addr);
	IMSG("current_inst_addr :0x%llx\n", current_inst_addr);
	IMSG("virt_to_phys(current_par_addr) :0x%llx\n", virt_to_phys(current_par_addr));
	IMSG("virt_to_phys(current_inst_addr) :0x%llx\n", virt_to_phys(current_inst_addr));
#endif

	ret = LOAD_STA_SUCCUESS;
out:
	ret1 = core_mmu_remove_mapping(MEM_AREA_RAM_SEC, buf, buflen);
	if(ret1 != TEE_SUCCESS) {
		EMSG("remove mapping failed, buf %p, buflen 0x%x\n", buf, buflen);
	}
	return ret;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief clear hbm info
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_hbm_clear(void)
{
	uint32_t err = 0;

	//only map once, use map_flag to reuse map area.
	//don't need unmap here.
	current_par_addr = 0;
	current_inst_addr = 0;
	total_inst_size = SZ_64K;

	err = set_normal_firewall(inst_end_addr, inst_end_addr + SZ_256M);
	if (err) {
		EMSG("enable firewall fail when clear protect\n");
		//return LOAD_STA_ENABLE_FIREWALL_FAIL;
	}
	bpu_model_protect_disable();
}
