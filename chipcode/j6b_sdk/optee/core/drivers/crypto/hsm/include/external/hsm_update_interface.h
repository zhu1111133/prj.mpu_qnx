/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        drv_hsm_msg.h
 * @brief       header file template
 * @details     header file to reference
 * @todo
 * @author      yan.xiu@horizon.ai
 * @date        2022-11-15
 * @version     v1.0.0
 */

#ifndef _HSM_UPDATE_INTERFACE_H_
#define _HSM_UPDATE_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/
/*
 * @brief:[HSM][UPDATE]CMD 
 */
#define HSM_UPDATE_CMD_LOAD_CERT          (0x01)
#define HSM_UPDATE_CMD_INIT      	      (0x02)
#define HSM_UPDATE_CMD_AUTH        	      (0x03)
#define HSM_UPDATE_CMD_SECTION      	  (0x04)
#define HSM_FB_CMD_SCZ_UPDATE   	      (0x05)
#define HSM_FB_CMD_KMW_UPDATE             (0x06)
#define HSM_FB_CMD_USERLIST_UPDATE        (0x07)


/** @brief HSM ota service.
 *  @details  HSM ota service.
 *  */
typedef struct
{
    /** @brief   INPUT: The hash algorithm*/
	uint32_t fwSectionId;

	uint32_t fwEncInputAddr;
	
	uint32_t fwEncInputSize;

	uint32_t cvEncInputAddr;

	uint32_t cvEncInputSize;

	uint32_t cvNvmAddr;
	
    /** @brief   INPUT: host addr */
	uint32_t fwEncOutputAddr;
	
    /** @brief   INPUT: host addr */
	uint32_t fwEncOutputSize;
	
	uint32_t cvEncOutputAddr;

	uint32_t cvEncOutputSize;

} hsmOtaFwInfo_t;


/** @brief HSM ota service.
 *  @details  HSM ota service.
 *  */
typedef struct
{
	uint32_t certAddr;
	uint32_t certSize;
} hsmUpdateLoadCertSrv_t;

typedef struct
{
	uint32_t certIdAddr;
	uint32_t kUserTmpPubAddrSrc;
	uint32_t kSczTmpPubAddrDest;
} hsmUpdateInitSrv_t;

typedef struct
{
	uint32_t signAddr;
	uint32_t signSize;
} hsmUpdateAuthSrv_t;

typedef struct
{
	uint32_t sectionId;
	uint32_t sectionEncAddrSrc;
	uint32_t cvEncAddrSrc;
	uint32_t cvEncTagAddrSrc;
	uint32_t cvNvmAddr;
} hsmUpdateSectionSrv_t;


typedef struct {
	/**<@brief default 0,resolved. */
	uint32_t version;
	/**<@brief HSM_UPDATE_CMD_LOAD_CERT. */
	uint32_t cmd;
	union 
	{	
	    /** @brief   INPUT: send load cert service request to hsm */
		hsmUpdateLoadCertSrv_t           loadCertReq;				
	    /** @brief   INPUT: send update init service request to hsm 是否想让云服务控制;云服务完成or J6完成？*/
		hsmUpdateInitSrv_t               updateInitReq;			
	    /** @brief   INPUT: send update auth service request to hsm */
		hsmUpdateAuthSrv_t 		         updateAuthReq;		
	    /** @brief   INPUT: send update section service request to hsm */
		hsmUpdateSectionSrv_t            updateSecReq;
	} srv;
} hsmOtaSrv_t;

typedef struct
{
    /** @brief   lifecycle state*/
	uint32_t lcState;

} hsmFbInitSrv_t;

typedef struct
{
    /** @brief   INPUT: CV addr*/
	uint32_t cvAddr;
	uint32_t sectionId;
	
    /** @brief   INPUT: CV TAG addr*/
	uint32_t cvTag;
    /** @brief   INPUT: CV IV addr*/
	uint32_t ivTag;
	uint32_t sectionAddressNvm;
	uint32_t sectionAddressHost;
	uint32_t cvSize;
	uint32_t lcState;
} hsmKmwCvUpSrv_t;

typedef struct
{
    /** @brief   INPUT: CV addr*/
	uint32_t cvAddr;
	uint32_t sectionId;
	
    /** @brief   INPUT: CV TAG addr*/
	uint32_t cvTag;
    /** @brief   INPUT: CV IV addr*/
	uint32_t ivTag;
	uint32_t sectionAddressNvm;
	uint32_t sectionAddressHost;
	uint32_t cvSize;
	uint32_t lcState;
} hsmSczCvUpSrv_t;

typedef struct
{
    /** @brief   INPUT: CV addr*/
	uint32_t cvAddr;
	uint32_t sectionId;
	
    /** @brief   INPUT: CV TAG addr*/
	uint32_t cvTag;
    /** @brief   INPUT: CV IV addr*/
	uint32_t ivTag;
	uint32_t sectionAddressNvm;
	uint32_t sectionAddressHost;
	uint32_t cvSize;
	uint32_t lcState;
} hsmUserListUpSrv_t;

typedef struct
{
	uint32_t altMetadata;
	uint32_t altAddressNvm;
	uint32_t altAddressHost;
	uint32_t sectionId;

    /** @brief  input */
	uint32_t cvSize;
    /** @brief  output*/	
	uint32_t altSize;
	uint32_t lcState;

} hsmAltCvIinitSrv_t;

/* fastboot */
typedef struct {
	/**<@brief HSM_OTA_CMD_UPDATE. */
	uint32_t cmd;
	union 
	{	
		/** @brief	 Master key derive */	
		hsmFbInitSrv_t        fbInitReq;
		/** @brief	 KMW CV update */	
		hsmKmwCvUpSrv_t	      kmwFwReq;
		/** @brief	 SCZ CV update */		
		hsmSczCvUpSrv_t	      sczFwReq;
		/** @brief	 Inject K_CA_PUB */
		hsmUserListUpSrv_t    userlistReq ;
		/** @brief	 Inject K_CA_PUB */
		hsmAltCvIinitSrv_t    altCvInitReq ;
	} srv;

} hsmFbSrv_t;


#endif  // _HSM_UPDATE_INTERFACE_H_
