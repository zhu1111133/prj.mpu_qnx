
/**
 * @file hsm_key_manager.h
 *
 * @NO{S06E08C01U}
 * @ASIL{B}
 */ 

#ifndef __HSM_KEY_MANAGER_H_
#define __HSM_KEY_MANAGER_H_

#include <tee_api_defines.h>

/**
 * @def HB_KDF_HASH_CMD_LEN
 * kdf param cmd length
 */ 
#define HB_KDF_HASH_CMD_LEN     8
/**
 * @def HB_KDF_HASH_NAME_LEN
 * kdf param name length
 */ 
#define HB_KDF_HASH_NAME_LEN    16
/**
 * @def HB_KDF_MAX_PASSWD_LEN
 * kdf param passwd length
 */ 
#define HB_KDF_MAX_PASSWD_LEN   32
/**
 * @def HB_KDF_MAX_SALT_LEN
 * kdf param salt length
 */ 
#define HB_KDF_MAX_SALT_LEN     32
/**
 * @def HB_MAX_PATH_LEN
 * max key name length
 */ 
#define HB_MAX_PATH_LEN         128u

/**
 * @def HB_KEY_ENC_TYPE_DER
 * Key encode type
 */ 
#define HB_KEY_ENC_TYPE_DEF     0 /* Defualt:PEM */
#define HB_KEY_ENC_TYPE_DER     1
#define HB_KEY_ENC_TYPE_PEM     2
#define HB_KEY_ENC_TYPE_RAW     3
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef int64_t key_serial_t;

/**
 * @def hsm_key_usage_t
 * The key usage type
 */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint16_t hsm_key_usage_t;
#define HB_KEY_USAGE_GENERAL           ((hsm_key_usage_t)0) /**< use for keyimage update */
#define HB_KEY_USAGE_KIMAGE_UP         ((hsm_key_usage_t)1) /**< use for keyimage update */
#define HB_KEY_USAGE_SBL_SECBOOT       ((hsm_key_usage_t)2) /**< use for boot sbl */
#define HB_KEY_USAGE_BL31_SECBOOT      ((hsm_key_usage_t)3) /**< use for boot bl31 */
#define HB_KEY_USAGE_OPTEE_SECBOOT     ((hsm_key_usage_t)4) /**< use for boot optee */
#define HB_KEY_USAGE_UBOOT_SECBOOT     ((hsm_key_usage_t)6) /**< use for boot uboot */
#define HB_KEY_USAGE_LOAD_BPU          ((hsm_key_usage_t)7) /**< use for load bpu model */
#define HB_KEY_USAGE_LOAD_TA           ((hsm_key_usage_t)8) /**< NA Reserved for future */
#define HB_KEY_USAGE_IMPORT_KEY        ((hsm_key_usage_t)9) /**< use for import key */

/**
 * @def hsm_key_flag_t
 * The key rights type
 */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint16_t hsm_key_flag_t;
#define HB_KF_FUNC_ENCRYPT             ((hsm_key_flag_t)1 << 0) /**< The key use for encrypt */
#define HB_KF_FUNC_DECRYPT             ((hsm_key_flag_t)1 << 1) /**< The key use for decrypt */
#define HB_KF_FUNC_SIGN                ((hsm_key_flag_t)1 << 2) /**< The key use for sign */
#define HB_KF_FUNC_VERIFY              ((hsm_key_flag_t)1 << 3) /**< The key use for verify */
#define HB_KF_FUNC_EXCHANGE            ((hsm_key_flag_t)1 << 4) /**< The key use for exchange */
#define HB_KF_FUNC_DERIVE              ((hsm_key_flag_t)1 << 5) /**< The key use for derive */
#define HB_KF_FUNC_AUTHORIZATION       ((hsm_key_flag_t)1 << 6) /**< The key use for authorization */
#define HB_KF_ACCESS_WRITE_PROT        ((hsm_key_flag_t)1 << 7) /**< The key slot can be written */
#define HB_KF_ACCESS_DEBUG_PROT        ((hsm_key_flag_t)1 << 8) /**< NA Reserved for future */
#define HB_KF_ACCESS_EXPORTABLE        ((hsm_key_flag_t)1 << 9) /**< The key slot can be readed */
#define HB_KF_FUNC_MAC                 ((hsm_key_flag_t)1 << 10) /**< The key use for mac */

/**
* @def HB_KF_USAGE_MASK
* The Key Usage flags mask
*/
#define HB_KF_USAGE_MASK   \
       (HB_KF_FUNC_ENCRYPT | HB_KF_FUNC_DECRYPT | HB_KF_FUNC_SIGN | HB_KF_FUNC_VERIFY | \
        HB_KF_FUNC_EXCHANGE | HB_KF_FUNC_DERIVE | HB_KF_FUNC_AUTHORIZATION | HB_KF_ACCESS_WRITE_PROT |\
		HB_KF_ACCESS_DEBUG_PROT | HB_KF_ACCESS_EXPORTABLE | HB_KF_FUNC_MAC)

/**
* @def Hsm_KeyFlagType
* The Key Access flags mask
*/
#define HB_KF_ACCESS_MASK  (HB_KF_ACCESS_WRITE_PROT | HB_KF_ACCESS_DEBUG_PROT | HB_KF_ACCESS_EXPORTABLE)

/* KEY PORT FLAGS */
#define HB_KF_PORT_KEYINFO            ((Hsm_KfPortType)1 << 13) /**< KeyInfo Must be in container;import data of encrypt export */
#define HB_KF_PORT_PUBKEY             ((Hsm_KfPortType)1 << 14) /**< KeyInfo Must be in container;export */

#define HB_KDF_ALGO_PBKDF2HMAC          (6)  /**< This key derivation algorithm */
#define HB_KDF_ALGO_ANS_X963            (8)
#define HB_KDF_ALGO_PBKDF2_FDE          (0xA00000EE)
#define HB_KDF_FDE_KEY_LEN              (32u)

//#define HOST_ADDR                       uint64_t

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct hb_key_perm
 * @brief Describe key rights
 * @NO{S06E08C01}
 */
typedef struct {
	uint16_t key_flags; /**< HB_KF_FUNC_ENCRYPT */
	uint16_t key_usage; /**< HB_KEY_USAGE_SBL_SECBOOT */	
	uint32_t reserved;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_perm;

/**
 * @struct hb_key_gen_req
 * @brief Describe key generate
 * @NO{S06E08C01}
 */
typedef struct
{
	uint32_t         key_type; /**< key type; example:HB_KM_KEY_TYPE_AES */
	uint32_t         key_bit_len; /**< key length in bit */
	uint32_t         key_curve; /* ecc curve */
	char             key_name[HB_MAX_PATH_LEN]; /**< key name */
	hb_key_perm      key_perm; /**< key rigths */
	uint32_t         key_format; /* HB_KEY_ENC_TYPE_DEF default pem */
	uint32_t	 masterkeyid;
	uint8_t*	 id_addr;
	uint32_t	 id_len;
	uint32_t         reserved[2]; /**< reserve for future */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_gen_req;

/**
 * @struct hb_key_revoke_req
 * @brief Describe key delete
 * @NO{S06E08C01}
 */
typedef struct
{
    key_serial_t  key_id; /**< delete the key */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_revoke_req;

/**
 * @struct hb_key_import_req
 * @brief Describe import key material
 * @NO{S06E08C01}
 */
typedef struct
{
	uint32_t         key_type; /**< key type; example:HB_KM_KEY_TYPE_AES */
	uint32_t         key_bit_len; /**< key length in bit */
	uint32_t         key_curve; /* ecc curve */
	char             key_name[HB_MAX_PATH_LEN];	/**< key name;allow to be "\0" */
	hb_key_perm      key_perm; /**< key rigths */
	uint32_t         key_format; /* HB_KEY_ENC_TYPE_DEF default pem */
	uint8_t*         key_data_addr;    /**< INPUT: Pointer to key values.
										* - key_data_addr:align 4 bytes
										*   - The symmetric key (e.g AES, HMAC):(align 4 bytes)
										*   - RSA public (big-endian):n(align 4 bytes)|e(align 4 bytes)
										* 	- RSA private(big-endian):n(align 4 bytes)|e(align 4 bytes)|p(align 4 bytes)|q(align 4 bytes)|dp(align 4 bytes)|dq(align 4 bytes)|qinv(align 4 bytes)
										*   - ECC public: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes)
										*	- ECC private: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes) | priv(align 4 bytes)
										*   - EDDSA public:public(align 4 bytes) .
										*   - EDDSA private:public(align 4 bytes) | private(align 4 bytes) .
										*/
    uint32_t         key_data_len; /**< length of import data */
    uint8_t*         key_digest_addr;  /**< NA:addr of key digest */
    uint32_t         key_digest_len;  /**< NA:length of key digest */
	uint32_t         key_import_flag; /**< NA:flags of key import */
	uint8_t		key_workspace;
    uint8_t         reserved[3];
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_import_req;

/**
 * @struct hb_key_export_req
 * @brief Describe import key material
 * @NO{S06E08C01}
 */
typedef struct
{
 	key_serial_t	 key_id;
	uint32_t 		 key_type; /**<out key type */
	uint32_t 		 key_bit_len; /**<out key length in bit */
	uint32_t   		 key_curve; /**<out ecc curve type */
	uint32_t         key_format; /* HB_KEY_ENC_TYPE_DEF default pem */

    uint8_t*         key_data_addr;  /**< INPUT: Pointer to key values.	
										* - key_data_addr:align 4 bytes
										*   - Hsm_KeyInfoType
										*   - The symmetric key (e.g AES, HMAC):(align 4 bytes)
										*   - RSA public (big-endian):n(align 4 bytes)|e(align 4 bytes)
										* 	- RSA private(big-endian):n(align 4 bytes)|e(align 4 bytes)|p(align 4 bytes)|q(align 4 bytes)|dp(align 4 bytes)|dq(align 4 bytes)|qinv(align 4 bytes)
										*   - ECC public: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes)
										*	- ECC private: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes) | priv(align 4 bytes)
										*   - EDDSA public:public(align 4 bytes) .
										*   - EDDSA private:public(align 4 bytes) | private(align 4 bytes) .
										*/
    uint32_t         key_data_len; /**< length of export data */
	uint32_t         key_export_flag; /**< NA */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_export_req;

/**
 * @struct hb_key_update_req
 * @brief Describe import key material
 * @NO{S06E08C01}
 */
typedef struct
{
	key_serial_t     key_id; /**< update the key */
	uint32_t         key_type;  /**< NA */
	uint32_t         key_bit_len;  /**< NA */
	uint32_t         key_curve;	/* NA;ecc curve */
	uint32_t         key_format; /* HB_KEY_ENC_TYPE_DEF default pem */	
    uint8_t*         key_data_addr;  /**< src addr of key material for updating */
    uint32_t         key_data_len; /**< length of updating data */
    uint32_t         reserved; /**< reserve for future*/
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_update_req;

/**
 * @struct hb_key_search_req
 * @brief Describe search a key by key name
 * @NO{S06E08C01}
 */
typedef struct
{
	key_serial_t     key_id_target; /**< the result of search */
	char             key_name[HB_MAX_PATH_LEN]; /**< search the key name */
    uint32_t         reserved;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_search_req;

/**
 * @struct hb_key_derive_req
 * @brief Describe derive fde key
 * @NO{S06E08C01}
 */
typedef struct
{
	uint8_t   passwd[HB_KDF_MAX_PASSWD_LEN];  /**< passwd */
	uint8_t   salt[HB_KDF_MAX_SALT_LEN];  /**< salt value */
	uint8_t   fde_data[HB_KDF_FDE_KEY_LEN];  /**< salt value */
	uint32_t  interation;  /**< interation:default:2 */
	uint32_t  key_len; /* default:HB_KDF_FDE_KEY_LEN 32bytes*/
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_pbkdf2_fde_scheme;

typedef struct
{
    key_serial_t      	 src_key_id;   /**< The source key slot id used for the operation (shared secret) */
    uint32_t             hash_algo;   /**< INPUT: The hash algorithm for HMAC. */
	uint16_t             dst_key_type; 
	uint16_t	         dst_key_bytes;   /**< Output:<= 64bytes:sym slot size*/
	uint32_t	         dst_key_id;      /**< Output */
    uint32_t             iterations; /**< INPUT: The number of Iterations to be performed. */
    uint32_t             salt_length; /**< INPUT: Length of the salt. It must be < 8192 bytes. */
    uint8_t              *salt_addr;   /**< INPUT: A salt; 16 bytes or longer (randomly generated) */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_pbkdf2_scheme;
/**
 * @struct hsm_kdf_common_params
 * @brief Describe the srvice use to deriving a cryptographic key .
 * @NO{S06E11C01}
 */
typedef struct
{
    key_serial_t         src_key_id;    /**< The source key slot id used for the operation (shared secret) */
	uint32_t			 hash_algo;    /**< INPUT: The hash algorithm for HMAC. */
	uint16_t             dst_key_type[2];
	uint16_t             dst_key_bytes[2];
	uint32_t             dst_key_id[2];
    uint32_t             info_length;  /**< @brief INPUT: Length of the pInfo. It must be <= 256 bytes. */
    uint8_t              *info_addr;    /**< @brief INPUT: The Info. */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_kdf_common_params;

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef hb_kdf_common_params hb_ansx963_scheme;
/**
 * @struct Hsm_DeriveKeyReqType
 * @brief Describe the srvice used to derives one or more secret keys from a secret value.
 * The key material can be derived only in #HSM_KEY_TYPE_SHARED_SECRET slots (specified as srcKeyID),
 * which can not be exported outside HSM. 
 * @NO{S06E11C01}
 */
typedef struct
{
    //key_serial_t         target_key_id;;   /**< Input params for deriving a key;(The key material length to be derived must be >= 16 bytes and <= slot size)*/
 	uint32_t             kdf_type;   /**< Input key derivation algorithm:HB_KDF_ALGO_PBKDF2HMAC*/
 	//uint32_t             reserved;
    union
    {
        hb_pbkdf2_scheme   pbkdf_scheme; /**< Input dkf scheme */
		hb_pbkdf2_fde_scheme fde_schme;
		hb_ansx963_scheme  x963_scheme; /**< Input dkf scheme */
    } Sch;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_derive_req;

/* NA :reserve for future*/
typedef struct
{
	key_serial_t     key_id;
	hb_key_perm      key_perm;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_perm_req;

/**
 * @struct hb_key_info_req
 * @brief Describe the srvice used to get a key info.
 * @NO{S06E11C01}
 */
typedef struct
{
	key_serial_t key_id; /**< key id from hsm */
	uint32_t key_type; /**< key type */
	uint32_t key_bit_len; /**< key length in bit */
	uint32_t key_curve;
	uint32_t reserved;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_info_req;

/**
 * @struct hb_key_desc
 * @brief Describe key manager
 * @NO{S06E08C01}
 */
typedef struct {
	uint32_t magic; /**< magic naumber. HB_KM_HEAD_MAGIC. */
	uint32_t version; /**< NA */
	union 
	{
		hb_key_gen_req                 gen_req;    /**< generate a key request. */
		hb_key_revoke_req              revoke_req; /**< revoke a key request. */
		hb_key_import_req       	   import_req; /**< import a key request. */
		hb_key_export_req        	   export_req; /**< export a key request. */
		hb_key_update_req        	   update_req; /**< update a key request. */
		hb_key_search_req        	   search_req; /**< search a key request. */	 
		hb_key_derive_req       	   derive_req; /**< derive a key request. */
		hb_key_info_req                info_req;   /**< get key properties. */
	} srv;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_key_desc;

#endif /* __HSM_KEY_MANAGER_H_ */
