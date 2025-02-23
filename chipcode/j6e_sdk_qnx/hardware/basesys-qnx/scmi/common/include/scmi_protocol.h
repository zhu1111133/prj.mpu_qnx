#ifndef _SCMI_PROTOCOL_H
#define _SCMI_PROTOCOL_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// #include "scmi_common.h"

#define SCMI_MAX_STR_SIZE	64
#define SCMI_NAME_MAX_SIZE	16
#define SCMI_MAX_NUM_RATES	16

#define SCMI_MAX_MSG_SIZE 128

enum scmi_std_protocol {
	SCMI_PROTOCOL_BASE = 0x10,
	SCMI_PROTOCOL_POWER = 0x11,
	SCMI_PROTOCOL_SYSTEM = 0x12,
	SCMI_PROTOCOL_PERF = 0x13,
	SCMI_PROTOCOL_CLOCK = 0x14,
	SCMI_PROTOCOL_SENSOR = 0x15,
	SCMI_PROTOCOL_RESET = 0x16,
	SCMI_PROTOCOL_VOLTAGE = 0x17,
	SCMI_PROTOCOL_POWERCAP = 0x18,
};

#define PROTOCOL_REV_MINOR_MASK	GENMASK(15, 0)
#define PROTOCOL_REV_MAJOR_MASK	GENMASK(31, 16)
#define PROTOCOL_REV_MAJOR(x)	((uint16_t)(FIELD_GET(PROTOCOL_REV_MAJOR_MASK, (x))))
#define PROTOCOL_REV_MINOR(x)	((uint16_t)(FIELD_GET(PROTOCOL_REV_MINOR_MASK, (x))))

enum scmi_common_cmd {
	PROTOCOL_VERSION = 0x0,
	PROTOCOL_ATTRIBUTES = 0x1,
	PROTOCOL_MESSAGE_ATTRIBUTES = 0x2,
};

#define SCMI_PROTOCOL_NUM (SCMI_PROTOCOL_POWERCAP - SCMI_PROTOCOL_BASE + 1)

struct scmi_protocol;
struct scmi_xfer;
struct scmi_chan;

struct scmi_xfer_ops {
	int (*version_get)(struct scmi_protocol *proto, uint32_t *version);
	int (*xfer_get_init)(struct scmi_protocol *proto, uint8_t msg_id,
			     size_t tx_size, size_t rx_size,
			     struct scmi_xfer *p);
	void (*reset_rx_to_maxsz)(struct scmi_protocol *proto,
				  struct scmi_xfer *xfer);
	int (*do_xfer)(struct scmi_protocol *proto,
		       struct scmi_xfer *xfer);
	int (*do_xfer_with_response)(struct scmi_protocol *proto,
				     struct scmi_xfer *xfer);
	void (*xfer_put)(struct scmi_protocol *proto,
			 struct scmi_xfer *xfer);
};

struct scmi_iterator_state {
	unsigned int desc_index;
	unsigned int num_returned;
	unsigned int num_remaining;
	unsigned int max_resources;
	unsigned int loop_idx;
	size_t rx_len;
	void *priv;
};

struct scmi_fc_db_info {
	int width;
	uint64_t set;
	uint64_t mask;
	void *addr;
};

struct scmi_fc_info {
	void *set_addr;
	void *get_addr;
	struct scmi_fc_db_info *set_db;
};

struct scmi_iterator_ops {
	void (*prepare_message)(void *message, unsigned int desc_index,
				const void *priv);
	int (*update_state)(struct scmi_iterator_state *st,
			    const void *response, void *priv);
	int (*process_response)(struct scmi_protocol *proto,
				const void *response,
				struct scmi_iterator_state *st, void *priv);
};

struct scmi_proto_helpers_ops {
	int (*extended_name_get)(struct scmi_protocol *proto,
				 uint8_t cmd_id, uint32_t res_id, char *name, size_t len);
	void *(*iter_response_init)(struct scmi_protocol *proto,
				    struct scmi_iterator_ops *ops,
				    unsigned int max_resources, uint8_t msg_id,
				    size_t tx_size, void *priv);
	int (*iter_response_run)(void *iter);
	void (*fastchannel_init)(struct scmi_protocol *proto,
				 uint8_t describe_id, uint32_t message_id,
				 uint32_t valid_size, uint32_t domain,
				 void **p_addr,
				 struct scmi_fc_db_info **p_db);
	void (*fastchannel_db_ring)(struct scmi_fc_db_info *db);
};

struct scmi_protocol {
	uint8_t id;
	bool supported;
	struct scmi_drv *drv;
	struct device *dev;
	const struct scmi_xfer_ops *xfer_ops;
	const struct scmi_proto_helpers_ops *hops;
	const void *priv_ops;
	void *proto_priv;
};

struct scmi_msg_hdr {
	uint8_t id;
	uint8_t protocol_id;
	uint8_t type;
	uint16_t seq;
	uint32_t status;
	bool poll_completion;
};

struct scmi_msg {
	char buf[SCMI_MAX_MSG_SIZE];
	size_t len;
};

struct scmi_xfer {
	struct scmi_msg_hdr hdr;
	struct scmi_msg tx;
	struct scmi_msg rx;
};

struct scmi_shm {
	uint32_t resv;
	uint32_t chn_status;
	uint32_t resv1[2];
	uint32_t flags;
#define SCMI_SHMEM_FLAG_INTR_ENABLED	BIT(0)
	uint32_t length;
	uint32_t msg_header;
	uint8_t msg_payload[0];
};

enum scmi_power_scale {
	SCMI_POWER_BOGOWATTS,
	SCMI_POWER_MILLIWATTS,
	SCMI_POWER_MICROWATTS
};

void shm_tx_prepare(struct scmi_shm *shmem,
		      struct scmi_xfer *xfer, struct scmi_chan *cinfo);
uint32_t shm_read_header(struct scmi_shm *shmem);
void shm_fetch_response(struct scmi_shm *shmem,
			  struct scmi_xfer *xfer);
void shm_fetch_notification(struct scmi_shm *shmem,
			      size_t max_len, struct scmi_xfer *xfer);
void shm_clear_channel(struct scmi_shm *shmem);
bool shm_poll_done(struct scmi_shm *shmem,
		     struct scmi_xfer *xfer);
bool shm_channel_free(struct scmi_shm *shmem);

int scmi_proto_base_init(struct scmi_drv *scmi_drv);

int scmi_proto_clock_init(struct scmi_drv *scmi_drv);
int scmi_proto_clock_handle(struct scmi_protocol *proto, void *setting);

int scmi_proto_power_init(struct scmi_drv *scmi_drv);
int scmi_proto_pd_handle(struct scmi_protocol *proto, void *setting);

int scmi_proto_reset_init(struct scmi_drv *scmi_drv);
int scmi_proto_reset_handle(struct scmi_protocol *proto, void *setting);

int scmi_proto_perf_init(struct scmi_drv *scmi_drv);
int scmi_proto_perf_handle(struct scmi_protocol *proto, void *setting);

int scmi_sensors_protocol_init(struct scmi_drv *scmi_drv);
int scmi_proto_sensor_handle(struct scmi_protocol *proto, void *setting);


#endif
