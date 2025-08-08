/***************************************************************************
 *   Copyright (C) 2019 by horizon.                                        *
 *   zhe01.zhang@horizon.cc                                                  *
 *                                                                         *
 *   l2 fchm driver header file.                                                 *
 *	 version: v1.0                                                         *
 *                                                                         *
 ***************************************************************************/

#ifndef L2_FCHM_DRIVER_H
#define L2_FCHM_DRIVER_H

#if defined __QNX__
#include <osal.h>
#else
#include <linux/types.h> 
#endif

#define MAX_L2_FCHM_ID 23

#define L2_FCHM_VID 0x0
#define L2_FCHM_VID_PER_REG 8
#define L2_FCHM_VID_LEN 4
#define L2_FCHM_VID_TYPE_BITS 3
#define L2_FCHM_VID_TYPE_FIELD 0x1
#define L2_FCHM_VID_VM_BITS 0
#define L2_FCHM_VID_VM_FIELD 0x7
#define L2_FCHM_TYPE_OFFSET 15
#define L2_FCHM_VID_OFFSET 0x8000
#define L2_FCHM_EN 0x400
#define L2_FCHM_EN_PER_REG 32
#define L2_FCHM_CTRL 0x700
#define L2_FCHM_CTRL_CF_ERR_CODE 0x700
#define L2_FCHM_CTRL_CF_ERR_CODE_BITS 0
#define L2_FCHM_CTRL_CF_ERR_CODE_FIELD 0x7FFF
#define L2_FCHM_CTRL_NCF_ERR_CODE 0x704
#define L2_FCHM_CTRL_NCF_ERR_CODE_BITS 0
#define L2_FCHM_CTRL_NCF_ERR_CODE_FIELD 0x7FFF
#define L2_FCHM_CTRL_CF_EN 0x708
#define L2_FCHM_CTRL_CF_EN_BITS 0
#define L2_FCHM_CTRL_CF_EN_FIELD 0x1
#define L2_FCHM_CTRL_NCF_EN 0x70C
#define L2_FCHM_CTRL_NCF_EN_BITS 0
#define L2_FCHM_CTRL_NCF_EN_FIELD 0x1
#define L2_FCHM_CTRL_SW_ERR 0x710
#define L2_FCHM_CTRL_SW_ERR_FIELD 0x1

#define L2_FCHM_ACORE_MAX 23u

#define MAX_EXVID_SET_NUM 2
#define MAX_HWVID_SET_NUM 20
#define MAX_SWVID_SET_NUM 128

#define MAX_HW_EN_SET_NUM 16
#define MAX_SW_EN_SET_NUM 20

#define L2_FCHM_NCF_OFFSET (0x704u)
#define L2_FCHM_NCF_EN_OFFSET (0x70cu)
#define L2_FCHM_EX_VID_EN_OFFSET (0x0u)
#define L2_FCHM_HW_VID_EN_OFFSET (0x4u)
#define L2_FCHM_EX_EN_OFFSET (0x400u)
#define L2_FCHM_HW_EN_OFFSET (0x404u)
#define L2_FCHM_PASSWORD_OFFSET (0x800u)
#define L2_FCHM_VID_VM_FIELD 0x7
#define L2_FCHM_FFFFFFFF (0xffffffffu)

#define UNLOCK_PASSWORD		(0x95F2D303u)
#define LOCK_PASSWORD		(0x0u)

#define DEBUG_INJECT_ERR_PASSWORD (0xa000u)
#define DEBUG_INJECT_ERR_CTRL (0xa004u)
#define DEBUG_CF_BIT 2
#define DEBUG_NCF_BIT 3
#define DEBUG_ENABLE_FAULT_BIT 1

#define L2_FCHM_INV_VAL (0x7FFFu)
#define L2_FCHM_CLEAR_ERRCODE (0x7FFF0000u)

#define L2_FCHM_CTRL_NCF_EN_FIELD 0x1
#define L2_FCHM_CTRL_NCF_EN_BITS 0
#define VAL_32 32u
#define VAL_17 17u
#define VAL_16 16u
#define VAL_8 8u
#define VAL_4 4u
#define VAL_3 3u
#define VAL_1 1u
#define L2_FCHM_ANSWER_CORE_BITS 3

struct l2_fchm_hw_config {
    uint16_t fchm_id;             //2
    uint64_t ex_err_num;          //4
    uint64_t hw_err_num;          //5
    uint64_t sw_err_num;          //6
    uint64_t l2_err_num;          //7
    uint64_t ex_vid_base;         //8
    uint64_t ex_en_base;          //9
    uint32_t l2_fchm_sw_assert;   //10
    uint32_t cf_err_code;         //11
    uint32_t ncf_err_code;        //12
    uint32_t cf_ctrl_en;          //13
    uint32_t ncf_ctrl_en;         //14
    uint32_t passwd_addr_offset;  //16
    uint32_t ctrl_addr_offset;    //17
    uint32_t err1_bit;            //18
    uint32_t err2_bit;            //19
    uint8_t status;               //20
};

enum domain_name {
	DOMAIN_INVALID = 0,
	DOMAIN_MAIN,
	DOMAIN_MCU,
	DOMAIN_HSM,
};

enum l2_fchm_enable {
	disable = 1,
	enable,
};

#define NCF 1
#define CF  2

#define Acore 1
#define Rcore 2
#define Enable  1
#define Disable 2

enum l2_fchm_init_sta {
	NOT_INIT_OK = 0,
	INIT_OK,
};

struct l2_fchm_ctrl_info {
	uint16_t fchm_id;
	void __iomem *base;
	void __iomem *fchm_err_code;
	void __iomem *cf_fchm_err_code;
	void __iomem *fchm_err_code_en;
	void __iomem *fchm_reg_passwd;
	void __iomem *fchm_ex_vid_set;
	void __iomem *fchm_hw_vid_set;
	void __iomem *fchm_sw_vid_set;
	void __iomem *fchm_ex_en_set;
	void __iomem *fchm_hw_en_set;
	void __iomem *fchm_sw_en_set;
	void __iomem *fchm_sw_assert;
	uint8_t init_status;
};

struct l2_fchm_debug_info {
    struct regmap *sysreg;
    uint8_t init_status;
};

typedef struct {
    const uint8_t * l2_fchm_name;
    uint16_t fchm_id;
    uint32_t passwd_addr;
    uint32_t ctrl_addr;
    uint32_t err1_bit;
    uint32_t err2_bit;
}fchm_debug_port;

void l2_fchm_clear_errcode(uint16_t fchm_id);
int32_t l2_fchm_load_or_not(uint16_t fchm_id);
int32_t l2_fchm_cf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_ncf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_assert_sw_error(uint16_t fchm_id, uint16_t fchm_err_code);
int32_t l2_fchm_deassert_sw_error(uint16_t fchm_id, uint16_t fchm_err_code);
int32_t l2_fchm_clear_ncf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_clear_cf_debug_port(uint16_t fchm_id);
void l2_fchm_ctrl_enable(uint16_t fchm_id);
void l2_fchm_dynamics_hw_init(uint16_t fchm_id);
void l2_fchm_dynamics_hw_deinit(uint16_t fchm_id);
void l2_fchm_enable_errcode(uint16_t fchm_id);
void l2_fchm_disable_errcode(uint16_t fchm_id);
int32_t l2_fchm_hw_init(uint16_t fchm_id);
void l2_fchm_sysreg_init(struct platform_device *pdev, uint16_t fchm_id);
void l2_fchm_vid_init(uint16_t fchm_id);

extern int32_t fchm_code_set_answer_core(uint16_t fchm_id, uint16_t fchm_err_code, int8_t answer_core);
extern struct l2_fchm_debug_info fchm_sysreg_map[L2_FCHM_ACORE_MAX];
extern struct l2_fchm_hw_config l2fchm_hw_config[L2_FCHM_ACORE_MAX];
extern struct l2_fchm_ctrl_info l2_fchm_ctrl[L2_FCHM_ACORE_MAX];
extern osal_mutex_t g_map_mutex;
extern int32_t l2_fchm_probe(struct platform_device *pdev);

#endif
