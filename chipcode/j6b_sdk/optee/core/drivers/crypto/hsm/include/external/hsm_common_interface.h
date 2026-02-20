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
 * @file hsm_common_interface.h
 * @NO{S01E04C02}
 * @ASIL{D}
 */


#ifndef _HSM_COMMON_INTERFACE_H_
#define _HSM_COMMON_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include "hsm_crypto_interface.h"
/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

#define HOST_ADDR                     uint32_t

#define HSM_IPC_TO_MAIN  0      /**< ipc to main mark */
#define HSM_IPC_TO_MCU   1      /**< ipc to mcu mark */

typedef uint8_t Hsm_MsgChanType;
#define HSM_MSG_TYPE_IPC      ((Hsm_MsgChanType)0)
#define HSM_MSG_TYPE_SPI      ((Hsm_MsgChanType)1)

typedef uint16_t Hsm_CoreTypeType;
#define HSM_CORE_ID_HSM_R52      (0U)
#define HSM_CORE_ID_MCU_R52      (1U)
#define HSM_CORE_ID_MAIN_A78     (2U)
#define HSM_CORE_ID_MAIN_PART0   (3U)
#define HSM_CORE_ID_MAIN_PART1   (4U)
#define HSM_CORE_ID_MAIN_VM0     (5U)
#define HSM_CORE_ID_MAIN_VM1     (6U)
#define HSM_CORE_ID_MAIN_VM2     (7U)
#define HSM_CORE_ID_MAIN_VM3     (8U)
#define HSM_CORE_TYPE_COUNT      (9U)

#define HSM_CORE_TYPE_NONE         ((Hsm_CoreTypeType)0x0u)
#define HSM_CORE_TYPE_HSM_R52      ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_HSM_R52)
#define HSM_CORE_TYPE_MCU_R52      ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_MCU_R52)
#define HSM_CORE_TYPE_MAIN_A78     ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_MAIN_A78)
#define HSM_CORE_TYPE_MAIN_PART0   ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_MAIN_PART0)
#define HSM_CORE_TYPE_MAIN_PART1   ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_MAIN_PART1)
#define HSM_CORE_TYPE_MAIN_VM0     ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_MAIN_VM0)
#define HSM_CORE_TYPE_MAIN_VM1     ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_MAIN_VM1)
#define HSM_CORE_TYPE_MAIN_VM2     ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_MAIN_VM2)
#define HSM_CORE_TYPE_MAIN_VM3     ((Hsm_CoreTypeType)0x1u<<HSM_CORE_ID_MAIN_VM3)
#define HSM_CORE_TYPE_MASK         ((Hsm_CoreTypeType)(~(0x1u<<HSM_CORE_TYPE_COUNT)))

/**
 * @enum Hsm_FreezeType
 * Describe clear service type
 */
typedef uint8_t Hsm_FreezeType;
#define HSM_FREEZE_TYPE_SUSPEND      ((Hsm_FreezeType)1)
#define HSM_FREEZE_TYPE_RESUME       ((Hsm_FreezeType)2)
#define HSM_FREEZE_TYPE_SHUTDOWN     ((Hsm_FreezeType)3)
#define HSM_FREEZE_TYPE_BOOTUP       ((Hsm_FreezeType)4)
#define HSM_FREEZE_TYPE_DEEPSLEEP    ((Hsm_FreezeType)5)
#define HSM_FREEZE_TYPE_MAX          ((Hsm_FreezeType)6)

#define HSM_FREEZE_BIT_SUSPEND       ((Hsm_FreezeType)0x1<<HSM_FREEZE_TYPE_SUSPEND)
#define HSM_FREEZE_BIT_SHUTDOWN      ((Hsm_FreezeType)0x1<<HSM_FREEZE_TYPE_SHUTDOWN)
#define HSM_FREEZE_BIT_MASK          ((Hsm_FreezeType)(~(0x1<<HSM_FREEZE_TYPE_MAX)))

/**
 * @enum Hsm_ServiceType
 * Describe hsm service type
 */
enum hsmSrvType {
	/* key manager type*/
	HSM_SRV_INIT = 1U,       /**< service init type */
	/* key manager type*/
	HSM_SRV_KEYM,           /**< service key manager type*/
	/* cryptographytype */
	HSM_SRV_CRYPTO,         /**< service crypto type */
	/* trng message type */
	HSM_SRV_TRNG,           /**< service trng type */
	/* recover message type */
	HSM_SRV_RECOVER,        /**< service recover type */
	/* debug message type */
	HSM_SRV_SYS_AUTH,       /**< service system auth type */
	/* debug message type */
	HSM_SRV_RESPONSE,       /**< service response type */
	/* efuse message type */
	HSM_SRV_EFUSE,          /**< service efuse type */
	/* lifecycle message type */
	HSM_SRV_LIFECYCLE,      /**< service lifecycle type */
    /* autosense message type */
	HSM_SRV_AUTOSENSE,      /**< service autosense type */
	/* hsm fw update type */
	HSM_SRV_FWUPDATE,      /**< service hsm fw update type */
	/* hsm provision message type */
	HSM_SRV_HSMPT,      /**< service hsm provision type */
	/* host provision message type */
	HSM_SRV_HOSTPT,      /**< service host provision type */
	/* otfcrc message type */
	HSM_SRV_OTFCRC,      /**< service otfcrc type */
	/* hsm fusa type */
	HSM_SRV_FUSA,      /**< service fusa type */
	/* hsm fusa send dtc type */
	HSM_SRV_FUSA_SEND_DTC,      /**< service send dtc type */
	/* clear request from Acore or MCU */
	HSM_SRV_FREEZE_REQ,	    /**< clear request */
    /* hsm log message type */
    HSM_SRV_LOG,        /**< service hsm log type */
	/* max type */
	HSM_SRV_TYPE_MAX,       /**< number of max types */
};

/**
 * @enum Hsm_ClearType
 * Describe clear service type
 */
typedef enum {
	HSM_CLEAR_TYPE_CORE = 0x1,         /**< clear all request of MsgOwner */
	HSM_CLEAR_TYPE_SESSION,             /**< clear all request of SessionId */
	HSM_CLEAR_TYPE_ALL,                 /**< clear all request */
	HSM_CLAER_MSG_TYPE_MAX,             /**< Max msg type */
} Hsm_ClearType;

/**
 * @enum Hsm_ReqType
 * Describe request<->reponse type
 */
typedef enum{
	/* @brief wait for finish */
    HSM_IPC_REQTYPE_SYNC = 0U,     /**< wait for finish */
    /* @brief async irq mode;return immediately;response when finish */
    HSM_IPC_REQTYPE_ASYNC_IRQ,      /**< async irq mode;return immediately;response when finish */
    /* @brief NA;async poll mode; return immediately;set finish flag;wait for polling; */
    HSM_IPC_REQTYPE_ASYNC_POLL,      /**< async poll mode; return immediately;set finish flag;wait for polling;reserve for uboot */
    HSM_IPC_REQTYPE_INVALID      /**< async poll mode; return immediately;set finish flag;wait for polling; */
} Hsm_ReqType;

/*
 * @brief:[HSM]
 */
#define HSM_MAX_PATH_LEN     (256U)
#define HSM_MSG_TYPE_MAGIC   (0x436E746CU)
#define HSM_MSG_DATA_MAGIC   (0x44617461U)

#define HSM_SRC_CREATE_INSTANCE         (1U)
#define HSM_SRC_CANCEL_CHANNEL          (2U)

/** @brief    Symmetric Cipher Algorithms .*/
typedef uint8_t Hsm_CipherAlgoType;
#define HSM_CIPHER_ALGO_NULL         ((Hsm_CipherAlgoType)0xffU)     /**< @brief NULL cipher */
#define HSM_CIPHER_ALGO_AES          (HSM_ALGO_AES)     /**< @brief AES cipher */
#define HSM_CIPHER_ALGO_SM4          (HSM_ALGO_SM4)	   /**< @brief SM4 cipher */

/** @brief   HSM MAC algorithm.*/
typedef uint8_t Hsm_MacAlgoType;
#define HSM_MAC_ALGO_CMAC            (HSM_ALGO_CMAC)         /**< @brief CMAC (AES)*/
#define HSM_MAC_ALGO_GMAC            (HSM_ALGO_GMAC)         /**< @brief GMAC (AES)*/
#define HSM_MAC_ALGO_HMAC            (HSM_ALGO_HMAC)         /**< @brief HMAC */

/** @brief   Signature scheme enumeration.*/
typedef uint8_t Hsm_SignAlgoType;
#define HSM_SIGN_ECDSA                (HSM_ALGO_ECDSA) /**< @brief ECDSA signature scheme */
#define HSM_SIGN_SM2_DSA              (HSM_ALGO_SM2_DSA) /**< @brief RSASSA_PSS signature scheme */
#define HSM_SIGN_RSASSA_PKCS1_V15     (HSM_ALGO_RSASSA_PKCS1_V15) /**< @brief RSASSA_PKCS1_V15 signature scheme */
#define HSM_SIGN_RSASSA_PSS           (HSM_ALGO_RSASSA_PSS) /**< @brief RSASSA_PSS signature scheme */
#define HSM_SIGN_ED25519              (HSM_ALGO_ED25519)
/** @brief   Acipher encrypt algorithm types.*/
typedef uint8_t Hsm_AcipherAlgoType;
#define HSM_ACIPHER_RSAES_OAEP        	(HSM_ALGO_RSAES_OAEP)        /**< @brief RSAES OAEP cipher */
#define HSM_ACIPHER_RSAES_PKCS1_V15   	(HSM_ALGO_RSAES_PKCS1_V15)        /**< @brief ECDSA RSAES_PKCS1_V15 cipher */
#define HSM_ACIPHER_ECIES				(HSM_ALGO_ECIES)
#define HSM_ACIPHER_SM2_PKE   			(HSM_ALGO_SM2_PKE)

/* @brief  General Response code no. */
typedef uint32_t  Hsm_SrvResponseType;
#define HSM_RSP_BASE                            ((Hsm_SrvResponseType)0x10001000U)
#define HSM_RSP_NO_RESPONSE                     ((Hsm_SrvResponseType)0x10001001U)
#define HSM_RSP_INIT                            ((Hsm_SrvResponseType)0x10001002U)  /**< @brief HSM service successfully executed with no error. */
#define HSM_RSP_OK                              ((Hsm_SrvResponseType)0x10001003U)  /**< @brief HSM service successfully executed with no error. */
#define HSM_RSP_NOK                             ((Hsm_SrvResponseType)0x10001004U)  /**< @brief HSM service successfully executed with no error. */
#define HSM_RSP_INVALID_PARAM                   ((Hsm_SrvResponseType)0x10001005U)
#define HSM_RSP_NOT_ALLOWED                     ((Hsm_SrvResponseType)0x10001006U)
#define HSM_RSP_NOT_SUPPORTED                   ((Hsm_SrvResponseType)0x10001007U)
#define HSM_RSP_POLL_RECEIVED                   ((Hsm_SrvResponseType)0x10001008U)
#define HSM_RSP_INVALID_CORE                    ((Hsm_SrvResponseType)0x10001009U)
#define HSM_RSP_ERR_PUSH_QUE                    ((Hsm_SrvResponseType)0x1000100AU)
#define HSM_RSP_ERR_POP_QUE                     ((Hsm_SrvResponseType)0x1000100BU)

/* @brief IPC Response code no. */
#define HSM_RSP_IPC_BASE                        ((Hsm_SrvResponseType)0x10002000U)
#define HSM_RSP_IPC_NOBUF                       ((Hsm_SrvResponseType)0x10002001U)  /**< @brief HSM service successfully executed with no error. */
#define HSM_RSP_IPC_MAGIC_INVALID               ((Hsm_SrvResponseType)0x10002002U)  /**< @brief HSM service successfully executed with no error. */
#define HSM_RSP_IPC_REQ_INVALID                 ((Hsm_SrvResponseType)0x10002003U)  /**< @brief HSM service successfully executed with no error. */
#define HSM_RSP_IPC_TIMEOUT                     ((Hsm_SrvResponseType)0x10002004U)
#define HSM_RSP_IPC_INVALID_CHAN                ((Hsm_SrvResponseType)0x10002005U)
#define HSM_RSP_IPC_INVALID_CORE                ((Hsm_SrvResponseType)0x10002006U)
#define HSM_RSP_IPC_REPLY_SIZE                  ((Hsm_SrvResponseType)0x10002007U)
#define HSM_RSP_IPC_FREEZE_BUSY                 ((Hsm_SrvResponseType)0x10002200U)
#define HSM_RSP_IPC_MCU_DOWN                    ((Hsm_SrvResponseType)0x10002201U)
#define HSM_RSP_IPC_BUSY                        ((Hsm_SrvResponseType)0x10002202U)
#define HSM_RSP_IPC_INVALID_PARAM               ((Hsm_SrvResponseType)0x10002203U)
#define HSM_RSP_IPC_ERR_FREE_BUF                ((Hsm_SrvResponseType)0x10002204U)
#define HSM_RSP_IPC_INVALID_INST                ((Hsm_SrvResponseType)0x10002205U)
#define HSM_RSP_IPC_INVALID_SESS                ((Hsm_SrvResponseType)0x10002206U)
#define HSM_RSP_IPC_INVALID_ADDR                ((Hsm_SrvResponseType)0x10002207U)
#define HSM_RSP_IPC_INVALID_TASK                ((Hsm_SrvResponseType)0x10002208U)
#define HSM_RSP_IPC_INVALID_LIST                ((Hsm_SrvResponseType)0x10002209U)
#define HSM_RSP_IPC_INVALID_PRIO                ((Hsm_SrvResponseType)0x1000220AU)
#define HSM_RSP_IPC_BUF_SIZE_ERR                ((Hsm_SrvResponseType)0x1000220BU)
#define HSM_RSP_IPC_SHAD_BUF_ERR                ((Hsm_SrvResponseType)0x1000220CU)
/* @brief KeyMananger Response code no. */
#define HSM_RSP_KM_SUCCESS                      (0)
#define HSM_RSP_KM_BASE                         ((Hsm_SrvResponseType)0x10003000U)
#define HSM_RSP_KM_ERR_GENERAL                  ((Hsm_SrvResponseType)0x10003001U)
#define HSM_RSP_KM_ERR_PARAM                    ((Hsm_SrvResponseType)0x10003002U)
#define HSM_RSP_KM_ERR_ADD                      ((Hsm_SrvResponseType)0x10003003U)
#define HSM_RSP_KM_ERR_REVOKE                   ((Hsm_SrvResponseType)0x10003004U)
#define HSM_RSP_KM_ERR_READ                     ((Hsm_SrvResponseType)0x10003005U)
#define HSM_RSP_KM_ERR_WRITE                    ((Hsm_SrvResponseType)0x10003006U)
#define HSM_RSP_KM_ERR_IMPORT                   ((Hsm_SrvResponseType)0x10003007U)
#define HSM_RSP_KM_ERR_EXPORT                   ((Hsm_SrvResponseType)0x10003008U)
#define HSM_RSP_KM_ERR_GINFO                    ((Hsm_SrvResponseType)0x10003009U)
#define HSM_RSP_KM_ERR_GSLOT                    ((Hsm_SrvResponseType)0x10003010U)
#define HSM_RSP_KM_ERR_COPY                     ((Hsm_SrvResponseType)0x10003011U)
#define HSM_RSP_KM_ERR_DERIVE                   ((Hsm_SrvResponseType)0x10003012U)
#define HSM_RSP_KM_ERR_GENKEK                   ((Hsm_SrvResponseType)0x10003013U)
#define HSM_RSP_KM_ERR_CLEAR                    ((Hsm_SrvResponseType)0x10003014U)
#define HSM_RSP_KM_ERR_PERMIT                   ((Hsm_SrvResponseType)0x10003015U)
#define HSM_RSP_KM_NO_ENOUGH_SPACE             ((Hsm_SrvResponseType)0x10003016U)  /**< @brief There is no enough space to perform service (e.g. format key store) */
#define HSM_RSP_KM_NOT_AVAILABLE                ((Hsm_SrvResponseType)0x10003017U)  /**< @brief This error code is returned if a key is locked due to failed boot measurement or an active debugger. */
#define HSM_RSP_KM_INVALID                      ((Hsm_SrvResponseType)0x10003018U)
#define HSM_RSP_KM_EMPTY                        ((Hsm_SrvResponseType)0x10003019U)
#define HSM_RSP_KM_ERR_KEYINFO                  ((Hsm_SrvResponseType)0x1000302AU)
#define HSM_RSP_KM_PORT_ERR_AUTH                ((Hsm_SrvResponseType)0x1000302BU)
#define HSM_RSP_KM_ERR_SHORT_BUF                ((Hsm_SrvResponseType)0x1000302CU)
#define HSM_RSP_KM_ERR_KEYTYPE                  ((Hsm_SrvResponseType)0x1000302DU)
#define HSM_RSP_KM_ERR_KEYFLAG                  ((Hsm_SrvResponseType)0x1000302EU)
#define HSM_RSP_KM_ERR_KEYLEN                   ((Hsm_SrvResponseType)0x1000302FU)
#define HSM_RSP_KM_ERR_KEYSLOT                  ((Hsm_SrvResponseType)0x10003030U)
#define HSM_RSP_KM_ERR_KEYCURVE                 ((Hsm_SrvResponseType)0x10003031U)
#define HSM_RSP_KM_ERR_OVER_SLOT                ((Hsm_SrvResponseType)0x10003032U)
#define HSM_RSP_KM_ERR_HASH_ALGO                ((Hsm_SrvResponseType)0x10003033U)
#define HSM_RSP_KM_ERR_CLEARTYPE                ((Hsm_SrvResponseType)0x10003034U)
#define HSM_RSP_KM_INVALID_KEYSTAT              ((Hsm_SrvResponseType)0x10003035U)

/* @brief Crypto Response code no. */
#define HSM_RSP_CRYPTO_SUCCESS                  (0)
#define HSM_RSP_CRYPTO_BASE                     ((Hsm_SrvResponseType)0x10004000U)
#define HSM_RSP_CRYPTO_ERR_OUT_OF_MEMORY        ((Hsm_SrvResponseType)0x10004001U)
#define HSM_RSP_CRYPTO_ERR_SHORT_BUFFER			((Hsm_SrvResponseType)0x10004002U)
#define HSM_RSP_CRYPTO_ERR_BAD_STATE			((Hsm_SrvResponseType)0x10004003U)
#define HSM_RSP_CRYPTO_ERR_BAD_PARAMETERS		((Hsm_SrvResponseType)0x10004004U)
#define HSM_RSP_CRYPTO_ERR_NOT_SUPPORTED		((Hsm_SrvResponseType)0x10004005U)
#define HSM_RSP_CRYPTO_ERR_SIGNATURE_INVALID    ((Hsm_SrvResponseType)0x10004006U)
#define HSM_RSP_CRYPTO_ERR_CONFIG_INVALID		((Hsm_SrvResponseType)0x10004007U)
#define HSM_RSP_CRYPTO_ERR_INPUT_INVALID		((Hsm_SrvResponseType)0x10004008U)
#define HSM_RSP_CRYPTO_ERR_GENERIC_ERROR		((Hsm_SrvResponseType)0x10004009U)
#define HSM_RSP_CRYPTO_ERR_DEVICE_BUSY			((Hsm_SrvResponseType)0x1000400AU)
#define HSM_RSP_CRYPTO_ERR_BLOCKSIZE_ALIGN		((Hsm_SrvResponseType)0x1000400BU)
#define HSM_RSP_CRYPTO_ERR_BUFFER_NULL			((Hsm_SrvResponseType)0x1000400CU)
#define HSM_RSP_CRYPTO_ERR_BAD_KEY				((Hsm_SrvResponseType)0x1000400DU)
#define HSM_RSP_CRYPTO_ERR_TIMEOUT				((Hsm_SrvResponseType)0x1000400EU)
#define HSM_RSP_CRYPTO_ERR_ADDR_INVALID         ((Hsm_SrvResponseType)0x1000400FU)

/* @brief EFUSE Response code no. */
#define HSM_RSP_EFUSE_SUCCESS                  (0)
#define HSM_RSP_EFUSE_BASE                     ((Hsm_SrvResponseType)0x10005000U)
#define HSM_RSP_EFUSE_ERR_NOT_RDY              ((Hsm_SrvResponseType)0x10005001U)
#define HSM_RSP_EFUSE_ERR_TIMEOUT              ((Hsm_SrvResponseType)0x10005002U)
#define HSM_RSP_EFUSE_ERR_BANK_LOCK            ((Hsm_SrvResponseType)0x10005003U)
#define HSM_RSP_EFUSE_ERR_BAD_PARAM            ((Hsm_SrvResponseType)0x10005004U)
#define HSM_RSP_EFUSE_ERR_ACCESS_DENIED        ((Hsm_SrvResponseType)0x10005005U)
#define HSM_RSP_EFUSE_ERR_NOT_SUPPORT          ((Hsm_SrvResponseType)0x10005006U)
#define HSM_RSP_EFUSE_ERR_AUTH_FAILED          ((Hsm_SrvResponseType)0x10007007U)

/* @brief FWUPDATE AUTOSENSE code no. */
#define HSM_RSP_AUTOSENSE_SUCCESS               (0)
#define HSM_RSP_AUTOSENSE_BASE                  ((Hsm_SrvResponseType)0x10006000U)
#define HSM_RSP_AUTOSENSE_ERR_NOT_RDY           ((Hsm_SrvResponseType)0x10006001U)
#define HSM_RSP_AUTOSENSE_ERR_TIMEOUT           ((Hsm_SrvResponseType)0x10006002U)
#define HSM_RSP_AUTOSENSE_ERR_BANK_LOCK         ((Hsm_SrvResponseType)0x10006003U)
#define HSM_RSP_AUTOSENSE_ERR_BAD_PARAM         ((Hsm_SrvResponseType)0x10006004U)
#define HSM_RSP_AUTOSENSE_ERR_ACCESS_DENIED     ((Hsm_SrvResponseType)0x10006005U)
#define HSM_RSP_AUTOSENSE_ERR_NOT_SUPPORT       ((Hsm_SrvResponseType)0x10006006U)

/* @brief FWUPDATE LIFECYCLE code no. */
#define HSM_RSP_LIFECYCLE_SUCCESS               (0)
#define HSM_RSP_LIFECYCLE_BASE                  ((Hsm_SrvResponseType)0x10007000U)
#define HSM_RSP_LIFECYCLE_ERR_NOT_RDY           ((Hsm_SrvResponseType)0x10007001U)
#define HSM_RSP_LIFECYCLE_ERR_TIMEOUT           ((Hsm_SrvResponseType)0x10007002U)
#define HSM_RSP_LIFECYCLE_ERR_BANK_LOCK         ((Hsm_SrvResponseType)0x10007003U)
#define HSM_RSP_LIFECYCLE_ERR_BAD_PARAM         ((Hsm_SrvResponseType)0x10007004U)
#define HSM_RSP_LIFECYCLE_ERR_ACCESS_DENIED     ((Hsm_SrvResponseType)0x10007005U)
#define HSM_RSP_LIFECYCLE_ERR_NOT_SUPPORT       ((Hsm_SrvResponseType)0x10007006U)
#define HSM_RSP_LIFECYCLE_ERR_AUTH_FAILED       ((Hsm_SrvResponseType)0x10007007U)

/* @brief FWUPDATE Response code no. */
#define HSM_RSP_FWUPDATE_SUCCESS                 (0)
#define HSM_RSP_FWUPDATE_BASE                    ((Hsm_SrvResponseType)0x10008000U)
#define HSM_RSP_FWUPDATE_ERR_BAD_PARAM           ((Hsm_SrvResponseType)0x10008001U)
#define HSM_RSP_FWUPDATE_ERR_BAD_FORMAT          ((Hsm_SrvResponseType)0x10008002U)
#define HSM_RSP_FWUPDATE_ERR_UNSUPPORT_FORMAT    ((Hsm_SrvResponseType)0x10008003U)
#define HSM_RSP_FWUPDATE_ERR_TIME_EXPIRED        ((Hsm_SrvResponseType)0x10008004U)
#define HSM_RSP_FWUPDATE_ERR_AUTH_STATE          ((Hsm_SrvResponseType)0x10008005U)
#define HSM_RSP_FWUPDATE_ERR_NOT_SECURE          ((Hsm_SrvResponseType)0x10008006U)
#define HSM_RSP_FWUPDATE_ERR_RCA_NOT_LOAD        ((Hsm_SrvResponseType)0x10008006U)
#define HSM_RSP_FWUPDATE_ERR_VERIFY_FAILED       ((Hsm_SrvResponseType)0x10008007U)
#define HSM_RSP_FWUPDATE_ERR_WRONG_LIFECYCLE     ((Hsm_SrvResponseType)0x10008008U)
#define HSM_RSP_FWUPDATE_ERR_KEY_LEN_ERROR       ((Hsm_SrvResponseType)0x10008009U)
#define HSM_RSP_FWUPDATE_ERR_UNSUPPORT_CMD       ((Hsm_SrvResponseType)0x10008010U)
#define HSM_RSP_FWUPDATE_ERR_BAD_STAT            ((Hsm_SrvResponseType)0x10008011U)

/* @brief OTFCRC Response code no. */
#define HSM_RSP_OTFCRC_SUCCESS                   (0)
#define HSM_RSP_OTFCRC_BASE                      ((Hsm_SrvResponseType)0x10009000U)
#define HSM_RSP_OTFCRC_ERR_BAD_PARAM             ((Hsm_SrvResponseType)0x10009001U)
#define HSM_RSP_OTFCRC_ERR_EXCESS_DATA           ((Hsm_SrvResponseType)0x10009002U)
#define HSM_RSP_OTFCRC_ERR_UNALIAN               ((Hsm_SrvResponseType)0x10009003U)
#define HSM_RSP_OTFCRC_ERR_TIME_OUT              ((Hsm_SrvResponseType)0x10009004U)
#define HSM_RSP_OTFCRC_ERR_CHECK_FAILED          ((Hsm_SrvResponseType)0x10009005U)
#define HSM_RSP_OTFCRC_ERR_UNSUPPORT_CMD         ((Hsm_SrvResponseType)0x10009006U)
#define HSM_RSP_OTFCRC_ERR_SEND_EVENT_FAILED     ((Hsm_SrvResponseType)0x10009005U)

/* @brief KeyMananger Response code no. */
#define HSM_RSP_MISC_BASE                       ((Hsm_SrvResponseType)0x10006000U)

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct Hsm_CreateInstanceType
 * @brief Define create request to hsm
 * @NO{S01E04C02}
 */
typedef struct
{
	uint8_t  ChannelId;    /**< channel number */
	uint8_t  Resolved[3];
} Hsm_CreateInstanceType;

/**
 * @struct Hsm_CancelChannelType
 * @brief Define cancel channel request to hsm
 * @NO{S01E04C02}
 */
typedef struct
{
	uint8_t  ChannelId;       /**< channel id */
	uint8_t  Resolved[3];
} Hsm_CancelChannelType;

/**
 * @struct Hsm_InitReqType
 * @brief Define init request to hsm
 * @NO{S01E04C02}
 */
typedef struct {
	uint16_t  MsgOwner;      /**< Hsm_CoreTypeType:hsm Msg Owner Type */
	uint8_t   Instance;      /**< NA:reserve for future */
	uint8_t   Resolved[1];   /**< NA:reserve for future */
	uint32_t  Cmd;           /**< request cmd to hsm */
	union
	{
		Hsm_CreateInstanceType		   CreateReq;   /**< create req to hsm */
		Hsm_CancelChannelType		   CancelReq;   /**< cancel req to hsm */
	} Srv;
} Hsm_InitReqType;

/**
 * @struct Hsm_FreezeReqType
 * @brief Define clear request to hsm.
 * @NO{S01E04C02}
 */
 typedef struct {
	 uint8_t   FreezeType;    /**< Hsm_FreezeType */
	 uint8_t   ClearType;	 /**< Hsm_ClearType */
	 uint16_t  MsgOwner;     /**< Hsm_CoreTypeType */
	 uint32_t  SessionId;    /**< Session id */
     uint32_t  TimeOutMs;    /**< Milliseconds of time out  */
     uint32_t  HostRetVal;   /**< Only for Deep Sleep */
 } Hsm_FreezeReqType;

/**
 * @struct Hsm_MsgType
 * @brief Define msg identification.
 * @NO{S01E04C02}
 */
typedef struct {
	uint8_t   ChanType;      /**< enum Hsm_MsgChanType */
	uint8_t   Prio;    /**< default:0 */
	uint16_t  MsgOwner;      /**< enum Hsm_CoreTypeType */
	uint32_t  MsgId;         /**< reserved;default:0 */
} Hsm_MsgType;

/** @brief  No scheme (or parameters) are defined. */
typedef uint32_t Hsm_NoSchemeType;

/**
 * @struct Hsm_RsaOAEPSchemeType
 * @brief Define RSAES OAEP Scheme. Includes parameters needed for RSAES OAEP encryption/ decryption.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_HashAlgoType  HashAlgo;     /**< INPUT: The Hash algorithm for RSA OAEP padding. */
    uint8_t           Reserved[3];
    uint32_t          LabelLength;  /**< INPUT: Optional OAEP label length (it can be 0). Must be less than 128. */
    uint32_t          LabelPtr;       /**< INPUT: Optional OAEP label (it can be NULL if label length is 0). Must be less than 128 bytes long. */
} Hsm_RsaOAEPSchemeType;
/**
 * @struct Hsm_SM2SchemeType
 * @brief cipher text order.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_Sm2PkeOrder	Order;				/**< cipher text order, C1C2C3 or C1C3C2 */
} Hsm_SM2SchemeType;
/**
 * @struct Hsm_EcdsaSchemeType
 * @brief Define ECDSA signature scheme. Includes parameters needed for ECDSA signature generate/verify.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_HashAlgoType   HashAlgo;     /**< @brief   INPUT: The hash algorithm used to hash the input before applying the ECDSA operation.
                                     * Must not be #HSM_HASH_ALGO_NULL.HSM_HASH_SHA256/384/512 sm3 */
    uint8_t            Reserved[3];
} Hsm_EcdsaSchemeType;

typedef struct
{
    /** @brief   INPUT: Whether to pre-hash the input, and perform a HashEddsa signature. */
    Hsm_EddsaMode   EddsaMode;

    /** @brief   INPUT: The length of the EDDSA context. Length of zero means no context. */
    uint8_t         ContextLength;

    uint8_t         Reserved[2];

    /** @brief   INPUT: The EDDSA context. Ignored if contextLength is zero.
     *           Must remain unchanged until the signing operation is finished (especially in streaming),
     *           or the signature will be incorrect */
    HOST_ADDR       ContextPtr;
} Hsm_EddsaSchemeType;

/**
 * @struct Hsm_RsaPssSignSchemeType
 * @brief Define RSASSA_PSS signature scheme. Includes parameters needed for RSASSA_PSS signature generate/verify.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_HashAlgoType   HashAlgo;     /**< INPUT: The hash algorithm used to hash the input before applying the RSA operation.
                                     * Must not be #HSM_HASH_ALGO_NULL or #HSM_HASH_ALGO_MD5.
                                     */

    uint8_t            Reserved[3];

    /** @brief   INPUT: The length of the salt in bytes. It must fulfill one of the following conditions:
     *                    - 0 <= SaltLength <= 62 if the key length is 128 bytes and SHA-512 is used as hash algorithm;
     *                    - 0 <= SaltLength <= hashLength otherwise, where hashLength denotes the output length of the chosen hash algorithm.

     */
    uint32_t           SaltLength;         /**< INPUT: The length of the salt in bytes. It must fulfill one of the following conditions:
                                         * - 0 <= SaltLength <= 62 if the key length is 128 bytes and SHA-512 is used as hash algorithm
                                         * - 0 <= SaltLength <= hashLength otherwise, where hashLength denotes the output length of the chosen hash algorithm.
                                         */
} Hsm_RsaPssSignSchemeType;

/**
 * @struct Hsm_RsaPkcs1v15SchemeType
 * @brief Define RSASSA_PKCS1_V15 signature scheme. Includes parameters needed for RSASSA_PKCS1_V15 signature generate/verify.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_HashAlgoType   HashAlgo;     /** @brief   INPUT: The hash algorithm
                                     * Must not be HSM_HASH_ALGO_NULL or HSM_HASH_ALGO_MD5. Must not be HSM_HASH_ALGO_NULL or HSM_HASH_ALGO_MD5.
                                     */

    uint8_t            Reserved[3];
} Hsm_RsaPkcs1v15SchemeType;

/**
 * @struct Hsm_Sm2dsachemeType
 * @brief Define SM2 signature scheme. Includes parameters needed for SM2 signature generate/verify.
 * @NO{S01E04C02}
 */
typedef struct
{
    uint32_t        IdentityLength;     /**< INPUT: SM2 DSA identity length. */

    HOST_ADDR       IdentityPtr;           /**< INPUT: SM2 DSA identity. */

    uint8_t         Reserved[3];
} Hsm_Sm2dsachemeType;

/**
 * @struct Hsm_SignSchemeType
 * @brief Define the HSM signature scheme. Includes parameters needed for signature generate/verify.
 * @NO{S01E04C02}
 */
typedef struct
{
    uint8_t                   SignSch;     /**< INPUT: Signature scheme. Hsm_SignAlgoType*/
    uint8_t                   Reserved[3];
    union
    {
        Hsm_EcdsaSchemeType       Ecdsa;       /**< INPUT: ECDSA signature scheme. */
        Hsm_EddsaSchemeType       Eddsa;
        Hsm_RsaPssSignSchemeType  RsaPss;      /**< INPUT: RSA PSS signature scheme. */
        Hsm_RsaPkcs1v15SchemeType RsaPkcs1v15; /**< INPUT: RSASSA_PKCS1_V15 signature scheme. */
		Hsm_Sm2dsachemeType	      Sm2dsa;         /**< INPUT: SM2 signature scheme. */
    } Sch;                                   /**< INPUT: Additional information for selected Signature scheme. */
}Hsm_SignSchemeType;

/**
 * @struct Hsm_SymCipherSchemeType
 * @brief Define HSM symmetric cipher scheme. Includes parameters needed for a symmetric cipher.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_CipherAlgoType      CipherAlgo;         /**< INPUT: Select an symmetric cipher. */
    uint8_t                 CipherBlockMode;    /**< INPUT: Specifies the cipher block mode. Hsm_SymModeType*/
    uint8_t                 Reserved[2];
    uint32_t                IvLength;           /**< INPUT: Initialization Vector length(at least 16 bytes). */
    HOST_ADDR               IvPtr;                /**< INPUT: Initialization Vector/Nonce. */
} Hsm_SymCipherSchemeType;

/**
 * @struct Hsm_AeadSchemeType
 * @brief Define HSM aead cipher scheme. Performs the aead encryption/decryption.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_CipherAlgoType      CipherAlgo;
    Hsm_AuthCipherModeType  AuthCipherMode; /**< INPUT: Specifies the authenticated cipher mode. */
    uint8_t                 Reserved[1];
    uint16_t                TagLength;      /**< INPUT: Specifies the tag length{4,6,8,10,12,14,16}. */
    HOST_ADDR               TagPtr;           /**< INPUT: Tag pointer. */
    uint32_t                IvLength;       /**< INPUT: Initialization Vector length(at least 12 bytes). */
    HOST_ADDR               IvPtr;             /**< INPUT: Initialization Vector/Nonce.[7,13] */
    uint32_t                AadLength;      /**< INPUT: The length of Additional Data (in bytes).any bytes. Can be zero. */
    HOST_ADDR               AadPtr;            /**< INPUT: The AAD Header data. Ignored if AadLength is zero. */
} Hsm_AeadSchemeType;

/**
 * @struct Hsm_AcipherSchemeType
 * @brief Define acipher scheme. Performs the acipher encryption/decryption).
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_AcipherAlgoType      AcipherSch;   /**< INPUT: acipher algorithm. */
    uint8_t                  Reserved[3];
    union
    {
        Hsm_RsaOAEPSchemeType   RsaOAEP;           /**< INPUT: RSA-OAEP scheme. */
        Hsm_NoSchemeType        RsaPkcs1v15;       /**< INPUT: No scheme for RSA-PKCS1V15. WAITTODO */
		Hsm_SM2SchemeType		Sm2Pke;            /**< INPUT: SM2 encrypt scheme. */
    } Sch;                                       /**< INPUT: Scheme for selected acipher algorithm. */
} Hsm_AcipherSchemeType;

/**
 * @struct Hsm_CipherSchemeType
 * @brief Define HSM Cipher scheme. Includes parameters needed for symmetric cipher/RSA encryption and decryption.
 * @NO{S01E04C02}
 */
typedef union
{
    Hsm_SymCipherSchemeType      SymCipher;    /**< INPUT: Symmetric cipher scheme. */
    Hsm_AeadSchemeType           AeadCipher;   /**< INPUT: Authenticated encryption scheme (AEAD-GCM/CCM). */
    Hsm_AcipherSchemeType        AsymCipher;    /**< INPUT: RSA cipher scheme. */
} Hsm_CipherSchemeType;

/**
 * @struct Hsm_CmacSchemeType
 * @brief Define CMAC scheme. Includes parameters needed for CMAC tag generation/verification.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_CipherAlgoType    CipherAlgo;      /**< INPUT: Select a cipher algorithm for CMAC. */
    uint8_t               Reserved[3];
} Hsm_CmacSchemeType;

/**
 * @struct Hsm_HmacSchemeType
 * @brief Define HMAC scheme. Includes parameters needed for HMAC tag generation/verification.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_HashAlgoType      HashAlgo;      /**< INPUT: Specifies the hash algorithm for HMAC. SHA3 and Miyaguchi-Preneel are not supported for HMAC */
    uint8_t               Reserved[3];
} Hsm_HmacSchemeType;

/**
 * @struct Hsm_GmacSchemeType
 * @brief Define GMAC scheme. Includes parameters needed for GMAC tag generation/verification.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_CipherAlgoType   CipherAlgo;  /**< INPUT: Select a cipher algorithm for CMAC. */
    uint32_t             IvLength;    /**< INPUT: Initialization Vector length. Zero is not allowed. */
    uint32_t             IvPtr;          /**< INPUT: Initialization Vector/Nonce. */
} Hsm_GmacSchemeType;

/**
 * @struct Hsm_MacSchemeType
 * @brief Define HSM MAC scheme. Includes parameters needed for MAC computation.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_HashAlgoType     HashAlgo;      /**< INPUT: Select an MAC algorithm. */
    uint8_t              Reserved[3];
} Hsm_HashSchemeType;
/**
 * @struct Hsm_MacSchemeType
 * @brief Define HSM MAC scheme. Includes parameters needed for MAC computation.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_MacAlgoType      MacAlgo;      /**< INPUT: Select an MAC algorithm. */
    uint8_t              Reserved[3];
    union
    {
        Hsm_CmacSchemeType        Cmac;        /**< INPUT: CMAC scheme (AES). */
        Hsm_HmacSchemeType        Hmac;        /**< INPUT: HMAC scheme. */
        Hsm_GmacSchemeType        Gmac;        /**< INPUT: GMAC scheme. */
        Hsm_NoSchemeType          XCbcmac;     /**< INPUT: NA. */
    } Sch;
} Hsm_MacSchemeType;
/**
 * @struct Hsm_AuthSchemeType
 * @brief Define HSM authentication scheme. Includes parameters needed for authentication.
 * @NO{S01E04C02}
 */
typedef struct
{
    Hsm_AuthClassType    AuthType;     /**< INPUT: Hsm_AuthClassType. */
    uint8_t              Reserved[3];
    Hsm_MacSchemeType    MacScheme;    /**< INPUT: MAC scheme. */
    Hsm_SignSchemeType   SigScheme;    /**< INPUT: Signature scheme. */
} Hsm_AuthSchemeType;

#endif  // _HSM_COMMON_INTERFACE_H_
