/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#include "system_isp_io.h"
#include "system_types.h"
#include "acamera_configuration.h"
#include "acamera_control_config.h"
#include "acamera_logger.h"
#include "acamera_math.h"
#include "acamera.h"
#include "isp.h"
#include "isp_drv.h"

#if ISP_HAS_CONNECTION_BUFFER

#define ALIGNMENT_MASK 3
#include "acamera_cmd_queues_config.h"
#include "acamera_connection_buffer_manager.h"
#define CMD_QUEUES_HALF_WORD_INX (ACAMERA_CMD_QUEUES_SIZE >> 3)

#elif ISP_HAS_CONNECTION_CHARDEV
#define ALIGNMENT_MASK 0
#include "system_chardev.h"

#endif

#include "acamera_command_api.h"
#include "hobot_sensor_iq_api.h"

static uint32_t act_active_flow_id;

#if ISP_HAS_CONNECTION_BUFFER

typedef struct {
	uint32_t id;
	uint32_t data; // actual data or detailled error code

	union {
		// Parsed values of ACT_CMD_FIELD:
		struct {
			uint32_t cmd_type : 8; // as in application_command( cmd_type, cmd, value, COMMAND_GET, &value );
			uint32_t cmd : 8;
			uint32_t status : 8;
			uint32_t req_type : 8; // One of API_READ, API_WRITE, API_RESET
		};
		uint32_t cmd_field;
	};
} acamera_api_request_t;

typedef struct {
	union {
		// Parsed values of ACT_ACK_CMD_FIELD:
		struct {
			uint32_t acked_req_type : 8; // One of API_READ, API_WRITE, API_RESET
			uint32_t unused : 8;
			uint32_t status : 8;
			uint32_t unused_2 : 8;
		};
		uint32_t ack_cmd_field;
	};

	uint32_t id;
	uint32_t data; // actual data or detailled error code
} acamera_api_ack_t;

static acamera_buffer_manager_t buff_mgr[ISP_IP_MAX] = { 0 };

#endif // ISP_HAS_CONNECTION_BUFFER

#ifdef TRACE
/* This printf library call put there intentionally to debug the connection
 * on the limited subset of the supported architectures
 * bypassing project loglevel settings.
 */
#define ACAMERA_CONNECTION_TRACE pr_info
#else
#define ACAMERA_CONNECTION_TRACE(...)
#endif // TRACE

enum { API_RESET = 0,
       API_READ,
       API_WRITE };

enum TransactionType {
	TransactionTypeRegRead = 1,
	TransactionTypeRegWrite,
	TransactionTypeRegMaskWrite,
	TransactionTypeLUTRead,
	TransactionTypeLUTWrite,

	TransactionTypeAPIRead = 10,
	TransactionTypeAPIWrite,

	TransactionTypeBUFRead = 20,
	TransactionTypeBUFWrite
};

typedef int (*data_read_f)(uint32_t hw_id, void *p_ctrl, uint8_t *data, int size);
typedef int (*data_write_f)(uint32_t hw_id, void *p_ctrl, const uint8_t *data, int size);

enum { STATE_IDLE,
       STATE_RX_DATA,
       STATE_SKIP_DATA,
       STATE_TX_PACKET };

typedef struct {
	void *param;
	data_read_f data_read;
	data_write_f data_write;
	int state;
	uint8_t buffer[CONNECTION_BUFFER_SIZE];
	uint32_t rx_buffer_inx;
	uint32_t rx_buffer_size;
	uint32_t tx_buffer_inx;
	uint32_t tx_buffer_size;
} acamera_socket_connection_t;

// sizeof(.) == 12
typedef struct {
	uint32_t total_size;
	uint32_t id;

	uint16_t type;
	uint8_t context;
	uint8_t reserved;
} acamera_socket_packet_header_t;

typedef struct {
	acamera_socket_packet_header_t header;

	union {
		// TransactionTypeRegRead/Write, TransactionTypeRegMaskWrite, TransactionTypeLUTRead/Write:
		struct {
			uint32_t offset;
			uint32_t size;
		} lut_reg_rw;

		// TransactionTypeAPIRead/Write
		struct {
			uint16_t cmd_type;
			uint16_t cmd;
			uint32_t value;
		} api_rw;

		// TransactionTypeBUFRead/Write
		struct {
			uint16_t id;
			uint16_t type;
			uint32_t size;
		} calibration_rw;
	} metadata;

	uint8_t data[];
} acamera_socket_input_packet_t;

typedef struct {
	acamera_socket_packet_header_t header;

	uint32_t status;

	uint8_t data[];
} acamera_socket_output_packet_t;

typedef union {
	acamera_socket_input_packet_t in;
	acamera_socket_output_packet_t out;
} acamera_socket_packet_t;

#if ISP_HAS_STREAM_CONNECTION
static acamera_socket_connection_t con;

static void reset_connection(void)
{
	con.state = STATE_IDLE;
	con.rx_buffer_inx = 0;
	con.tx_buffer_inx = 0;
	ACAMERA_CONNECTION_TRACE("Reset connection");
}
#endif // ISP_HAS_STREAM_CONNECTION

#if ISP_HAS_CONNECTION_BUFFER

// Both acamera_api_request_t and acamera_api_ack_t have the same size, 12 bytes
// The layout of the structure corresponds to the layout in memory
static void receive_api_request_and_ack(uint32_t hw_id, acamera_api_request_t *req, acamera_api_ack_t *ack)
{
	req->cmd_field = acamera_cmd_queues_array_data_read(phy_addr_isp(hw_id), 2);
	ack->ack_cmd_field = acamera_cmd_queues_array_data_read(phy_addr_isp(hw_id), CMD_QUEUES_HALF_WORD_INX);

	req->id = acamera_cmd_queues_array_data_read(phy_addr_isp(hw_id), 0);
	req->data = acamera_cmd_queues_array_data_read(phy_addr_isp(hw_id), 1);
}

static void send_api_request_and_ack(uint32_t hw_id, acamera_api_request_t *req, const acamera_api_ack_t *ack)
{
	acamera_cmd_queues_array_data_write(phy_addr_isp(hw_id), CMD_QUEUES_HALF_WORD_INX + 1, ack->id);
	acamera_cmd_queues_array_data_write(phy_addr_isp(hw_id), CMD_QUEUES_HALF_WORD_INX + 2, ack->data);
	acamera_cmd_queues_array_data_write(phy_addr_isp(hw_id), CMD_QUEUES_HALF_WORD_INX + 0, ack->ack_cmd_field);

	acamera_cmd_queues_array_data_write(phy_addr_isp(hw_id), 2, req->cmd_field);
}

#endif // ISP_HAS_CONNECTION_BUFFER

void acamera_connection_init(uint32_t hw_id)
{
	act_active_flow_id = 0;
#if ISP_HAS_STREAM_CONNECTION
	reset_connection();
#if ISP_HAS_CONNECTION_BUFFER
	acamera_api_request_t req = { 0 };
	acamera_api_ack_t ack = { 0 };

	acamera_buffer_manager_init(hw_id, &buff_mgr[hw_id], ACAMERA_CMD_QUEUES_BASE_ADDR, ACAMERA_CMD_QUEUES_SIZE / 2);
	LOG(LOG_INFO, "acamera connection Init.");
	con.param = &buff_mgr;
	con.data_read = (data_read_f)acamera_buffer_manager_read;
	con.data_write = (data_write_f)acamera_buffer_manager_write;

	req.req_type = API_RESET;
	ack.acked_req_type = API_RESET;

	send_api_request_and_ack(hw_id, &req, &ack);

	ACAMERA_CONNECTION_TRACE("Connection is buffer");

#elif ISP_HAS_CONNECTION_CHARDEV
	if (!acamera_chardev_init()) {
		ACAMERA_CONNECTION_TRACE("Connection is character device");
		con.data_read = (data_read_f)acamera_chardev_read;
		con.data_write = (data_write_f)acamera_chardev_write;
	} else {
		LOG(LOG_ERR, "Unable to register character device");
	}
#endif
	if (!con.data_read || !con.data_write) {
		LOG(LOG_WARNING, "Connection method is not defined");
	}
#endif // ISP_HAS_STREAM_CONNECTION
}

void acamera_connection_destroy(void)
{
	act_active_flow_id = 0;
#if ISP_HAS_STREAM_CONNECTION
#if ISP_HAS_CONNECTION_CHARDEV
	int rc = acamera_chardev_destroy();
	if (rc)
		LOG(LOG_ERR, "Unable to destroy character device with error %d", rc);
#else
	ACAMERA_CONNECTION_TRACE(LOG_WARNING, "Connection destroy method is not defined");
#endif /* connection type */
	con.param = NULL;
	con.data_read = NULL;
	con.data_write = NULL;
#endif /*ISP_HAS_STREAM_CONNECTION*/
}

#if ISP_HAS_STREAM_CONNECTION

static void set_active_flow_id(uint32_t flow_id)
{
	act_active_flow_id = flow_id;
}

static uint32_t get_active_flow_id(void)
{
	int32_t ret = 0;
	uint32_t hw_id = 0;
	uint32_t slot_id = 0;
	uint32_t flow_id = act_active_flow_id;
	ret = isp_get_hw_id_slot_id(flow_id, &hw_id, &slot_id);
	if (ret) {
		// search flow_id
		for (flow_id = 0; flow_id < ISP_SOC_SLOTS_MAX; flow_id++) {
			ret = isp_get_hw_id_slot_id(flow_id, &hw_id, &slot_id);
			if (!ret) {
				act_active_flow_id = flow_id;
				break;
			}
		}
	}
	return act_active_flow_id;
}

static void get_active_info(uint32_t *flow_id, uint32_t *hw_id, uint32_t *slot_id)
{
	int32_t ret = 0;
	*hw_id = 0;
	*slot_id = 4;
	*flow_id = get_active_flow_id();
	ret = isp_get_hw_id_slot_id(*flow_id, hw_id, slot_id);
	if (ret) {
		LOG(LOG_ERR, "no flow id is exist");
	}
}

static void isp_write_8(uint32_t hw_id, uint32_t slot_id, uint32_t addr, uint8_t value)
{
	int shift = (addr & 3) << 3;
	uint32_t mask = 0xFF << shift;
	uint32_t addr_align = addr & ~3;
	uint32_t addr_base = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)NULL;
	uint32_t data = 0;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if (acamera_isp_ctx_ptr) {
		addr_base = acamera_isp_ctx_ptr->settings.isp_base;

		data = system_isp_read_32(addr_base + addr_align);
		data = (data & ~mask) | ((uint32_t)value << shift);
		system_isp_write_32(addr_base + addr_align, data);
	}
}

static uint8_t isp_read_8(uint32_t hw_id, uint32_t slot_id, uint32_t addr)
{
	uint32_t addr_base = 0;
	uint8_t data = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)NULL;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if (acamera_isp_ctx_ptr) {
		addr_base = acamera_isp_ctx_ptr->settings.isp_base;
		data = system_isp_read_8(addr_base + addr);
	}

	return data;
}

static void isp_write_32(uint32_t hw_id, uint32_t slot_id, uint32_t addr, uint32_t value)
{
	uint32_t addr_base = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)NULL;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if (acamera_isp_ctx_ptr) {
		addr_base = acamera_isp_ctx_ptr->settings.isp_base;
		system_isp_write_32(addr_base + addr, value);
	}
}

static uint32_t isp_read_32(uint32_t hw_id, uint32_t slot_id, uint32_t addr)
{
	uint32_t addr_base = 0;
	uint32_t data = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)NULL;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if (acamera_isp_ctx_ptr) {
		addr_base = acamera_isp_ctx_ptr->settings.isp_base;
		data = system_isp_read_32(addr_base + addr);
	}

	return data;
}

static uint32_t check_request_reg_offset_range(uint32_t offset, uint32_t size)
{
	uint32_t ip_mode = 0;
	uint32_t end_offset = offset + size;
	if (end_offset <= LEN_ADDR_ISP) {
		ip_mode = ISP_PART; // isp
	} else if ((offset >= CIM_OFFSET) && (end_offset <= LEN_ADDR_CIM)) {
		ip_mode = CIM_PART; // cim
	} else if ((offset >= YNR_OFFSET) && (end_offset <= LEN_ADDR_YNR)) {
		ip_mode = YNR_PART; // ynr
	}
	return ip_mode;
}

static void cim_write8(uint32_t flow_id, uint32_t offset, uint8_t *data)
{
	uint32_t offset1 = (offset / 4) * 4;
	uint32_t rem = offset % 4;
	uint32_t r_data;
	uint32_t w_data;
	struct cim_interface_ops *cim_ops = (isp_module_cim_func_ops())->cops;
	if (cim_ops == NULL) {
		return;
	}
	cim_ops->cim_isp_read_reg(flow_id, offset1, &r_data);
	r_data = r_data & ~(0xff << (rem * 8));
	w_data = r_data | ((*data) << (rem * 8));
	cim_ops->cim_isp_write_reg(flow_id, offset1, &w_data);
	LOG(LOG_DEBUG, "[S%d] rem %d [%d], write offset %d, data %d", flow_id, rem, *data, offset1, w_data);
	return;
}

static uint8_t cim_read8(uint32_t flow_id, uint32_t offset)
{
	uint32_t offset1 = (offset / 4) * 4;
	uint32_t rem = offset % 4;
	uint32_t r_data;
	uint8_t data;
	struct cim_interface_ops *cim_ops = (isp_module_cim_func_ops())->cops;
	if (cim_ops == NULL) {
		return 0;
	}
	cim_ops->cim_isp_read_reg(flow_id, offset1, &r_data);
	data = (r_data >> (rem * 8)) & 0xff;
	return data;
}

static void ynr_write8(uint32_t offset, uint8_t *data, uint32_t flow_id, uint32_t slave_mode)
{
	uint32_t offset1 = (offset / 4) * 4;
	uint32_t rem = offset % 4;
	uint32_t r_data;
	uint32_t w_data;
	struct ynr_interface_ops *ynr_ops = (isp_module_ynr_func_ops())->cops;
	if (ynr_ops == NULL) {
		return;
	}
	r_data = ynr_ops->hobot_ynr_tool_read32_register(flow_id, slave_mode, offset1);
	r_data = r_data & ~(0xff << (rem * 8));
	if (data == NULL){
		LOG(LOG_ERR, "data is null\n");
		return;
	} else {
		w_data = r_data | ((*data) << (rem * 8));
		ynr_ops->hobot_ynr_tool_write32_register(flow_id, slave_mode, offset1, w_data);
		LOG(LOG_DEBUG, "[S%d] rem %d [%d], write offset %d, data %d", flow_id, rem, *data, offset1, w_data);
	}
	return;
}

static uint8_t ynr_read8(uint32_t offset, uint32_t flow_id, uint32_t slave_mode)
{
	uint32_t offset1 = (offset / 4) * 4;
	uint32_t rem = offset % 4;
	uint32_t r_data;
	uint8_t data;
	struct ynr_interface_ops *ynr_ops = (isp_module_ynr_func_ops())->cops;
	if (ynr_ops == NULL) {
		return 0;
	}
	r_data = ynr_ops->hobot_ynr_tool_read32_register(flow_id, slave_mode, offset1);
	data = (r_data >> (rem * 8)) & 0xff;
	return data;
}

static int32_t act_reg_read_8(uint32_t offset, uint32_t size, uint8_t *data)
{
	int32_t ret = 0;
	uint32_t len = size;
	uint32_t addr = offset;
	uint32_t addr_cim = offset - CIM_OFFSET;
	uint32_t addr_ynr = offset - YNR_OFFSET;
	uint32_t ip_mode = check_request_reg_offset_range(offset, size);
	uint32_t hw_id = 0;
	uint32_t slot_id = 0;
	uint32_t flow_id = 0;
	uint32_t slave_mode = 0;
	uint8_t *b = data;
	get_active_info(&flow_id, &hw_id, &slot_id);

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] read offset %d, size %d", hw_id, slot_id, flow_id, offset, size);
	switch (ip_mode) {
	case ISP_PART: // isp
		while (len--) {
			*b++ = isp_read_8(hw_id, slot_id, addr++);
		}
		break;
		case CIM_PART: // cim
 			while (len--) {
				*b++ = cim_read8(flow_id, addr_cim++);
			}
			break;
		case YNR_PART: // ynr
 			while (len--) {
				*b++ = ynr_read8(addr_ynr++, flow_id, slave_mode);
			}
			break;
	default:
		break;
	}
	return ret;
}

static int32_t act_reg_write_8(uint32_t offset, uint32_t size, uint8_t *data)
{
	int32_t ret = 0;
	uint32_t len = size;
	uint32_t addr = offset;
	uint32_t addr_cim = offset - CIM_OFFSET;
	uint32_t addr_ynr = offset - YNR_OFFSET;
	uint32_t ip_mode = check_request_reg_offset_range(offset, size);
	uint32_t hw_id = 0;
	uint32_t slot_id = 0;
	uint8_t *b = data;
	uint32_t flow_id = 0;
	uint32_t slave_mode = 0;
	get_active_info(&flow_id, &hw_id, &slot_id);

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] write offset %d, size %d", hw_id, slot_id, flow_id, offset, size);
	switch (ip_mode) {
	case ISP_PART: // isp
		while (len--) {
			isp_write_8(hw_id, slot_id, addr++, *b++);
		}
		break;
		case CIM_PART: // cim
            while(len--){
                cim_write8(flow_id, addr_cim++, b++);
            }
			break;
		case YNR_PART: // ynr
            while(len--){
                ynr_write8(addr_ynr++, b++, flow_id, slave_mode);
            }
			break;
	default:
		break;
	}
	return ret;
}

static int32_t act_reg_mask_write_8(uint32_t offset, uint32_t size, uint8_t *data, uint8_t *mask)
{
	int32_t ret = 0;
	uint32_t len = size;
	uint32_t addr = offset;
	uint32_t addr_cim = offset - CIM_OFFSET;
	uint32_t addr_ynr = offset - YNR_OFFSET;
	uint32_t ip_mode = check_request_reg_offset_range(offset, size);
	uint32_t hw_id = 0;
	uint32_t slot_id = 0;
	uint8_t *b = data;
	uint8_t temp = 0;
	uint8_t m = 0;
	uint32_t flow_id = 0;
	uint32_t slave_mode = 0;
	get_active_info(&flow_id, &hw_id, &slot_id);

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] write offset %d, size %d", hw_id, slot_id, flow_id, offset, size);
	switch (ip_mode) {
	case ISP_PART: // isp
		while (len--) {
			m = *mask++;
			temp = isp_read_8(hw_id, slot_id, addr);
			temp = (temp & ~m) | (m & *b++);
			isp_write_8(hw_id, slot_id, addr, temp);
			addr++;
		}
		break;
		case CIM_PART: // cim
            while(len--){
                m = *mask++;
                temp = cim_read8(flow_id, addr_cim);
                temp = (temp & ~m) | (m & *b++);
                cim_write8(flow_id, addr_cim, &temp);
                addr_cim++;
            }
			break;
		case YNR_PART: // ynr
            while(len--){
                m = *mask++;
                temp = ynr_read8(addr_ynr, flow_id, slave_mode);
                temp = (temp & ~m) | (m & *b++);
                ynr_write8(addr_ynr, &temp, flow_id, slave_mode);
                addr_ynr++;
            }
			break;
	default:
		break;
	}
	return ret;
}

static int32_t act_reg_read_32(uint32_t offset, uint32_t size, uint32_t *data)
{
	int32_t ret = 0;
	//uint32_t len = size;
	uint32_t addr = offset;
	uint32_t addr_cim = offset - CIM_OFFSET;
	uint32_t addr_ynr = offset - YNR_OFFSET;
	uint32_t ip_mode = check_request_reg_offset_range(offset, size);
	uint32_t hw_id = 0;
	uint32_t slot_id = 0;
	uint32_t *b = data;
	uint32_t i = 0;
	uint32_t flow_id = 0;
	uint32_t slave_mode = 0;
	struct ynr_interface_ops *ynr_ops = (isp_module_ynr_func_ops())->cops;
	struct cim_interface_ops *cim_ops = (isp_module_cim_func_ops())->cops;
	if ((cim_ops == NULL) || (ynr_ops == NULL)) {
		return 0;
	}
	get_active_info(&flow_id, &hw_id, &slot_id);

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] read offset %d, size %d", hw_id, slot_id, flow_id, offset, size);
	switch (ip_mode) {
	case ISP_PART: // isp_isp
		for (i = 0; i < size; i += 4) {
			*b++ = isp_read_32(hw_id, slot_id, addr);
			addr += 4;
		}
		break;
	case CIM_PART: // cim
		for (i = 0; i < size; i += 4) {
			cim_ops->cim_isp_read_reg(flow_id, addr_cim, b++);
			addr_cim += 4;
		}
		break;
	case YNR_PART: // ynr
		for (i = 0; i < size; i += 4) {
			*b = ynr_ops->hobot_ynr_tool_read32_register(flow_id, slave_mode, addr_ynr);
			b++;
			addr_ynr += 4;
		}
		break;
	default:
		break;
	}
	return ret;
}

static int32_t act_reg_write_32(uint32_t offset, uint32_t size, uint32_t *data)
{
	int32_t ret = 0;
	//uint32_t len = size;
	uint32_t addr = offset;
	uint32_t addr_cim = offset - CIM_OFFSET;
	uint32_t addr_ynr = offset - YNR_OFFSET;
	uint32_t ip_mode = check_request_reg_offset_range(offset, size);
	uint32_t hw_id = 0;
	uint32_t slot_id = 0;
	uint32_t *b = data;
	uint32_t i = 0;
	uint32_t flow_id = 0;
	uint32_t slave_mode = 0;
	struct ynr_interface_ops *ynr_ops = (isp_module_ynr_func_ops())->cops;
	struct cim_interface_ops *cim_ops = (isp_module_cim_func_ops())->cops;
	if ((cim_ops == NULL) || (ynr_ops == NULL)) {
		return 0;
	}
	get_active_info(&flow_id, &hw_id, &slot_id);

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] write offset %d, size %d", hw_id, slot_id, flow_id, offset, size);
	switch (ip_mode) {
	case ISP_PART: // isp
		for (i = 0; i < size; i += 4) {
			isp_write_32(hw_id, slot_id, addr, *b++);
			addr += 4;
		}
		break;
	case CIM_PART: // cim
		for (i = 0; i < size; i += 4) {
			cim_ops->cim_isp_write_reg(flow_id, addr_cim, b++);
			addr_cim += 4;
		}
		break;
	case YNR_PART: // ynr
		for (i = 0; i < size; i += 4) {
			ynr_ops->hobot_ynr_tool_write32_register(flow_id, slave_mode, addr_ynr, *b);
			b++;
			addr_ynr += 4;
		}
		break;
	default:
		break;
	}
	return ret;
}

static int32_t act_app_cmd(uint32_t cmd_type, uint32_t cmd, uint32_t value, uint32_t direction, uint32_t *ret_value)
{
	int32_t ret = 0;
	uint32_t hw_id = 0;
	uint32_t slot_id = 0;
	uint32_t flow_id = 0;
	uint32_t width = 0;
	struct sensor_iq_ops_s *iq_ops = (isp_module_iq_func_ops())->cops;

	if (iq_ops == NULL) {
		return -1;
	}

	*ret_value = SUCCESS;
	get_active_info(&flow_id, &hw_id, &slot_id);
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] cmd_type %d, cmd %d, value %d, direction %d", hw_id, slot_id, flow_id,
	    cmd_type, cmd, value, direction);
	if ((cmd_type == TSYSTEM) && (cmd == BUFFER_DATA_TYPE) && (value >= CALIBRATION_TOTAL_SIZE)) {
		// get cim/ynr calib info
		calib_table lut;
		ret = iq_ops->p_sensor_iq_get_calib_data(flow_id, value, &lut);
		// the description format is 2 bits for width
		// 15 bits for rows number and 15 bits for cols number
		if (lut.width > 0) {
			width = lut.width - 1;
		}
		*ret_value = ((width << 30) | ((uint32_t)lut.rows << 15) | (uint32_t)lut.cols);
	} else if ((cmd_type == TGENERAL) && (cmd == ACTIVE_FLOW_ID_CONTEXT)) {
		if (direction == COMMAND_SET) {
			set_active_flow_id(value);
		} else if (direction == COMMAND_GET) {
			*ret_value = get_active_flow_id();
		} else {
			ret = -1;
		}
	} else if ((cmd_type == TGENERAL) && (cmd == CONTEXT_NUMBER)) {
		if (direction == COMMAND_GET) {
			*ret_value = ISP_SOC_SLOTS_MAX;
		} else {
			ret = -1;
		}
	} else {
		acamera_command(hw_id, slot_id, cmd_type, cmd, value, direction, ret_value);
	}
	return ret;
}

static int32_t act_calib_lut(uint32_t type, uint32_t id, uint32_t direction, void *data, uint32_t data_size,
			     uint32_t *ret_value)
{
	int32_t ret = 0;
	uint32_t hw_id = 0;
	uint32_t slot_id = 0;
	uint32_t flow_id = 0;
	struct sensor_iq_ops_s *iq_ops = (isp_module_iq_func_ops())->cops;

	if (iq_ops == NULL) {
		return -1;
	}

	get_active_info(&flow_id, &hw_id, &slot_id);
	*ret_value = SUCCESS;
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] type %d, id %d, data size %d direction %d", hw_id, slot_id, flow_id,
	    type, id, data_size, direction);
	if (id < CALIBRATION_TOTAL_SIZE) {
		// isp
		acamera_api_calibration(hw_id, slot_id, type, id, direction, data, data_size, ret_value);
	} else {
		// ynr/cim
		ret = iq_ops->p_sensor_iq_api_calib(flow_id, id, direction, data, data_size);
		if (ret) {
			*ret_value = FAIL;
		}
	}
	return ret;
}

static uint32_t process_request(void)
{
	acamera_socket_packet_t *packet = (acamera_socket_packet_t *)con.buffer;

	// Max packet sizes, for read and writes. We check max_write_size is not "negative" further below.
	static const uint32_t max_read_size = CONNECTION_BUFFER_SIZE - sizeof(acamera_socket_output_packet_t);
	uint32_t max_write_size = packet->in.header.total_size - sizeof(acamera_socket_input_packet_t);

	// Temporary variables
	uint16_t type = packet->in.header.type;
	bool has_extra_data;
	uint32_t offset, size, value;
	uint16_t cmdtype, cmd, id, buf_class;
	int32_t ret = 0;

	//uint32_t hw_id = application_get_active_param();

	// Note: if the input is truncated, only the header is sent back...
	// Note: STATE_IDLE set rx_buffer_size to packet->in.header.total_size
	ACAMERA_CONNECTION_TRACE("Processing packet size %u, id %u, type %u\n", packet->in.header.total_size,
				 packet->in.header.id, type);

	// Check if the packet may contain extra data. If it doesn't, the maximum allowed size of the packet is sizeof(acamera_socket_input_packet_t), also the minimum.
	has_extra_data = type == TransactionTypeRegWrite || type == TransactionTypeRegMaskWrite ||
			 type == TransactionTypeLUTWrite || type == TransactionTypeBUFWrite;

	// Check the minimum size of the input packet, and the maximum size allowed by the protocol:
	if (packet->in.header.total_size < sizeof(acamera_socket_input_packet_t) ||
	    (!has_extra_data && packet->in.header.total_size > sizeof(acamera_socket_input_packet_t))) {
		LOG(LOG_WARNING, "Wrong packet size %u for type %u.", (unsigned int)con.rx_buffer_size,
		    (unsigned int)type);
		con.state = STATE_TX_PACKET;
		con.tx_buffer_inx = 0;
		con.tx_buffer_size = sizeof(acamera_socket_packet_header_t);
		packet->out.header.total_size = sizeof(acamera_socket_packet_header_t);
		return packet->out.header.total_size;
	}

	// Set output packet minimum size. Note that this overwrites packet->in.header.total_packet_size and packet->in.total_packet_size...
	packet->out.header.total_size = sizeof(acamera_socket_output_packet_t);

	// Setting output packet status overwrites input metadata fields, so we must parse them first.

	switch (type) {
	case TransactionTypeRegRead:
		offset = packet->in.metadata.lut_reg_rw.offset;
		size = packet->in.metadata.lut_reg_rw.size;
		if (size <= max_read_size) {
			packet->out.header.total_size += size;
			packet->out.status = SUCCESS;
			uint8_t *b = packet->out.data;
			act_reg_read_8(offset, size, b);
		} else {
			packet->out.status = FAIL;
			LOG(LOG_WARNING, "Wrong request size %u for type %u.", (unsigned int)size, (unsigned int)type);
		}
		break;
	case TransactionTypeRegWrite:
		offset = packet->in.metadata.lut_reg_rw.offset;
		size = packet->in.metadata.lut_reg_rw.size;
		if (size <= max_write_size) {
			packet->out.status = SUCCESS;
			uint8_t *b = packet->in.data;
			act_reg_write_8(offset, size, b);
		} else {
			packet->out.status = FAIL;
			LOG(LOG_WARNING, "Wrong request size %u for type %u.", (unsigned int)size, (unsigned int)type);
		}
		break;
	case TransactionTypeRegMaskWrite:
		offset = packet->in.metadata.lut_reg_rw.offset;
		size = packet->in.metadata.lut_reg_rw.size;
		if (2 * size <= max_write_size) {
			packet->out.status = SUCCESS;
			uint8_t *b = packet->in.data;
			uint8_t *mask = packet->in.data + size;
			act_reg_mask_write_8(offset, size, b, mask);
		} else {
			packet->out.status = FAIL;
			LOG(LOG_WARNING, "Wrong request size %u for type %u.", (unsigned int)size, (unsigned int)type);
		}
		break;
	case TransactionTypeLUTRead:
		offset = packet->in.metadata.lut_reg_rw.offset;
		size = packet->in.metadata.lut_reg_rw.size;
		if (size <= max_read_size && !(size & 3) && !(offset & 3)) {
			packet->out.header.total_size += size;
			packet->out.status = SUCCESS;
			uint32_t *b = (uint32_t *)packet->out.data;
			act_reg_read_32(offset, size, b);
		} else {
			packet->out.status = FAIL;
			LOG(LOG_WARNING, "Wrong request size %u for type %u.", (unsigned int)size, (unsigned int)type);
		}
		break;
	case TransactionTypeLUTWrite:
		offset = packet->in.metadata.lut_reg_rw.offset;
		size = packet->in.metadata.lut_reg_rw.size;
		if (size <= max_write_size && !(size & 3) && !(offset & 3)) {
			packet->out.status = SUCCESS;
			uint32_t *b = (uint32_t *)packet->in.data;
			act_reg_write_32(offset, size, b);
		} else {
			packet->out.status = FAIL;
			LOG(LOG_WARNING, "Wrong request size %u for type %u.", (unsigned int)size, (unsigned int)type);
		}
		break;
	case TransactionTypeAPIRead:
		cmdtype = packet->in.metadata.api_rw.cmd_type;
		cmd = packet->in.metadata.api_rw.cmd;
		value = packet->in.metadata.api_rw.value;
		packet->out.header.total_size += 4;
		ret = act_app_cmd(cmdtype, cmd, value, COMMAND_GET, (uint32_t *)packet->out.data);
		if (ret) {
			packet->out.status = FAIL;
		} else {
			packet->out.status = SUCCESS;
		}
		break;
	case TransactionTypeAPIWrite:
		cmdtype = packet->in.metadata.api_rw.cmd_type;
		cmd = packet->in.metadata.api_rw.cmd;
		value = packet->in.metadata.api_rw.value;
		packet->out.header.total_size += 4; // FIXME: explain why? Shouldn't we discard the result?
		ret = act_app_cmd(cmdtype, cmd, value, COMMAND_SET, (uint32_t *)packet->out.data);
		if (ret) {
			packet->out.status = FAIL;
		} else {
			packet->out.status = SUCCESS;
		}
		break;
	case TransactionTypeBUFRead:
		id = packet->in.metadata.calibration_rw.id;
		buf_class = packet->in.metadata.calibration_rw.type;
		size = packet->in.metadata.calibration_rw.size;
		if (size <= max_read_size) {
			switch (buf_class) {
			case STATIC_CALIBRATIONS_ID:
			case DYNAMIC_CALIBRATIONS_ID:
				ret = act_calib_lut(buf_class, id, COMMAND_GET, packet->out.data, size, &value);
				if (ret) {
					packet->out.status = FAIL;
				} else {
					packet->out.status = SUCCESS;
				}

				if (packet->out.status == SUCCESS) {
					packet->out.header.total_size += size;
				}
				break;
			case FILE_TRANSFER_ID:
			default:
				packet->out.status = FAIL;
				LOG(LOG_WARNING, "Wrong buffer class %u.", (unsigned int)buf_class);
			}
		} else {
			packet->out.status = FAIL;
			LOG(LOG_WARNING, "Wrong request size %u for type %u.", (unsigned int)size, (unsigned int)type);
		}
		break;
	case TransactionTypeBUFWrite:
		id = packet->in.metadata.calibration_rw.id;
		buf_class = packet->in.metadata.calibration_rw.type;
		size = packet->in.metadata.calibration_rw.size;
		if (size <= max_read_size) {
			switch (buf_class) {
			case STATIC_CALIBRATIONS_ID:
			case DYNAMIC_CALIBRATIONS_ID:
				ret = act_calib_lut(buf_class, id, COMMAND_SET, packet->in.data, size, &value);
				if (ret) {
					packet->out.status = FAIL;
				} else {
					packet->out.status = SUCCESS;
				}
				break;
			case FILE_TRANSFER_ID:
			default:
				packet->out.status = FAIL;
				LOG(LOG_WARNING, "Wrong buffer class %d.", buf_class);
			}
		} else {
			packet->out.status = FAIL;
			LOG(LOG_WARNING, "Wrong request size %u for type %u.", (unsigned int)size, (unsigned int)type);
		}
		break;
	default:
		packet->out.header.total_size = sizeof(acamera_socket_packet_header_t); // no output
		LOG(LOG_WARNING, "Wrong packet type %d.", type);
	}

	return packet->out.header.total_size;
}

#endif // ISP_HAS_STREAM_CONNECTION

#if ISP_HAS_CONNECTION_BUFFER

static void send_api_response(uint32_t hw_id, acamera_api_request_t *req, acamera_api_ack_t *ack, uint32_t status,
			      uint32_t data)
{
	ack->id = req->id;
	ack->acked_req_type = req->req_type;
	ack->status = status;
	ack->data = data;
	req->req_type = API_RESET;
	req->status = 0;
	send_api_request_and_ack(hw_id, req, ack);
}

static void process_api_request(uint32_t hw_id)
{
	acamera_api_request_t req;
	acamera_api_ack_t ack;

	receive_api_request_and_ack(hw_id, &req, &ack);

	uint32_t status;
	uint32_t data;

	switch (req.req_type) {
	case API_READ:
		if (ack.acked_req_type == API_RESET) {
			status = application_command(hw_id, (uint8_t)req.cmd_type, (uint8_t)req.cmd, req.data,
						     COMMAND_GET, &data);
			if ((status != SUCCESS) && (status != NOT_SUPPORTED) && (status != NOT_IMPLEMENTED)) {
				LOG(LOG_ERR, "Error at cmd: 0x%x, value: %d, status: %d.", req.cmd, req.data, status);
			}
			send_api_response(hw_id, &req, &ack, status, data);
		}
		break;
	case API_WRITE:
		if (ack.acked_req_type == API_RESET) {
			status = application_command(hw_id, (uint8_t)req.cmd_type, (uint8_t)req.cmd, req.data,
						     COMMAND_SET, &data);
			if ((status != SUCCESS) && (status != NOT_SUPPORTED) && (status != NOT_IMPLEMENTED)) {
				LOG(LOG_ERR, "Error at cmd: %d, value: %d, status: %d.", req.cmd, req.data, status);
			}
			send_api_response(hw_id, &req, &ack, status, data);
		}
		break;
	case API_RESET:
		break;
	default:
		LOG(LOG_ERR, "Wrong request %u.", req.req_type);
		data = ERR_BAD_ARGUMENT;
		status = FAIL;
		send_api_response(hw_id, &req, &ack, status, data);
		break;
	}
}

#endif // ISP_HAS_CONNECTION_BUFFER

void process_socket_request(uint32_t hw_id)
{
#if ISP_HAS_STREAM_CONNECTION
	int res = 0;
	int cnt = 20;
	uint32_t *const buf = (uint32_t *)con.buffer;

	if (!con.data_read || !con.data_write) {
		return;
	}

	do {
		switch (con.state) {
		case STATE_IDLE:
			res = con.data_read(hw_id, con.param, &con.buffer[con.rx_buffer_inx],
					    sizeof(acamera_socket_packet_header_t) - con.rx_buffer_inx);
			if (res != 0)
				ACAMERA_CONNECTION_TRACE("State %d res %d\n", con.state, res);
			if (res < 0) {
				reset_connection();
				return;
			}
			con.rx_buffer_inx += res;
			if (con.rx_buffer_inx >= sizeof(acamera_socket_packet_header_t)) {
				con.rx_buffer_size = buf[0];
				if (con.rx_buffer_size > CONNECTION_BUFFER_SIZE) {
					reset_connection();
					LOG(LOG_WARNING, "Too big request %u, maximum allowed %u.",
					    (unsigned int)con.rx_buffer_size, (unsigned int)CONNECTION_BUFFER_SIZE);
					con.state = STATE_SKIP_DATA;
				} else {
					con.state = STATE_RX_DATA;
				}
			}
			break;
		case STATE_SKIP_DATA:
			res = con.data_read(hw_id, con.param, &con.buffer[sizeof(acamera_socket_packet_header_t)],
					    MIN(CONNECTION_BUFFER_SIZE - sizeof(acamera_socket_packet_header_t),
						con.rx_buffer_size - con.rx_buffer_inx));
			if (res != 0)
				ACAMERA_CONNECTION_TRACE("State %d res %d\n", con.state, res);
			if (res < 0) {
				reset_connection();
				return;
			}
			con.rx_buffer_inx += res;
			if (con.rx_buffer_inx >= con.rx_buffer_size) {
				con.tx_buffer_size = sizeof(acamera_socket_packet_header_t);
				*buf = con.tx_buffer_size;
				con.tx_buffer_inx = 0;
				con.state = STATE_TX_PACKET;
			}
			break;
		case STATE_RX_DATA:
			res = con.data_read(hw_id, con.param, &con.buffer[con.rx_buffer_inx],
					    con.rx_buffer_size - con.rx_buffer_inx);
			if (res != 0)
				ACAMERA_CONNECTION_TRACE("State %d res %d\n", con.state, res);
			if (res < 0) {
				reset_connection();
				return;
			}
			con.rx_buffer_inx += res;
			if (con.rx_buffer_inx >= con.rx_buffer_size) {
				uint32_t sz = process_request();
				con.tx_buffer_size = (sz + ALIGNMENT_MASK) & ~ALIGNMENT_MASK;
				con.tx_buffer_inx = 0;
				con.state = STATE_TX_PACKET;
			}
			break;
		case STATE_TX_PACKET:
			res = con.data_write(hw_id, con.param, &con.buffer[con.tx_buffer_inx],
					     con.tx_buffer_size - con.tx_buffer_inx);
			if (res != 0)
				ACAMERA_CONNECTION_TRACE("State %d res %d\n", con.state, res);
			if (res < 0) {
				reset_connection();
				return;
			}
			con.tx_buffer_inx += res;
			if (con.tx_buffer_inx >= con.tx_buffer_size) {
				ACAMERA_CONNECTION_TRACE("Packet size %ld is transferred\n", con.tx_buffer_size);
				reset_connection();
				return; // This will make sure that FW itself will work as required.
			}
			break;
		default:
			res = -1;
			LOG(LOG_CRIT, "Wrong state %d", con.state);
			reset_connection();
			return;
		}
	} while (res > 0 && --cnt);
#endif // ISP_HAS_STREAM_CONNECTION
}

void acamera_connection_process(uint32_t hw_id)
{
#if ISP_HAS_STREAM_CONNECTION
#if ISP_HAS_CONNECTION_BUFFER
	process_api_request(hw_id);
#endif // ISP_HAS_CONNECTION_BUFFER

	process_socket_request(hw_id);
#endif // ISP_HAS_STREAM_CONNECTION
}
