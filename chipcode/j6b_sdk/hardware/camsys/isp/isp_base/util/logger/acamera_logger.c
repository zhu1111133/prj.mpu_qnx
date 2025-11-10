/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2021 ARM or its affiliates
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

#include "acamera_logger.h"
#include "vio_debug_api.h"
#include "osal.h"
/* If the kernel is not used then simply define these strings to empty string.
 * This way we can have a single LUT definition */

#ifndef KERN_DEBUG
#define KERN_DEBUG ""
#endif

#ifndef KERN_INFO
#define KERN_INFO ""
#endif

#ifndef KERN_NOTICE
#define KERN_NOTICE ""
#endif

#ifndef KERN_WARNING
#define KERN_WARNING ""
#endif

#ifndef KERN_ERR
#define KERN_ERR ""
#endif

#ifndef KERN_CRIT
#define KERN_CRIT ""
#endif

#ifndef KERN_ALERT
#define KERN_ALERT ""
#endif

#ifndef KERN_EMERG
#define KERN_EMERG ""
#endif

/*Table of const pointers to const strings. */
static const char *const m_level_names[LOG_LEVEL_MAX] = {
	[LOG_LEVEL_DEBUG] = KERN_DEBUG LOG_COLOR_DEBUG "[D|ISP"LOG_COLOR_DEFAULT"",
	[LOG_LEVEL_INFO] = KERN_INFO LOG_COLOR_INFO "[I|ISP"LOG_COLOR_DEFAULT"",
	[LOG_LEVEL_NOTICE] = KERN_NOTICE LOG_COLOR_NOTICE "[N|ISP"LOG_COLOR_DEFAULT"",
	[LOG_LEVEL_WARNING] = KERN_WARNING LOG_COLOR_WARN "[W|ISP"LOG_COLOR_DEFAULT"",
	[LOG_LEVEL_ERROR] = KERN_ERR LOG_COLOR_ERROR "[E|ISP"LOG_COLOR_DEFAULT"",
	[LOG_LEVEL_CRIT] = KERN_CRIT LOG_COLOR_CRIT "[C|ISP"LOG_COLOR_DEFAULT"",
	[LOG_LEVEL_ALERT] = KERN_ALERT LOG_COLOR_CRIT "[A|ISP"LOG_COLOR_DEFAULT"",
	[LOG_LEVEL_EMERG] = KERN_EMERG LOG_COLOR_CRIT "[EMERG|ISP"LOG_COLOR_DEFAULT"",
};

/*Table of const pointers to const strings. */
static const char *const m_mask_names[LOG_MODULE_MAX] = {
	[LOG_MODULE_FW_GENERIC] = "[GENERIC]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_MCFE] = "[MCFE]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_SBUF] = "[SBUF]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_CMOS] = "[CMOS]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_SENSOR] = "[SENSOR]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_DECOMPANDER] = "[DECOMPANDER]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_AE_MANUAL] = "[AE_MANUAL]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_AWB_MANUAL] = "[AWB_MANUAL]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_SHARPENING] = "[SHARPENING]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_MESH_SHADING] = "[MESH_SHADING]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_DEFECT_PIXEL] = "[DEFECT_PIXEL]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_IRIDIX8_MANUAL] = "[IRIDIX8_MANUAL]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_COLOR_MATRIX] = "[COLOR_MATRIX]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_NOISE_REDUCTION] = "[NOISE_REDUCTION]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_OUTPUT_FORMATTER] = "[OUTPUT_FORMATTER]"LOG_COLOR_DEFAULT"",
	[LOG_MODULE_SOC_SENSOR] = "[SOC_SENSOR]"LOG_COLOR_DEFAULT"",
};

/** logger internal data structure*/
static struct {
	void *lock; /**< Pointer to a lock object (optional). */
	alog_lock_fn log_lock_fn; /**< User provided locking function, NULL by default. */
	alog_level_t level; /**< Current log level. */
	alog_mask_t mask; /**< current log mask*/

} g_alog = { .lock = NULL,
	     .log_lock_fn = NULL,
	     .level = LOG_DEFAULT_VALUE,
	     .mask = (alog_mask_t)((1u << LOG_MODULE_MAX) - 1u) };

void alog_lock(void)
{
	if (g_alog.log_lock_fn)
		g_alog.log_lock_fn(true, g_alog.lock);
}

void alog_unlock(void)
{
	if (g_alog.log_lock_fn)
		g_alog.log_lock_fn(false, g_alog.lock);
}

void alog_set_locking(alog_lock_fn fun, void *lock)
{
	g_alog.log_lock_fn = fun;
	g_alog.lock = lock;
}

void alog_set_level(const alog_level_t level)
{
	if (level < LOG_LEVEL_MAX) {
		alog_lock();
		g_alog.level = level;
		alog_unlock();
	}
}

alog_level_t alog_get_level(void)
{
	return g_alog.level;
}

void alog_set_mask(const alog_mask_t mask)
{
	alog_lock();
	g_alog.mask = mask;
	alog_unlock();
}

alog_mask_t alog_get_mask(void)
{
	return g_alog.mask;
}

bool alog_check_level(const alog_level_t level)
{
	if (g_alog.level == LOG_LEVEL_NOTHING)
		return false;
	if (level < g_alog.level)
		return false;
	// if ( ( ( 1 << level ) & g_alog.mask ) == 0 ) return false;
	return true;
}

bool alog_check_mask(const alog_mask_t mask)
{
	if (g_alog.mask & (1 << mask))
		return true;
	return false;
}

const char *alog_level_string(const alog_level_t level)
{
	return m_level_names[level % LOG_LEVEL_MAX];
}

const char *alog_mask_string(const alog_mask_t mask)
{
	return m_mask_names[mask % LOG_MODULE_MAX];
}

void LOG_ISP(alog_level_t level, int32_t module, const char *format, ...)
{
#ifndef HOBOT_MCU_CAMSYS
	va_list ptr;
#else
	char *ptr;
#endif
	char buf[1024] = { 0 };

	if (alog_check_level(level) && alog_check_mask(module)) {
		if (level == LOG_LEVEL_NOTICE) {
#ifndef HOBOT_MCU_CAMSYS
	#ifdef CONFIG_DYNAMIC_DEBUG
			DEFINE_DYNAMIC_DEBUG_METADATA(id, __func__);
			if (!DYNAMIC_DEBUG_BRANCH(id)) {
				return;
			}
	#endif
#endif
		}
		va_start(ptr, format);
		(void)vsnprintf(buf, 1024, format, ptr);
		va_end(ptr);
		ACAMERA_LOG_WRITE(level, module, buf);
	}
	return;
}

void LOG_ISP_TRACE_WRAPPER(const char *format, ...)
{
#ifndef HOBOT_MCU_CAMSYS
	va_list ptr;
#else
	char *ptr;
#endif
	va_start(ptr, format);
	char buf[1024];
	vsnprintf(buf, 1023, format, ptr);
	strcat(buf, "\n");
	va_end(ptr);
	vio_trace_log_warpper(buf);
}

