/* optee_log/arm-smccc.h
 *
 * Copyright (C) 2022 horizon
 * Author: root
 *
 */
#ifndef SRC_HARDWARE_OPTEE_OPTEE_LOG_ARM_SMCCC_H_
#define SRC_HARDWARE_OPTEE_OPTEE_LOG_ARM_SMCCC_H_

#define ARM_SMCCC_QUIRK_QCOM_A6          1 /* Save/restore register a6 */
#define ARM_SMCCC_QUIRK_ID_OFFS 0 /* offsetof(struct arm_smccc_quirk, id) */
#define ARM_SMCCC_RES_X2_OFFS 16 /* offsetof(struct arm_smccc_res, a2) */
#define ARM_SMCCC_RES_X0_OFFS 0 /* offsetof(struct arm_smccc_res, a0) */
#define ARM_SMCCC_QUIRK_STATE_OFFS 8 /* offsetof(struct arm_smccc_quirk, state) */
#endif // SRC_HARDWARE_OPTEE_OPTEE_LOG_ARM_SMCCC_H_
