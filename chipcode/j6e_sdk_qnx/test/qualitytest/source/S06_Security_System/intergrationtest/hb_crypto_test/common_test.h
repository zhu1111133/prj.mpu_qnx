#include <hb_st_key_manager.h>
#include "logging.h"
/* #include <sys/syscall.h> */

#include <hb_crypto.h>

#define	DEBUG 1

#ifdef LOG_TAG
#undef LOG_TAG
#endif

#define LOG_TAG			"[HB_CRYPTO_TEST]"

#ifdef Log_Debug
#undef Log_Debug
#endif

#ifdef DEBUG

/* #define Log_Debug(...) 	pr_debug(__VA_ARGS__); */
#define Log_Debug(...) 	printf(__VA_ARGS__);
#else
#define Log_Debug
#endif

#ifdef Log_Error
#undef Log_Error
#endif

/* #define Log_Error(...) 	pr_err(__VA_ARGS__); */
#define Log_Error(...) 	printf(__VA_ARGS__);

#define 	SZ_16K                    0x4000U
#define 	SZ_64K                    0x10000U
#define SZ_1M		0x100000
#define SZ_4M		0x400000
#define SZ_8M		0x800000
#define SZ_16M		0x1000000
#define SZ_100M		0x6400000
#define SZ_1G		0x40000000

#define ARRAY_SIZE(arr) (int)(sizeof(arr) / sizeof(arr[0]))
/* #define gettid() syscall(__NR_gettid) */
#define gettid() (0)

/*ECIES*/

typedef enum curve_name_t {
    P_CURVE_256 = 0,
    P_CURVE_384,
    P_CURVE_521,
    P_CURVE_SM2,
    X_CURVE_25519,
    X_CURVE_448,
    CURVE_TYPE_MAX,
} curve_name;

typedef struct {
	uint32_t 	kdf_hash_type;	
	uint32_t 	hmac_hash_type;
	uint32_t	hmac_key_len;
	uint32_t 	kdf_share_info_len;
	uint32_t 	hmac_share_info_len;
} ECIES_TEST_VECTOR;

int32_t get_random(void *buf, size_t len);
uint32_t get_random_number(uint32_t max_number);

int test_sm9_encrypt_decrypt(uint8_t *id, size_t id_len, uint8_t *pt, size_t pt_len);
int test_sm9_sign_verify(uint8_t *id, size_t id_len, uint8_t *msg, size_t msg_len);
int test_sm9_keyexchange(uint8_t *id1, size_t id1_len, uint8_t *id2, size_t id2_len, int derive_key_len);
int test_ecies_encrypt_decrypt(ECIES_TEST_VECTOR *test_vector, curve_name curve, uint8_t *pt, size_t pt_len);
int test_gmac(hb_gmac_config *gmac_config, const uint8_t *key, uint32_t keylen, 
					uint8_t *message, size_t msg_len, const uint8_t *std_mac, size_t std_mac_len);
int test_get_trng(void *buf, size_t len);


