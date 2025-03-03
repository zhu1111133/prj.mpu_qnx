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
	int i, wait_time = 0;

	while(!(in32((_Uintptrt)&shmem->chn_status) & SCMI_SHM_CHAN_STAT_FREE) &&
		wait_time < cinfo->rx_timeout) {
		delay(1);
		wait_time++;
	}

	if (wait_time == cinfo->rx_timeout) {
		osal_pr_err("Err, Timeout waiting for a free TX channel !\n");
		return;
	}

	/* Mark channel busy + clear error */
	out32((_Uintptrt)&shmem->chn_status, 0);
	out32((_Uintptrt)&shmem->flags, cinfo->poll_completion ? 0 : SCMI_SHMEM_FLAG_INTR_ENABLED);
	out32((_Uintptrt)&shmem->length, sizeof(shmem->msg_header) + xfer->tx.len);
	out32((_Uintptrt)&shmem->msg_header, pack_scmi_header(&xfer->hdr));

	if (xfer->tx.len) {
		for (i = 0; i < xfer->tx.len; i++)
			out8((_Uintptrt)(shmem->msg_payload + i), *(uint8_t*)(xfer->tx.buf + i));
	}
}

uint32_t shm_read_header(struct scmi_shm *shmem)
{
	return in32((_Uintptrt)&shmem->msg_header);
}

void shm_fetch_response(struct scmi_shm *shmem, struct scmi_xfer *xfer)
{
	int i;
	size_t len = in32((_Uintptrt)&shmem->length);

	xfer->hdr.status = in32((_Uintptrt)shmem->msg_payload);
	/* Skip the length of header and status in shmem area i.e 8 bytes */
	xfer->rx.len = min(xfer->rx.len, len > 8 ? len - 8 : 0);

	/* Take a copy to the rx buffer.. */
	for (i = 0; i < xfer->rx.len; i++)
		xfer->rx.buf[i] = in8((_Uintptrt)(shmem->msg_payload + 4 + i));
}

void shm_fetch_notification(struct scmi_shm *shmem,
			      size_t max_len, struct scmi_xfer *xfer)
{
	int i;
	size_t len = in32((_Uintptrt)&shmem->length);

	/* Skip only the length of header in shmem area i.e 4 bytes */
	xfer->rx.len = min(max_len, len > 4 ? len - 4 : 0);

	/* Take a copy to the rx buffer.. */
	for (i = 0; i < xfer->rx.len; i++)
		*(uint8_t*)xfer->rx.buf = in8((_Uintptrt)(shmem->msg_payload + i));
}

void shm_clear_channel(struct scmi_shm *shmem)
{
	out32((_Uintptrt)&shmem->chn_status, SCMI_SHM_CHAN_STAT_FREE);
}

bool shm_poll_done(struct scmi_shm *shmem,
		     struct scmi_xfer *xfer)
{
//	uint16_t xfer_id;

//	xfer_id = MSG_XTRACT_TOKEN(in32((_Uintptrt)&shmem->msg_header));

//	if (xfer->hdr.seq != xfer_id)
//		return false;

	return in32((_Uintptrt)&shmem->chn_status) &
		(SCMI_SHM_CHAN_STAT_ERROR |
		 SCMI_SHM_CHAN_STAT_FREE);
}

bool shm_channel_free(struct scmi_shm *shmem)
{
	return (in32((_Uintptrt)&shmem->chn_status) &
			SCMI_SHM_CHAN_STAT_FREE);
}