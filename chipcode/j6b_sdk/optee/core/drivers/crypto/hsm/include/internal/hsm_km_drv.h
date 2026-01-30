/**
 * @file hsm_km_drv.h
 *
 * @NO{S06E08C01}
 * @ASIL{B}
 */

#ifndef _HSM_KM_DRV_H_
#define _HSM_KM_DRV_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include "hsm_key_manager.h"
#include "hsm_km_format.h"
#include <kernel/tee_common_otp.h>
#include "hsm_km_interface.h"
/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/**
 * @NO{S06E08C01}
 * @def HB_KM_HEAD_MAGIC
 * Magic of key manager request information
 */ 
#define HB_KM_HEAD_MAGIC	0x6b646174u
#define HSM_ROOT_KEK_ITERS   (3)
#define HSM_ROOT_KEK_SIZE    (32)  /**< Bytes */
#define HSM_RPMB_KEK_ITERS   (6)
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/**
 * @struct hsm_km_param
 * @brief Describe key manager params of km driver
 * @NO{S06E08C01}
 */
struct hsm_km_param {
	uint32_t part_id; /**< partition id or vm id */
	uint32_t key_type; /**< key type in hsm */
	uint32_t key_curve;
	uint32_t key_bit_len;
	union {
		uint64_t session; /**< km ta session id */
		struct hobot_km_ctx * session_ptr;
	};
	uint8_t key_workspace;
	uint8_t reserved[3];
	uint32_t key_id_target[2];  /**< key id return from hsm */
	hb_key_perm perm; /**< key rights */	
	struct hsm_key_obj *key_obj;
	hb_key_desc *pdesc; /**< description of key managerring */
	uint8_t *data_addr;
	uint32_t AddrIdb;
	uint32_t data_len;
};

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
extern uint8_t *ta_pub_key_n;
extern size_t ta_pub_key_n_size;
extern uint32_t ta_pub_key_e;

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
#if 0
uint32_t hsm_km_init(void);

uint32_t hsm_km_deinit(void);
#endif
uint32_t hsm_km_key_add(struct hsm_km_param *param);

uint32_t hsm_km_key_export(struct hsm_km_param *param);

uint32_t hsm_km_key_export_enc(struct hsm_km_param *param, int64_t kek_id, uint8_t *tag);

uint32_t hsm_km_key_import(struct hsm_km_param *param);

uint32_t hsm_km_key_import_enc(struct hsm_km_param *param,
				uint8_t hsm_key_type,
				uint8_t hsm_key_curve,
				Hsm_KfPortType key_port_flag,
				int64_t kek_id, uint8_t *tag);

uint32_t hsm_km_key_revoke(struct hsm_km_param *param);

uint32_t hsm_km_key_update(struct hsm_km_param *param);

uint32_t hsm_km_key_derive(struct hsm_km_param *param);

uint32_t hsm_km_kek_derive(struct hsm_km_param *param, uint8_t *kekaddr, int32_t enlock);

uint32_t hsm_km_key_info_get(struct hsm_km_param *param);

uint32_t hsm_km_key_id_get(Hsm_KeyFlagType key_flag, Hsm_KeyUsageType key_usage,struct hsm_km_param *param);

TEE_Result hsm_km_curve_tee2hsm(uint8_t *hsm_key_curve, uint32_t tee_key_curve, uint32_t tee_key_type);

TEE_Result hsm_km_key2curve(uint32_t *key_curve, uint32_t key_type, uint32_t key_size_bit);

TEE_Result hsm_km_key_tee2hsm(uint8_t *hsm_key_type, uint32_t tee_key_type);

TEE_Result hsm_km_key_hsm2tee(uint32_t *tee_key_type, uint8_t hsm_key_type);

#if 0
uint32_t hsm_km_key_update_raw(struct hsm_km_param *param, uint8_t hsm_key_type, uint8_t hsm_key_curve);
#endif

TEE_Result hsm_km_get_unique_key(struct tee_hw_unique_key *hwkey);
TEE_Result hsm_km_get_ta_enc_key(uint8_t *key_data, uint32_t key_data_len);
TEE_Result hsm_km_get_ta_verify_key(uint8_t *key_data, uint32_t key_data_len, uint32_t *key_bit_len);
TEE_Result tee_get_ta_verify_key(void);

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/

#endif  // _HSM_KM_DRV_H_
