/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file
 * @brief       header file template
 * @details     header file to reference
 * @todo
 * @author      @horizon.ai
 * @date        2022-11-12
 * @version     v1.0.0
 */

#ifndef HSM_PKG_PARASE_H_
#define HSM_PKG_PARASE_H_

#include <stdint.h>

#define HSM_SUCCESS 0

#define SECTION_UNAVALABLE 0
#define SECTION_AVALABLE 1
#define MAX_SECTION_NUM 4

#define GCMTAG_BYTES  (96/8)

enum section_id_t {
	SCZ_FW_ID = 1,
	KMW_FW_ID,
	USERLIST_ID,
	SECTION_ID_MAX
};

struct sec_info_t {
	uint32_t status;
	uintptr_t cv_offset;
	uint32_t section_id;
	uintptr_t cv_tag_offset;
	uintptr_t iv_tag_offset;
	uint32_t cv_dst_offset;
	uint32_t cv_size;
};

struct sec_gcm_tag_t {
	uint32_t status;
	uint32_t tag_len;
	uint8_t tag[GCMTAG_BYTES];
};

struct hsmfw_info_t {
	uintptr_t hsm_addr;
	uintptr_t hsm_paddr;
	uint32_t hsm_size;
	struct sec_info_t hsm_sec_info[MAX_SECTION_NUM];
};

struct cert_info_t {
	uintptr_t cert_addr;
	uintptr_t cert_paddr;
	uint32_t cert_size;
};

struct hsmpkg_info_t {
	uintptr_t pkg_addr;
	uint32_t pkg_size;
	struct cert_info_t cert_info;
	struct hsmfw_info_t hsmfw_info;
};

struct hsmpkg_header_t {
	uint32_t hsmfw_offset;
	uint32_t hsmfw_size;
	uint32_t cert_offset;
	uint32_t cert_size;
};


int32_t hsm_pkg_parase(struct hsmpkg_info_t *pkg_info, uintptr_t hsm_pkg_addr, uint32_t hsm_pkg_size);
int32_t hsm_fw_parase(struct hsmfw_info_t *hsmfw_info, uintptr_t hsm_fw_addr, uint32_t hsm_fw_size);

#endif /*HSM_PKG_PARASE_H_*/
