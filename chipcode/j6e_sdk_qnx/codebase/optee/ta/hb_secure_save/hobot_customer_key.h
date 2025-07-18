#ifndef __HOBOT_CUSTOMER_KEY_H__
#define __HOBOT_CUSTOMER_KEY_H__

#include <tee_api_types.h>
#include <stdint.h>

#include "hb_km_core.h"

typedef uint32_t gid_t;
typedef uint32_t uid_t;

/**
 * @struct custom_key
 * @brief Defined custom key
 * @NO{S21E05C03}
 */
typedef struct custom_key {
	int8_t		is_inited;	/**< if this is inited */
	int64_t		keyid;		/**< the key id */
} custom_key;

/**
 * @struct key_header_t
 * @brief Define raw key header
 * @NO{S21E05C03}
 */
struct key_header_t {
	uint32_t magic;		/**< magic number */
	uint32_t keytype;	/**< key type */
	uint32_t keysize;	/**< key size */
	uint32_t keycurve;	/**< key size */
	uint32_t keydata_len;	/**< key data length */
	uint8_t  keydata[0];	/**< key data first char */
};

/*
 * @struct hb_user_id
 * @brief Record the information about user
 * @NO{S21E05C02}
 */
typedef struct {
	uid_t uid;	/**< user id of user */
	gid_t gid;	/**< group id of user */
} hb_user_id;

/*
 * @struct hb_key_meta_data
 * @brief Record key information
 * @NO{S21E05C02}
 */
typedef struct {
	uint32_t	version;	/**< key version */
	/* 暂未使用 */
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t	index;		/**< key index */
	hb_user_id	usergroup;	/**< user and group information */

	/*
	用于判断key的来源：
	key_src=0表示客户原生的key(非在设备上新生成).
	key_src=1表示客户新生成的key(在设备上新生成).
	接口未使用
	*/
	uint32_t	key_src;	/**< key source if is create in the device
					* range:[0,1]; default:0
					*/
	/*
	import接口关注，其他不管
	bit0=1:导出时使用cloud_pub_key加密
	bit0=0:导出时不使用cloud_pub_key加密.
	举例：只有Reset_AES_key 置1；
	*/
	uint32_t	export_type;	/**< key export type
					* range:[0,1]; default:0
					*/
	/* 密钥存储的类型：
	bit0=1:key被设备kek加密过, 适用于tee新生成的私钥.
	bit0=0:key未被设备kek加密过;适用于tee新生成的公钥.
	bit1=1:key被一级密钥(rsa)加密过，适用于二级密钥(aes). 使用security_pri_key(rsa2048私钥)解密.
	bit1=0:key未被一级密钥加密过，适用于tee新生成公私钥和客户原生且非二级密钥.
	bit2=1:key被二级密钥(aes)加密过,适用于客户原生密钥.使用二级kek AesKey解密.
	bit2=0:key未被二级密钥加密过，适用于tee新生公私钥.
	bit3=1:使用客户公钥servicePub验证签名.
	bit3=0:不使用客户公钥servicePub验证签名.
	bit4=1:使用客户根公钥root_pub_key验证签名.
	bit4=0:不使用客户根公钥root_pub_key验证签名.


	举例：
	1 从RPMB读出后，注入二级公钥明文servicePub及签名servicePubSign进入tee : key_st_type=0x10=0b10000，需要使用根公钥验证明文签名.
	2 从RPMB读出后，注入二级kek密文encryptedAesKey及二级kek明文签名aesKeySign进入tee :key_st_type= 0xa = 0b1010，需要使用security_pri_key(rsa2048私钥)解密，使用客户公钥验证明文签名.
	3 从RPMB读出后，注入CMAC_AES_Key:key_st_type=0xc=0b1100，需要tee使用二级 KEK解密，使用客户公钥验证明文签名.
	4 从RPMB读出后，注入IOT密钥：key_st_type=0xc=0b1100，需要tee使用二级 KEK解密，使用客户公钥验证明文签名.
	5 从RPMB读出后，注入TEE新生密钥Encrypt_AES_Key：key_st_type==0x1=0b0001，需要tee使用J5 KEK解密
	6 从RPMB读出后，注入TEE新生密钥Reset_AES_Key：key_st_type==0x1=0b0001,需要tee使用J5 KEK解密
	*/
	uint32_t	key_st_type;	/**< key store type, need to decrypt by which key
					* range:[0,31]; default:0
					*/

	/* 密钥类型:见hb_key_type  */
	uint32_t	key_type;	/**< key type */

	union {
		struct {
			uint32_t	data_type;	/**< Data type of the key, data_type=1: data is sensitive data, data_type=0: data is key
							 * range:[0,1]; default: 0
							 */

			uint32_t	keyid;		/**< this key or data decrypt need keyid
							 * range:[0,); default: 0
							 */

			/* 选择的加解密类型，参考 hb_persist_cipher_type */
			uint32_t	cipher;		/**< data encrypt used cipher
							 * range:[0,8]; default: 0
							 */

			/* 选择的hash类型 参考 hb_persist_hash_type */
			uint32_t	hash;		/**< data degist used hash
							 * range:[1,2]; default: 1
							 */
		};
		uint32_t reserved[4];	/* reserved[0] 0表示密钥存储，1表示文件存储 文件存储时，reserved[1] keyid reserved[2] 文件cipher类型 reserved[3] 文件digest类型 */
	};

	/*
	存储方式
	0: rpmb存储
	1: REE FS存储
	*/
	uint8_t		store_mode;	/**< store mode, RPMB or REE FS
					 * range:[0,1]; default: 0
					 */
	uint8_t		key_workspace;
	uint8_t		reservedchar[2];/**< reserved bits */
	uint32_t	reserved2[3];	/**< reserved bits */

	/* 密钥keysize大小，单位bit,如rsa2048：keysize=2048 */
	uint32_t	keysize;	/**< key size
					 * range:[0:); default: 4096
					 */

	/* 元数据长度 */
	uint32_t	keydata_len;	/**< data length in payload
					 * range:[0,); default: 0
					 */

	/* 摘要数据长度：如果没有摘要数据则为0 */
	uint64_t	digest_len;	/**< digest length
					 * range:[0,); default: 0
					 */

	/* 密钥内容+摘要数据内容：rpmb上数据形如: --hb_key_meta_data | keydata | digest； 传二进制数据；
	非对称密钥格式：真正实现时决定ned 、pem or DER？*/
	unsigned char payload[0];	/**< data head */
} hb_key_meta_data;

#if 0
TEE_Result hobot_customer_get_security_pri_key(uint8_t** rsa_key_data, uint32_t *keydata_len,
						uint32_t *key_type, uint32_t *key_len);
#endif

TEE_Result hobot_customer_get_root_pub_key(uint8_t** rsa_pub_key, uint32_t *keydata_len,
					uint32_t *key_type, uint32_t *key_len);

TEE_Result hobot_customer_get_cloud_pub_key(uint8_t** rsa_pub_key, uint32_t *keydata_len,
						uint32_t *key_type, uint32_t *key_len);
#endif /* __HOBOT_CUSTOMER_KEY_H__ */