#ifndef _SCMI_COMMON_H
#define _SCMI_COMMON_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <sys/types.h>
#include <osal.h>

#include "scmi_protocol.h"

struct scmi_version {
	uint16_t major;
	uint16_t minor;
	uint8_t num_proto;
	uint8_t num_agent;
	uint32_t impl_ver;
	char vend_id[SCMI_NAME_MAX_SIZE];
	char sub_vend_id[SCMI_NAME_MAX_SIZE];
};

struct scmi_chan {
	uint32_t rx_timeout;
	bool poll_completion;
	void *trans_info;
};

struct scmi_xport_ops {
	int (*chan_setup)(struct scmi_chan *cinfo, struct device *dev, bool tx);
	int (*chan_free)(void *p);
	int (*send_message)(struct scmi_chan *cinfo, struct scmi_xfer *xfer);
	void (*mark_txdone)(struct scmi_chan *cinfo, int ret,
			    struct scmi_xfer *xfer);
	void (*fetch_response)(struct scmi_chan *cinfo,
			       struct scmi_xfer *xfer);
	bool (*poll_done)(struct scmi_chan *cinfo, struct scmi_xfer *xfer);
};

struct scmi_xport_desc {
	const struct scmi_xport_ops *ops;
	int max_rx_timeout;
	int max_msg;
	int max_msg_size;
	const bool sync_cmds_completed_on_ret;
};

struct scmi_info {
	struct scmi_version version;
	struct scmi_xfer *xfer;
	struct scmi_chan *cinfo;
};

struct scmi_xfers_buf {
//	unsigned long *xfer_alloc_table;
//	spinlock_t xfer_lock;
	int max_msg;
//	struct hlist_head free_xfers;
//	DECLARE_HASHTABLE(pending_xfers, SCMI_PENDING_XFERS_HT_ORDER_SZ);
};

struct scmi_drv {
	struct device *dev;
	struct scmi_version version;
	struct scmi_protocol proto[SCMI_PROTOCOL_NUM];
	const struct scmi_xfer_ops *xfer_ops;
	const struct scmi_proto_helpers_ops *hops;
	const struct scmi_xport_desc *xport_desc;
	struct scmi_xfers_buf tx_xfer; /* not used yet */
	struct scmi_xfers_buf rx_xfer;
	struct scmi_chan *tx_cinfo;
	struct scmi_chan *rx_cinfo;
	uint8_t *proto_supported;
};

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(a) (sizeof(a) / sizeof(a[0])) 
#endif

#define BIT(nr)	(1UL << (nr))

#define __bf_shf(x) (__builtin_ffsll(x) - 1)
#define BITS_PER_HEADER 32U
#define GENMASK(h, l)       (((~0U) - (1U << (l)) + 1U) & (~0U >> (BITS_PER_HEADER - 1U - (h))))

#define FIELD_PREP(_mask, _val)						\
({								\
	((__typeof__(_mask))(_val) << __bf_shf(_mask)) & (_mask);	\
})

#define FIELD_GET(_mask, _reg)						\
({								\
	(__typeof__(_mask))(((_reg) & (_mask)) >> __bf_shf(_mask));	\
})

#define MSG_ID_MASK		GENMASK(7U, 0U)
#define MSG_XTRACT_ID(hdr)	FIELD_GET(MSG_ID_MASK, (hdr))
#define MSG_TYPE_MASK		GENMASK(9U, 8U)
#define MSG_XTRACT_TYPE(hdr)	FIELD_GET(MSG_TYPE_MASK, (hdr))
#define MSG_TYPE_COMMAND	0
#define MSG_TYPE_DELAYED_RESP	2
#define MSG_TYPE_NOTIFICATION	3
#define MSG_PROTOCOL_ID_MASK	GENMASK(17U, 10U)
#define MSG_XTRACT_PROT_ID(hdr)	FIELD_GET(MSG_PROTOCOL_ID_MASK, (hdr))
#define MSG_TOKEN_ID_MASK	GENMASK(27U, 18U)
#define MSG_XTRACT_TOKEN(hdr)	FIELD_GET(MSG_TOKEN_ID_MASK, (hdr))
#define MSG_TOKEN_MAX		(MSG_XTRACT_TOKEN(MSG_TOKEN_ID_MASK) + 1)

#define put_unaligned_t(type, val, ptr) do {					\
	struct { type x; } __attribute__ ((packed)) *__pptr = (__typeof__(__pptr))(ptr);		\
	__pptr->x = (val);							\
} while (0)

#define get_unaligned_t(type, ptr) ({						\
	const struct { type x; } __attribute__ ((packed)) *__pptr = (__typeof__(__pptr))(ptr);	\
	__pptr->x;								\
})

static __inline__ void __attribute__((__unused__))
out64(_Uintptrt __addr, _Uint64t __data) {
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	*(volatile _Uint64t *)__addr = __data;
}

static __inline__ _Uint64t __attribute__((__unused__))
in64(_Uintptrt __addr) {
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	return *(volatile _Uint64t *)__addr;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline uint32_t pack_scmi_header(struct scmi_msg_hdr *hdr)
{
	return FIELD_PREP(MSG_ID_MASK, hdr->id) |
		FIELD_PREP(MSG_TYPE_MASK, hdr->type) |
		FIELD_PREP(MSG_TOKEN_ID_MASK, hdr->seq) |
		FIELD_PREP(MSG_PROTOCOL_ID_MASK, hdr->protocol_id);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline void unpack_scmi_header(uint32_t msg_hdr, struct scmi_msg_hdr *hdr)
{
	hdr->id = (uint8_t)MSG_XTRACT_ID(msg_hdr);
	hdr->protocol_id = (uint8_t)MSG_XTRACT_PROT_ID(msg_hdr);
	hdr->type = (uint8_t)MSG_XTRACT_TYPE(msg_hdr);
}

#endif
