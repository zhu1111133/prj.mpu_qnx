// Copyright (c) 2020-2023 by Cadence Design Systems Inc.  ALL RIGHTS RESERVED.
// These coded instructions, statements, and computer programs are the
// copyrighted works and confidential proprietary information of Cadence Design Systems Inc.
// They may not be modified, copied, reproduced, distributed, or disclosed to
// third parties in any manner, medium, or form, in whole or in part, without
// the prior written consent of Cadence Design Systems Inc.
//
// Uncertified Software Test Library
// STL Version RI-2023.11-STL.1

#ifndef _stl_utils_h_
#define _stl_utils_h_

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define XTSTL_PASS				0x50415353 //ASCII "PASS"
#define XTSTL_FAIL				0x4641494C //ASCII "FAIL"
#define XTSTL_FUNC_FAIL_2			0x46414932 //ASCII "FAI2"
#define XTSTL_FUNC_FAIL_3			0x46414933 //ASCII "FAI3"
#define XTSTL_FUNC_FAIL_4			0x46414934 //ASCII "FAI4"
#define XTSTL_NOT_ALIGNED_PROPERLY		0x50414C4E //ASCII "PALN"
#define XTSTL_IC_NOT_IN_SYS_RAM			0x4E495352 //ASCII "NISR"
#define XTSTL_IN_DATA_RAM			0x50494452 //ASCII "PIDR"
#define XTSTL_NOT_IN_INST_RAM			0x4E494952 //ASCII "NIIR"
#define XTSTL_LS_IN_INST_RAM			0x4C534952 //ASCII "LSIR"
#define XTSTL_NOT_IN_DATA_RAM			0x4E494452 //ASCII "NIDR"
#define XTSTL_WRONG_CNFG			0x434E4647 //ASCII "CNFG"
#define XTSTL_RUNNING_ICACHED			0x49434552 //ASCII "ICER"

#define XTSTL_DRAM0_BUF_BYTES			128
#define XTSTL_IDMA_ECC_ENC_DRAM0_BUF_BYTES	128
#define XTSTL_DRAM1_BUF_BYTES			128
#define XTSTL_IDMA_ECC_ENC_DRAM1_BUF_BYTES	128
#define XTSTL_DCACHE_BUF_BYTES			64
#define XTSTL_ICACHE_BUF_BYTES			128

#define STL_MAX_REGFILE_WIDTH			256
#define STL_PIF_WIDTH				0x00000080
#define STL_NONCACHED_ADDR			0xB3FF0000
#define STL_NONCACHED_SIZE			0x10000

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern uint32_t xtstl_checksum(uint32_t*, uint32_t);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_empty();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_version();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_win_rot();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_tie_ops();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dcache_ways(uint32_t *);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dcache_prot();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_prefetch_prot();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dtag_prot();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dram_prot(uint32_t *, uint32_t);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_externint(uint32_t *,uint32_t );
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_instfetch();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_loadstore(uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_regfile_loadstore(uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_icache_ways(uint32_t *);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_icache_prot_noncached();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_itag_prot_noncached();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_sr();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_er();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_idma(uint32_t*, uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_idma_ecc_enc(uint32_t* dram_buf, uint32_t poll_limit);
#define XTSTL_IDMA_DRAM_BUF_BYTES 2080
#define XTSTL_IDMA_SRAM_BUF_BYTES 1024
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_sg(uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_sg_ecc_enc(uint32_t* dram_buf);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_mpu();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_mpu_entry(uint32_t *);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_wwdt();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_csrparity();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_ar_reg_csrparity();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_vec_reg_csrparity();


extern void stl_set_bypass(void * addr, unsigned int size);
extern void stl_set_cacheable(void * addr, unsigned int size);
static inline int set_mmu_access (void* vaddr, uint32_t size, int32_t accessRights, int32_t memoryType, uint32_t flags) {
	int err;
	err = xthal_mpu_set_region_attribute((void *)vaddr,size,accessRights,memoryType,flags);
	XT_MEMW();
	return err;
}
#else
#define XTSTL_PASS				0x50415353 //ASCII "PASS"
#define XTSTL_FAIL				0x4641494C //ASCII "FAIL"
#define XTSTL_FUNC_FAIL_2			0x46414932 //ASCII "FAI2"
#define XTSTL_FUNC_FAIL_3			0x46414933 //ASCII "FAI3"
#define XTSTL_FUNC_FAIL_4			0x46414934 //ASCII "FAI4"
#define XTSTL_NOT_ALIGNED_PROPERLY		0x50414C4E //ASCII "PALN"
#define XTSTL_IC_NOT_IN_SYS_RAM			0x4E495352 //ASCII "NISR"
#define XTSTL_IN_DATA_RAM			0x50494452 //ASCII "PIDR"
#define XTSTL_NOT_IN_INST_RAM			0x4E494952 //ASCII "NIIR"
#define XTSTL_LS_IN_INST_RAM			0x4C534952 //ASCII "LSIR"
#define XTSTL_NOT_IN_DATA_RAM			0x4E494452 //ASCII "NIDR"
#define XTSTL_WRONG_CNFG			0x434E4647 //ASCII "CNFG"
#define XTSTL_RUNNING_ICACHED			0x49434552 //ASCII "ICER"

#define XTSTL_DRAM0_BUF_BYTES			256
#define XTSTL_IDMA_ECC_ENC_DRAM0_BUF_BYTES	256
#define XTSTL_DRAM1_BUF_BYTES			256
#define XTSTL_IDMA_ECC_ENC_DRAM1_BUF_BYTES	256

#define STL_MAX_REGFILE_WIDTH			512
#define STL_PIF_WIDTH				0x00000080
#define STL_NONCACHED_ADDR			0xF3FF0000
#define STL_NONCACHED_SIZE			0x10000

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int32_t xtstl_init_buffer(uint32_t*, uint32_t, uint32_t);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern void xtstl_fill_buffer(uint32_t*, uint32_t, uint32_t);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern uint32_t xtstl_checksum(uint32_t*, uint32_t);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_empty();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_win_rot();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_iram_prot(uint32_t *);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dcache_ways();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dcacheb0_prot();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dcacheb1_prot();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dtag_prot();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dram_prot(uint32_t *, uint32_t);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_externint(uint32_t *,uint32_t );
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_instfetch();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_loadstore(uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_iram_loadstore(uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_iram0_l32r();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_regfile_loadstore(uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_icache_ways();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_icache_prot_iram0();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_itag_prot_iram0();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_icache_prot_noncached();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_itag_prot_noncached();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_sr();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_er();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_idma(uint32_t*, uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_idma_ecc_enc(uint32_t* dram_buf, uint32_t poll_limit);
#define XTSTL_IDMA_DRAM_BUF_BYTES 1056
#define XTSTL_IDMA_SRAM_BUF_BYTES 512
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_sg(uint32_t*);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_sg_ecc_enc(uint32_t* dram_buf);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_mpu();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_mpu_entry(uint32_t *);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_dsp_vq8_all_noDspOpts(uint32_t dataIndex);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_wwdt();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int xtstl_csrparity();
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
long unsigned int get_64_7_adjust_synd(int address, int size);
#endif

int32_t xtlx_correctecc_injection(char *recvbuf);
int32_t xtlx_arithmetic_injection(char *recvbuf);

int32_t hb_stl_inject_pfatal();

int32_t hb_stl_start();

int32_t hb_stl_stop();

#endif
