/************************************************************************
 * FILE         : oem_sa.h
 * SW-COMPONENT : sec_service
 * DESCRIPTION  : header of data storage
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef TA_SEC_SERVICE_OEM_SA_H_
#define TA_SEC_SERVICE_OEM_SA_H_

#include <inttypes.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#define OEM_SA_CONSTANT_SIZE 5
#define OEM_SA_SEED_SIZE 3
#define OEM_SA_RESPONSE_SIZE 3
#define CONSTANT_19 0x11
#define CONSTANT_01 0x12
#define CONSTANT_05 0x13
#define OEM_ZK 0x01
#define OEM_LK 0x02
#define OEM_SA_KEY_SIZE 16

void GetSecurityConstant(uint32_t storage_type, uint32_t key_id,
                         uint8_t constant_buf[]);

void CalculateSAKey(uint8_t seed[], uint8_t constant[], uint8_t key[]);

void LoadChallengeBits(uint8_t seed[], uint8_t constant[], uint8_t CB[]);
void LoadInitialValue(uint32_t init_value, uint8_t A[]);
void GenerateResponseByte(uint8_t C[], uint8_t key[]);

TEE_Result VerifyOemSAKey(uint32_t storage_type, uint32_t key_id,
                          uint32_t oem_id, uint8_t *data_input,
                          uint32_t data_len);
TEE_Result VerifyZKSAKey(uint32_t storage_type, uint32_t key_id,
                         uint8_t *data_input, uint32_t data_len);
TEE_Result VerifyAesCmacResponse(uint32_t storage_type, uint32_t key_id,
                                 uint8_t *data_input, uint32_t data_len);
int GenerateAesCmac(uint8_t *seed, uint32_t seed_len, uint8_t *key,
                    uint32_t key_len, uint8_t *cmac, uint32_t *cmac_size);
uint8_t GetSecurityAccessKey(uint32_t storage_type, uint32_t key_id,
                             uint8_t *key, uint32_t key_len, const char *label);

#endif  // TA_SEC_SERVICE_OEM_SA_H_
