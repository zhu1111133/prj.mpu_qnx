/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2024, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file heartbeat.h
 */
#ifndef HEARTBEAT_H
#define HEARTBEAT_H

void hb_heartbeat_enable(void);
void hb_heartbeat_disable(void);
int8_t hb_heartbeat_is_enabled(void);

uint32_t hb_heartbeat_interval_get();
void hb_heartbeat_interval_set(uint32_t interval_ms);
void hb_heartbeat_inject_set(int8_t val);

#endif
