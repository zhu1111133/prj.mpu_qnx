/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef __MIPI_DSI_HOST_DEBUG_H__
#define __MIPI_DSI_HOST_DEBUG_H__
#ifdef __linux__
#include <linux/types.h>
#endif

#define DSI_DEBUG_NUM			(128U)
#define IRQ_NAME_MAX			(128)
#define MIPI_DSI_HOST_NAME_LENGTH	(16)

enum mipi_dsi_host_irq_type_e {
       MIPI_DSI_HOST_INT0,
       MIPI_DSI_HOST_INT1,
       MIPI_DSI_HOST_INT_AP0,
       MIPI_DSI_HOST_INT_AP1,
       MIPI_DSI_HOST_INT_AP2,
       MIPI_DSI_HOST_INT_MAX,
};

struct mipi_dsi_host_debug_pri_t {
	uint32_t 			id;
	uint32_t 			irq_cnt;
	uint32_t 			fchm[DSI_DEBUG_NUM];
	uint32_t 			irq_status[DSI_DEBUG_NUM];
	char 			    	irq_name[DSI_DEBUG_NUM][IRQ_NAME_MAX];
	uint32_t 			irq_list[MIPI_DSI_HOST_INT_MAX];
	enum mipi_dsi_host_irq_type_e	irq_type;
};

struct dentry *mipi_dsi_host_create_debugfs(struct mipi_dsi_host_debug_pri_t *debug, uint8_t id);
void mipi_dsi_host_save_irq(uint8_t id, uint16_t fchm, char *name, uint32_t status, enum mipi_dsi_host_irq_type_e type);
void mipi_dsi_host_save_curr_irq(uint8_t id, enum mipi_dsi_host_irq_type_e type, uint32_t irq);
#endif
