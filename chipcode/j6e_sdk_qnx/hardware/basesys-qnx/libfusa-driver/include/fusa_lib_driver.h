/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/


#ifndef HB_LIB_FUSA_DRIVER_H
#define HB_LIB_FUSA_DRIVER_H


int32_t l2_fchm_cf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_ncf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_clear_ncf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_clear_cf_debug_port(uint16_t fchm_id);
#endif /* HB_LIB_FUSA_DRIVER_H */