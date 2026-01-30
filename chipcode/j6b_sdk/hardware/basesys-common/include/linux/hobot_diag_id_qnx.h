/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: junhui.wang<junhui.wang@horizon.cc>
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *  Author: jiahua.zhang<jiahua.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef HOBOT_DIAG_ID_QNX_H_
#define HOBOT_DIAG_ID_QNX_H_

/* diag ipc */
#define FUSA_IOC_MAGIC	'r'
#define	DIAG_FUSA_FUNC_REGISTER		            _IOWR(FUSA_IOC_MAGIC, 1U, int)
#define	DIAG_WAIT_EVENT                         _IOWR(FUSA_IOC_MAGIC, 2U, int)
#define	DIAG_SEND_EVENT_HARDWARE                _IOWR(FUSA_IOC_MAGIC, 3U, int)
#define DIAG_SEND_EVENT_HARDWARE_PLAYLOAD       _IOWR(FUSA_IOC_MAGIC, 4U, int)
#define	DIAG_SEND_EVENT_SOFTWARE_PLAYLOAD       _IOWR(FUSA_IOC_MAGIC, 5U, int)
#define	DIAG_SET_STL_LOCATION                   _IOWR(FUSA_IOC_MAGIC, 6U, int)
#define DIAG_CF_DEBUG_PORT                      _IOWR(FUSA_IOC_MAGIC, 7U, int)
#define DIAG_NCF_DEBUG_PORT                     _IOWR(FUSA_IOC_MAGIC, 8U, int)
#define DIAG_CLEAR_CF_DEBUG_PORT                _IOWR(FUSA_IOC_MAGIC, 9U, int)
#define DIAG_CLEAR_NCF_DEBUG_PORT               _IOWR(FUSA_IOC_MAGIC, 10U, int)
#define DIAG_CODE_DETECT_SWITCH                 _IOWR(FUSA_IOC_MAGIC, 11U, int)
// #define DIAG_INJECT_CB                          _IOWR(FUSA_IOC_MAGIC, 12, int)
#define DIAG_REPORT_PROBE_STA                   _IOWR(FUSA_IOC_MAGIC, 13U, int)
#define DIAG_REPORT_REMOVE_STA                  _IOWR(FUSA_IOC_MAGIC, 14U, int)
#define DIAG_REPORT_SUSPEND_STA                 _IOWR(FUSA_IOC_MAGIC, 15U, int)
#define DIAG_REPORT_RESMUE_STA                  _IOWR(FUSA_IOC_MAGIC, 16U, int)
#define	DIAG_FUSA_FUNC_UNREGISTER		        _IOWR(FUSA_IOC_MAGIC, 17U, int)
#define	DIAG_REPORT_SELFCHECK_STA		        _IOWR(FUSA_IOC_MAGIC, 18U, int)
#define	DIAG_SEND_EVENT_SOFTWARE		        _IOWR(FUSA_IOC_MAGIC, 19U, int)
#define	DIAG_CODE_SET_ANSWER_CORE		        _IOWR(FUSA_IOC_MAGIC, 20U, int)
#define	DIAG_GET_MODULEID_BY_ERRCODE		    _IOWR(FUSA_IOC_MAGIC, 21U, int)
#define	DIAG_OBTAIN_EXECUTION_PERMISSIONS	    _IOWR(FUSA_IOC_MAGIC, 22U, int)
#define	DIAG_GET_SELFCHECK_BY_ERRCODE	        _IOWR(FUSA_IOC_MAGIC, 23U, int)
#define	DIAG_CLEAR_STL_ERRCNT	                _IOWR(FUSA_IOC_MAGIC, 24U, int)
#define	DIAG_CODE_SET_VM	                    _IOWR(FUSA_IOC_MAGIC, 25U, int)

#define	DIAG_SEND_EVENT	                        _IOWR(FUSA_IOC_MAGIC, 26U, int)
#define	DIAG_SEND_EVENT_PAYLOAD                 _IOWR(FUSA_IOC_MAGIC, 27U, int)
#define	DIAG_REPORT_PERIODIC_STA                _IOWR(FUSA_IOC_MAGIC, 28U, int)

#define	FUSA_HANDLER_CB		            1
#define	INJECT_CB		                2
#define	SELFCHECK_CB	                3
#define	CLEAR_CB	                    4
#define	PERIODIC_CHECK	                5

#define DIAG_CALLBACK_ONLINE            1
#define DIAG_CALLBACK_RECEIVED          2
#define DIAG_CALLBACK_GET               3

#define DIAG_PERIODIC_CHECK_MASK_INVALID      -4
#define FUSA_QNX_THREAD_STACK_SIZE		(32 * 1024)

/** @brief Autogen:typedef_ModuleId_QNX */
typedef enum {
    ModuleDiag_APPStart = 0x1000,        /*4096 Don't change this enum!!!*/
    ModuleId_APPInitrc = 0x1001,        /*4097 For Initrc */
    ModuleDiag_APPMax = 0x1FFF,
}Hobot_ModuleId_QNX;

#endif /*ifndef HOBOT_DIAG_ID_QNX_H_*/
