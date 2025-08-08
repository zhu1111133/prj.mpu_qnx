#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "cJSON.h"
#include "file_proc.h"
#include "crc32.h"

#define PTR_CHECK(Ptr)                                                                                                 \
    do {                                                                                                                  \
        if (Ptr == NULL) {                                                                                                              \
            printf("%s %d:Ptr is NULL\n", __func__, __LINE__);                                               \
            return EFUSEMAP_PARSE_FAILED;                                                                     \
        }                                                                                                              \
    } while (0)

#define JSON_TYPE_CHECK(Jsonname, Jsonptr, Type)                                                                                                 \
    do {                                                                                                                  \
        if ((Jsonptr->type & (Type)) == 0) {                                                                                                              \
            printf("%s %d: %s type error, should be %d, not %d\n", __func__, __LINE__, Jsonname, Type, Jsonptr->type);                                               \
            return EFUSEMAP_PARSE_FAILED;                                                                     \
        }                                                                                                              \
    } while (0)


#define EndianSw32(A)        ((((uint32_t)(A) & 0xff000000) >> 24) | \
                               (((uint32_t)(A) & 0x00ff0000) >> 8) | \
                               (((uint32_t)(A) & 0x0000ff00) << 8) | \
                               (((uint32_t)(A) & 0x000000ff) << 24))

#define CHIP_TYPE_FIPS  (0u)
#define CHIP_TYPE_OSCCA (1u)

#define HCK_BANK_NUM	(4U)
#define HUK_BANK_NUM	(4U)
#define HRK_BANK_NUM	(8U)
#define FLAGRegin_BANK	(1U)
#define HORIZON_LOCK_BANK	(4U)
#define CUSTOMER_BANK_NUM  (47)

#define EFUSEMAP_JSON_FILE "efuse_keyregion.json"

#define CUSTOMER_STARTBANK_NUM  (65)
#define KEY_REGION_SIZE (16u)
#define KEY_REGION_BANKNUM (4u)
#define KEY_REGION_NUMMAX (9u)
#define HRK_REGION_SIZE (32u)
#define HCK_REGION_SIZE (16u)

#define EFUSEMAP_PARSE_SUCCESS (0)
#define EFUSEMAP_PARSE_FAILED  (-1)

#define LOCK_H_BANK_BITS (13u)
#define LOCK_H_REGION_BITS (10u)

#define EFUSEMAP_CONF_105_BANK     (105u - CUSTOMER_STARTBANK_NUM)
#define EFUSEMAP_CONF_106_BANK     (106u - CUSTOMER_STARTBANK_NUM)
#define EFUSEMAP_CONF_107_BANK     (107u - CUSTOMER_STARTBANK_NUM)
#define EFUSEMAP_CONF_CRC_BANK     (108u - CUSTOMER_STARTBANK_NUM)
#define EFUSEMAP_CONF_CRCMASK_BANK (109u - CUSTOMER_STARTBANK_NUM)

#define EFUSEMAP_LOCK_BANK_L (CUSTOMER_BANK_NUM - 2)
#define EFUSEMAP_LOCK_BANK_H (CUSTOMER_BANK_NUM - 1)

#define CONF_CRC_START_BANK (65u - CUSTOMER_STARTBANK_NUM)
#define CONF_CRC_END_BANK   (107u - CUSTOMER_STARTBANK_NUM)
#define CONF_CRC_BANKNUMS   (CONF_CRC_END_BANK - CONF_CRC_START_BANK + 1)

#define SECURE_CSIGHT_AUTH_PW_START_BANK       (65u - CUSTOMER_STARTBANK_NUM)
#define SECURE_CSIGHT_AUTH_PW_BANK_NUM         (4u)
#define SECURE_CSIGHT_AUTH_PW_OSCCA_CRC_BANK   (81u - CUSTOMER_STARTBANK_NUM)

#define NORMAL_CSIGHT_AUTH_PW_START_BANK       (69u - CUSTOMER_STARTBANK_NUM)
#define NORMAL_CSIGHT_AUTH_PW_BANK_NUM         (4u)
#define NORMAL_CSIGHT_AUTH_PW_OSCCA_CRC_BANK   (82u - CUSTOMER_STARTBANK_NUM)

#define KTK_START_BANK                         (73u - CUSTOMER_STARTBANK_NUM)
#define KTK_BANK_NUM                           (4u)
#define KTK_OSCCA_CRC_BANK                     (83u - CUSTOMER_STARTBANK_NUM)

#define OSCCA_CRC_REGION_NUM (4u)

#define BANK_BITS (32u)
#define BANK_BYTES (BANK_BITS / 8)

#define HUK_LOCK_MASK 0x003c0000
#define HRK_LOCK_MASK 0x3fc00000

static uint32_t chip_type_flag;
static uint32_t crc_status_flag = 0;
static uint32_t crcmask_status_flag = 0;

static void printf_hex(char* title, unsigned char* buf, unsigned long lenth)
{
       unsigned long i;
       printf("title:%s, hex size %ld\n",title, lenth);
       for(i = 0; i < lenth; i++) {
               printf("%02x ", buf[i]);
               if( (i + 1) % 32 == 0)
                       printf("\n");
       }
       printf("\n");
}

static uint32_t efusemap_region_lock(uint32_t *efusemap, uint32_t region_num)
{
	if (region_num <= 7)
	{
		efusemap[EFUSEMAP_LOCK_BANK_L] |= 0xf << (region_num << 2);
	} else if ((8 == region_num) || (9 == region_num)) {
		efusemap[EFUSEMAP_LOCK_BANK_H] |= 0xf << ((region_num-8) << 2);
	}

	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_bank_lock(uint32_t *efusemap, uint32_t bank_num)
{
	uint32_t lock_bit;
	if(bank_num < EFUSEMAP_CONF_105_BANK || bank_num > EFUSEMAP_CONF_CRCMASK_BANK) {
		printf("%s %d:lock bit failed! bank_num %d\n", __func__, __LINE__, bank_num);
		return EFUSEMAP_PARSE_FAILED;
	}
	lock_bit = bank_num - BANK_BITS;
	efusemap[EFUSEMAP_LOCK_BANK_H] |= 1 << lock_bit;

	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_keystr_to_buf(char* keystr, uint32_t *keybuf)
{
	char* str_ptr = keystr;
	uint32_t cnt = 0;
	uint32_t val;
	union efusebank_u{
		uint32_t bank[KEY_REGION_BANKNUM];
		uint8_t bytes[KEY_REGION_SIZE];
	} efusebank;

	str_ptr = strsep(&keystr, ",");
	while (sscanf(str_ptr, "0x%x", &val) == 1) {
		assert(val <= 0xff);
		efusebank.bytes[cnt] = val;
		str_ptr = strsep(&keystr, ",");
		if(str_ptr == NULL)
			break;
		while(*str_ptr == ' ' || *str_ptr == '\t') {
			str_ptr++;
		}
		cnt++;
	}
	if(cnt != KEY_REGION_SIZE - 1) {
		printf("%s %d:failed!\n", __func__, __LINE__);
		return EFUSEMAP_PARSE_FAILED;
	}
	for(cnt = 0; cnt < KEY_REGION_BANKNUM; cnt++) {
		keybuf[cnt] = EndianSw32(efusebank.bank[cnt]);
	}
	printf("keybuf 0x%x 0x%x 0x%x 0x%x\n", keybuf[0], keybuf[1], keybuf[2], keybuf[3]);
	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_flagstr_to_buf(char* keystr, uint32_t *keybuf)
{
	char* str_ptr = keystr;
	uint32_t val;
	if (sscanf(str_ptr, "0x%x", &val) != 1) {
		printf("%s %d:failed!\n", __func__, __LINE__);
		return EFUSEMAP_PARSE_FAILED;
	}
	assert(val <= 0xff);
	*keybuf = EndianSw32(val);
	printf("flagbuf 0x%x\n", *keybuf);
	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_keyregion_keystr(cJSON* KeyRegionArr, uint32_t *efusemap, uint32_t region_num)
{
	cJSON* KeyStr;
	cJSON* Lock;
	uint32_t res;
	KeyStr = cJSON_GetObjectItem(KeyRegionArr, "KeyStr");
	PTR_CHECK(KeyStr);
	JSON_TYPE_CHECK("KeyStr", KeyStr, cJSON_String);
	printf("key: %s\n", KeyStr->valuestring);
	res = efusemap_parse_keystr_to_buf(KeyStr->valuestring, &efusemap[region_num * KEY_REGION_BANKNUM]);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("write key str to buf failed\n");
		return res;
	}
	Lock = cJSON_GetObjectItem(KeyRegionArr, "Lock");
	PTR_CHECK(Lock);
	JSON_TYPE_CHECK("Lock", Lock, cJSON_False | cJSON_True);
	printf("Lock: %d, type 0x%x\n", Lock->valueint,  Lock->type);
	if(Lock->valueint != 0) {
		res = efusemap_region_lock(efusemap, region_num);
		if(res != EFUSEMAP_PARSE_SUCCESS) {
			printf("write key str to buf failed\n");
			return res;
		}
	}
	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_keyregion_index(cJSON* KeyRegionArr, uint32_t *efusemap, uint32_t region_num)
{
	cJSON* Index;
	cJSON* Lock;
	uint32_t res;

	Index = cJSON_GetObjectItem(KeyRegionArr, "Index0");
	PTR_CHECK(Index);
	JSON_TYPE_CHECK("Index", Index, cJSON_String);
	printf("Index0: %s\n", Index->valuestring);
	if(sscanf(Index->valuestring, "0x%x", &efusemap[region_num * KEY_REGION_BANKNUM]) != 1) {
		printf("%s %d:failed!\n", __func__, __LINE__);
		return EFUSEMAP_PARSE_FAILED;
	}
	Index = cJSON_GetObjectItem(KeyRegionArr, "Index1");
	PTR_CHECK(Index);
	JSON_TYPE_CHECK("Index", Index, cJSON_String);
	printf("Index1: %s\n", Index->valuestring);
	if(sscanf(Index->valuestring, "0x%x", &efusemap[region_num * KEY_REGION_BANKNUM + 1]) != 1) {
		printf("%s %d:failed!\n", __func__, __LINE__);
		return EFUSEMAP_PARSE_FAILED;
	}
	Index = cJSON_GetObjectItem(KeyRegionArr, "Index2");
	PTR_CHECK(Index);
	JSON_TYPE_CHECK("Index", Index, cJSON_String);
	printf("Index2: %s\n", Index->valuestring);
	if(sscanf(Index->valuestring, "0x%x", &efusemap[region_num * KEY_REGION_BANKNUM + 2]) != 1) {
		printf("%s %d:failed!\n", __func__, __LINE__);
		return EFUSEMAP_PARSE_FAILED;
	}
	Index = cJSON_GetObjectItem(KeyRegionArr, "Index3");
	PTR_CHECK(Index);
	JSON_TYPE_CHECK("Index", Index, cJSON_String);
	printf("Index3: %s\n", Index->valuestring);
	if(sscanf(Index->valuestring, "0x%x", &efusemap[region_num * KEY_REGION_BANKNUM + 3]) != 1) {
		printf("%s %d:failed!\n", __func__, __LINE__);
		return EFUSEMAP_PARSE_FAILED;
	}
	Lock = cJSON_GetObjectItem(KeyRegionArr, "Lock");
	PTR_CHECK(Lock);
	JSON_TYPE_CHECK("Lock", Lock, cJSON_False | cJSON_True);
	if(Lock->valueint != 0) {
		res = efusemap_region_lock(efusemap, region_num);
		if(res != EFUSEMAP_PARSE_SUCCESS) {
			printf("%s %d:efuse region lock failed, region %d\n", __func__, __LINE__, region_num);
			return res;
		}
	}
	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_hukregion_keystr(cJSON* hukRegionArr, uint32_t *efusemap)
{
	cJSON* KeyStr;
	uint32_t res;
	KeyStr = cJSON_GetObjectItem(hukRegionArr, "KeyStr");
	PTR_CHECK(KeyStr);
	JSON_TYPE_CHECK("KeyStr", KeyStr, cJSON_String);
	printf("key: %s\n", KeyStr->valuestring);
	res = efusemap_parse_keystr_to_buf(KeyStr->valuestring, efusemap);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("write key str to buf failed\n");
		return res;
	}

	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_hrkstr_to_buf(char* keystr, uint32_t *keybuf)
{
	char* str_ptr = keystr;
	uint32_t cnt = 0;
	uint32_t val;
	union efusebank_u{
		uint32_t bank[HRK_BANK_NUM];
		uint8_t bytes[HRK_REGION_SIZE];
	} efusebank;

	str_ptr = strsep(&keystr, ",");
	while (sscanf(str_ptr, "0x%x", &val) == 1) {
		assert(val <= 0xff);
		efusebank.bytes[cnt] = val;
		str_ptr = strsep(&keystr, ",");
		if(str_ptr == NULL)
			break;
		while(*str_ptr == ' ' || *str_ptr == '\t') {
			str_ptr++;
		}
		cnt++;
	}
	if(cnt != HRK_REGION_SIZE - 1) {
		printf("%s %d:failed!\n", __func__, __LINE__);
		return EFUSEMAP_PARSE_FAILED;
	}
	for(cnt = 0; cnt < HRK_BANK_NUM; cnt++) {
		keybuf[cnt] = EndianSw32(efusebank.bank[cnt]);
	}
	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_hrkregion_keystr(cJSON* hukRegionArr, uint32_t *efusemap)
{
	cJSON* KeyStr;
	uint32_t res;
	KeyStr = cJSON_GetObjectItem(hukRegionArr, "KeyStr");
	PTR_CHECK(KeyStr);
	JSON_TYPE_CHECK("KeyStr", KeyStr, cJSON_String);
	printf("hrk: %s\n", KeyStr->valuestring);
	res = efusemap_parse_hrkstr_to_buf(KeyStr->valuestring, efusemap);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("write key str to buf failed\n");
		return res;
	}

	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_hukregion(cJSON* KeyRegion, uint32_t *efusemap)
{
	cJSON* RegionType;
	cJSON* region_arr;
	uint32_t arr_size;
	uint32_t res;
	cJSON* Lock;
	uint32_t *HorizonLockFlagAddr;

	arr_size = cJSON_GetArraySize(KeyRegion);
	if (arr_size != 1) {
		printf("%s arr_size=%d\n", __func__, arr_size);
		return EFUSEMAP_PARSE_FAILED;
	}

	region_arr = cJSON_GetArrayItem(KeyRegion, 0);
	PTR_CHECK(region_arr);

	RegionType = cJSON_GetObjectItem(region_arr, "RegionType");
	PTR_CHECK(RegionType);
	JSON_TYPE_CHECK("RegionType", RegionType, cJSON_String);

	if(strcmp(RegionType->valuestring, "KeyStr") != 0) {
		printf("%s %d:RegionType %s should be KeyStr\n", __func__, __LINE__, RegionType->valuestring);
		return EFUSEMAP_PARSE_FAILED;
	}

	Lock = cJSON_GetObjectItem(region_arr, "Lock");
	PTR_CHECK(Lock);
	JSON_TYPE_CHECK("Lock", Lock, cJSON_False | cJSON_True);
	printf("huk lock %d\n", Lock->valueint);

	if (Lock->valueint != 0) {
		HorizonLockFlagAddr = efusemap + HUK_BANK_NUM + FLAGRegin_BANK + HRK_BANK_NUM + HCK_BANK_NUM;
		HorizonLockFlagAddr[1] |= HUK_LOCK_MASK;
	}

	res = efusemap_parse_hukregion_keystr(region_arr, efusemap);
	return res;
}

static uint32_t efusemap_parse_hrkregion(cJSON* KeyRegion, uint32_t *efusemap)
{
	cJSON* RegionType;
	cJSON* region_arr;
	uint32_t arr_size;
	uint32_t res;
	cJSON* Lock;
	uint32_t *HorizonLockFlagAddr;

	arr_size = cJSON_GetArraySize(KeyRegion);
	if (arr_size != 1) {
		printf("%s arr_size=%d\n", __func__, arr_size);
		return EFUSEMAP_PARSE_FAILED;
	}

	region_arr = cJSON_GetArrayItem(KeyRegion, 0);
	PTR_CHECK(region_arr);

	RegionType = cJSON_GetObjectItem(region_arr, "RegionType");
	PTR_CHECK(RegionType);
	JSON_TYPE_CHECK("RegionType", RegionType, cJSON_String);

	if(strcmp(RegionType->valuestring, "KeyStr") != 0) {
		printf("%s %d:RegionType %s should be KeyStr\n", __func__, __LINE__, RegionType->valuestring);
		return EFUSEMAP_PARSE_FAILED;
	}

	Lock = cJSON_GetObjectItem(region_arr, "Lock");
	PTR_CHECK(Lock);
	JSON_TYPE_CHECK("Lock", Lock, cJSON_False | cJSON_True);
	printf("hrk lock %d\n", Lock->valueint);

	if (Lock->valueint != 0) {
		HorizonLockFlagAddr = efusemap + HRK_BANK_NUM + HCK_BANK_NUM;
		HorizonLockFlagAddr[1] |= HRK_LOCK_MASK;
	}

	res = efusemap_parse_hrkregion_keystr(region_arr, efusemap);
	return res;
}

static uint32_t efusemap_parse_flagregion_keystr(cJSON* flagRegionArr, uint32_t *flagAddr)
{
	cJSON* KeyStr;
	uint32_t res;
	KeyStr = cJSON_GetObjectItem(flagRegionArr, "KeyStr");
	PTR_CHECK(KeyStr);
	JSON_TYPE_CHECK("KeyStr", KeyStr, cJSON_String);
	printf("flag: %s\n", KeyStr->valuestring);
	res = efusemap_parse_flagstr_to_buf(KeyStr->valuestring, flagAddr);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("write key str to buf failed\n");
		return res;
	}

	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_flagregion(cJSON* FlagRegion, uint32_t *flagAddr)
{
	cJSON* RegionType;
	cJSON* region_arr;
	uint32_t arr_size;
	uint32_t res;

	arr_size = cJSON_GetArraySize(FlagRegion);
	if (arr_size != 1) {
		printf("%s arr_size=%d\n", __func__, arr_size);
		return EFUSEMAP_PARSE_FAILED;
	}

	region_arr = cJSON_GetArrayItem(FlagRegion, 0);
	PTR_CHECK(region_arr);

	RegionType = cJSON_GetObjectItem(region_arr, "RegionType");
	PTR_CHECK(RegionType);
	JSON_TYPE_CHECK("RegionType", RegionType, cJSON_String);

	if(strcmp(RegionType->valuestring, "KeyStr") != 0) {
		printf("%s %d:RegionType %s should be KeyStr\n", __func__, __LINE__, RegionType->valuestring);
		return EFUSEMAP_PARSE_FAILED;
	}

	res = efusemap_parse_flagregion_keystr(region_arr, flagAddr);
	return res;
}

static uint32_t efusemap_parse_keyregion(cJSON* KeyRegion, uint32_t *efusemap)
{
	cJSON* RegionNum;
	cJSON* RegionType;
	cJSON* region_arr;
	uint32_t arr_size;
	uint32_t res;

	arr_size = cJSON_GetArraySize(KeyRegion);
	printf("%s arr_size=%d\n", __func__, arr_size);
	for (int i = 0; i < arr_size; ++i)
	{
		region_arr = cJSON_GetArrayItem(KeyRegion, i);
		PTR_CHECK(region_arr);
		RegionNum = cJSON_GetObjectItem(region_arr, "RegionNum");
		PTR_CHECK(RegionNum);
		JSON_TYPE_CHECK("RegionNum", RegionNum, cJSON_Number);

		if(RegionNum->valueint > KEY_REGION_NUMMAX) {
			printf("%s %d:key region num overflow, num %d should less than %d\n",
				__func__, __LINE__, RegionNum->valueint, KEY_REGION_NUMMAX);
			return EFUSEMAP_PARSE_FAILED;
		}

		RegionType = cJSON_GetObjectItem(region_arr, "RegionType");
		PTR_CHECK(RegionType);
		JSON_TYPE_CHECK("RegionType", RegionType, cJSON_String);

		if(RegionNum->valueint == OSCCA_CRC_REGION_NUM && chip_type_flag == CHIP_TYPE_OSCCA) {
			if(strcmp(RegionType->valuestring, "OsccaCrc") == 0) {
				continue;
			} else {
				printf("%s %d:in oscca chip, %d bank will be store oscca crc value, type shoud be OsccaCrc, and value should be null in json\n",
					__func__, __LINE__, OSCCA_CRC_REGION_NUM);
				return EFUSEMAP_PARSE_FAILED;
			}
		}

		if(strcmp(RegionType->valuestring, "KeyStr") == 0) {
			res = efusemap_parse_keyregion_keystr(region_arr, efusemap, RegionNum->valueint);
		} else if(strcmp(RegionType->valuestring, "Index") == 0) {
			res = efusemap_parse_keyregion_index(region_arr, efusemap, RegionNum->valueint);
		} else {
			printf("region should be KeyStr or Index\n");
			return EFUSEMAP_PARSE_FAILED;
		}

	}
	return res;
}

static uint32_t efusemap_parse_confbank(cJSON* ConfRegionArr, const char* confbank_name, uint32_t confbank_num, uint32_t *efusemap)
{
	cJSON* RegionElement;
	cJSON* Lock;
	uint32_t res = EFUSEMAP_PARSE_SUCCESS;;
	RegionElement = cJSON_GetObjectItem(ConfRegionArr, confbank_name);
	if(RegionElement != NULL) {
		JSON_TYPE_CHECK(confbank_name, RegionElement, cJSON_String);
		if(sscanf(RegionElement->valuestring, "0x%x", &efusemap[confbank_num]) != 1) {
			printf("%s %d:failed!\n", __func__, __LINE__);
			return EFUSEMAP_PARSE_FAILED;
		}
		Lock = cJSON_GetObjectItem(ConfRegionArr, "Lock");
		PTR_CHECK(Lock);
		JSON_TYPE_CHECK("Lock", Lock, cJSON_False | cJSON_True);
		if(Lock->valueint != 0) {
			res = efusemap_bank_lock(efusemap, confbank_num);
			if(res != EFUSEMAP_PARSE_SUCCESS) {
				printf("%s %d:efuse bank lock failed, region %d\n", __func__, __LINE__, confbank_num);
				return res;
			}
		}
	} else {
		res = EFUSEMAP_PARSE_SUCCESS;
	}
	return res;
}

static uint32_t efusemap_parse_confbank_crc(cJSON* ConfRegionArr, uint32_t *efusemap)
{
	cJSON* RegionElement;
	cJSON* Lock;
	uint32_t res = EFUSEMAP_PARSE_SUCCESS;;
	RegionElement = cJSON_GetObjectItem(ConfRegionArr, "CustomerCrcFillStatus");
	if(RegionElement != NULL) {
		JSON_TYPE_CHECK("CustomerCrcFillStatus", RegionElement, cJSON_String);
		if(memcmp(RegionElement->valuestring, "Enable", sizeof("Enable")) == 0) {
			crc_status_flag = true;
		}
		Lock = cJSON_GetObjectItem(ConfRegionArr, "Lock");
		PTR_CHECK(Lock);
		JSON_TYPE_CHECK("Lock", Lock, cJSON_False | cJSON_True);
		if(Lock->valueint != 0) {
			res = efusemap_bank_lock(efusemap, EFUSEMAP_CONF_CRC_BANK);
			if(res != EFUSEMAP_PARSE_SUCCESS) {
				printf("%s %d:efuse bank lock failed, region %d\n", __func__, __LINE__, EFUSEMAP_CONF_CRC_BANK);
				return res;
			}
		}
	} else {
		res = EFUSEMAP_PARSE_SUCCESS;
	}
	return res;
}

static uint32_t efusemap_parse_confbank_crcmask(cJSON* ConfRegionArr, uint32_t *efusemap)
{
	cJSON* RegionElement;
	cJSON* Lock;
	uint32_t res = EFUSEMAP_PARSE_SUCCESS;;
	RegionElement = cJSON_GetObjectItem(ConfRegionArr, "CustomerCrcMaskStatus");
	if(RegionElement != NULL) {
		JSON_TYPE_CHECK("CustomerCrcMaskStatus", RegionElement, cJSON_String);
		if(memcmp(RegionElement->valuestring, "Enable", sizeof("Enable")) == 0) {
			crcmask_status_flag = true;
		}
		Lock = cJSON_GetObjectItem(ConfRegionArr, "Lock");
		PTR_CHECK(Lock);
		JSON_TYPE_CHECK("Lock", Lock, cJSON_False | cJSON_True);
		if(Lock->valueint != 0) {
			res = efusemap_bank_lock(efusemap, EFUSEMAP_CONF_CRCMASK_BANK);
			if(res != EFUSEMAP_PARSE_SUCCESS) {
				printf("%s %d:efuse bank lock failed, region %d\n", __func__, __LINE__, EFUSEMAP_CONF_CRC_BANK);
				return res;
			}
		}
	} else {
		res = EFUSEMAP_PARSE_SUCCESS;
	}
	return res;
}

static uint32_t efusemap_parse_confregion(cJSON* ConfRegion, uint32_t *efusemap)
{
	cJSON* region_arr;
	uint32_t arr_size;
	uint32_t res;

	arr_size = cJSON_GetArraySize(ConfRegion);
	for (int i = 0; i < arr_size; ++i)
	{
		region_arr = cJSON_GetArrayItem(ConfRegion, i);
		PTR_CHECK(region_arr);

		res  = efusemap_parse_confbank(region_arr, "CustomerConfBank105", EFUSEMAP_CONF_105_BANK, efusemap);
		res |= efusemap_parse_confbank(region_arr, "CustomerConfBank106", EFUSEMAP_CONF_106_BANK, efusemap);
		res |= efusemap_parse_confbank(region_arr, "CustomerConfBank107", EFUSEMAP_CONF_107_BANK, efusemap);
		res |= efusemap_parse_confbank_crc(region_arr, efusemap);
		res |= efusemap_parse_confbank_crcmask(region_arr, efusemap);
		if(res != EFUSEMAP_PARSE_SUCCESS) {
			printf("%s %d:efuse conf bank parse failed\n", __func__, __LINE__);
			return res;
		}
	}
	return res;

}

static uint32_t efusemap_parse_fill_oscca_crc(uint32_t *efusemap)
{
	uint32_t crc;
	crc = crc32(0, (uint8_t*)(efusemap + SECURE_CSIGHT_AUTH_PW_START_BANK),
					SECURE_CSIGHT_AUTH_PW_BANK_NUM * BANK_BYTES);
	printf(" secure csight CRC: Banks %d, val 0x%x\n", SECURE_CSIGHT_AUTH_PW_OSCCA_CRC_BANK, crc);
	efusemap[SECURE_CSIGHT_AUTH_PW_OSCCA_CRC_BANK] = crc;

	crc = crc32(0, (uint8_t*)(efusemap + NORMAL_CSIGHT_AUTH_PW_START_BANK),
					NORMAL_CSIGHT_AUTH_PW_BANK_NUM * BANK_BYTES);
	printf(" secure csight CRC: Banks %d, val 0x%x\n", NORMAL_CSIGHT_AUTH_PW_OSCCA_CRC_BANK, crc);
	efusemap[NORMAL_CSIGHT_AUTH_PW_OSCCA_CRC_BANK] = crc;

	crc = crc32(0, (uint8_t*)(efusemap + KTK_START_BANK),
					KTK_BANK_NUM * BANK_BYTES);
	printf(" secure csight CRC: Banks %d, val 0x%x\n", KTK_OSCCA_CRC_BANK, crc);
	efusemap[KTK_OSCCA_CRC_BANK] = crc;

	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_fill_crcbank(uint32_t *efusemap)
{
	uint32_t crc;
	crc = crc32(0, (uint8_t*)efusemap, CONF_CRC_BANKNUMS * BANK_BYTES);
	printf("CRC: Banks %d, val 0x%x\n", CONF_CRC_BANKNUMS, crc);
	efusemap[EFUSEMAP_CONF_CRC_BANK] = crc;
	return EFUSEMAP_PARSE_SUCCESS;
}

static uint32_t efusemap_parse_crc(uint32_t *efusemap)
{
	uint32_t res;

	if(crc_status_flag == false && crcmask_status_flag == true) {
		printf("%s %d:error:status conflict, if crc mask enable, crcmask must be enable\n", __func__, __LINE__);
		return EFUSEMAP_PARSE_FAILED;
	}

	if(crc_status_flag == true && crcmask_status_flag == false) {
		printf("%s %d:warn:crc is enable, but crcmask is disable, crc value is invalid\n", __func__, __LINE__);
	}

	if(crc_status_flag == true) {
		res = efusemap_parse_fill_crcbank(efusemap);
		if(res != EFUSEMAP_PARSE_SUCCESS) {
			printf("%s %d:efuse fill crc failed\n", __func__, __LINE__);
			return res;
		}
	}

	if(crcmask_status_flag == true) {
		efusemap[EFUSEMAP_CONF_CRCMASK_BANK] = 0xFF;
	}

	if(chip_type_flag == CHIP_TYPE_OSCCA) {
		res = efusemap_parse_fill_oscca_crc(efusemap);
		if(res != EFUSEMAP_PARSE_SUCCESS) {
			printf("%s %d:efuse fill crcmask failed\n", __func__, __LINE__);
			return res;
		}
	}
	return EFUSEMAP_PARSE_SUCCESS;
}

int main()
{
	static uint32_t efusemap[CUSTOMER_BANK_NUM + HUK_BANK_NUM + FLAGRegin_BANK + HRK_BANK_NUM + HCK_BANK_NUM + HORIZON_LOCK_BANK] = {0};
	char* json_buf;
	uint32_t json_size;
	cJSON* efuse_json;
	cJSON* ChipType;
	cJSON* HUKRegion;
	cJSON* HRKRegion;
	cJSON* FLAGRegion;
	cJSON* KeyRegion;
	cJSON* ConfRegion;
	uint32_t res;
	uint32_t *HukAddr;
	uint32_t *HrkAddr;
	uint32_t *FlagAddr;
	uint32_t *HorizonLockFlagAddr;

	memset(efusemap, 0, sizeof(efusemap));
	printf("efusemap size = %ld\n", sizeof(efusemap));

	json_buf = (char*)file_read_alloc(EFUSEMAP_JSON_FILE, &json_size);
	PTR_CHECK(json_buf);
	efuse_json = cJSON_Parse(json_buf);
	PTR_CHECK(efuse_json);

	ChipType = cJSON_GetObjectItem(efuse_json, "ChipType");
	PTR_CHECK(ChipType);
	JSON_TYPE_CHECK("ChipType", ChipType, cJSON_String);
	if(memcmp(ChipType->valuestring, "Fips", strlen("Fips")) == 0) {
		chip_type_flag = CHIP_TYPE_FIPS;
	} else if (memcmp(ChipType->valuestring, "Oscca", strlen("Oscca")) == 0) {
		chip_type_flag = CHIP_TYPE_OSCCA;
	} else {
		printf("%s %d:type should be Fips or Oscca!\n", __func__, __LINE__);
	}

	KeyRegion = cJSON_GetObjectItem(efuse_json, "KeyRegion");
	PTR_CHECK(KeyRegion);
	JSON_TYPE_CHECK("KeyRegion", KeyRegion, cJSON_Array);
	res = efusemap_parse_keyregion(KeyRegion, efusemap);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("%s %d:efuse map parse failed\n", __func__, __LINE__);
		return res;
	}

	ConfRegion = cJSON_GetObjectItem(efuse_json, "ConfRegion");
	PTR_CHECK(ConfRegion);
	JSON_TYPE_CHECK("ConfRegion", ConfRegion, cJSON_Array);
	res = efusemap_parse_confregion(ConfRegion, efusemap);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("%s %d:efuse map parse failed\n", __func__, __LINE__);
		return res;
	}

	res = efusemap_parse_crc(efusemap);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("%s %d:efuse map parse crc failed\n", __func__, __LINE__);
		return res;
	}

	HukAddr = efusemap + CUSTOMER_BANK_NUM;

	HUKRegion = cJSON_GetObjectItem(efuse_json, "HUKRegion");
	PTR_CHECK(HUKRegion);
	JSON_TYPE_CHECK("HUKRegion", HUKRegion, cJSON_Array);
	res = efusemap_parse_hukregion(HUKRegion, HukAddr);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("%s %d:efuse map parse huk failed\n", __func__, __LINE__);
		return res;
	}

	FlagAddr = efusemap + CUSTOMER_BANK_NUM + HUK_BANK_NUM;
	FLAGRegion = cJSON_GetObjectItem(efuse_json, "FLAGRegion");
	PTR_CHECK(FLAGRegion);
	JSON_TYPE_CHECK("FLAGRegion", FLAGRegion, cJSON_Array);
	res = efusemap_parse_flagregion(FLAGRegion, FlagAddr);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("%s %d:efuse map parse flag failed\n", __func__, __LINE__);
		return res;
	}

	HrkAddr = efusemap + CUSTOMER_BANK_NUM + HUK_BANK_NUM + FLAGRegin_BANK;

	HRKRegion = cJSON_GetObjectItem(efuse_json, "HRKRegion");
	PTR_CHECK(HRKRegion);
	JSON_TYPE_CHECK("HRKRegion", HRKRegion, cJSON_Array);
	res = efusemap_parse_hrkregion(HRKRegion, HrkAddr);
	if(res != EFUSEMAP_PARSE_SUCCESS) {
		printf("%s %d:efuse map parse hrk failed\n", __func__, __LINE__);
		return res;
	}

	printf_hex("efusemap", (uint8_t*)efusemap, sizeof(efusemap));

	for(int i=0; i < CUSTOMER_BANK_NUM; i++)
	{
		printf("bank[%d]:%x\n", i+65, ((uint32_t*)efusemap)[i]);
	}

	for(int i=0; i < HUK_BANK_NUM; i++)
	{
		printf("huk_bank[%d]:%x\n", i+50, HukAddr[i]);
	}

	for(int i=0; i < HRK_BANK_NUM; i++)
	{
		printf("hrk_bank[%d]:%x\n", i+54, HrkAddr[i]);
	}

	HorizonLockFlagAddr = efusemap + CUSTOMER_BANK_NUM + HUK_BANK_NUM + FLAGRegin_BANK + HRK_BANK_NUM + HCK_BANK_NUM;
	printf("horizon_lock_l:%x\n", HorizonLockFlagAddr[0]);
	printf("horizon_lock_h:%x\n", HorizonLockFlagAddr[1]);

	file_write("efuse_map.bin", (uint8_t*)efusemap, sizeof(efusemap));
	return 0;
}
