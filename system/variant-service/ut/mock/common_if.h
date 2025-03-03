/*
 * Copyright (c) 2020, NVIDIA CORPORATION.  All rights reserved.
 *
 * NVIDIA CORPORATION and its licensors retain all intellectual property
 * and proprietary rights in and to this software, related documentation
 * and any modifications thereto.  Any use, reproduction, disclosure or
 * distribution of this software and related documentation without an express
 * license agreement from NVIDIA CORPORATION is strictly prohibited.
 */

/**
 * @file common_if.h
 * @brief <b> Header file for common interfaces to MCU </b>
 *
 * File contains data types and API declarations for
 * MCU common interface library.
 */

#ifndef MCU_COMMON_INTERFACE_H_
#define MCU_COMMON_INTERFACE_H_

/*==================[inclusions]==============================================*/
#include <stdint.h>
extern int mock_mcu_flag;


/*==================[macros]==================================================*/

/** Return types for APIs.
 */

/** Success. The requested operation is successfully completed.
 */
#define CommonIf_E_OK                        0x55U

/** Out of range error. Response data validation failed at MCU.
 */
#define CommonIf_E_DATA_OOR                  0xF2U

/** Incorrect Interface ID sent from Common_If library to MCU.
 */
#define CommonIf_E_INVALID_IF_ID             0xF3U

/** Update firmware (UFW) on MCU is not valid
 */
#define CommonIf_E_INVALID_UPDATE_FW         0xF4U

/** Condition not valid at MCU to perform request operation
 */
#define CommonIf_E_COND_NOT_MET              0xF5U

/** Incorrect message length sent from Common_If library to MCU
 */
#define CommonIf_E_SIZE_ERR                  0xF6U

/** Flash write operation failed at MCU due to flash lock
 */
#define CommonIf_E_WR_FLASH_LOCK_ERR         0xF7U

/** Flash write operation failed at MCU as flash is busy
 */
#define CommonIf_E_WR_FLASH_BUSY_ERR         0xF8U

/** Flash write operation generic failure at MCU
 */
#define CommonIf_E_WR_FLASH_ERR              0xF9U

/** Flash erase operation failed at MCU due to flash lock
 */
#define CommonIf_E_ERASE_FLASH_LOCK_ERR      0xFAU

/** Flash erase operation generic failure at MCU
 */
#define CommonIf_E_ERASE_FLASH_ERR           0xFBU

/** Programming sequence error
 */
#define CommonIf_E_SEQ_ERR                   0xFCU

/** CRC computed at MCU doesn't not match with
 *  received CRC from common_If library
 */
#define CommonIf_E_CHKSUM_ERR                0xFDU

/** Invalid data sent from Common_If library to MCU
 */
#define CommonIf_E_INVALID_DATA_ERR          0xFEU

/** Incorrect block ID sent from Common_If library to MCU
 */
#define CommonIf_E_BLKID_INVALID_ERR         0xFFU

/** Response not received by Common_If within timeout
 */
#define CommonIf_E_TIMEOUT                   0x0FU

/** API called with invalid parameter
 */
#define CommonIf_E_INVALID_PARAMS            0x0EU

/** Flashed Aurix FW does not support mcu common interface
 */
#define CommonIf_E_COMMONIF_NOT_SUPPORTED    0x0DU

/** Common_If library failed to transmit request to MCU
 */
#define CommonIf_E_COMM_ERR                  0x0CU

/** HW step of provided Hex file does not match with flashed Aurix FW
 */
#define CommonIf_E_INCOMPATIBLE_MCU          0x0BU

/** Board type of provided Hex file does not match with flashed Aurix FW
 */
#define CommonIf_E_INCOMPATIBLE_BOARD        0x0AU

/** Generic failure in common interface library
 */
#define CommonIf_E_NOK                       0x09U


/** Macros for MCU FW type
 */
#define MCU_FWTYPE_AUTOSAR    0x00U
#define MCU_FWTYPE_INTERNAL   0x01U
#define MCU_FWTYPE_UPDATE     0x02U

/*==================[type definitions]========================================*/

/** Data types
 */
typedef uint8_t         U8;
typedef uint16_t        U16;
typedef uint32_t        U32;

#ifndef ONLY_BOOT_CHAIN_APIS

/** Structure to hold MCU FW version information data
 */
typedef struct {
    U8 Aurix_Major_Version;   /* Aurix Firmware versions */
    U8 Aurix_Minor_Version;
    U8 Aurix_Revision_Version;
    U8 Aurix_Snapshot_Version;
    U8 BoardType;  /* Board type: 0x01(P3479), 0x02(E3550) */
    U8 buffer_2;
    U8 FW_Type;  /* Aurix Firmware type : 0x00(AFW), 0x01(IFW), 0x02 (UFW) */
    U8 buffer_3;  /* 2 bytes buffer */
    U8 buffer_4;
    U8 FW_config_Hyp; /* FW configuration type : Hyperion (0x01) / Non-Hyperion (0x00) */
    U8 FW_config_Sfty; /* FW configuration type : safety enabled (0x01) / safety disabled (0x00) */
    U8 buffer_5;  /* 2 bytes buffer */
    U8 buffer_6;
    U8 Aurix_HWStep; /* 0x00 (A-Step), 0x01 (B-step) */
} CommonIf_MCU_FWVersion_Type;

/** MCU boot mode data
 */
typedef enum {
    MCU_BOOT_NORMAL_FW,
    MCU_BOOT_UPDATE_FW,
    MCU_BOOT_INVALID_MODE
} CommonIf_MCU_Boot_Mode;

/** Tegra BootStrap Media
 */
typedef enum  {
    BOOT_UFS,
    BOOT_QSPI,
    BOOT_EMMC,
    BOOT_INVALID_ID
} CommonIf_BootStrap_ID;

/** NW configuration types
 */

typedef enum {
    BASE,
    BASE_SAFETY,
    HYPERION_DEV,
    HYPERION_8_1_DEV,
    HYPERION_8_1_SAFETY,
    RESERVED_5,
    RESERVED_6,
    RESERVED_7,
    RESERVED_8,
    RESERVED_9,
    RESERVED_10,
    NW_INVALID_CONFIG
} CommonIf_NWCfg_Type;

/** Data buffer for InfoROM
 */
typedef struct  {
    U8 data[256];
    U8 length;
} CommonIf_infoRom_data;

/** Outputs of compare Fw version API
 */
typedef enum {
    OLD_VERSION,
    NEW_VERSION,
    SAME_VERSION
} CommonIf_CompareFwVersionOut_Type;

#endif /* ifndef ONLY_BOOT_CHAIN_APIS */

/** Tegra device IDs
 */
typedef enum  {
    TEGRA_X1,
    TEGRA_X2,
    TEGRA_INVALID_ID
} CommonIf_Tegra_Device_ID;

/** Drive Update Boot Chain IDs
 */
typedef enum  {
    BootChain_A,
    BootChain_B,
    BootChain_C,
    BootChain_D,
    BootChain_INVALID_ID
} CommonIf_BootChain_ID;

/** Drive Update Boot Chain TYpes
 */
typedef enum  {
    BootChain_DEFAULT,
    BootChain_ALTERNATE,
    BootChain_INVALID_TYPE
} CommonIf_BootChain_Type;

/** Parameters for Tegra HOLD.
 */
typedef enum  {
    TEGRA_HOLD_OFF,
    TEGRA_HOLD_ON,
    TEGRA_INVALID_HOLD_TYPE
} CommonIf_Tegra_HoldType;

/** Parameters for Tegra recovery enable.
 */
typedef enum  {
    TEGRA_REC_DISABLE,
    TEGRA_REC_ENABLE,
    TEGRA_INVALID_REC_TYPE
} CommonIf_Tegra_RecEnaType;

/** Common interface API return type
 */
typedef U8 CommonIf_RET_Types;


#ifndef ONLY_BOOT_CHAIN_APIS

/***************************************************************/
/* Interface APIs for Aurix_update */
/***************************************************************/
#if 0
/**
 * MCU_CommonIf_getMCU_Hexfile_Version() is the interface to get the
 * Aurix FW Version from the hexfile available in the Tegra file system.
 *
 * This function reads the FW version information from the hexfile and
 * provides in the format described by MCU_FW_Version_Type.
 *
 * @param buffer: for copying the FW version data
 * @param file_path: full path of the hexfile in file system
 * @return : CommonIF_RET_Types : success/failure to read the data from file.
 */
CommonIf_RET_Types MCU_CommonIf_getMCU_Hexfile_Version(
    CommonIf_MCU_FWVersion_Type* buffer,
    char* file_path);

/**
 * MCU_CommonIf_getMCU_FW_Version() is the interface to read currently running
 * FW version details from MCU
 *
 * This function requests MCU to send the running FW version
 * details over vLAN interface. Upon receiving acknowledgment from MCU,
 * the data is copied to the buffer.
 *
 * @param buffer: for storing FW version details
 * @return : CommonIF_RET_Types : success/failure in reading MCU FW version
 */
CommonIf_RET_Types MCU_CommonIf_getMCU_FW_Version(
    CommonIf_MCU_FWVersion_Type* buffer);

/**
 * MCU_CommonIf_getMCU_UpdateFW_Version() is the interface to read currently available
 * Update-FW version details from MCU
 *
 * This function requests MCU to send the running Update FW version
 * details over vLAN interface. Upon receiving acknowledgment from MCU,
 * the data is copied to the buffer.
 *
 * @param buffer: for storing FW version details
 * @return : CommonIf_RET_Types : success/failure in reading MCU UFW Version
 */
CommonIf_RET_Types MCU_CommonIf_getMCU_UpdateFW_Version(
    CommonIf_MCU_FWVersion_Type* buffer);


/**
 * MCU_CommonIf_dump_InfoROM() is the interface to dump the data
 * from InfoROM content.
 *
 * This function requests MCU to dump the data of InfoROM. This data
 * is then updated to the out param by API.
 *
 * @param buffer: for storing InfoROM dump data. Buffer size shall be 256 bytes.
 * Actual data in InfoROM is 224 bytes, which will be copied to the buffer.
 * @return : CommonIF_RET_Types : success/failure in reading InfoROM
 */
CommonIf_RET_Types MCU_CommonIf_dump_InfoROM(
    CommonIf_infoRom_data* buffer);


/**
 * MCU_CommonIf_RebootAurix() is the interface to request MCU to
 * reboot in Update-FW mode or Production-FW mode
 *
 * This function requests MCU to reboot in the selected mode based
 * on input param.
 *
 * @param : BOOT_MODE: Mode in which MCU will reboot.
 *           MCU_BOOT_NORMAL_FW - boot in production-fw mode.
 *           MCU_BOOT_UPDATE_FW - boot in update-fw mode.
 * @param timeDelay : TimeDelay value in Seconds, MCU shall wait before issuing Aurix reset.
 * @param st_Recovery : status of recovery mode for Tegra-x1.
 *                    TEGRA_REC_DISABLE : no action
 *                    TEGRA_REC_ENABLE : Set Tegra-x1 into recovery mode before MCU reboot
 * @return : CommonIF_RET_Types : success/failure in communicating with MCU
 */
CommonIf_RET_Types MCU_CommonIf_RebootAurix(
    CommonIf_MCU_Boot_Mode BOOT_MODE,
    U8 timeDelay,
    CommonIf_Tegra_RecEnaType st_Recovery);

/**
 * MCU_CommonIf_Flash_MCUFirmware() is the interface to request programming
 * of Aurix Flash, with the hexfile provided.
 *
 * This function requests MCU FW to program the hexfile contents
 * onto the MCU flash memory.
 * When MCU boots up in Update-FW mode, it can program the production-FW.
 * When its running the production-FW, the update-FW can be programmed.
 * Production and Update FW are available in different hexfiles.
 *
 * @param file_path : hex file path in the Tegra file system.
 * @return : CommonIF_RET_Types : success/failure in flashing
 */
CommonIf_RET_Types MCU_CommonIf_Flash_MCUFirmware(
    char* file_path);

/**
 * MCU_CommonIf_End_Update is the interface to inform MCU that
 * Aurix update sequence is completed
 *
 * This function indicates the end of update to MCU
 *
 * @param : buffer: pointer to buffer containing flashed firmware version.
 * @return : CommonIF_RET_Types : success/failure in communicating with MCU
 */
CommonIf_RET_Types MCU_CommonIf_End_Update(
    CommonIf_MCU_FWVersion_Type* buffer);

/***************************************************************/
/* Interface API for Tegra BootStatp device selection */
/***************************************************************/

/**
 * MCU_CommonIf_Set_TegraBootStrap() is the interface for configuring
 * the BootStrap medium for Tegra.
 *
 * This function requests MCU to set the BootStrap medium
 * for Tegra via a GPIO line.
 * Devices available for selection - (1) UFS, (2) QSPI, (3)eMMC
 *
 * boot_media :  Medium   : strap_value (used by MCU for setting GPIO)
 *      0     :   UFS     :     5
 *      1     :   QSPI    :     1
 *      2     :   eMMC    :     0
 *
 * @param Tegra_id: Tegra ID for Tegra x1 or x2
 * @param boot_media : select the BootStrap device to be set
 * @return : CommonIF_RET_Types : success/failure in setting Bootstrap
 */
CommonIf_RET_Types MCU_CommonIf_Set_TegraBootStrap(
    CommonIf_Tegra_Device_ID dev_id,
    CommonIf_BootStrap_ID boot_media);

/***************************************************************/
/* Interface API for configuring and reading safety services status*/
/***************************************************************/

/**
 * MCU_CommonIf_Configure_SafetyServices() is the interface for enabling
 * or disabling safety services.
 *
 * This function requests MCU to enable/disable safety services.
 *
 * @param EnableConfig: true: Safety services is enabled
 *                      false: Safety services is disabled
 * @return: CommonIF_RET_Types: success/failure in configuring safety services.
 */
CommonIf_RET_Types MCU_CommonIf_Configure_SafetyServices(
    bool EnableConfig);

/**
 * MCU_CommonIf_Get_SafetyServicesStatus() is the interface for getting
 * current safety services status (enabled/disabled).
 *
 * This function requests MCU to get current safety services status.
 *
 * @param (out)SafetyServicesStatus : variable to store safety services status.
 *             SafetyServicesStatus = 0x01 If Safety services is enabled
 *             SafetyServicesStatus = 0x00 If Safety services is disabled
 * @return: CommonIF_RET_Types: success/failure in getting safety services status.
 */
CommonIf_RET_Types MCU_CommonIf_Get_SafetyServicesStatus(
    U8 *SafetyServicesStatus);

/***************************************************************/
/* Interface API for configuring and reading Hyperion config*/
/***************************************************************/

/**
 * MCU_CommonIf_Set_NWCfg() is the interface for selecting
 * NW configuration.
 *
 * This function requests MCU to choose NW configuration.
 *
 * @param  NWConfig: NW Config type.
 * @return: CommonIF_RET_Types: success/failure in configuring NW config.
 */
CommonIf_RET_Types MCU_CommonIf_Set_NWCfg(
    CommonIf_NWCfg_Type NWConfig);

/**
 * MCU_CommonIf_Get_NWCfg() is the interface for getting
 * current NW config info.
 *
 * This function requests MCU to get current NW config info.
 *
 * @param (out)NWCfgInfo : variable to store NW config info.
 *             0x0      -> BASE
 *             0x1      -> BASE_SAFETY
 *             0x2      -> HYPERION_DEV
 *             0x3      -> HYPERION_8_1_DEV
 *             0x4      -> HYPERION_8_1_SAFETY
 * @return: CommonIF_RET_Types: success/failure in getting NW config info.
 */
CommonIf_RET_Types MCU_CommonIf_Get_NWCfg(
    U8 *NWCfgInfo);

/***************************************************************/
/* Interface APIs for Mission mode set / clear */
/***************************************************************/

/**
 * MCU_CommonIf_Set_MissionMode() is the interface to inform Aurix that Tegra
 * has entered mission mode.
 *
 * This function requests MCU to save the status of Mission mode
 * in persistent memory so that further requests to reboot Tegra are not accepted.
 *
 *
 * @param None
 * @return : CommonIF_RET_Types : success/failure in setting mission mode
 */
CommonIf_RET_Types MCU_CommonIf_Set_MissionMode(
    CommonIf_Tegra_Device_ID Tegra_id);

/**
 * MCU_CommonIf_Reset_MissionMode() is the interface to inform Aurix that Tegra
 * has come out of mission mode.
 *
 * This function requests MCU to save the status of Mission mode
 * in persistent memory so that further requests to reboot Tegra can be takenup.
 *
 *
 * @param None
 * @return : CommonIF_RET_Types : success/failure in reset mission mode
 */
CommonIf_RET_Types MCU_CommonIf_Reset_MissionMode(
    CommonIf_Tegra_Device_ID Tegra_id);

/**
 * MCU_CommonIf_CompareFwVersions is the interface to compare
 * FW version of MCU FW hex file with FW version of flashed
 * MCU FW.
 *
 * This function extracts FW version from given hex file,
 * then compares it with the current flashed FW version obtained
 * from MCU.
 *
 * @param (in) file_path: full path of the hexfile in file system
 * @param (out) output : result of FW version compare
 *              = OLD_VERSION If provided FW is older than flashed FW
 *              = NEW_VERSION If provided FW is newer than flashed FW
 *              = SAME_VERSION If provided FW is same as flashd FW
 * @return : CommonIF_RET_Types : success/failure in Compare FW version
 */
CommonIf_RET_Types MCU_CommonIf_CompareFwVersions(
    char* file_path,
    CommonIf_CompareFwVersionOut_Type *output);

/**
 * MCU_CommonIf_EnterSC7() is the interface for notifying MCU that Tegra is entering into SC7 mode.
 *
 * This function notifies MCU that Tegra is entering into SC7 mode.
 *
 * @return : CommonIF_RET_Types : success/failure in entering SC7 mode
 */
CommonIf_RET_Types MCU_CommonIf_EnterSC7(void);

/**
 * MCU_CommonIf_getUSSMon() is the interface for USS Monitor data
 *
 * This function gets USS Monitor data from Aurix
 *
 * @param USSInfo : pointer to store recieved data
 *
 * @return : CommonIF_RET_Types : success/failure in getting USS Monitor info
 */
CommonIf_RET_Types MCU_CommonIf_getUSSMon(U8 *USSInfo);

#endif /* ifndef ONLY_BOOT_CHAIN_APIS */

/***************************************************************/
/* Interface APIs for reset and recovery */
/***************************************************************/

/**
 * MCU_CommonIf_TegraReboot() is the interface for requesting reboot of Tegra
 *
 * This function requests MCU to Reboot Tegra.
 * An option is provided to hold Tegra in reset state.
 *
 * @param Tegra_id: Tegra ID for Tegra x1 or x2
 * @param st_hold : option to hold the reset state or release.
 *    st_hold = TEGRA_HOLD_ON : Hold enable
 *    st_hold = TEGRA_HOLD_OFF : Hold disable
 * @param timeout : Timeout value in Seconds, MCU shall wait before performing Tegra reset.
 * @return : CommonIF_RET_Types : success/failure in Tegra Reboot
 */
CommonIf_RET_Types MCU_CommonIf_TegraReboot(
   CommonIf_Tegra_Device_ID Tegra_id,
   CommonIf_Tegra_HoldType st_hold,
   U8 timeout);

/**
 * MCU_CommonIf_SystemReset() is the interface to reset Aurix.
 *
 * This function requests MCU FW to reset the Aurix controller.
 * This will result in reset of all the Tegras and the peripherals
 * on the board
 *
 * @param timeDelay : Timeout value in Seconds, MCU shall wait before issuing Tegra reset.
 * @param st_Recovery : status of recovery mode for Tegra-x1.
 *                    TEGRA_REC_DISABLE : no action
 *                    TEGRA_REC_ENABLE : Set Tegra-x1 into recovery mode before MCU reset
 * @return : CommonIF_RET_Types : success/failure in Aurix reset / complete board reset
 */
CommonIf_RET_Types MCU_CommonIf_SystemReset(
    U8 timeDelay,
    CommonIf_Tegra_RecEnaType st_Recovery);

/**********************************************************************/
/* Interface APIs for GPIO based Boot-chain selection for Tegra x1/x2 */
/**********************************************************************/

/**
 * MCU_CommonIf_SetNext_BootChain() is the interface to request MCU
 * to switch the BootChain of Tegra to default or alternate.
 * (only for the next immediate reboot of Xavier).
 *
 * This function requests MCU to switch the BootChain of Tegra to default or
 * alternate boot-chain, by changing the state of the GPIO line.
 * This will not change the default BootChain in persistent memory.
 * This shall be followed by a MCU_TegraReboot request, to boot the
 * Tegra in the selected BootChain.
 *
 * @param Tegra_id : Id of Tegra x1 or x2 for which the BootChain
 * switching is requested
 * @param CommonIf_BootChain_ID : A|B|C|D
 * @return : CommonIF_RET_Types : success/failure in set BootChain for next reboot
 */
// CommonIf_RET_Types MCU_CommonIf_SetNext_BootChain(
//     CommonIf_Tegra_Device_ID Tegra_id,
//     CommonIf_BootChain_ID BootChainType);

/**
 * MCU_CommonIf_SetDefault_BootChain() is the interface to request MCU
 * to set the default BootChain of the Tegra.
 *
 * This function requests MCU to set the default BootChain selection
 * status in persistent memory to the supplied Boot_id values.
 *
 * This function will change status in persistent memory only,
 * does not set the GPIO line accordingly.
 *
 * MCU will evaluate boot chain configuration from persistent memory
 * to set the GPIO line during every boot-up of Tegra.
 *
 * @param Tegra_id : Id of Tegra x1 or x2
 * @param Boot_id : Id of default BootChain to be set
 * @return : CommonIF_RET_Types : success/failure in set default BootChain
 */
// CommonIf_RET_Types MCU_CommonIf_SetDefault_BootChain(
//     CommonIf_Tegra_Device_ID Tegra_id,
//     CommonIf_BootChain_ID Boot_id);

/**********************************************************************/
/* Interface APIs for getting Boot-chain information for Tegra x1/x2  */
/**********************************************************************/

/**
 * MCU_CommonIf_GetDefault_BootChain() is the interface to request MCU
 * to get default boot chain configuration for Tegra.
 *
 * This function requests MCU to get default boot chain configuration for Tegra.
 * MCU gets the boot chain status by reading default boot chain configuration
 * in persistent memory for supplied Tegra Id.
 *
 * @param Tegra_id: Id of Tegra x1 or x2 for which the Default BootChain
 *                  configuration is requested.
 * @param DefaultBootChain (out): out param to store obtained default
 *        BootChain configuration. = 0x0 for BootChain_A, 0x1 for BootChain_B
 * @return : CommonIF_RET_Types : success/failure in getting default BootChain configuration.
 */
// CommonIf_RET_Types MCU_CommonIf_GetDefault_BootChain(
//     CommonIf_Tegra_Device_ID Tegra_id,
//     U8 *DefaultBootChain);
#endif
/**
 * MCU_CommonIf_GetActive_BootChain() is the interface to request MCU
 * to get active boot chain selection for Tegra.
 *
 * This function requests MCU to get active boot chain selection for Tegra.
 * MCU gets the boot chain selected while booting the Tegra.
 *
 * @param Tegra_id: Id of Tegra x1 or x2 for which the active BootChain
 *                  selection is requested.
 * @param ActiveBootChain (out): out param to store obtained active
 *        BootChain configuration. = 0x0 for BootChain_A, 0x1 for BootChain_B
 * @return : CommonIF_RET_Types : success/failure in getting active BootChain selection.
 */
extern CommonIf_RET_Types MCU_CommonIf_GetActive_BootChain(CommonIf_Tegra_Device_ID Tegra_id,
                                                    U8 *ActiveBootChain);

#endif /* MCU_COMMON_INTERFACE_H_ */

/*==================[end of file]=============================================*/
