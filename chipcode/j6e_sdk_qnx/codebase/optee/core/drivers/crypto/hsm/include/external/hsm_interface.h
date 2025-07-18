/*======================================================================================================================
 *  COPYRIGHT NOTICE
 *
 *  Copyright (C) 2023-2025 Horizon Robotics, Inc.
 *
 *  All rights reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : Crypto
 *  Dependencies         : MCU
 *
 *  SW Version           :
 *  Build Version        :
 *  Author               :
 *  Vendor               : Horizon Robotics
 *
 *  Autosar Version      : 4.4.0
 *  Autosar Revision     : ASR_REL_4_4_REV_0000
 *  Autosar Conf.Variant :
======================================================================================================================*/
/**
 * @file hsm_interface.h
 *
 * @NO{S06E11C01}
 * @ASIL{B}
 */

#ifndef _HSM_INTERFACE_H_
#define _HSM_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

#include "hsm_km_interface.h"
#include "hsm_trng_interface.h"
#include "hsm_crypto_interface.h"
#include "hsm_efuse_interface.h"
#include "hsm_update_interface.h"
#include "hsm_common_interface.h"
#include "hsm_debug_interface.h"
#include "hsm_fusa_interface.h"
#include "hsm_lifecycle_interface.h"
#include "hsm_firprogram_interface.h"
#include "hsm_fw_update_interface.h"
#include "hsm_prov_interface.h"
#include "host_prov_interface.h"
#include "hsm_autosense_interface.h"
#include "hsm_otfcrc_interface.h"
#include "hsm_log_interface.h"

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct Hsm_MsgSrvType
 * Describe all ipc serivces supported by hsm
 * @NO{S06E11C01}
 */
typedef struct {
	uint32_t Magic; /**< Magic of ipc serivce. HSM_MSG_DATA_MAGIC */
	uint32_t SrvType; /**< Type of ipc serivce. Hsm_ServiceType */
	uint32_t Session; /**<@ Channed id or Session id of host */
	uint16_t ChanId; /**<@ Channed id or Session id of host */
	uint16_t Instance; /**<@ Channed id or Session id of host */
    uint32_t TimeOut; /**< TimeOut for the synchronous requests(us) */
	uint32_t ReplySize;	/**< Example: sizeof(CryptoReply) */
	Hsm_ReqType  ReqType; /**< Hsm_ReqType */
	Hsm_MsgType  SrcId;   /**< Owner of source msg source.Hsm_MsgType*/
	Hsm_MsgType  DstId;  /**< Owner of destination msg. Hsm_MsgType*/
	Hsm_SrvResponseType Result; /**< Response from hsm init value=HSM_RSP_INIT*/
	Hsm_SrvResponseType PollState; /**< Response from hsm init value=HSM_RSP_INIT;NA*/
	union {
		/**<@brief inter core init hsm */
		Hsm_InitReqType     InitReq; /**< Request of hsm init service */
		Hsm_KmReqType       KmReq;  /**< Request of hsm key manager service */
		Hsm_CryproSrv       CryptoReq; /**< Request of hsm crypto service */
		hsmOtaSrv_t         otaReq; /**< Request of hsm ota service */
		Hsm_TrngSrv         TrngReq; /**< Request of hsm trng service */
		/**<@brief inter core debug service */
		//hsmDebugSrv_t       debugReq;
		Hsm_SysAuthReqType  sysAuthReq; /**< Rserve for future */
		Hsm_FreezeReqType   FreezeReq; /**< Request of hsm clearservice */
		/**<@brief inter core efuse service */
		HsmEfuseSrvType		EfuseReq;
		/**<@brief inter core lifecycle service */
		HsmLifecycleSrv_t	LifecycleReq;
		/**<@brief inter core fw update service */
		HsmFwUpdateSrv_t	FwupdateReq;
		/**<@brief inter hsm prov service */
		HsmProvSrvType	    HsmprovReq;
		/**<@brief inter host prov service */
		HostProvSrvType	    HostprovReq;
		/**<@brief inter core fw update service */
		HsmAutosenseSrv_t	AutosenseReq;
		/**<@brief inter otfcrc service */
		HsmOtfCrcSrv_t	    OtfCrcReq;
		Hsm_CryptoReply     CryptoReply;
		/**<@brief inter log service */
		hsmLogSrv_t		logReq;
	} HsmSrv;

} Hsm_MsgSrvType;

/**
 * @struct Hsm_MsgEntryType
 * Describe entry of ipc msg
 * @NO{S06E11C01}
 */
typedef struct {
	Hsm_MsgSrvType MsgEntry;
	uint64_t       PrivData;
} Hsm_MsgEntryType;

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

#endif  // _HSM_INTERFACE_H_
