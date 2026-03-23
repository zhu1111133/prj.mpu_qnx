#ifndef BPU_TMU_REG_H
#define BPU_TMU_REG_H

//
//Register macro defines
//
//#define BASE_ADDR_BPU_TMU_SYS_REG(i)                 (0x28000000U + i*0x800000U)
#define BASE_ADDR_BPU_TMU_SYS_REG(i)                 (0U)

//-------------------------------------------------
//Register addr macro defines
//-------------------------------------------------
#define REG_BPU_SYS_REG_TMU_AVAIL_ENTRY(i)                       (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0000U)
#define REG_BPU_SYS_REG_TMU_P0Q_STATUS(i)                        (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0004U)
#define REG_BPU_SYS_REG_TMU_P1Q_STATUS(i)                        (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0008U)
#define REG_BPU_SYS_REG_TMU_P2Q_STATUS(i)                        (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x000CU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_P0Q_INT_TO_APM(i)                    (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0010U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_P1Q_INT_TO_APM(i)                    (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0014U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_P2Q_INT_TO_APM(i)                    (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0018U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_KILL_TASK_INTERRUPT_TO_APM(i)        (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x001CU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_ENTRY(i,n)                      (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x4U * (uint32_t)(n) + 0x0800U)

#define REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD0(i,n)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x20U + 0x20U * (uint32_t)(n))
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD1(i,n)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x24U + 0x20U * (uint32_t)(n))
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD2(i,n)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x28U + 0x20U * (uint32_t)(n))  
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD3(i,n)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x2CU + 0x20U * (uint32_t)(n))        
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD4(i,n)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x30U + 0x20U * (uint32_t)(n))  
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD5(i,n)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x34U + 0x20U * (uint32_t)(n))  
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD6(i,n)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x38U + 0x20U * (uint32_t)(n))  
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD7(i,n)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x3CU + 0x20U * (uint32_t)(n)) 

#define REG_BPU_SYS_REG_TMU_TASK_ENTRY_N(i,n)                    (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x800U + 0x4U * (uint32_t)(n)) 

#define REG_BPU_SYS_REG_TMU_GET_AVAILABLE_BY_HOST(i)             (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E00U)
#define REG_BPU_SYS_REG_TMU_REL_BOOKED_ENTRY_BY_HOST(i)          (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E04U)
#define REG_BPU_SYS_REG_TMU_PUT_P0_TASK_BY_HOST(i)               (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E08U)
#define REG_BPU_SYS_REG_TMU_PUT_P1_TASK_BY_HOST(i)               (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E0CU)
#define REG_BPU_SYS_REG_TMU_PUT_P2_TASK_BY_HOST(i)               (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E10U)
#define REG_BPU_SYS_REG_TMU_GET_P0_TASK_BY_BPU(i)                (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E14U)
#define REG_BPU_SYS_REG_TMU_GET_P1_TASK_BY_BPU(i)                (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E18U)
#define REG_BPU_SYS_REG_TMU_GET_P2_TASK_BY_BPU(i)                (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E1CU)
#define REG_BPU_SYS_REG_TMU_DONE_TASK_BY_BPU(i)                  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E20U)
#define REG_BPU_SYS_REG_TMU_DEL_TASK_BY_HOST(i)                  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E24U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_KILL_TASK_REQ_BY_HOST(i)             (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E28U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_KILL_TASK_ACK_BY_BPU(i)              (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E2CU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_CLEAR_TASK_BUFFER_BY_HOST(i)         (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E30U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_CTRL0(i)                         (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E34U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_CTRL1(i)                         (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E38U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT_CLEAR(i)                  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E3CU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_MACRO_INS_P0_DESC_WORD(i, n)         (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E40U + (uint32_t)(n) * 0x4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_MACRO_INS_P1_DESC_WORD(i, n)         (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E60U + (uint32_t)(n) * 0x4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_MACRO_INS_P2_DESC_WORD(i, n)         (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0E80U + (uint32_t)(n) * 0x4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_MACRO_INS_TERMINATE_TASK_BY_HOST(i)  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0EA0U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_QUEUE_N_TO_HOSTx(i, n ,x)  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0xEC0U + (uint32_t)(x) * 0x4U + (uint32_t)(n) * 0x4U)
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_QUEUE_N_TO_HOST0(i, n)  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0xEC0U + (uint32_t)(n) * 0x4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_QUEUE_N_TO_HOST1(i, n)  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0xF00U + (uint32_t)(n) * 0x4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_QUEUE_N_TO_HOST2(i, n)  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0xF40U + (uint32_t)(n) * 0x4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_QUEUE_N_TO_HOST3(i, n)  (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0xF80U + (uint32_t)(n) * 0x4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INT_QUEUE_STATUS_HOST0(i)       (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FC0U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INT_QUEUE_STATUS_HOST1(i)       (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FC4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INT_QUEUE_STATUS_HOST2(i)       (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FC8U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INT_QUEUE_STATUS_HOST3(i)       (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FCCU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_TO_HOST0(i)           (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FD0U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_TO_HOST1(i)           (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FD4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_TO_HOST2(i)           (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FD8U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_TO_HOST3(i)           (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FDCU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT0_1(i)                     (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FE0U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT2_3(i)                     (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FE4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT4_5(i)                     (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FE8U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT6_7(i)                     (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FECU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT8_9(i)                     (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FF0U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT10_11(i)                   (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FF4U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT12_13(i)                   (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FF8U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_ACU_BUFCNT14_15(i)                   (BASE_ADDR_BPU_TMU_SYS_REG(i) + 0x0FFCU)

#define BPU_SYS_REG_TMU_DONE_INT_STATUS_BIT			 ((uint32_t)0x1 << 28)
#define BPU_SYS_REG_TMU_TERMINATE_INT_STATUS_BIT		 ((uint32_t)0x1 << 29)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TMU_AVAIL_ENTRY_MASK		(0x3fu)

#endif
