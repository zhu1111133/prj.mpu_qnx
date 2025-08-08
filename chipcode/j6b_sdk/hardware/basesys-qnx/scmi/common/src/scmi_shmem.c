#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/platform.h>
#include <aarch64/inout.h>

#include "../include/scmi_common.h"
#include "../include/scmi_protocol.h"

#define SCMI_SHM_CHAN_STAT_ERROR	BIT(1)
#define SCMI_SHM_CHAN_STAT_FREE	BIT(0)

void shm_tx_prepare(struct scmi_shm *shmem,
				struct scmi_xfer *xfer, struct scmi_chan *cinfo)
{
	uint32_t i, wait_time = 0U;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	while(((in32((_Uintptrt)&shmem->chn_status) & SCMI_SHM_CHAN_STAT_FREE) == 0U) &&
                (wait_time < cinfo->rx_timeout)) {
		delay(1);
		wait_time++;
	}

	if (wait_time == cinfo->rx_timeout) {
		osal_pr_err("Err, Timeout waiting for a free TX channel !\n");
		return;
	}

	/* Mark channel busy + clear error */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	out32((_Uintptrt)&shmem->chn_status, 0U);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	out32((_Uintptrt)&shmem->flags, cinfo->poll_completion ? 0U : (uint32_t)(SCMI_SHMEM_FLAG_INTR_ENABLED));
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	out32((_Uintptrt)&shmem->length, (uint32_t)(sizeof(shmem->msg_header) + (uint32_t)(xfer->tx.len)));
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	out32((_Uintptrt)&shmem->msg_header, pack_scmi_header(&xfer->hdr));

	if (xfer->tx.len) {
		for (i = 0; i < xfer->tx.len; i++)
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			out8((_Uintptrt)(shmem->msg_payload + i), *(uint8_t*)(xfer->tx.buf + i));
	}
}

// static uint32_t shm_read_header(struct scmi_shm *shmem)
// {
// 	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
// 	return in32((_Uintptrt)&shmem->msg_header);
// }

void shm_fetch_response(struct scmi_shm *shmem, struct scmi_xfer *xfer)
{
	uint32_t i;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	size_t len = in32((_Uintptrt)&shmem->length);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	xfer->hdr.status = in32((_Uintptrt)shmem->msg_payload);
	/* Skip the length of header and status in shmem area i.e 8 bytes */
	xfer->rx.len = min(xfer->rx.len, len > 8U ? len - 8U : 0U);

	/* Take a copy to the rx buffer.. */
	for (i = 0; i < xfer->rx.len; i++)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		xfer->rx.buf[i] = (char)(in8((_Uintptrt)(shmem->msg_payload + 4u + (uint8_t)i)));
}

// static void shm_fetch_notification(struct scmi_shm *shmem,
// 			      size_t max_len, struct scmi_xfer *xfer)
// {
// 	uint32_t i;
// 	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
// 	size_t len = in32((_Uintptrt)&shmem->length);

// 	/* Skip only the length of header in shmem area i.e 4 bytes */
// 	xfer->rx.len = min(max_len, len > 4U ? len - 4U : 0U);

// 	/* Take a copy to the rx buffer.. */
// 	for (i = 0; i < xfer->rx.len; i++)
// 		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
// 		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
// 		*(uint8_t*)xfer->rx.buf = in8((_Uintptrt)(shmem->msg_payload + i));
// }

// static void shm_clear_channel(struct scmi_shm *shmem)
// {
// 	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
// 	out32((_Uintptrt)&shmem->chn_status, (uint32_t)SCMI_SHM_CHAN_STAT_FREE);
// }

bool shm_poll_done(struct scmi_shm *shmem,
		     struct scmi_xfer *xfer)
{
//	uint16_t xfer_id;

//	xfer_id = MSG_XTRACT_TOKEN(in32((_Uintptrt)&shmem->msg_header));

//	if (xfer->hdr.seq != xfer_id)
//		return false;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	return ((in32((_Uintptrt)&shmem->chn_status) &
		(SCMI_SHM_CHAN_STAT_ERROR |
		 SCMI_SHM_CHAN_STAT_FREE)) == 0U) ? false : true;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
bool shm_channel_free(struct scmi_shm *shmem)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	return ((in32((_Uintptrt)&shmem->chn_status) &
			SCMI_SHM_CHAN_STAT_FREE) == 0U) ? false : true;
}