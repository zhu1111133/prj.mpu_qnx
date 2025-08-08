/**
 * @file hb_key_mananger.c
 *
 * @NO{S21E05C03}
 * @ASIL{B}
 */
#include "hb_km_format.h"

#include "mbedtls/pk.h"
#include "mbedtls/asn1.h"
#include "mbedtls/asn1write.h"
#include "mbedtls/oid.h"
#include "mbedtls/platform_util.h"
#include "mbedtls/error.h"
#include "mbedtls/pk_internal.h"

#include <string.h>

#if defined(MBEDTLS_ECP_C)
#include "mbedtls/ecp.h"
#include "mbedtls/bignum.h"
#endif
#if defined(MBEDTLS_ECDSA_C)
#include "mbedtls/ecdsa.h"
#endif
#if defined(MBEDTLS_PEM_PARSE_C)
#include "mbedtls/pem.h"
#endif
#if defined(MBEDTLS_PKCS5_C)
#include "mbedtls/pkcs5.h"
#endif
#if defined(MBEDTLS_PKCS12_C)
#include "mbedtls/pkcs12.h"
#endif

#define PK_VALIDATE_RET( cond )    \
    MBEDTLS_INTERNAL_VALIDATE_RET( cond, MBEDTLS_ERR_PK_BAD_INPUT_DATA )

// extern char *strstr(const char *big, const char *little);

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief translate optee key curve to hsm key curve
 *
 * @param[in] key_type: key type in tee
 * @param[in] key_size_bit: key size in bit
 * @param[out] key_curve: ecc curve in hsm
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_km_key2curve(int32_t *key_curve, uint32_t key_type, uint32_t key_size_bit )
{
	TEE_Result res = TEE_SUCCESS;

	if (key_curve == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	switch (key_type) {
		case TEE_TYPE_ECDSA_KEYPAIR:
		case TEE_TYPE_ECDSA_PUBLIC_KEY:
			switch (key_size_bit) {
				case 192u:
					*key_curve = TEE_ECC_CURVE_NIST_P192;
					break;
				case 224u:
					*key_curve = TEE_ECC_CURVE_NIST_P224;
					break;
				case 256u:
					*key_curve = TEE_ECC_CURVE_NIST_P256;
					break;
				case 384u:
					*key_curve = TEE_ECC_CURVE_NIST_P384;
					break;
				case 521u:
					*key_curve = TEE_ECC_CURVE_NIST_P521;
					break;
				default:
					res = TEE_ERROR_NOT_SUPPORTED;
			}
			break;
		case TEE_TYPE_SM2_PKE_KEYPAIR:
		case TEE_TYPE_SM2_DSA_KEYPAIR:
		case TEE_TYPE_SM2_KEP_KEYPAIR:
		case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
		case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
			*key_curve = TEE_ECC_CURVE_SM2;
			break;
		case TEE_TYPE_ED25519_KEYPAIR:
		case TEE_TYPE_X25519_KEYPAIR:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_ED25519_PUBLIC_KEY:
			*key_curve = TEE_ECC_CURVE_25519;
			break;
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_X448_KEYPAIR:
		case TEE_TYPE_X448_PUBLIC_KEY:
		case TEE_TYPE_ED448_PUBLIC_KEY:
			*key_curve = TEE_ECC_CURVE_448;
			break;
		default:
			res = TEE_SUCCESS;
			break;
	}

	return res;
}

static TEE_Result hb_km_get_rsakey_size(uint32_t key_size_bit, uint16_t *sizeb_n, uint16_t *sizeb_e, uint16_t *sizeb_elm)
{
	uint32_t RetVal = 0;

    switch(key_size_bit) {
		case 4096:
			*sizeb_e   = HSM_RSA_PUB_E_SIZEW_MAX<<2;
			*sizeb_elm = 256;
			*sizeb_n = *sizeb_elm*2u;
            break;
		case 3072:
			*sizeb_e   = HSM_RSA_PUB_E_SIZEW_MAX<<2;
			*sizeb_elm = 192;
			*sizeb_n = *sizeb_elm*2u;
            break;
		case 2048:
			*sizeb_e   = HSM_RSA_PUB_E_SIZEW_MAX<<2;
			*sizeb_elm = 128;
			*sizeb_n = *sizeb_elm*2u;
            break;

        default:
			RetVal = TEE_ERROR_BAD_PARAMETERS;
    }

	return RetVal;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
static TEE_Result hb_km_get_ecckey_size(uint32_t key_type, int32_t curve_type, uint16_t *sizeb_pub, uint16_t *sizeb_pri,
				 uint16_t *datasizeb_pub, uint16_t *datasizeb_pri)
{
	uint32_t RetVal = 0;

	switch(key_type) {
		case TEE_TYPE_ED25519_PUBLIC_KEY:
		case TEE_TYPE_ED25519_KEYPAIR:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_KEYPAIR:
			*sizeb_pub = HSM_ED25519_PUB_KEY_SIZEW<<2;
			*sizeb_pri = HSM_ED25519_PRIV_KEY_SIZEW<<2;
			*datasizeb_pub = HSM_ED25519_PUB_KEY_SIZEW<<2;
			*datasizeb_pri = HSM_ED25519_PRIV_KEY_SIZEW<<2;
			break;
		case TEE_TYPE_X448_KEYPAIR:
		case TEE_TYPE_X448_PUBLIC_KEY:
			*sizeb_pub = X448_PUBLIC_KEY_WORD_LEN<<2;
			*sizeb_pri = X448_PRIVATE_KEY_WORD_LEN<<2;
			*datasizeb_pub = X448_PUBLIC_KEY_WORD_LEN<<2;
			*datasizeb_pri = X448_PRIVATE_KEY_WORD_LEN<<2;
			break;
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_ED448_PUBLIC_KEY:
			*sizeb_pub = ED448_PUBLIC_KEY_WORD_LEN<<2;
			*sizeb_pri = ED448_PRIVATE_KEY_WORD_LEN<<2;
			*datasizeb_pub = ED448_PUBLIC_KEY_BYTE_LEN;
			*datasizeb_pri = ED448_PRIVATE_KEY_BYTE_LEN;
			break;
		case TEE_TYPE_SM2_DSA_KEYPAIR:
		case TEE_TYPE_SM2_PKE_KEYPAIR:
		case TEE_TYPE_SM2_KEP_KEYPAIR:
		case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
		case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
			if(curve_type == TEE_ECC_CURVE_SM2) {
				*sizeb_pub = HSM_SM2_PUB_SIZEW<<2;
				*sizeb_pri = HSM_SM2_PRI_SIZEW<<2;
				*datasizeb_pub = HSM_SM2_PUB_SIZEB;
				*datasizeb_pri = HSM_SM2_PRI_SIZEW<<2;
			} else {
          			RetVal = TEE_ERROR_BAD_PARAMETERS;
			}
			break;
        	case TEE_TYPE_SM9_PKE_PUBLIC_KEY:
		case TEE_TYPE_SM9_PKE_KEYPAIR:
			*sizeb_pub = HSM_SM9_PUB_MENC_SIZEW<<2;
			*sizeb_pri = HSM_SM9_PRI_MENC_SIZEW<<2;
			*datasizeb_pub = HSM_SM9_PUB_MENC_SIZEW<<2;
			*datasizeb_pri = HSM_SM9_PRI_MENC_SIZEW<<2;
            	break;
        	case TEE_TYPE_SM9_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM9_DSA_KEYPAIR:
			*sizeb_pub = HSM_SM9_PUB_MSIGN_SIZEW<<2;
			*sizeb_pri = HSM_SM9_PRI_MSIGN_SIZEW<<2;
			*datasizeb_pub = HSM_SM9_PUB_MENC_SIZEW<<2;
			*datasizeb_pri = HSM_SM9_PRI_MENC_SIZEW<<2;
            	break;
        	case TEE_TYPE_SM9_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM9_KEP_KEYPAIR:
			*sizeb_pub = HSM_SM9_PUB_MEXC_SIZEW<<2;
			*sizeb_pri = HSM_SM9_PRI_MEXC_SIZEW<<2;
			*datasizeb_pub = HSM_SM9_PUB_MENC_SIZEW<<2;
			*datasizeb_pri = HSM_SM9_PRI_MENC_SIZEW<<2;
            	break;
        	case TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM9_TEM_KEP_KEYPAIR:
			*sizeb_pub = HSM_SM9_PUB_TEXC_SIZEW<<2;
			*sizeb_pri = HSM_SM9_PRI_TEXC_SIZEW<<2;
			*datasizeb_pub = HSM_SM9_PUB_MENC_SIZEW<<2;
			*datasizeb_pri = HSM_SM9_PRI_MENC_SIZEW<<2;
		break;
		case TEE_TYPE_ECDSA_KEYPAIR:
		case TEE_TYPE_ECDSA_PUBLIC_KEY:
			if(curve_type == TEE_ECC_CURVE_NIST_P256) {
				*sizeb_pri = HSM_P256_SIZEW<<2;
				*sizeb_pub = (HSM_P256_SIZEW<<3);
				*datasizeb_pub = HSM_P256_SIZEW<<3;
				*datasizeb_pri = (HSM_P256_SIZEW<<2);
			} else if(curve_type == TEE_ECC_CURVE_NIST_P384) {
				*sizeb_pri = HSM_P384_SIZEW<<2;
				*sizeb_pub = HSM_P384_SIZEW<<3;
				*datasizeb_pub = HSM_P384_SIZEW<<3;
				*datasizeb_pri = HSM_P384_SIZEW<<2;
			} else if(curve_type == TEE_ECC_CURVE_NIST_P521) {
				*sizeb_pri = HSM_P521_SIZEW<<2;
				*sizeb_pub = HSM_P521_SIZEW<<3;
				*datasizeb_pri = (HSM_P521_BIT >> 3) + 1u;
				*datasizeb_pub = ((HSM_P521_BIT >> 3) + 1u) << 1;
			} else {
				RetVal = TEE_ERROR_BAD_PARAMETERS;
			}
			break;

		default:
			RetVal = TEE_ERROR_BAD_PARAMETERS;
	}
	return RetVal;
}

static TEE_Result hb_km_format_bin2pem(mbedtls_pk_context *pk, uint8_t *out_buf, uint32_t *out_len, int32_t key_format, uint32_t is_pub)
{
	// uint32_t   size_pem;
	int32_t    mbedtls_ret = 0;
	TEE_Result res = TEE_SUCCESS;

	if(out_buf == NULL || out_len == NULL || pk == NULL) {
		EMSG("%s:input param error!\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if(is_pub) {
		if(key_format == HB_KEY_ENC_TYPE_PEM) {
			mbedtls_ret = mbedtls_pk_write_pubkey_pem(pk, out_buf, *out_len);
		} else if(key_format == HB_KEY_ENC_TYPE_DER) {
			mbedtls_ret = mbedtls_pk_write_pubkey_der(pk, out_buf, *out_len);
		} else {
			res = TEE_ERROR_BAD_FORMAT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
	} else {
		if(key_format == HB_KEY_ENC_TYPE_PEM) {
			mbedtls_ret = mbedtls_pk_write_key_pem(pk, out_buf, *out_len);
		} else if(key_format == HB_KEY_ENC_TYPE_DER) {
			mbedtls_ret = mbedtls_pk_write_key_der(pk, out_buf, *out_len);
		} else {
			res = TEE_ERROR_BAD_FORMAT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
	}

	if (mbedtls_ret) {
		EMSG("mbedtls_ret %x", -mbedtls_ret);
		if (mbedtls_ret == MBEDTLS_ERR_BASE64_BUFFER_TOO_SMALL)
			res = TEE_ERROR_SHORT_BUFFER;
		else if (mbedtls_ret == MBEDTLS_ERR_ASN1_BUF_TOO_SMALL ||
			mbedtls_ret == MBEDTLS_ERR_PEM_ALLOC_FAILED)
			res = TEE_ERROR_OUT_OF_MEMORY;
		else if (mbedtls_ret == MBEDTLS_ERR_PEM_BAD_INPUT_DATA)
			res = TEE_ERROR_BAD_PARAMETERS;
		else
			res = TEE_ERROR_GENERIC;
	} else {
		*out_len = (uint32_t)strlen((char *)out_buf);
	}

out:
	return res;
}

static int pk_write_ecx_key( unsigned char **p, unsigned char *start,
                               const mbedtls_mpi *X, uint32_t keydata_len )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;
    unsigned char buf[MBEDTLS_ECP_MAX_PT_LEN];

    len = keydata_len;

    if( ( ret = mbedtls_mpi_write_binary_le( X, buf, len ) ) != 0 )
    {
        return( ret );
    }

    if( *p < start || *p - start < (int32_t)len )
        return( MBEDTLS_ERR_ASN1_BUF_TOO_SMALL );

//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    *p -= len;
    memcpy( *p, buf, len );

    return( (int) len );
}

static int pk_write_ec_param( unsigned char **p, unsigned char *start,
                              mbedtls_ecp_keypair *ec )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    int len = 0;
    const char *oid;
    size_t oid_len;

    if( ( ret = mbedtls_oid_get_oid_by_ec_grp( ec->grp.id, &oid, &oid_len ) ) != 0 )
        return( ret );

    MBEDTLS_ASN1_CHK_ADD( len, mbedtls_asn1_write_oid( p, start, oid, oid_len ) );

    return( (int) len );
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int write_ecx_key(mbedtls_pk_context *key, uint32_t is_pub, int *len, unsigned char *buf, unsigned char *c, uint32_t keydata_len)
{
	int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
	mbedtls_ecp_keypair *ec = mbedtls_pk_ec( *key );
        int key_len = 0, par_len = 0;

        if (is_pub) {
		MBEDTLS_ASN1_CHK_ADD( key_len, pk_write_ecx_key( &c, buf, &ec->Q.X, keydata_len ) );
		*--c = 0;
    		key_len += 1;
		MBEDTLS_ASN1_CHK_ADD( key_len, mbedtls_asn1_write_len( &c, buf, (size_t)key_len ) );
		MBEDTLS_ASN1_CHK_ADD( key_len, mbedtls_asn1_write_tag( &c, buf, MBEDTLS_ASN1_BIT_STRING ) );
	}
	else {
		MBEDTLS_ASN1_CHK_ADD( key_len, pk_write_ecx_key( &c, buf, &ec->d, keydata_len ) );
		MBEDTLS_ASN1_CHK_ADD( key_len, mbedtls_asn1_write_len( &c, buf, (size_t)key_len ) );
		MBEDTLS_ASN1_CHK_ADD( key_len, mbedtls_asn1_write_tag( &c, buf, MBEDTLS_ASN1_OCTET_STRING ) );
		MBEDTLS_ASN1_CHK_ADD( key_len, mbedtls_asn1_write_len( &c, buf, (size_t)key_len ) );
		MBEDTLS_ASN1_CHK_ADD( key_len, mbedtls_asn1_write_tag( &c, buf, MBEDTLS_ASN1_OCTET_STRING ) );
	}
	*len += key_len;

	MBEDTLS_ASN1_CHK_ADD( par_len, pk_write_ec_param( &c, buf, ec ) );
	MBEDTLS_ASN1_CHK_ADD( par_len, mbedtls_asn1_write_len( &c, buf, (size_t)par_len ) );
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	MBEDTLS_ASN1_CHK_ADD( par_len, mbedtls_asn1_write_tag( &c, buf, MBEDTLS_ASN1_CONSTRUCTED |
                                                    MBEDTLS_ASN1_SEQUENCE ) );
	*len += par_len;
	if (is_pub == 0u) {
		MBEDTLS_ASN1_CHK_ADD( *len, mbedtls_asn1_write_int( &c, buf, 0 ) );
	}

	MBEDTLS_ASN1_CHK_ADD( *len, mbedtls_asn1_write_len( &c, buf, (size_t)*len ) );
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	MBEDTLS_ASN1_CHK_ADD( *len, mbedtls_asn1_write_tag( &c, buf, MBEDTLS_ASN1_CONSTRUCTED |
                                                    MBEDTLS_ASN1_SEQUENCE ) );
	return 0;
}

static int mbedtls_pk_write_ecx_key_der( mbedtls_pk_context *key, unsigned char *buf, size_t size, uint32_t is_pub, uint32_t keydata_len )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    unsigned char *c;
    int len = 0;

    PK_VALIDATE_RET( key != NULL );
    if( size == 0u )
        return( MBEDTLS_ERR_ASN1_BUF_TOO_SMALL );
    PK_VALIDATE_RET( buf != NULL );

//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    c = buf + size;

    if( mbedtls_pk_get_type( key ) == MBEDTLS_PK_ECKEY )
    {
        ret = write_ecx_key(key, is_pub, &len, buf, c, keydata_len);
	if (ret != 0) {
		return ret;
	}
    }
    else
        return( MBEDTLS_ERR_PK_FEATURE_UNAVAILABLE );

    return( (int) len );
}

#define PEM_BEGIN_PUBLIC_KEY    "-----BEGIN PUBLIC KEY-----\n"
#define PEM_END_PUBLIC_KEY      "-----END PUBLIC KEY-----\n"
#define PEM_BEGIN_PRIVATE_KEY    "-----BEGIN PRIVATE KEY-----\n"
#define PEM_END_PRIVATE_KEY      "-----END PRIVATE KEY-----\n"
#define PUB_DER_MAX_BYTES   ( 30 + 2 * MBEDTLS_ECP_MAX_BYTES )

static int mbedtls_pk_write_ecx_key_pem( mbedtls_pk_context *key, unsigned char *buf, size_t size, uint32_t is_pub, uint32_t key_len )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    unsigned char output_buf[PUB_DER_MAX_BYTES];
    size_t olen = 0;

    PK_VALIDATE_RET( key != NULL );
    PK_VALIDATE_RET( buf != NULL || size == 0 );

    if( ( ret = mbedtls_pk_write_ecx_key_der( key, output_buf,
                                     sizeof(output_buf), is_pub, key_len ) ) < 0 )
    {
        return( ret );
    }

	if (is_pub)
		ret = mbedtls_pem_write_buffer( PEM_BEGIN_PUBLIC_KEY, PEM_END_PUBLIC_KEY,
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
                                  output_buf + sizeof(output_buf) - ret,
                                   (size_t)ret, buf, size, &olen );
	else
		ret = mbedtls_pem_write_buffer( PEM_BEGIN_PRIVATE_KEY, PEM_END_PRIVATE_KEY,
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
                                  output_buf + sizeof(output_buf) - ret,
                                  (size_t)ret, buf, size, &olen);
    return ret;
}

static TEE_Result hb_km_ecx_format_bin2pem(mbedtls_pk_context *pk, uint8_t *out_buf, uint32_t *out_len, int32_t key_format, uint32_t is_pub, uint32_t key_len)
{
	// uint32_t   size_pem;
	int32_t    mbedtls_ret = 0;
	TEE_Result res = TEE_SUCCESS;

	if(out_buf == NULL || out_len == NULL || pk == NULL) {
		EMSG("%s:input param error!\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if(key_format == HB_KEY_ENC_TYPE_PEM) {
		mbedtls_ret = mbedtls_pk_write_ecx_key_pem(pk, out_buf, *out_len, is_pub, key_len);
	} else if(key_format == HB_KEY_ENC_TYPE_DER) {
		mbedtls_ret = mbedtls_pk_write_ecx_key_der(pk, out_buf, *out_len, is_pub, key_len);
	} else {
		res = TEE_ERROR_BAD_FORMAT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	if (mbedtls_ret) {
		EMSG("mbedtls_ret %x", -mbedtls_ret);
		if (mbedtls_ret == MBEDTLS_ERR_BASE64_BUFFER_TOO_SMALL)
			res = TEE_ERROR_SHORT_BUFFER;
		else if (mbedtls_ret == MBEDTLS_ERR_ASN1_BUF_TOO_SMALL ||
			mbedtls_ret == MBEDTLS_ERR_PEM_ALLOC_FAILED)
			res = TEE_ERROR_OUT_OF_MEMORY;
		else if (mbedtls_ret == MBEDTLS_ERR_PEM_BAD_INPUT_DATA)
			res = TEE_ERROR_BAD_PARAMETERS;
		else
			res = TEE_ERROR_GENERIC;
	} else {
		*out_len = (uint32_t)strlen((char *)out_buf);
	}

out:
	return res;
}

static TEE_Result trans_input_check(uint8_t *out_buf, uint32_t *out_len,
				hb_key_export_req *export_req, uint8_t *in_buf,
				uint32_t in_len)
{
	if(out_buf == NULL || out_len == NULL || export_req == NULL) {
		EMSG("%s:%d input param error!\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if(in_buf == NULL || in_len == 0u) {
		EMSG("%s:%d input param error!\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return TEE_SUCCESS;
}

/*convert rsa_keypair to pem, ispri decides convert to private or public*/
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hb_km_rsa_bin2pem(hb_key_export_req *export_req, uint8_t *in_buf, uint32_t in_len, uint8_t *out_buf, uint32_t *out_len, uint32_t is_pub)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t    mbedtls_ret = 0;
	uint32_t   i = 0;
	uint16_t   sizeb_n = 0;
	uint16_t   sizeb_e = 0;
	uint16_t   sizeb_elem = 0;
	uint32_t   key_bit_len;
	int32_t   key_format;
	uint8_t    *key_attr_buf = NULL;
	uint32_t   key_attr_buf_size[HSM_RSA_CRT_ELM_NUM] = {0};
	// uint8_t mid;
	mbedtls_pk_context pk;
	mbedtls_rsa_context *rsa = NULL;
	mbedtls_mpi attrs[HSM_RSA_CRT_ELM_NUM] = {0};
	const mbedtls_pk_info_t *pk_info = NULL;

	res = trans_input_check(out_buf, out_len, export_req, in_buf, in_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d trans_input_check failed\n", __func__, __LINE__);
		return res;
	}

	key_bit_len = export_req->key_bit_len;
	key_format = (int32_t)export_req->key_format;

	res = hb_km_get_rsakey_size(key_bit_len, &sizeb_n, &sizeb_e, &sizeb_elem);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_get_rsakey_size fail\n",__func__);
		return res;
	}
	if(((in_len < ((uint32_t)sizeb_n + sizeb_e + 5u*sizeb_elem)) && is_pub == 0u) ||
	   (in_len < ((uint32_t)sizeb_n + sizeb_e) && is_pub == 1u)) {
		EMSG("%s:input param error in_len %d sizeb_n + sizeb_e + 5*sizeb_elem %d!\n", __func__, in_len, sizeb_n + sizeb_e + 5u * sizeb_elem);
		EMSG("key_bit_len:%d sizeb_n %d sizeb_e %d sizeb_elem %d", key_bit_len, sizeb_n, sizeb_e, sizeb_elem);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	key_attr_buf = in_buf;

	key_attr_buf_size[HSM_RSA_CRT_ELM_N] = sizeb_n;
	key_attr_buf_size[HSM_RSA_CRT_ELM_E] = sizeb_e;

	if(is_pub){
		key_attr_buf_size[HSM_RSA_CRT_ELM_D] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_P] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_Q] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_DP] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_DQ] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_QP] = 0;
	} else {
		key_attr_buf_size[HSM_RSA_CRT_ELM_D] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_P] = sizeb_elem;
		key_attr_buf_size[HSM_RSA_CRT_ELM_Q] = sizeb_elem;
		key_attr_buf_size[HSM_RSA_CRT_ELM_DP] = sizeb_elem;
		key_attr_buf_size[HSM_RSA_CRT_ELM_DQ] = sizeb_elem;
		key_attr_buf_size[HSM_RSA_CRT_ELM_QP] = sizeb_elem;
	}

	mbedtls_pk_init(&pk);

	pk_info = mbedtls_pk_info_from_type(MBEDTLS_PK_RSA);
	if ((mbedtls_ret = (uint32_t)mbedtls_pk_setup(&pk, pk_info)) != 0u) {
		EMSG("mbedtls_pk_setup returned %d\n",mbedtls_ret);
		res = TEE_ERROR_GENERIC;
		mbedtls_pk_free(&pk);
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rsa = pk.pk_ctx;
	mbedtls_rsa_init(rsa, MBEDTLS_RSA_PKCS_V15, 0);

	for (i = 0; i < HSM_RSA_CRT_ELM_NUM; i++) {

		if(key_attr_buf_size[i] == 0u){
			continue;
		}
		/* provide sane value */
		mbedtls_mpi_init(&attrs[i]);

		/* convert to mbedtls mpi structure from binary data */
		if ((mbedtls_ret = (uint32_t)mbedtls_mpi_read_binary_le(&attrs[i],
							key_attr_buf,
							key_attr_buf_size[i])) != 0u) {
			EMSG("mbedtls_mpi_read_binary returned %d\n\n",mbedtls_ret);
			res = TEE_ERROR_BAD_FORMAT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		key_attr_buf += key_attr_buf_size[i];
	}

	mbedtls_ret = (uint32_t)mbedtls_mpi_copy(&rsa->N, &attrs[HSM_RSA_CRT_ELM_N]);
	mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&rsa->E, &attrs[HSM_RSA_CRT_ELM_E]);
	rsa->len = mbedtls_mpi_size( &rsa->N );

	if(is_pub == 0u) {
		mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&rsa->P, &attrs[HSM_RSA_CRT_ELM_P]);
		mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&rsa->Q, &attrs[HSM_RSA_CRT_ELM_Q]);
		mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&rsa->DP, &attrs[HSM_RSA_CRT_ELM_DP]);
		mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&rsa->DQ, &attrs[HSM_RSA_CRT_ELM_DQ]);
		mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&rsa->QP, &attrs[HSM_RSA_CRT_ELM_QP]);
		mbedtls_ret |= (uint32_t)mbedtls_rsa_complete(rsa);
	}

	if (mbedtls_ret != 0u) {
		EMSG("%s:key bignum copy Error, res 0x%x\n", __func__, mbedtls_ret);
		res = TEE_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	rsa->len = mbedtls_mpi_size(&rsa->N);

	res = hb_km_format_bin2pem(&pk, out_buf, out_len, key_format, is_pub);

out:
	for (i = 0; i < HSM_RSA_CRT_ELM_NUM; i++) {
		mbedtls_mpi_free(&attrs[i]);
	}
	mbedtls_pk_free(&pk);
	return res;
}

//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
static TEE_Result hb_km_ecc_before_bin2pem(uint8_t *out_buf, uint32_t *out_len,
				hb_key_export_req *export_req, uint8_t *in_buf,
				uint32_t in_len, uint32_t *key_type, int32_t *curve_type,
				uint16_t *sizeb_pub, uint16_t *sizeb_pri,
				uint16_t *datasizeb_pub, uint16_t *datasizeb_pri,
				uint32_t is_pub)
{
	TEE_Result res = TEE_SUCCESS;
	res = trans_input_check(out_buf, out_len, export_req, in_buf, in_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d trans_input_check failed\n", __func__, __LINE__);
		return res;
	}
	*key_type = export_req->key_type;

	res = hb_km_key2curve(curve_type, *key_type, export_req->key_bit_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_key2curve fail\n",__func__);
		return res;
	}
	res = hb_km_get_ecckey_size(*key_type, *curve_type, sizeb_pub, sizeb_pri,
				    datasizeb_pub, datasizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_get_ecckey_size fail\n",__func__);
		return res;
	}
	if((in_len < ((uint32_t)*sizeb_pub + *sizeb_pri) && is_pub == 0u) ||
	   (in_len < *sizeb_pub && is_pub == 1u)) {
		EMSG("%s:input param error!\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return res;
}

static void sm2_key_attr_buf_skip(uint32_t key_type, uint8_t **key_attr_buf, uint32_t *key_attr_buf_size)
{
	if (key_type == TEE_TYPE_SM2_DSA_KEYPAIR ||
	    key_type == TEE_TYPE_SM2_PKE_KEYPAIR ||
	    key_type == TEE_TYPE_SM2_KEP_KEYPAIR ||
	    key_type == TEE_TYPE_SM2_PKE_PUBLIC_KEY ||
	    key_type == TEE_TYPE_SM2_DSA_PUBLIC_KEY ||
	    key_type == TEE_TYPE_SM2_KEP_PUBLIC_KEY) {
		(*key_attr_buf)++;
		key_attr_buf_size[HSM_ECC_ELM_Y]--;
	}
}

static TEE_Result ecc_get_grpid(int32_t curve_type, mbedtls_ecp_group_id *grp_id)
{
	switch (curve_type) {
		case TEE_ECC_CURVE_SM2:
			*grp_id = MBEDTLS_ECP_DP_SM2;
			break;
		case TEE_ECC_CURVE_NIST_P192:
			*grp_id = MBEDTLS_ECP_DP_SECP192R1;
			break;
		case TEE_ECC_CURVE_NIST_P224:
			*grp_id = MBEDTLS_ECP_DP_SECP224R1;
			break;
		case TEE_ECC_CURVE_NIST_P256:
			*grp_id = MBEDTLS_ECP_DP_SECP256R1;
			break;
		case TEE_ECC_CURVE_NIST_P384:
			*grp_id = MBEDTLS_ECP_DP_SECP384R1;
			break;
		case TEE_ECC_CURVE_NIST_P521:
			*grp_id = MBEDTLS_ECP_DP_SECP521R1;
			break;
		default:
			return TEE_ERROR_NOT_SUPPORTED;
	}
	return TEE_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hb_km_ecc_bin2pem(hb_key_export_req *export_req, uint8_t *in_buf, uint32_t in_len, uint8_t *out_buf, uint32_t *out_len, uint32_t is_pub)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t    mbedtls_ret = 0;
	uint32_t   i = 0;
	uint16_t   sizeb_pub = 0;
	uint16_t   sizeb_pri = 0;
	uint16_t   datasizeb_pub = 0;
	uint16_t   datasizeb_pri = 0;
	uint32_t   key_type;
	int32_t   curve_type;
	int32_t   key_format;
	uint8_t    *key_attr_buf = NULL;
	uint32_t   key_attr_buf_size[HSM_ECC_ELM_NUM-1] = {0};
	uint32_t   key_attr_data_size[HSM_ECC_ELM_NUM-1] = {0};
	mbedtls_pk_context pk;
	mbedtls_ecdsa_context *ecc = NULL;
	mbedtls_mpi attrs[HSM_ECC_ELM_NUM-1] = {0};
	const mbedtls_pk_info_t *pk_info = NULL;
	mbedtls_ecp_group_id grp_id;

	res = hb_km_ecc_before_bin2pem(out_buf, out_len, export_req, in_buf, in_len,
					&key_type, &curve_type, &sizeb_pub, &sizeb_pri,
					&datasizeb_pub, &datasizeb_pri, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d hb_km_ecc_before_bin2pem failed ret = %d\n", __func__, __LINE__, res);
		return res;
	}

	key_format = (int32_t)export_req->key_format;

	key_attr_buf = in_buf;

	key_attr_buf_size[HSM_ECC_ELM_X] = (uint32_t)datasizeb_pub>>1;
	key_attr_data_size[HSM_ECC_ELM_X] = (uint32_t)datasizeb_pub>>1;

	key_attr_buf_size[HSM_ECC_ELM_Y] = (uint32_t)sizeb_pub - ((uint32_t)datasizeb_pub>>1);
	key_attr_data_size[HSM_ECC_ELM_Y] = (uint32_t)datasizeb_pub>>1;

	if(is_pub){
		key_attr_buf_size[HSM_ECC_ELM_D] = 0;
		key_attr_data_size[HSM_ECC_ELM_D] = 0;
	} else {
		key_attr_buf_size[HSM_ECC_ELM_D] = sizeb_pri;
		key_attr_data_size[HSM_ECC_ELM_D] = datasizeb_pri;
	}

	mbedtls_pk_init(&pk);

	pk_info = mbedtls_pk_info_from_type(MBEDTLS_PK_ECKEY);
	if ((mbedtls_ret = (uint32_t)mbedtls_pk_setup(&pk, pk_info)) != 0u) {
		EMSG("mbedtls_pk_setup returned %d\n",mbedtls_ret);
		res = TEE_ERROR_GENERIC;
		mbedtls_pk_free(&pk);
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ecc = pk.pk_ctx;
	mbedtls_ecdsa_init(ecc);

	sm2_key_attr_buf_skip(key_type, &key_attr_buf, key_attr_buf_size);
	for (i = 0; i < (HSM_ECC_ELM_NUM - 1u); i++) {

		if(key_attr_buf_size[i] == 0u){
			continue;
		}
		/* provide sane value */
		mbedtls_mpi_init(&attrs[i]);

		/* convert to mbedtls mpi structure from binary data */
		if ((mbedtls_ret = (uint32_t)mbedtls_mpi_read_binary(&attrs[i],
							key_attr_buf,
							key_attr_data_size[i])) != 0u) {
			EMSG("mbedtls_mpi_read_binary returned %d\n\n",mbedtls_ret);
			res = TEE_ERROR_BAD_FORMAT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		key_attr_buf += key_attr_buf_size[i];
	}

	res = ecc_get_grpid(curve_type, &grp_id);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d get unsupport grpid res= %x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	mbedtls_ret = (uint32_t)mbedtls_ecp_group_load(&ecc->grp, grp_id);
	if (mbedtls_ret != 0u) {
		EMSG("%s %d:mbedtls_ecp_group_load failed, res %d\n", __func__, __LINE__, mbedtls_ret);
		res = TEE_ERROR_NOT_SUPPORTED;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	mbedtls_ret = (uint32_t)mbedtls_mpi_copy(&ecc->Q.X, &attrs[HSM_ECC_ELM_X]);
	mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&ecc->Q.Y, &attrs[HSM_ECC_ELM_Y]);
	mbedtls_ret |= (uint32_t)mbedtls_mpi_lset( &ecc->Q.Z, 1 );
	if(is_pub == 0u) {
		mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&ecc->d, &attrs[HSM_ECC_ELM_D]);
	}

	if (mbedtls_ret != 0u) {
		EMSG("%s:key bignum copy Error, res 0x%x\n", __func__, mbedtls_ret);
		res = TEE_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	res = hb_km_format_bin2pem(&pk, out_buf, out_len, key_format, is_pub);

out:
	for (i = 0; i < HSM_ECC_ELM_NUM - 1u; i++) {
		mbedtls_mpi_free(&attrs[i]);
	}
	mbedtls_pk_free(&pk);
	return res;
}

static TEE_Result ecx_get_grpid(uint32_t key_type, mbedtls_ecp_group_id *grp_id)
{
	TEE_Result res = TEE_SUCCESS;
	if(key_type == TEE_TYPE_X25519_KEYPAIR || key_type == TEE_TYPE_X25519_PUBLIC_KEY){
		*grp_id = MBEDTLS_ECP_DP_CURVE25519;
	} else if(key_type == TEE_TYPE_ED25519_KEYPAIR || key_type == TEE_TYPE_ED25519_PUBLIC_KEY){
		*grp_id = MBEDTLS_ECP_DP_ED25519;
	} else if(key_type == TEE_TYPE_X448_KEYPAIR || key_type == TEE_TYPE_X448_PUBLIC_KEY){
		*grp_id = MBEDTLS_ECP_DP_CURVE448;
	} else if(key_type == TEE_TYPE_ED448_KEYPAIR || key_type == TEE_TYPE_ED448_PUBLIC_KEY){
		*grp_id = MBEDTLS_ECP_DP_ED448;
	} else {
		res = TEE_ERROR_NOT_SUPPORTED;
	}
	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hb_km_ecx_bin2pem(hb_key_export_req *export_req, uint8_t *in_buf, uint32_t in_len, uint8_t *out_buf, uint32_t *out_len, uint32_t is_pub)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t    mbedtls_ret = 0;
	uint32_t   i = 0;
	uint16_t   sizeb_pub = 0;
	uint16_t   sizeb_pri = 0;
	uint16_t   datasizeb_pub = 0;
	uint16_t   datasizeb_pri = 0;
	uint32_t   key_type;
	int32_t   curve_type;
	int32_t   key_format;
	uint8_t    *key_attr_buf = NULL;
	uint32_t   key_attr_buf_size[HSM_ECC_ELM_NUM-1] = {0};
	uint32_t   key_attr_data_size[HSM_ECC_ELM_NUM-1] = {0};
	mbedtls_pk_context pk;
	mbedtls_ecdsa_context *ecc = NULL;
	mbedtls_mpi attrs[HSM_ECC_ELM_NUM-1] = {0};
	const mbedtls_pk_info_t *pk_info = NULL;
	mbedtls_ecp_group_id grp_id;

	res = hb_km_ecc_before_bin2pem(out_buf, out_len, export_req, in_buf, in_len,
					&key_type, &curve_type, &sizeb_pub, &sizeb_pri,
					&datasizeb_pub, &datasizeb_pri, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d hb_km_ecc_before_bin2pem failed ret = %d\n", __func__, __LINE__, res);
		return res;
	}

	key_format = (int32_t)export_req->key_format;

	key_attr_buf = in_buf;

	if(is_pub){
		key_attr_buf_size[HSM_ECC_ELM_D] = 0;
		key_attr_data_size[HSM_ECC_ELM_D] = 0;
		key_attr_buf_size[HSM_ECC_ELM_X] = sizeb_pub;
		key_attr_data_size[HSM_ECC_ELM_X] = datasizeb_pub;

		key_attr_buf_size[HSM_ECC_ELM_Y] = 0;
		key_attr_data_size[HSM_ECC_ELM_Y] = 0;
	} else {
		key_attr_buf_size[HSM_ECC_ELM_D] = sizeb_pri;
		key_attr_data_size[HSM_ECC_ELM_D] = datasizeb_pri;

		key_attr_buf_size[HSM_ECC_ELM_X] = sizeb_pub;
		key_attr_data_size[HSM_ECC_ELM_X] = datasizeb_pub;

		key_attr_buf_size[HSM_ECC_ELM_Y] = 0;
		key_attr_data_size[HSM_ECC_ELM_Y] = 0;
	}

	mbedtls_pk_init(&pk);

	pk_info = mbedtls_pk_info_from_type(MBEDTLS_PK_ECKEY);
	if ((mbedtls_ret = (uint32_t)mbedtls_pk_setup(&pk, pk_info)) != 0u) {
		EMSG("mbedtls_pk_setup returned %d\n",mbedtls_ret);
		res = TEE_ERROR_GENERIC;
		mbedtls_pk_free(&pk);
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ecc = pk.pk_ctx;
	mbedtls_ecdsa_init(ecc);

	for (i = 0; i < (HSM_ECC_ELM_NUM - 1u); i++) {

		if(key_attr_buf_size[i] == 0u){
			continue;
		}
		/* provide sane value */
		mbedtls_mpi_init(&attrs[i]);

		/* convert to mbedtls mpi structure from binary data */
		if ((mbedtls_ret = (uint32_t)mbedtls_mpi_read_binary_le(&attrs[i],
							key_attr_buf,
							key_attr_data_size[i])) != 0u) {
			EMSG("mbedtls_mpi_read_binary_le returned %d\n\n",mbedtls_ret);
			res = TEE_ERROR_BAD_FORMAT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		key_attr_buf += key_attr_buf_size[i];
	}

	res = ecx_get_grpid(key_type, &grp_id);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	mbedtls_ret = (uint32_t)mbedtls_ecp_group_load(&ecc->grp, grp_id);
	if (mbedtls_ret != 0u) {
		EMSG("%s %d:mbedtls_ecp_group_load failed, res %d\n", __func__, __LINE__, mbedtls_ret);
		res = TEE_ERROR_NOT_SUPPORTED;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	mbedtls_ret = (uint32_t)mbedtls_mpi_copy(&ecc->Q.X, &attrs[HSM_ECC_ELM_X]);
	mbedtls_ret |= (uint32_t)mbedtls_mpi_lset( &ecc->Q.Z, 1 );
	if(is_pub == 0u) {
		mbedtls_ret |= (uint32_t)mbedtls_mpi_copy(&ecc->d, &attrs[HSM_ECC_ELM_D]);
	}

	if (mbedtls_ret != 0u) {
		EMSG("%s:key bignum copy Error, res 0x%x\n", __func__, mbedtls_ret);
		res = TEE_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	res = hb_km_ecx_format_bin2pem(&pk, out_buf, out_len, key_format, is_pub, datasizeb_pub);

out:
	for (i = 0; i < HSM_ECC_ELM_NUM - 1u; i++) {
		mbedtls_mpi_free(&attrs[i]);
	}
	mbedtls_pk_free(&pk);
	return res;
}

#if 0
int mbedtls_mpi_write_word_le( const mbedtls_mpi *X,
                                 unsigned char *buf, size_t buflen )
{
    size_t stored_bytes = X->n * ciL;
    size_t bytes_to_copy;
    size_t i;

    if( stored_bytes < buflen )
    {
        bytes_to_copy = stored_bytes;
    }
    else
    {
        bytes_to_copy = buflen;

        /* The output buffer is smaller than the allocated size of X.
         * However X may fit if its leading bytes are zero. */
        for( i = bytes_to_copy; i < stored_bytes; i++ )
        {
            if( GET_BYTE( X, i ) != 0 )
                return( MBEDTLS_ERR_MPI_BUFFER_TOO_SMALL );
        }
    }

    for( i = 0; i < bytes_to_copy; i++ )
        buf[i] = GET_BYTE( X, i );

    if( stored_bytes < buflen )
    {
        /* Write trailing 0 bytes */
        memset( buf + stored_bytes, 0, buflen - stored_bytes );
    }

    return( 0 );
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hb_km_rsa_pem2bin(hb_key_import_req *import_req, uint8_t *out_buf, uint32_t *out_len, uint32_t is_pub)
{
	TEE_Result res = TEE_SUCCESS;
	int32_t    mbedtls_ret = 0;
	// uint32_t   i = 0;
	uint16_t   sizeb_n = 0;
	uint16_t   sizeb_e = 0;
	uint16_t   sizeb_elem = 0;
	uint16_t   sizeb_all;
	// uint32_t   key_format;
	uint32_t   key_bit_len;
	uint8_t    *in_buf;
	uint32_t   in_len;
	// uint64_t   rsa_exp = 0;
	uint8_t    *key_attr_buf = NULL;
	uint32_t   key_attr_buf_size[HSM_RSA_CRT_ELM_NUM] = {0};
	// uint8_t mid;
	mbedtls_pk_context pk;
	mbedtls_rsa_context *rsa_ctx = NULL;
	mbedtls_pk_type_t pk_type;
	mbedtls_mpi *mpis[HSM_RSA_CRT_ELM_NUM] = {0};

	key_bit_len = import_req->key_bit_len;
	// key_format = import_req->key_format;
	in_buf = import_req->key_data_addr;
	in_len = import_req->key_data_len;
	if(in_buf == NULL || in_len == 0u) {
		EMSG("%s %d: input buffer size error\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_PARAMETERS;
		return res;
	}

	res = hb_km_get_rsakey_size(key_bit_len, &sizeb_n, &sizeb_e, &sizeb_elem);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_get_rsakey_size fail key_bit_len %d\n",__func__, key_bit_len);
		return res;
	}
	sizeb_all = sizeb_n + sizeb_e + 5u * sizeb_elem;
	if(*out_len < sizeb_all) {
		EMSG("%s:input param error!\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	mbedtls_pk_init(&pk);
	if(is_pub == 0u) {
		mbedtls_ret = mbedtls_pk_parse_key(&pk, in_buf, in_len, NULL, 0);
		if (mbedtls_ret != 0) {
			EMSG("Failed to parse pkcs8 key %d %p %d", mbedtls_ret, in_buf, in_len);
			return TEE_ERROR_BAD_FORMAT;
		}
	} else {
		mbedtls_ret = mbedtls_pk_parse_public_key(&pk, in_buf, in_len);
		if (mbedtls_ret != 0) {
			EMSG("%s:parse rsa public key failed, res 0x%x %x\n", __func__, mbedtls_ret, -mbedtls_ret);
			res = TEE_ERROR_BAD_FORMAT;
			return res;
		}
	}
	pk_type = mbedtls_pk_get_type(&pk);

	if (pk_type != MBEDTLS_PK_RSA) {
		EMSG ("Algorithm mismatch.");
		res = TEE_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rsa_ctx = pk.pk_ctx;
	key_attr_buf = out_buf;
	mpis[HSM_RSA_CRT_ELM_N] = &rsa_ctx->N;
	mpis[HSM_RSA_CRT_ELM_E] = &rsa_ctx->E;
	key_attr_buf_size[HSM_RSA_CRT_ELM_N] = sizeb_n;
	key_attr_buf_size[HSM_RSA_CRT_ELM_E] = sizeb_e;

	if(is_pub) {
		mpis[HSM_RSA_CRT_ELM_D] = NULL;
		mpis[HSM_RSA_CRT_ELM_P] = NULL;
		mpis[HSM_RSA_CRT_ELM_Q] = NULL;
		mpis[HSM_RSA_CRT_ELM_DP] = NULL;
		mpis[HSM_RSA_CRT_ELM_DQ] = NULL;
		mpis[HSM_RSA_CRT_ELM_QP] = NULL;
		key_attr_buf_size[HSM_RSA_CRT_ELM_D] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_P] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_Q] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_DP] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_DQ] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_QP] = 0;
	} else {
		mpis[HSM_RSA_CRT_ELM_D] = &rsa_ctx->D;
		mpis[HSM_RSA_CRT_ELM_P] = &rsa_ctx->P;
		mpis[HSM_RSA_CRT_ELM_Q] = &rsa_ctx->Q;
		mpis[HSM_RSA_CRT_ELM_DP] = &rsa_ctx->DP;
		mpis[HSM_RSA_CRT_ELM_DQ] = &rsa_ctx->DQ;
		mpis[HSM_RSA_CRT_ELM_QP] = &rsa_ctx->QP;
		key_attr_buf_size[HSM_RSA_CRT_ELM_D] = 0;
		key_attr_buf_size[HSM_RSA_CRT_ELM_P] = sizeb_elem;
		key_attr_buf_size[HSM_RSA_CRT_ELM_Q] = sizeb_elem;
		key_attr_buf_size[HSM_RSA_CRT_ELM_DP] = sizeb_elem;
		key_attr_buf_size[HSM_RSA_CRT_ELM_DQ] = sizeb_elem;
		key_attr_buf_size[HSM_RSA_CRT_ELM_QP] = sizeb_elem;
	}

	for (uint32_t i = 0; i < HSM_RSA_CRT_ELM_NUM; i++) {
		if(key_attr_buf_size[i] == 0u){
			continue;
		}

		if (mbedtls_mpi_write_binary_le(mpis[i], key_attr_buf, key_attr_buf_size[i])) {
			EMSG ("Failed to write mpi to buffer");
			return TEE_ERROR_GENERIC;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		key_attr_buf += key_attr_buf_size[i];
	}

	*out_len = sizeb_all;
out:
	mbedtls_pk_free(&pk);
	return res;
}

static TEE_Result hb_km_ecc_before_pem2bin(hb_key_import_req *import_req, uint8_t *out_buf, uint32_t *out_len)
{
	if(out_buf == NULL || out_len == NULL || import_req == NULL) {
		EMSG("%s:input param error!\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return TEE_SUCCESS;
}

static void sm2_key_attr_buf_fill(uint32_t key_type, uint8_t **key_attr_buf, uint32_t *key_attr_buf_size)
{
	if (key_type == TEE_TYPE_SM2_DSA_KEYPAIR ||
	    key_type == TEE_TYPE_SM2_PKE_KEYPAIR ||
	    key_type == TEE_TYPE_SM2_KEP_KEYPAIR ||
	    key_type == TEE_TYPE_SM2_PKE_PUBLIC_KEY ||
	    key_type == TEE_TYPE_SM2_DSA_PUBLIC_KEY ||
	    key_type == TEE_TYPE_SM2_KEP_PUBLIC_KEY) {
		**key_attr_buf = 0x04;
		(*key_attr_buf)++;
		key_attr_buf_size[HSM_ECC_ELM_Y]--;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hb_km_ecc_pem2bin(hb_key_import_req *import_req, uint8_t *out_buf, uint32_t *out_len, uint32_t is_pub)
{
	TEE_Result res = TEE_SUCCESS;
	int32_t    mbedtls_ret = 0;
	// uint32_t   i = 0;
	// uint32_t   length;
	uint16_t   sizeb_pub = 0;
	uint16_t   sizeb_pri = 0;
	uint16_t   sizeb_all = 0;
	uint16_t   datasizeb_pub = 0;
	uint16_t   datasizeb_pri = 0;
	// uint32_t   key_format;
	uint32_t   key_type;
	int32_t   curve_type;
	uint8_t    *in_buf;
	uint32_t   in_len;
	// uint64_t   rsa_exp = 0;
	uint8_t    *key_attr_buf = NULL;
	uint32_t   key_attr_buf_size[HSM_ECC_ELM_NUM-1] = {0};
	uint32_t   key_attr_data_size[HSM_ECC_ELM_NUM-1] = {0};
	mbedtls_pk_context pk;
	mbedtls_ecdsa_context *ec_ctx;
	mbedtls_pk_type_t pk_type;
	mbedtls_mpi *mpis[HSM_ECC_ELM_NUM-1] = {0};

	res = hb_km_ecc_before_pem2bin(import_req, out_buf, out_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return TEE_ERROR_BAD_PARAMETERS;
	}
	key_type = import_req->key_type;
	// key_format = import_req->key_format;
	in_buf = import_req->key_data_addr;
	in_len = import_req->key_data_len;

	if(in_buf == NULL || in_len == 0u) {
		EMSG("%s:input param error! in_buf %p in_len %d\n", __func__, in_buf, in_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hb_km_key2curve(&curve_type, key_type, import_req->key_bit_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_get_rsakey_size fail\n",__func__);
		return res;
	}
	res = hb_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri,
				    &datasizeb_pub, &datasizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_get_ecckey_size fail key_type %x curve_type %x\n",__func__, key_type, curve_type);
		return res;
	}
	sizeb_all = sizeb_pub + sizeb_pri;
	if(*out_len < sizeb_all) {
		EMSG("%s:input param error!\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	mbedtls_pk_init(&pk);
	if(is_pub == 0u) {
		mbedtls_ret = mbedtls_pk_parse_key(&pk, in_buf, in_len, NULL, 0);
	} else {
		mbedtls_ret = mbedtls_pk_parse_public_key(&pk, in_buf, in_len);
	}
	if (mbedtls_ret != 0) {
		EMSG("%s:parse rsa public key failed, mbedtls_ret 0x%x is_pub %d\n", __func__, -mbedtls_ret, is_pub);
		res = TEE_ERROR_BAD_FORMAT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
	pk_type = mbedtls_pk_get_type(&pk);

	if (pk_type != MBEDTLS_PK_ECKEY) {
		EMSG ("Algorithm mismatch.");
		res = TEE_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ec_ctx = pk.pk_ctx;
	key_attr_buf = out_buf;
	mpis[HSM_ECC_ELM_X] = &ec_ctx->Q.X;
	mpis[HSM_ECC_ELM_Y] = &ec_ctx->Q.Y;

	key_attr_buf_size[HSM_ECC_ELM_X] = (uint32_t)datasizeb_pub>>1;
	key_attr_data_size[HSM_ECC_ELM_X] = (uint32_t)datasizeb_pub>>1;
	key_attr_buf_size[HSM_ECC_ELM_Y] = (uint32_t)sizeb_pub - ((uint32_t)datasizeb_pub>>1);
	key_attr_data_size[HSM_ECC_ELM_Y] = (uint32_t)datasizeb_pub>>1;

	if(is_pub){
		key_attr_buf_size[HSM_ECC_ELM_D] = 0;
		key_attr_data_size[HSM_ECC_ELM_D] = 0;
		mpis[HSM_ECC_ELM_D] = NULL;
	} else {
		key_attr_buf_size[HSM_ECC_ELM_D] = sizeb_pri;
		key_attr_data_size[HSM_ECC_ELM_D] = datasizeb_pri;
		mpis[HSM_ECC_ELM_D] = &ec_ctx->d;
	}

	sm2_key_attr_buf_fill(key_type, &key_attr_buf, key_attr_buf_size);
	for (uint32_t i = 0; i < (HSM_ECC_ELM_NUM - 1u); i++) {
		if(key_attr_buf_size[i] == 0u){
			continue;
		}

		mbedtls_ret = mbedtls_mpi_write_binary(mpis[i], key_attr_buf, key_attr_data_size[i]);
		if (mbedtls_ret != 0) {
			EMSG ("Failed to write mpi to buffer %x", -mbedtls_ret);
			res = TEE_ERROR_GENERIC;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		key_attr_buf += key_attr_buf_size[i];
	}

	*out_len = sizeb_all;
out:
	mbedtls_pk_free(&pk);
	return res;
}

#define PK_VALIDATE_RET( cond )    \
    MBEDTLS_INTERNAL_VALIDATE_RET( cond, MBEDTLS_ERR_PK_BAD_INPUT_DATA )

static int pk_get_pk_alg( unsigned char **p,
                          const unsigned char *end,
                          mbedtls_pk_type_t *pk_alg, mbedtls_asn1_buf *params )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    mbedtls_asn1_buf alg_oid;

    memset( params, 0, sizeof(mbedtls_asn1_buf) );

    if( ( ret = mbedtls_asn1_get_alg( p, end, &alg_oid, params ) ) != 0 )
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_INVALID_ALG, ret ) );

    if( mbedtls_oid_get_pk_alg( &alg_oid, pk_alg ) != 0 )
        return( MBEDTLS_ERR_PK_UNKNOWN_PK_ALG );

    /*
     * No parameters with RSA (only for EC)
     */
    if( *pk_alg == MBEDTLS_PK_RSA &&
            ( ( params->tag != MBEDTLS_ASN1_NULL && params->tag != 0 ) ||
                params->len != 0u ) )
    {
        return( MBEDTLS_ERR_PK_INVALID_ALG );
    }

    return( 0 );
}

// extern const mbedtls_pk_info_t mbedtls_eckeydh_info;

static int pk_parse_ecx_key_pkcs8_unencrypted_der(
                                    mbedtls_pk_context *pk,
                                    unsigned char* key,
                                    size_t keylen )
{
    int ret, version;
    size_t len;
    mbedtls_asn1_buf params;
    unsigned char *p = (unsigned char *) key;
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    unsigned char *end = p + keylen;
    mbedtls_pk_type_t pk_alg = MBEDTLS_PK_NONE;
//     const mbedtls_pk_info_t *pk_info;

    if( ( ret = mbedtls_asn1_get_tag( &p, end, &len,
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE ) ) != 0 )
    {
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT, ret ) );
    }

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    end = p + len;

    if( ( ret = mbedtls_asn1_get_int( &p, end, &version ) ) != 0 )
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT, ret ) );

    if( version != 0 )
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_VERSION, ret ) );

    if( ( ret = pk_get_pk_alg( &p, end, &pk_alg, &params ) ) != MBEDTLS_ERR_PK_UNKNOWN_PK_ALG )
    {
        return( ret );
    }

    if( ( ret = mbedtls_asn1_get_tag( &p, end, &len, MBEDTLS_ASN1_OCTET_STRING ) ) != 0 )
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT, ret ) );

    if( len < 1u )
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT,
                MBEDTLS_ERR_ASN1_OUT_OF_DATA ) );

if( ( ret = mbedtls_asn1_get_tag( &p, end, &len, MBEDTLS_ASN1_OCTET_STRING ) ) != 0 )
	return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT, ret ) );

if( len < 1u )
	return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT,
		MBEDTLS_ERR_ASN1_OUT_OF_DATA ) );

    if( ( ret = mbedtls_pk_setup( pk, &mbedtls_eckeydh_info ) ) != 0 )
        return( ret );
    if( ( ret = mbedtls_mpi_read_binary_le( &mbedtls_pk_ec( *pk )->d, p, len ) ) != 0 )
    {
        mbedtls_ecp_keypair_free( mbedtls_pk_ec( *pk ) );
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT, ret ) );
    }

    return( 0 );
}

static int mbedtls_pk_parse_ecx_key( mbedtls_pk_context *pk,
                  const unsigned char *key, size_t keylen,
                  const unsigned char *pwd, size_t pwdlen )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
//     const mbedtls_pk_info_t *pk_info;
#if defined(MBEDTLS_PEM_PARSE_C)
    size_t len;
    mbedtls_pem_context pem;
#endif

    PK_VALIDATE_RET( pk != NULL );
    if( keylen == 0u )
        return( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT );
    PK_VALIDATE_RET( key != NULL );

    ((void) pwd);
    ((void) pwdlen);

#if defined(MBEDTLS_PEM_PARSE_C)
   mbedtls_pem_init( &pem );

    /* Avoid calling mbedtls_pem_read_buffer() on non-null-terminated string */
    if( key[keylen - 1u] != (unsigned char)'\0' )
        ret = MBEDTLS_ERR_PEM_NO_HEADER_FOOTER_PRESENT;
    else
        ret = mbedtls_pem_read_buffer( &pem,
                               "-----BEGIN PRIVATE KEY-----",
                               "-----END PRIVATE KEY-----",
                               key, NULL, 0, &len );
    if( ret == 0 )
    {
        if( ( ret = pk_parse_ecx_key_pkcs8_unencrypted_der( pk,
                                                pem.buf, pem.buflen ) ) != 0 )
        {
            mbedtls_pk_free( pk );
        }

        mbedtls_pem_free( &pem );
        return( ret );
    }
#endif /* MBEDTLS_PEM_PARSE_C */

    return( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT );
}

static int pk_use_ecparams( const mbedtls_asn1_buf *params, mbedtls_ecp_group *grp )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    mbedtls_ecp_group_id grp_id;

    if( params->tag == MBEDTLS_ASN1_OID )
    {
        if( mbedtls_oid_get_ec_grp( params, &grp_id ) != 0 )
            return( MBEDTLS_ERR_PK_UNKNOWN_NAMED_CURVE );
    }
    else
    {
        return( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT );
    }

    /*
     * grp may already be initialized; if so, make sure IDs match
     */
    if( grp->id != MBEDTLS_ECP_DP_NONE && grp->id != grp_id )
        return( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT );

    if( ( ret = mbedtls_ecp_group_load( grp, grp_id ) ) != 0 )
        return( ret );

    return( 0 );
}

static int pk_get_ecpubkey( const unsigned char **p, const unsigned char *end,
                            mbedtls_ecp_keypair *key )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    int plen = (int)(end - *p);

	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	MBEDTLS_MPI_CHK( mbedtls_mpi_read_binary_le( &key->Q.X, *p, (size_t)plen) );
	mbedtls_mpi_free( &key->Q.Y );

	if( key->grp.id == MBEDTLS_ECP_DP_CURVE25519 )
		/* Set most significant bit to 0 as prescribed in RFC7748 §5 */
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		MBEDTLS_MPI_CHK( mbedtls_mpi_set_bit( &key->Q.X, (size_t)plen * 8u - 1u, 0 ) );

	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	MBEDTLS_MPI_CHK( mbedtls_mpi_lset( &key->Q.Z, 1 ) );

    /*
     * We know mbedtls_ecp_point_read_binary consumed all bytes or failed
     */
    *p = (const unsigned char *) end;

cleanup:
    return( ret );
}

static int mbedtls_pk_parse_ecx_subpubkey( unsigned char **p, const unsigned char *end,
                        mbedtls_pk_context *pk )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    size_t len;
    mbedtls_asn1_buf alg_params;
//     const mbedtls_pk_info_t *pk_info;

    PK_VALIDATE_RET( p != NULL );
    PK_VALIDATE_RET( *p != NULL );
    PK_VALIDATE_RET( end != NULL );
    PK_VALIDATE_RET( pk != NULL );

    if( ( ret = mbedtls_asn1_get_tag( p, end, &len,
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                    MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE ) ) != 0 )
    {
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT, ret ) );
    }

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    end = *p + len;

    if( ( ret = mbedtls_asn1_get_tag( p, end, &len,
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                    MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE ) ) != 0 )
    {
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT, ret ) );
    }

    alg_params.tag = (int)**p;
    (*p)++;

    if( ( ret = mbedtls_asn1_get_len( p, end, &alg_params.len ) ) != 0 )
        return( ret );

    alg_params.p = *p;
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    *p += alg_params.len;

    if( ( ret = mbedtls_asn1_get_bitstring_null( p, end, &len ) ) != 0 )
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_INVALID_PUBKEY, ret ) );

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    if( *p + len != end )
        return( MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_INVALID_PUBKEY,
                MBEDTLS_ERR_ASN1_LENGTH_MISMATCH ) );

    if( ( ret = mbedtls_pk_setup( pk, &mbedtls_eckeydh_info ) ) != 0 )
        return( ret );

#if defined(MBEDTLS_ECP_C)
	ret = pk_use_ecparams( &alg_params, &mbedtls_pk_ec( *pk )->grp );
	if( ret == 0 )
		ret = pk_get_ecpubkey( (const unsigned char **)p, end, mbedtls_pk_ec( *pk ) );
#endif /* MBEDTLS_ECP_C */

    if( ret == 0 && *p != end )
        ret = MBEDTLS_ERROR_ADD( MBEDTLS_ERR_PK_INVALID_PUBKEY,
              MBEDTLS_ERR_ASN1_LENGTH_MISMATCH );

    if( ret != 0 )
        mbedtls_pk_free( pk );

    return( ret );
}

static int mbedtls_pk_parse_ecx_public_key( mbedtls_pk_context *ctx,
                         const unsigned char *key, size_t keylen )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    unsigned char *p;
#if defined(MBEDTLS_RSA_C)
//     const mbedtls_pk_info_t *pk_info;
#endif
#if defined(MBEDTLS_PEM_PARSE_C)
    size_t len;
    mbedtls_pem_context pem;
#endif

    PK_VALIDATE_RET( ctx != NULL );
    if( keylen == 0u )
        return( MBEDTLS_ERR_PK_KEY_INVALID_FORMAT );
    PK_VALIDATE_RET( key != NULL || keylen == 0 );

#if defined(MBEDTLS_PEM_PARSE_C)
    mbedtls_pem_init( &pem );

    /* Avoid calling mbedtls_pem_read_buffer() on non-null-terminated string */
    if( key[keylen - 1u] != (unsigned char)'\0' )
        ret = MBEDTLS_ERR_PEM_NO_HEADER_FOOTER_PRESENT;
    else
        ret = mbedtls_pem_read_buffer( &pem,
                "-----BEGIN PUBLIC KEY-----",
                "-----END PUBLIC KEY-----",
                key, NULL, 0, &len );

    if( ret == 0 )
    {
        /*
         * Was PEM encoded
         */
        p = pem.buf;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        ret = mbedtls_pk_parse_ecx_subpubkey( &p,  p + pem.buflen, ctx );
        mbedtls_pem_free( &pem );
        return( ret );
    }
    mbedtls_pem_free( &pem );
#endif /* MBEDTLS_PEM_PARSE_C */

    return( ret );
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hb_km_ecx_pem2bin(hb_key_import_req *import_req, uint8_t *out_buf, uint32_t *out_len, uint32_t is_pub)
{
	TEE_Result res = TEE_SUCCESS;
	int32_t    mbedtls_ret = 0;
	// uint32_t   key_format;
	uint32_t   key_type;
	uint8_t    *in_buf;
	uint32_t   in_len;
	uint16_t   sizeb_pub = 0;
	uint16_t   sizeb_pri = 0;
	uint16_t   sizeb_all = 0;
	uint16_t   datasizeb_pub = 0;
	uint16_t   datasizeb_pri = 0;
	int32_t   curve_type;
	uint32_t   key_attr_buf_size[HSM_ECC_ELM_NUM-1] = {0};
	uint32_t   key_attr_data_size[HSM_ECC_ELM_NUM-1] = {0};
	mbedtls_pk_context pk;
	mbedtls_ecdsa_context *ec_ctx;
	uint8_t    *key_attr_buf = NULL;
	mbedtls_mpi *mpis[HSM_ECC_ELM_NUM-1] = {0};

	key_type = import_req->key_type;
	// key_format = import_req->key_format;
	in_buf = import_req->key_data_addr;
	in_len = import_req->key_data_len;

	mbedtls_pk_init(&pk);

	if (is_pub) {
		mbedtls_ret = mbedtls_pk_parse_ecx_public_key(&pk, in_buf, in_len);
	}
	else {
		mbedtls_ret = mbedtls_pk_parse_ecx_key(&pk, in_buf, in_len, NULL, 0);
	}
	if (mbedtls_ret != 0) {
		EMSG("mbedtls_ret %x", -mbedtls_ret);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ec_ctx = pk.pk_ctx;
	key_attr_buf = out_buf;

	res = hb_km_key2curve(&curve_type, key_type, import_req->key_bit_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_get_rsakey_size fail\n",__func__);
		return res;
	}
	res = hb_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri,
				    &datasizeb_pub, &datasizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_get_ecckey_size fail key_type %x curve_type %x\n",__func__, key_type, curve_type);
		return res;
	}

	if(is_pub){
		key_attr_buf_size[HSM_ECC_ELM_D] = 0;
		key_attr_data_size[HSM_ECC_ELM_D] = 0;
		mpis[HSM_ECC_ELM_D] = NULL;
		mpis[HSM_ECC_ELM_X] = &ec_ctx->Q.X;
		key_attr_buf_size[HSM_ECC_ELM_X] = sizeb_pub;
		key_attr_data_size[HSM_ECC_ELM_X] = datasizeb_pub;
		sizeb_all = sizeb_pub;
	} else {
		key_attr_buf_size[HSM_ECC_ELM_D] = sizeb_pri;
		key_attr_data_size[HSM_ECC_ELM_D] = datasizeb_pri;
		mpis[HSM_ECC_ELM_D] = &ec_ctx->d;
		mpis[HSM_ECC_ELM_X] = NULL;
		key_attr_buf_size[HSM_ECC_ELM_X] = 0;
		key_attr_data_size[HSM_ECC_ELM_X] = 0;
		sizeb_all = sizeb_pri;
	}
	key_attr_buf_size[HSM_ECC_ELM_Y] = 0;

	for (uint32_t i = 0; i < (HSM_ECC_ELM_NUM - 1u); i++) {
		if(key_attr_buf_size[i] == 0u){
			continue;
		}

		// DMSG("key_attr_data_size[i]: %d %d n: %d", i, key_attr_data_size[i], mpis[i]->n);
		mbedtls_ret = mbedtls_mpi_write_binary_le(mpis[i], key_attr_buf, key_attr_data_size[i]);
		if (mbedtls_ret != 0) {
			EMSG ("Failed to write mpi to buffer %x", -mbedtls_ret);
			res = TEE_ERROR_GENERIC;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		key_attr_buf += key_attr_buf_size[i];
	}

	*out_len = sizeb_all;
out:
	mbedtls_pk_free(&pk);

	return res;
}

#if 0
TEE_Result hb_km_parse_key(uint8_t **p_data, mbedtls_pk_context *pk_ctx, char *buffer,uint32_t bufsize, uint32_t key_type)
{
	TEE_Result res = TEE_SUCCESS;

	if(buffer == NULL || bufsize == 0u || pk_ctx == NULL) {
		EMSG("%s %d: input buffer size error\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_PARAMETERS;
		return res;
	}
	switch(key_type)
	{
		case TEE_TYPE_RSA_KEYPAIR:
		case TEE_TYPE_ECDSA_KEYPAIR:
		case TEE_TYPE_SM2_DSA_KEYPAIR:
		case TEE_TYPE_SM2_KEP_KEYPAIR:
		case TEE_TYPE_SM2_PKE_KEYPAIR:
		{
			/* Hobot: pem read from file is not end with \0 ,add \0 here*/
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			if(*(buffer + bufsize - 1) != '\0' &&
				(strstr((const char*)buffer, "-----BEGIN RSA PRIVATE KEY-----") != NULL ||
					strstr((const char*)buffer, "-----BEGIN EC PRIVATE KEY-----") != NULL)) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				*(buffer + bufsize - 1) = '\0';
			}
			mbedtls_pk_init(pk_ctx);
			/* we don't support private key encrypted by password */
			res = (TEE_Result)mbedtls_pk_parse_key(pk_ctx, buffer, bufsize, NULL, 0);
			if (res != 0u) {
				EMSG("%s %d:parse rsa private key failed, res 0x%x\n", __func__, __LINE__, res);
				res = TEE_ERROR_BAD_FORMAT;
				return res;
			}
			*p_data = (uint8_t *)pk_ctx;
			break;
		}

		case TEE_TYPE_RSA_PUBLIC_KEY:
		case TEE_TYPE_ECDSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
		{
			/* Hobot: pem read from file is not end with \0 ,add \0 here*/
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			if(*(buffer + bufsize - 1) != '\0' &&
				(strstr((char*)buffer, "-----BEGIN RSA PRIVATE KEY-----") != NULL ||
					strstr((char*)buffer, "-----BEGIN EC PRIVATE KEY-----") != NULL)) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				*(buffer + bufsize - 1) = '\0';
			}
			mbedtls_pk_init(pk_ctx);
			/* we don't support private key encrypted by password */
			res = (TEE_Result)mbedtls_pk_parse_key(pk_ctx, buffer, bufsize, NULL, 0);
			if (res != 0u) {
				EMSG("%s %d:parse rsa private key failed, res 0x%x\n", __func__, __LINE__, res);
				res = TEE_ERROR_BAD_FORMAT;
				return res;
			}
			*p_data = (uint8_t *)pk_ctx;
			break;
		}
		case TEE_TYPE_AES:
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_SM4:
		case TEE_TYPE_HMAC_MD5:
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SM3:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
		case TEE_TYPE_GENERIC_SECRET:
		{
			*p_data = buffer;
			break;
		}
		case TEE_TYPE_ED25519_PUBLIC_KEY:
		case TEE_TYPE_ED25519_KEYPAIR:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_KEYPAIR:
		{
			*p_data = buffer;
			break;
		}
		default:
		{
			res = TEE_ERROR_BAD_PARAMETERS;
			break;
		}
	}

	return res;
}
#endif

static TEE_Result hb_km_sym_encode_key(uint32_t is_pub, uint8_t *in_buf, uint32_t in_len, uint8_t *out_buf, uint32_t *out_len)
{
	if (is_pub) {
		return TEE_ERROR_BAD_PARAMETERS;
	}
	if (*out_len < in_len) {
		return TEE_ERROR_SHORT_BUFFER;
	}
	TEE_MemMove(out_buf, in_buf, in_len);
	*out_len = in_len;
	return TEE_SUCCESS;
}

static TEE_Result hb_km_sm9_encode_key(uint32_t key_type, uint32_t is_pub, uint8_t *in_buf, uint32_t in_len, uint8_t *out_buf, uint32_t *out_len)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_pub, sizeb_pri, datasizeb_pub, datasizeb_pri;

	res = hb_km_get_ecckey_size(key_type, 0, &sizeb_pub, &sizeb_pri, &datasizeb_pub, &datasizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:hb_km_get_ecckey_size fail key_type %x\n",__func__, key_type);
		return res;
	}
	if (is_pub) {
		in_len = sizeb_pub;
	}
	else {
		in_len = (uint32_t)sizeb_pub + sizeb_pri;
	}
	if (*out_len < in_len) {
		return TEE_ERROR_SHORT_BUFFER;
	}
	TEE_MemMove(out_buf, in_buf, in_len);
	*out_len = in_len;
	return TEE_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
TEE_Result hb_km_encode_key(hb_key_export_req *export_req, uint8_t *in_buf, uint32_t in_len, uint8_t *out_buf, uint32_t *out_len)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t   is_pub;
	uint32_t   key_type;

	if(out_buf == NULL || out_len == NULL || export_req == NULL) {
		EMSG("%s %d: input buffer size error\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_PARAMETERS;
		return res;
	}

	key_type = export_req->key_type;
	is_pub = export_req->key_export_flag & HB_KF_PORT_PUBKEY;
	switch(key_type)
	{
		case TEE_TYPE_RSA_KEYPAIR:
		{
			res = hb_km_rsa_bin2pem(export_req, in_buf, in_len, out_buf, out_len, is_pub);
			break;
		}
		case TEE_TYPE_RSA_PUBLIC_KEY:
		{
			res = hb_km_rsa_bin2pem(export_req, in_buf, in_len, out_buf, out_len, 1);
			break;
		}
		case TEE_TYPE_ECDSA_KEYPAIR:
		case TEE_TYPE_ECDH_KEYPAIR:
		case TEE_TYPE_SM2_DSA_KEYPAIR:
		case TEE_TYPE_SM2_KEP_KEYPAIR:
		case TEE_TYPE_SM2_PKE_KEYPAIR:
		{
			res = hb_km_ecc_bin2pem(export_req, in_buf, in_len, out_buf, out_len, is_pub);
			break;
		}

		case TEE_TYPE_ECDSA_PUBLIC_KEY:
		case TEE_TYPE_ECDH_PUBLIC_KEY:
		case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
		{
			res = hb_km_ecc_bin2pem(export_req, in_buf, in_len, out_buf, out_len, 1);
			break;
		}
		case TEE_TYPE_AES:
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_SM4:
		case TEE_TYPE_HMAC_MD5:
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SM3:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
		case TEE_TYPE_GENERIC_SECRET:
		{
			res = hb_km_sym_encode_key(is_pub, in_buf, in_len, out_buf, out_len);
			break;
		}
		case TEE_TYPE_SM9_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM9_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM9_PKE_PUBLIC_KEY:
		case TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY:
		{
			res = hb_km_sm9_encode_key(key_type, 1, in_buf,in_len, out_buf, out_len);
			break;
		}
		case TEE_TYPE_SM9_DSA_KEYPAIR:
		case TEE_TYPE_SM9_KEP_KEYPAIR:
		case TEE_TYPE_SM9_PKE_KEYPAIR:
		case TEE_TYPE_SM9_TEM_KEP_KEYPAIR:
		{
			res = hb_km_sm9_encode_key(key_type, is_pub, in_buf, in_len, out_buf, out_len);
			break;
		}
		case TEE_TYPE_ED25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_X448_PUBLIC_KEY:
		case TEE_TYPE_ED448_PUBLIC_KEY:
			res = hb_km_ecx_bin2pem(export_req, in_buf, in_len, out_buf, out_len, 1);
			break;
		case TEE_TYPE_ED25519_KEYPAIR:
		case TEE_TYPE_X25519_KEYPAIR:
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_X448_KEYPAIR:
		{
			res = hb_km_ecx_bin2pem(export_req, in_buf, in_len, out_buf, out_len, is_pub);
			break;
		}
		default:
		{
			res = TEE_ERROR_BAD_PARAMETERS;
			break;
		}
	}

	return res;
}

static TEE_Result rsa_decode_key(char *in_buf, uint32_t in_len, uint32_t key_type, hb_key_import_req *import_req, uint8_t **out_buf, uint32_t *out_len)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t *p_buf = NULL;
	uint32_t is_pub = 1;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if(*(in_buf + in_len - 1) != '\0' &&
		(strstr((char*)in_buf,  "-----BEGIN RSA PRIVATE KEY-----") != NULL ||
			strstr((char*)in_buf,  "-----BEGIN PUBLIC KEY-----") != NULL ||
			strstr((char*)in_buf, "-----BEGIN PRIVATE KEY-----") != NULL)) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		*(in_buf + in_len - 1) = '\0';
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	p_buf = TEE_Malloc(HSM_KEY_SIZE_MAX, TEE_MALLOC_FILL_ZERO);
	if (p_buf == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	if(key_type == TEE_TYPE_RSA_KEYPAIR) {
		is_pub = 0;
	}
	/* we don't support private key encrypted by password */
	res = hb_km_rsa_pem2bin(import_req, p_buf, out_len, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:hb_km_rsa_pem2bin failed, res 0x%x\n", __func__, res);
		TEE_Free(p_buf);
		res = TEE_ERROR_BAD_FORMAT;
		return res;
	}
	*out_buf = p_buf;
	import_req->key_data_addr = p_buf;
	import_req->key_data_len = *out_len;

	return res;
}

static TEE_Result ecc_decode_key(char *in_buf, uint32_t in_len, uint32_t key_type, hb_key_import_req *import_req, uint8_t **out_buf, uint32_t *out_len)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t *p_buf = NULL;
	uint32_t is_pub = 1;
	/* Hobot: pem read from file is not end with \0 ,add \0 here*/
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if(*(in_buf + in_len - 1) != '\0' &&
		(strstr((char*)in_buf, "-----BEGIN EC PRIVATE KEY-----") != NULL ||
			strstr((char*)in_buf, "-----BEGIN PUBLIC KEY-----") != NULL ||
			strstr((char*)in_buf, "-----BEGIN PRIVATE KEY-----") != NULL)) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		*(in_buf + in_len - 1) = '\0';
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	p_buf = TEE_Malloc(HSM_KEY_SIZE_MAX, TEE_MALLOC_FILL_ZERO);
	if (p_buf == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	if(key_type == TEE_TYPE_ECDSA_KEYPAIR ||
		key_type == TEE_TYPE_SM2_DSA_KEYPAIR ||
		key_type == TEE_TYPE_SM2_KEP_KEYPAIR ||
		key_type == TEE_TYPE_SM2_PKE_KEYPAIR ) {
		is_pub = 0;
	}
	res = hb_km_ecc_pem2bin(import_req, p_buf, out_len, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:hb_km_rsa_pem2bin failed, res 0x%x\n", __func__, res);
		TEE_Free(p_buf);
		res = TEE_ERROR_BAD_FORMAT;
		return res;
	}
	*out_buf = p_buf;
	import_req->key_data_addr = p_buf;
	import_req->key_data_len = *out_len;

	return res;
}

static TEE_Result ecx_decode_key(char *in_buf, uint32_t in_len, uint32_t key_type, hb_key_import_req *import_req, uint8_t **out_buf, uint32_t *out_len)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t *p_buf = NULL;
	uint32_t is_pub = 1;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if(*(in_buf + in_len - 1) != '\0' &&
		(strstr((char*)in_buf, "-----BEGIN PUBLIC KEY-----") != NULL ||
			strstr((char*)in_buf, "-----BEGIN PRIVATE KEY-----") != NULL)) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		*(in_buf + in_len - 1) = '\0';
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	p_buf = TEE_Malloc(HSM_KEY_SIZE_MAX, TEE_MALLOC_FILL_ZERO);
	if (p_buf == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	if(key_type == TEE_TYPE_ED25519_KEYPAIR ||
		key_type == TEE_TYPE_X25519_KEYPAIR ||
		key_type == TEE_TYPE_ED448_KEYPAIR ||
		key_type == TEE_TYPE_X448_KEYPAIR) {
		is_pub = 0;
	}
	res = hb_km_ecx_pem2bin(import_req, p_buf, out_len, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:hb_km_rsa_pem2bin failed, res 0x%x\n", __func__, res);
		TEE_Free(p_buf);
		res = TEE_ERROR_BAD_FORMAT;
		return res;
	}
	*out_buf = p_buf;
	import_req->key_data_addr = p_buf;
	import_req->key_data_len = *out_len;

	return res;
}

TEE_Result hb_km_decode_key(hb_key_import_req *import_req,
							uint8_t **out_buf, uint32_t *out_len)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t   key_type;
	char    *in_buf;
	uint32_t   in_len;

	if(out_buf == NULL || out_len == NULL || import_req == NULL) {
		EMSG("%s %d: input buffer size error\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_PARAMETERS;
		return res;
	}

	key_type = import_req->key_type;
	in_buf = (char *)import_req->key_data_addr;
	in_len = import_req->key_data_len;

	switch(key_type)
	{
		case TEE_TYPE_RSA_KEYPAIR:
		case TEE_TYPE_RSA_PUBLIC_KEY:
		{
			res = rsa_decode_key(in_buf, in_len, key_type, import_req, out_buf, out_len);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s:rsa_decode_key failed, res 0x%x\n", __func__, res);
				return res;
			}
			break;
		}
		case TEE_TYPE_ECDSA_KEYPAIR:
		case TEE_TYPE_SM2_DSA_KEYPAIR:
		case TEE_TYPE_SM2_KEP_KEYPAIR:
		case TEE_TYPE_SM2_PKE_KEYPAIR:
		case TEE_TYPE_ECDSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
		{
			res = ecc_decode_key(in_buf, in_len, key_type, import_req, out_buf, out_len);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s:rsa_decode_key failed, res 0x%x\n", __func__, res);
				return res;
			}
			break;
		} 
		case TEE_TYPE_AES:
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_SM4:
		case TEE_TYPE_HMAC_MD5:
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SM3:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
		case TEE_TYPE_SM9_DSA_PUBLIC_KEY:
		case TEE_TYPE_SM9_DSA_KEYPAIR:
		case TEE_TYPE_SM9_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM9_KEP_KEYPAIR:
		case TEE_TYPE_SM9_PKE_PUBLIC_KEY:
		case TEE_TYPE_SM9_PKE_KEYPAIR:
		case TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY:
		case TEE_TYPE_SM9_TEM_KEP_KEYPAIR:
		case TEE_TYPE_GENERIC_SECRET:
		{
			break;
		}
		case TEE_TYPE_ED25519_PUBLIC_KEY:
		case TEE_TYPE_ED25519_KEYPAIR:
		case TEE_TYPE_X25519_PUBLIC_KEY:
		case TEE_TYPE_X25519_KEYPAIR:
		case TEE_TYPE_ED448_PUBLIC_KEY:
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_X448_PUBLIC_KEY:
		case TEE_TYPE_X448_KEYPAIR:
		{
			res = ecx_decode_key(in_buf, in_len, key_type, import_req, out_buf, out_len);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s:rsa_decode_key failed, res 0x%x\n", __func__, res);
				return res;
			}
			break;
		}
		default:
		{
			res = TEE_ERROR_BAD_PARAMETERS;
			break;
		}
	}

	return res;
}
#if 0
static TEE_Result hobot_secsave_export_sample(void *session,
					    uint32_t param_types,
					    TEE_Param params[4])
{
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_Result res;
	TEE_TASessionHandle session_in;
	//uint32_t keyid;
	uint8_t *outbuf, *rawbuf = NULL;
	uint32_t outlen, rawbufsize;
	hb_key_desc desc = {0};
	hb_key_desc *p_desc = {0};
	uint32_t ret_orig = 0;
	uint32_t params_types_in;
	TEE_Param params_in[4];
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	if (exp_param_types != param_types) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	/*take the maximum symkey len*/
	rawbufsize = HSM_KEY_SIZE_MAX;
	rawbuf = TEE_Malloc(rawbufsize, TEE_MALLOC_FILL_ZERO);
	if (rawbuf == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session_in, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		TEE_Free(rawbuf);
		return res;
	}
	p_desc = (hb_key_desc *)params_in[1].memref.buffer;
	params_types_in = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INOUT,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	desc.srv.export_req.key_id = p_desc->srv.export_req.key_id;
	desc.srv.export_req.key_is_pub = p_desc->srv.export_req.key_is_pub;
	desc.srv.export_req.key_export_flag = 0;
	desc.srv.export_req.key_data_addr = (uint32_t)rawbuf;
	desc.srv.export_req.key_data_len = rawbufsize;
	params_in[0].value.a = = params[0].value.a;
	params_in[1].memref.buffer = &desc;
	params_in[1].memref.size = sizeof(hb_key_desc);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_EXPORT_KEY, params_types_in, params_in, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_EXPORT_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session_in);
		TEE_Free(rawbuf);
		return res;
	}
	rawbufsize = desc.srv.export_req.key_data_len;
	TEE_CloseTASession(session_in);

	outbuf = params[1].memref.buffer;
	outlen = params[1].memref.size;
	res = hb_km_encode_key(&desc.srv.export_req, outbuf, &outlen);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_IMPORT_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session);
		return res;
	}

	res = hb_akcipher_crypt(TA_ALGO_RSAES_PKCS1_V1_5, EN_MODE_ENCRYPT, (uint8_t *)&s_custom_cloud_pubkey.keyid, sizeof(uint32_t),
				rawbuf, rawbufsize, outbuf, &outlen, 0);
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:hb_akcipher_crypt failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_Free(rawbuf);
		return res;
	}
	params[1].memref.size = outlen;

	TEE_Free(rawbuf);
	return res;
}

static TEE_Result hb_km_import_key_raw(uint8_t *key_data_addr, uint32_t key_data_len, 
				       uint32_t key_type, uint32_t key_bit_len, const char *description, int32_t *keyid)
{
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t part_id = 0;
	hb_key_desc desc = {0};
	uint32_t ret_orig = 0;

	if (strlen(description) >= HB_MAX_PATH_LEN) {
		EMSG("%s %d:description too long!\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	desc.srv.import_req.key_data_addr = key_data_addr;
	desc.srv.import_req.key_data_len = key_data_len;
	desc.srv.import_req.key_type = key_type;
	desc.srv.import_req.key_bit_len = key_bit_len;

	uint8_t *out_buf;
	uint8_t out_len = HSM_KEY_SIZE_MAX;
	out_buf = TEE_Malloc(HSM_KEY_SIZE_MAX, TEE_MALLOC_FILL_ZERO);
	if (out_buf == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	res = hb_km_decode_key(&desc.srv.import_req, out_buf, &out_len);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_IMPORT_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session);
		return res;
	}

	TEE_MemMove(desc.srv.import_req.key_name, description, HB_MAX_PATH_LEN);
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
				TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	params[0].value.a = part_id;
	params[1].memref.buffer = &desc;
	params[1].memref.size = sizeof(hb_key_desc);

	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_IMPORT_KEY, param_types, params, NULL);
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_IMPORT_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session);
		return res;
	}
	*keyid = params[0].value.a;
	TEE_CloseTASession(session);
	
	return res;
}
#endif