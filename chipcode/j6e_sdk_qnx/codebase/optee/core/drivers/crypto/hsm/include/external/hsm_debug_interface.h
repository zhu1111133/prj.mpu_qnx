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

#ifndef _HSM_DEBUG_INTERFACE_H_
#define _HSM_DEBUG_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

#define HSM_SRC_SYS_AUTH_REQ   (1)
#define HSM_SRC_SYS_AUTH_RESP  (2)
#define HSM_SRC_SYS_DEBUG_REQ  (3)

typedef uint8_t hsmSysAuthOption_t;
/** @brief Request SuperUser rights for Key Management services (e.g. import/export/erase/key generate/key derive). */
#define HSM_SYS_AUTH_KEY_MGMT            ((hsmSysAuthOption_t)(1U << 0U))
#define HSM_SYS_AUTH_ALL                 (HSM_SYS_AUTH_KEY_MGMT)

/** @brief Challenge length: Length of the challenge (in bytes) returned by a successful authorization request. */
#define HSM_SYS_AUTH_CHALLENGE_LENGTH    (32UL)

typedef uint8_t hsmSysRights_t;
#define HSM_RIGHTS_SUPER_USER           ((hsmSysRights_t)1U)
#define HSM_RIGHTS_USER                 ((hsmSysRights_t)2U)

typedef uint8_t hsmDebugMode_t;
#define HSM_DEBUG_MODE_NONE           ((hsmDebugMode_t)0U)
#define HSM_DEBUG_MODE_KMW            ((hsmDebugMode_t)1U) /*NA*/
#define HSM_DEBUG_MODE_HSM            ((hsmDebugMode_t)2U) /*NA*/
#define HSM_DEBUG_MODE_KMW_HSM        ((hsmDebugMode_t)3U)

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
 /**/
typedef struct {
	uint32_t certLen;
	uint32_t pCert;
	/* oem debug/horizon debug */
	uint32_t debugMode;
} hsmDebugSrv_t;

/**
 * @brief           HSM SYS Authorization Request service.
 */
typedef struct
{
	uint32_t certLen;
	uint32_t pCert;
	hsmDebugMode_t debugMode;
} hsmSysAuthDebugSrv_t;

/**
 * @brief           HSM SYS Authorization Request service.
 */
typedef struct
{
    /** @brief   INPUT: Authorization option: Key management/NVM configuration/Both. */
    hsmSysAuthOption_t  sysAuthOption;
    /** @brief   INPUT: Requested system rights: SuperUser (CUST/OEM) or User rights. */
    hsmSysRights_t      sysRights;
    uint8_t             reserved[2];
    /** @brief   INPUT: The owner key handle:
     *           -  if sysRights = HSM_RIGHTS_SUPER_USER, it shall be a CUST or OEM key used for only for signature verification.
     *           -  if sysRights = HSM_RIGHTS_USER, the key handle is not used. */
    uint32_t            ownerKeyHandle;
    /** @brief   INPUT: Authentication scheme. ONLY RSA, ECDSA,and CMAC schemes are supported. <br>
     *                  If sysRights = HSM_RIGHTS_USER, authScheme is not used.*/
    Hsm_AuthSchemeType     authScheme;
    /** @brief   OUTPUT: The output challenge that needs to be signed by the HOST.Random(16 bytes|16bytes)
     *                   If sysRights = HSM_RIGHTS_USER, pChallenge is not used. */
    uint32_t           pChallenge;
} hsmSysAuthReqSrv_t;


/**
 * @brief           HSM SYS Authorization Response service.
 */
typedef struct
{
    /** @brief   INPUT: Byte length(s) of the authentication tag(s).
     *                   @note
     *                   - For RSA signature and CMAC only authLen[0] is used.
     *                   - Both lengths are used for (R,S) (ECC). */
    uint16_t          authLen[2];
    /** @brief   INPUT: Address(es) to authentication tag.
     *                   @note
     *                   - For RSA signature and CMAC only pAuth[0] is used.
     *                   - Both pointers are used for (R,S) (ECC).*/
    uint32_t          pAuth[2];
} hsmSysAuthRespSrv_t;

/**
 * @brief           HSM SYS Authorization Response service.
 */
typedef struct
{
    uint32_t          passwordLen;
    uint32_t          passwordAddr;
} hsmSysAuthPasswordSrv_t;

typedef struct {
	/**<@brief HSM_SRC_SYS_AUTH_REQ. */
	uint32_t cmd;
	union 
	{	
		/**<@brief Authentication based on challenge and response;
		   Oem debug:super user rights */
		hsmSysAuthReqSrv_t		   sysAuthReq;
		/**<@brief Authentication based on challenge and response;
		    OEM debug:super user rights */
		hsmSysAuthRespSrv_t		   sysAuthResp;
		/**<@brief Authentication based on certificate;
		    horizon debug:hsm and kmw debug rights */
		hsmSysAuthDebugSrv_t	   sysAuthDebug;
		/**<@brief (NA) 
			Authentication based on password;
		    multi user debug:multiuser rights */
		hsmSysAuthPasswordSrv_t	   passwordAuth;
	} srv;
} Hsm_SysAuthReqType;

/*oem�û����ԣ������û���ͨ�û�*/
int32_t hsm_sys_auth_chal(void *pdata);
int32_t hsm_sys_auth_resp(void *pdata);
/* horizon���� ��hsm*/
int32_t hsm_sys_auth_debug(void *pdata);


#endif  // _HSM_DEBUG_INTERFACE_H_
