#include "hobot_mipi_csi_stl.h"
#include "hobot_mipi_host_regs.h"
#include "hobot_mipi_utils.h"
/* check fusa mask regs */
/** @Requirement ID {SYSSW-S61E04C01-0061} */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mipi_host_fusa_mask_check(struct mipi_csi_stl_priv *stl)
{
	uint32_t mask = 1U;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];

	if (mstl_isen(stl, ESTL_MipiHostMaskCheckErr) == 0) {
		return 0;
	}

	if (stl->ops_cb != NULL) {
		mask = (uint32_t)stl->ops_cb(stl, MIPI_HOST_OPS_DISABLE_MASK_GET, 0);
		if (mask != MIPI_HOST_FUSA_ENABLE_ALL) {
			mstl_err(stl, "rx fusa mask reg check fail, mask 0x%08x\n", mask);
			MIPI_TOBYTES(mask, payload, MIPI_CSI_DIAG_PAYLOAD_NUM);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostMaskCheckErr, 0U,
					payload, (uint32_t)sizeof(payload));
			return DIAG_PERIODIC_CHECK_MASK_INVALID;
		}

		mask = (uint32_t)stl->ops_cb(stl, MIPI_HOST_OPS_IPIMIS_MASK_GET, 0);
		if (mask != 0U) {
			mstl_err(stl, "ipimis fusa mask reg check fail, mask 0x%08x\n", mask);
			MIPI_TOBYTES(mask, payload, MIPI_CSI_DIAG_PAYLOAD_NUM);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostMaskCheckErr, 0U,
					payload, (uint32_t)sizeof(payload));
			return DIAG_PERIODIC_CHECK_MASK_INVALID;
		}
	}
	return 0;
}