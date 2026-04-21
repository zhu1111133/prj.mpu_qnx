/*
 * Copyright (c) 2019-2020, Horizon AI Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _HB_HBM_PARSER__
#define _HB_HBM_PARSER__

#include <stdint.h>
#include <string.h>

#define HB_CRYPTO_MODE_AES_CBC     1
#define HB_CRYPTO_MODE_HASH_SHA256 2

#define HOBOT_PHY_PTE_SHIFT       (28U)
#define HOBOT_SRC_CFG_MASK        (0x0fU)
#define HOBOT_PHY_PTE_MASK        (0xff0000000U)
#define HOBOT_CFG_REG_TYPE1       (4U)
#define HOBOT_REG_BIT_WIDTH       (0x8U)
#define HOBOT_LITEMMU_BPU0_BASE    (0x46010028U)
#define HOBOT_LITEMMU_BPU1_BASE    (0x46810028U)
#define HOBOT_REG_BIT_MASK        (0xFFU)
#define HOBOT_MAX_DDR_ADDR        DDR_MMAP_BASE + DDR_MMAP_SIZE

#define SECURE_CTRL_INTERLEAVE_SCHEME_MASK (0x3)
#define SECURE_CTRL_INTERLEAVE_SCHEME_OFF  (0x3) // 0x0:64B 0x1:512B 0x2:256B 0x3:off

/*
 * Why mmap here?
 * kernel only can map 0x26* to 6*, in bl31 we can use easy method to map 0x26* to 0x8*.
 */

/*
 * Why mmap this range?
 *   1.Reserved 0x26*,0x27*(NonECC）or 0x22*,0x23*(ECC) for bpu inst and par.
 *     the range of carveout2/carveout1 is 0x14*-0x16* /0xc*-0x13*, which may be conflict with 0x26*
 *     or 0x12* /0x13* mmap.
 *   2.0xA* is global cma, bpu also use this range.
 *     In order to avoid the conflict and keep the carveout1/carveout2/cma continuous,
 *     use 0x8* and 0x9* to mmap.
 */
#define BPU_MAP_INST_LOAD_ADDR    (0x90000000U)
#define BPU_MAP_PAR_LOAD_ADDR     (0x80000000U)

/*
 * BPU image parse result
 */
typedef struct bpu_load_info {
	uint64_t        inst_load_addr;
	uint32_t        inst_load_size;
	uint64_t        inst_enc_data_addr;
	uint64_t        par_load_addr;
	uint32_t        par_load_size;
	uint64_t        par_enc_data_addr;
	uint32_t        algo_aes;
	uint32_t        algo_hash;
	uint8_t         *aes_key;
	uint8_t         *aes_iv;
	uint8_t         *pubkey;
	uint8_t         *signature_addr;
	uint8_t         *hbm_start_addr;
	uint32_t        hbm_size;
	uint8_t         *verify_src_addr;
	uint32_t        verify_src_size;
	uint32_t        hbm_inst_enc_size;
	uint32_t        hbm_enc_type;
	uint32_t        hbm_inst_hash_size;
	uint32_t        hbm_hash_type;
} bpu_auth_info_t;

enum load_status {
	LOAD_STA_UNKOWN = 0,              /* UNKNOWN */
	LOAD_STA_SUCCUESS,                /* load success*/
	LOAD_STA_VERIFY_PUBKEY_FAILED,    /* load failed because of wrong pubkey */
	LOAD_STA_VERIFY_CERTI_FAILED,     /* load failed because of wrong certi */
	LOAD_STA_VERIFY_HBM_FAILED,       /* load failed because of wrong hash*/
	LOAD_STA_EFUSE_NOT_MATCH,         /* load failed because of efuse not match */
	LOAD_STA_UNIQUE_ID_NOT_MATCH,     /* load failed because of unique id not match*/
	LOAD_STA_CUSTOMER_ID_NOT_MATCH,   /* customer id not match*/
	LOAD_STA_NO_SPACE_FOR_HBM,        /* not enough memory */
	LOAD_STA_VERSION_NOT_MATCH,       /* version not match */
	LOAD_STA_KEYSEL_NOT_MATCH,        /* keysel not match */
	LOAD_STA_DECRYPT_FAIL,            /* decrypt fail*/
	LOAD_STA_ENABLE_FIREWALL_FAIL,    /* fail to enable firewall */
	LOAD_STA_CLEAR_FIREWALL_FAIL,     /* fail to clear firewall */
};

enum update_type {
	BPU_AUTH_PUBKEY, //verify pubkey
	BPU_AUTH_CERTI,  //verify certi
	BPU_AUTH_IMG,    //verify hbm file
	BPU_AUTH_DEC     //decrypt
};


/**************************************************************************************
 * @efuse_bank_num:    the efuse bank num that may be used
 * @efuse_bank_type:   the efuse bank type: 0-> normal bank, 1->secure bank
 * @efuse_mask:        the bits of efuse bank that may be used
 * @efuse_value:       the expected efuse value
 *************************************************************************************/
typedef struct efuse_info {
	uint32_t        efuse_bank_num;
	uint32_t        efuse_bank_type;
	uint32_t        efuse_mask;
	uint32_t        efuse_value;
} efuse_info_t;


/**************************************************************************************
 * @inst_offset:       the instruction offset in hbm
 * @inst_size:         the instruction size in hbm
 * @par_offset:        the parameter offset in hbm
 * @par_size:          the parameter size in hbm
 * @hbm_size:          the hbm size before sign, used to verify sign.
 * @hbm_sign_size:     the hbm size after sign, used to find next hbm.
 * @hbm_inst_enc_size: the encrypted instruction size.
 * @hbm_enc_type:      encrypted type->0:encrypt only part instruction, 1:all hbm.
 * @hbm_inst_hash_size:the hash size of instruction.
 * @hbm_hash_type:     hbm hash tpye->0:only hash part instruction, 1: all hbm.
 *************************************************************************************/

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


/**************************************************************************************
 * @model_hash:        all hbm hash value
 * @model_hash_part:   part hbm hash value
 * @efuse_info_check:  the check of efuse info that related to bpu model
 * @unique_id:         reserved for future to grant authorization for product lines
 * @unique_id_mask:    used with unique_id to check chip version
 * @hbm:               information about hbm
 * @plaintext:         a segment of plain text, reserved.
 * @ciphertext:        a segment of cipher text, reserved.
 * @version:           version, now only supported 1.
 * @customer_id:       customer id, our id is 1, now only support 1.
 * @key_sel:           key select value, use which aes key
 * @reserved:          reserverd bytes for the content of certificate(total 512 bytes)
 *************************************************************************************/
typedef struct bpu_certi_content {
	uint8_t model_hash[32];
	uint8_t model_hash_part[32];
	struct efuse_info efuse_info_check[4];
	uint32_t unique_id[4];
	uint32_t unique_id_mask[4];
	struct hbm_info_img hbm;
	uint8_t plaintext[64];
	uint8_t ciphertext[64];
	uint32_t version;
	uint32_t customer_id;
	uint32_t key_sel;
	uint8_t reserved[172];
} bpu_certi_content_t;

/**************************************************************************************
 * @pub_key:           second level public key, DER format
 * @magic:             reserved decrypt flag.
 * @customer_id:       customer id,need to compare with the customer id in bpu certi content
 * @reserved:          reserverd bytes for the content of certificate(total 512 bytes)
 *************************************************************************************/
struct customer_pk_id {
	uint8_t pub_key[296];
	uint64_t magic;
	uint32_t customer_id;
	uint8_t reserved[204];
};

/**************************************************************************************
 * @pk_id:             struct of second level public key,magic and customer id.
 * @pk_id_sign:        the sign of second level public key and id.
 * @content:           bpu certi content
 * @certi_sign:        the sign of bpu certi content
 *************************************************************************************/
struct bpu_certi {
	struct customer_pk_id pk_id;
	uint8_t pk_id_sign[256];
	struct bpu_certi_content content;
	uint8_t certi_sign[256];
};

/*hbm info that get from kernel*/
/**************************************************************************************
 * @model_hash:        the value is related hbm_hash_type
 * @hbm_start_addr:    the start phys address of hbm that kernel give.
 * @inst_addr:         the start address of instruction that after decrypt.
 * @inst_size:         the size of instructions after decrypt.
 * @par_addr:          the start address of parameter that after decrypt
 * @par_size:          the size of instructions after decrypt.
 * @file_size:         the size of hbm that used to mmu_memory_map in bl31.
 * @status:            the verify and decrypt status in bl31.
 *************************************************************************************/
typedef struct hbm_info {
	uint8_t model_hash[32];
	uint64_t hbm_start_addr;
	uint64_t inst_addr;
	uint32_t inst_size;
	uint64_t par_addr;
	uint32_t par_size;
	uint32_t file_size;
	uint32_t status;
} hbm_info_t;


int bpu_hbm_parse(struct hbm_info *hbm_info);
void bpu_hbm_clear(void);
void get_ddr_size_and_start(uint64_t *start, uint64_t *size, uint32_t *bank_num);

#define EKEYREJECTED	129

#define DEBUG_TEST 0

#endif /* __TEE_LITEMMU_TA_H__ */
