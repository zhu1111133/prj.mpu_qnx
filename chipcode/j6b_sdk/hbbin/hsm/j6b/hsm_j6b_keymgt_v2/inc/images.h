/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        images.h
 * @brief       header file template
 * @details     header file to reference
 * @todo        Pending Reviews
 * @author      peng.liu@horizon.ai
 * @date        2022-2-22
 * @version     v0.0.1
 */
#ifndef IMAGES_H_
#define IMAGES_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define ARRAY_SIZE(arr)             (sizeof(arr) / sizeof((arr)[0]))

#define IMG_NAME_MAX_LEN            64
#define KEYS_PATH_MAX_LEN           128
#define HSM_KM_HRK_MAX_BYTES         (32)
#define HSM_KM_HCK_MAX_BYTES         (16)
#define HSM_KM_HUK_MAX_BYTES         (16)
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
typedef unsigned char               uint8_t;
typedef signed char                 int8_t;
typedef unsigned short              uint16_t;
typedef signed short                int16_t;
typedef unsigned int                uint32_t;
typedef signed int                  int32_t;

enum image_tag_t {
	TAG_INVALID = 0,

	TAG_IVT = 0xD0,
	TAG_XSPICP,
	TAG_HSMFW,
	TAG_HSMRCA,
	TAG_KIMG,
	TAG_SBL,
	TAG_MISC,
	TAG_CMD
};

struct image_ivt_t {
	uint8_t  tag;
	uint8_t  rsvd1;
	uint16_t version;
	uint32_t xspicp_pos[2];
	uint32_t hsmfw_pos[2];
	uint32_t hsmrca_pos[3];
	uint32_t kimg_pos[3];
	uint32_t sbl_pos[3];
	uint32_t misc_pos;
#ifdef SOC_J6P
	uint32_t xspicp_r_pos;
	uint32_t hsmfw_r_pos;
	uint8_t  rsvd2[32];
#else
	uint8_t  rsvd2[40];
#endif
	uint32_t boot_cfg;
	uint32_t lifecycle_cfg;
	uint32_t crc_ref;
	uint8_t  mac_ref[16];
};
_Static_assert(sizeof(struct image_ivt_t) == 128, "size of struct image_ivt_t must be 128 bytes");

struct image_xspi_cp_t {
	uint8_t  tag;
	uint8_t  rsvd1;
	uint16_t version;
	uint8_t  cfg_param[168]; /* fill struct image_xspicp_t */
	uint32_t crc_ref;
	uint8_t  mac_ref[16];
	uint8_t  train_data[256];
};
_Static_assert(sizeof(struct image_xspi_cp_t) == 448, "size of struct image_xspi_cp_t must be 448 bytes");

struct image_header_t {
	uint8_t  tag;
	uint8_t  rsvd1;
	uint16_t version;
	uint32_t code_ofst;
	uint32_t code_len;
	uint32_t image_exec_addr;
	uint32_t code_entry_addr;
	uint32_t code_crc_ref;
	uint8_t  code_key[32];
	uint8_t  code_iv[16];
	uint8_t  code_mac_ref[16];
#ifdef SOC_J6P
	uint32_t hsig_ofst;
	uint32_t hsig_len;
	uint32_t hpubkey_ofst;
	uint32_t hpubkey_len;
	uint32_t csig_ofst;
	uint32_t csig_len;
	uint32_t cpubkey_ofst;
	uint32_t cpubkey_len;
	uint8_t  rsvd2[36];
#else
	uint8_t  rsvd2[68];
#endif
	uint32_t header_crc_ref;
	uint8_t  header_iv[16];
	uint8_t  header_mac_ref[16];
};
_Static_assert(sizeof(struct image_header_t) == 192, "size of struct image_header_t must be 192 bytes");

/* Command, total 64 bytes */
struct image_cmd_t {
	uint8_t  tag;
	uint8_t  rsvd1;
	uint16_t version;
	uint8_t  text[40];
	uint32_t crc_ref;
	uint8_t  mac_ref[16];
};
_Static_assert(sizeof(struct image_cmd_t) == 64, "size of struct image_cmd_t must be 64 bytes");

struct cmd_set_aon_reg_t {
	uint8_t  type;
	uint8_t  reg_idx;
	uint16_t reserved;
	uint32_t data;
	uint32_t mask;
};

struct cmd_load_image_t {
	uint8_t  type;
	uint8_t  img_tag;
	uint8_t  provision;
	uint8_t  reserved;
	uint32_t load_addr;
	uint32_t load_size;
};

struct inst_des_t {
	uint32_t type         : 2;  // [0..1]
	uint32_t profile      : 1;  // [2]
	uint32_t cmd          : 8;  // [3..10]
	uint32_t addr_bytes   : 3;  // [11..13]
	uint32_t dummy_cycles : 6;  // [14..19]
	uint32_t data_bytes   : 3;  // [20..22]
	uint32_t rsvd         : 9;  // [23..31]
};

_Static_assert(sizeof(struct inst_des_t) == 4, "size of struct inst_des_t must be 4 bytes");

/* 12 Bytes */
struct com_inst_t {
	//struct inst_des_t inst_des;   /* instruction description: cmd, addr len, data len, ... */
	uint32_t inst_des;
	uint8_t addr[4];              /* address */
	uint8_t wdata[4];             /* write data */
};

/* 4 Bytes */
struct flash_info_t {
	uint32_t type         : 2;    /* 0:nor, 1:hyper, 2:nand */
	uint32_t dqs_pin      : 1;    /* have dqs pin or not */
	uint32_t rst_pin      : 1;    /* have rst pin or not */
	uint32_t freq_sel     : 2;    /* cgm_xspi.sel */
	uint32_t freq_div     : 2;    /* cgm_xspi.div */
	uint32_t xspi_ds_en   : 1;
	uint32_t xspi_ds_val  : 4;
	uint32_t rd_del_sel   : 3;
	uint32_t dqs_drop_en  : 1;
	uint32_t cs_delay_en  : 1;
	uint32_t csda_delay   : 4;
	uint32_t cseot_delay  : 4;
	uint32_t cssot_delay  : 4;
	uint32_t reserved     : 2;
};
_Static_assert(sizeof(struct flash_info_t) == 4, "size of struct flash_info_t must be 4 bytes");


/* Total 4 + 12*10 + 16 + 18 = 158, must no more than 168 Bytes*/
#define CONF_INST_MAX_NUM         10
struct flash_xspicp_t {
	/* flash info */
	struct flash_info_t flash_info;

	/* xspi ctlr config*/
	struct com_inst_t conf_seq[CONF_INST_MAX_NUM];
	uint32_t global_seq_cfg;      /* for all */
	uint32_t read_seq_cfg0;       /* for nor flash */
	uint32_t read_seq_cfg1;       /* for nor flash */
	uint32_t read_seq_cfg2;       /* for hyper flash */

	/* training */
	uint32_t trn_data_pos;
	uint32_t trn_data_len;
	uint32_t trn_data_crc;
	uint8_t  trn_mode;            /* 0: skip training， 1: try training， 2: force training */
	uint8_t  trn_flag;            /* 0：training fail， 1: training pass */
	uint8_t  trn_step;            /* the training step */
	uint8_t  trn_start;
	uint8_t  trn_end;
	uint8_t  best_txdly;
	uint8_t  best_rxdly;
};
//_Static_assert(sizeof(struct flash_xspicp_t)      > 168, "size of struct flash_xspicp_t must be less than 168 bytes");

/* image cmd sub type */
enum cmd_type_e {
	CMD_TYPE_INVALID      = 0,

	CMD_TYPE_EXIT         = 0x3C,
	CMD_TYPE_REOOT        = 0x4B,
	CMD_TYPE_SET_AON_REG  = 0x5A,
	CMD_TYPE_DOWNLOAD_IMG = 0x78,
};

struct image_info {
	struct image_header_t header;
	uint8_t in_name[IMG_NAME_MAX_LEN];
	uint8_t out_name[IMG_NAME_MAX_LEN];
};

struct image_ivt_info {
	struct image_ivt_t ivt;
	uint8_t out_name[IMG_NAME_MAX_LEN];
};

struct image_xspi_cp_info {
	struct image_xspi_cp_t xspi_cp;
	uint8_t out_name[IMG_NAME_MAX_LEN];
};

struct image_cmd_info {
	struct image_cmd_t img_cmd;
	uint8_t out_name[IMG_NAME_MAX_LEN];
	uint8_t in_name[IMG_NAME_MAX_LEN];
};

struct img_layout {
	uint8_t pkg_name[IMG_NAME_MAX_LEN];
	uint8_t keys_path[KEYS_PATH_MAX_LEN];
	struct image_ivt_info ivt_a;
	struct image_ivt_info ivt_b;
	struct image_xspi_cp_info xspi_cp_a;
	struct image_xspi_cp_info xspi_cp_b;
	struct image_info hsmfw_a;
	struct image_info hsmfw_b;
	struct image_info hsmrca_a;
	struct image_info hsmrca_b;
	struct image_info keyimage_a;
	struct image_info keyimage_b;
	struct image_info sbl_a;
	struct image_info sbl_b;
	struct image_info misc_a;
	struct image_info misc_b;
	struct image_cmd_info cmd_set_aon;
	struct image_cmd_info cmd_load_hsmfw;
	struct image_cmd_info cmd_load_sbl;
	struct image_cmd_info cmd_exit;
	struct image_cmd_info cmd_reboot;

};

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
void print_ivt_info(struct image_ivt_t *ivt);
void print_xspicp_info(struct image_xspi_cp_t *xspicp);
void print_img_header_info(struct image_header_t *img_hdr);
void print_file_info(void);

bool write_image_package(uint8_t *pkg_name);
bool write_cmd_pkg(void);

#endif /*IMAGES_H_*/
