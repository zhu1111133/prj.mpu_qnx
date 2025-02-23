#ifndef __UFS_CMD_IF
#define __UFS_CMD_IF

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <devctl.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <inttypes.h>
#include <sys/mman.h>
#include <sys/dcmd_cam.h>
#include <gulliver.h>
#include <stdbool.h>
#include <net/netbyte.h>

/* Defines */
#define INQ_REPLY_LEN 36
#define INQ_CMD_CODE 0x12
#define INQ_CMD_LEN 6

#define HEALTH_DATA_VERSION_NO				0x01
#define QUERY_DESC_MAX_SIZE					255

#define INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_OFFSET		8
#define INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_LEN			8
	
	
#define INQUIRY_CMD_RESP_UFS_PRODUCT_IDENTIFICATION_OFFSET		16
#define INQUIRY_CMD_RESP_UFS_PRODUCT_IDENTIFICATION_LEN			16
	
#define INQUIRY_CMD_RESP_UFS_PRODUCT_REV_LEVEL_OFFSET			32
#define INQUIRY_CMD_RESP_UFS_PRODUCT_REV_LEVEL_LEN				4

#define INQUIRY_CMD_RESP_UFS_OEM_ID_OFFSET			0x17
#define INQUIRY_CMD_RESP_UFS_OEM_ID_LEN				126

#define INQUIRY_CMD_RESP_UFS_SERIAL_NO_OFFSET		0x16
#define INQUIRY_CMD_RESP_UFS_SERIAL_NO_LEN			126

#define WRITE_BUF_CMDLEN 				10
#define READ_BUF_CMDLEN 				10
#define WRITE_BUFFER_CMD 				0x3B
#define READ_BUFFER_CMD 				0x3C
#define MICRON_VENDOR_WRITE_MODE		0xE1
#define MICRON_VENDOR_READ_MODE			0xC1
#define MICRON_HEALTH_MARKER_1			0xFE
#define MICRON_HEALTH_MARKER_2			0x40
#define MICORN_VENDOR_DATA_W_BUF_LEN	0x2C
#define RW_CDB_BUFFER_LENGHT_OFFSET		6
#define MICORN_VENDOR_DATA_R_BUF_LEN	0x200

// Query Descriptor idn
#define QUERY_DESC_IDN_DEVICE				0x00
#define QUERY_DESC_IDN_CONFIGURAION			0x01
#define QUERY_DESC_IDN_UNIT					0x02
#define QUERY_DESC_IDN_INTERCONNECT			0x04
#define QUERY_DESC_IDN_STRING				0x05
#define QUERY_DESC_IDN_GEOMETRY				0x07
#define QUERY_DESC_IDN_POWER				0x08
#define QUERY_DESC_IDN_HEALTH				0x09

#define DEVICE_DESC_MANFACTURER_DATE		0x12
#define DEVICE_DESC_MANFACTURER_NAME		0x14
#define DEVICE_DESC_PRODUCT_NAME			0x15
#define DEVICE_DESC_SERIAL_NUMBER			0x16
#define DEVICE_DESC_OEM_ID					0x17
#define DEVICE_DESC_MANFACTURER_ID			0x18

// Descriptor offsets
#define QUERY_DESC_LENGTH					0x00
#define QUERY_DESC_DESCRIPTOR_IDN			0x01
#define QUERY_DESC_HDR_SIZE					0x02
#define QUERY_DESC_MAX_SIZE					255
#define QUERY_ATTR_MAX_SIZE					255
#define QUERY_FLAG_MAX_SIZE					255
#define QUERY_DESC_MIN_SIZE					2

// Device Health Descriptor offsets
#define HEALTH_DESC_PRE_EOL_INFO			0x02
#define HEALTH_DESC_DEVICE_LIFE_TIME_ESTA	0x03
#define HEALTH_DESC_DEVICE_LIFE_TIME_ESTB	0x04

#define STR_BUF_LEN 33

/* Macros */
#define MICRON_VENDOR_ID		"MICRON"
#define SAMSUNG_VENDOR_ID		"SAMSUNG"
#define TOSHIBA_VENDOR_ID		"TOSHIBA"
#define ARRAY_SIZE(x) 			(sizeof(x) / sizeof((x)[0]))
#define ATTR_RSRV() 			"Reserved", "Reserved", BYTE, ACC_INVALID, MODE_INVALID, LEVEL_INVALID,NULL

#define QUERY_DESC_DEVICE_MAX_SIZE			0x40
#define QUERY_DESC_GEOMETRY_MAX_SIZE		0x48
#define QUERY_DESC_INTERCONNECT_MAX_SIZE	0x06
#define QUERY_DESC_HEALTH_MAX_SIZE			0x2C
#define QUERY_ATTR_SIZE						0x1F
#define QUERY_FLAG_SIZE						0x0E

#define QUERY_DESC_CONFIGURAION_MAX_SIZE	0x90
#define QUERY_DESC_UNIT_MAX_SIZE			0x23
#define QUERY_DESC_STRING_MAX_SIZE			0xFE
#define QUERY_DESC_POWER_MAX_SIZE			0x62

/* Enum */

typedef enum vendor_name_en {
	VENDOR_INVALID,
	VENDOR_MICRON,
	VENDOR_SAMSUNG,
	VENDOR_TOSHIBA
}vendor_name;

enum field_width {
	BYTE	= (1 << 0),
	WORD	= (1 << 1),
	DWORD	= (1 << 2),
	DDWORD	= (1 << 3)
};

enum acc_mode {
	READ_NRML =	(1 << 0),
	READ_ONLY =	(1 << 1),
	WRITE_ONLY =	(1 << 2),
	WRITE_ONCE =	(1 << 3),
	WRITE_PRSIST =	(1 << 4),
	WRITE_VLT =	(1 << 5),
	SET_ONLY =	(1 << 6),
	WRITE_PWR =	(1 << 7),
	MODE_INVALID =	(1 << 8)
};

enum attr_level {
	DEV =		(1 << 0),
	ARRAY =		(1 << 1),
	LEVEL_INVALID =	(1 << 2)
};

enum access_type {
	URD =		(1 << 0),
	UWRT =		(1 << 1),
	ACC_INVALID =	(1 << 2)
};

typedef enum ufsRegisterType_e
{
	READ_DEVICE_INFO,
	READ_GEOMATRIC_INFO,
	READ_HEALTH_INFO,
	READ_UIC_INFO,
	READ_FLAGS,
	READ_ATTRIBUTES
}ufsRegisterType;

/* Structure */

struct attr_fields {
	char *name;
	char *desc;
	enum field_width width_in_bytes;
	enum access_type acc_type;
	enum acc_mode acc_mode;
	enum attr_level device_level;	
	void (*info)(void*,void*,void*,void*);
};


struct flag_fields {
	char *name;
	char *desc;
	enum access_type acc_type;
	enum acc_mode acc_mode;
	enum attr_level device_level;	
	void (*info)(void*,void*,void*,void*);
};

static struct attr_fields ufs_attrs[] = {
	{"bBootLunEn", "Boot LUN Enable",BYTE, (URD|UWRT), (READ_ONLY|WRITE_PRSIST), DEV,NULL},
	{ATTR_RSRV()},
	{"bCurrentPowerMode", "Current Power Mode",BYTE, URD, READ_ONLY, DEV,NULL},
	{"bActiveICCLevel", "Active ICC Level",BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV,NULL},
	{"bOutOfOrderDataEn", "Out of Order Data transfer Enable",BYTE, (URD|UWRT), (READ_NRML|WRITE_ONCE), DEV,NULL},
	{"bBackgroundOpStatus", "Background Operations Status",BYTE, URD, READ_ONLY, DEV,NULL},
	{"bPurgeStatus", "Purge Operation Status",BYTE, URD, READ_ONLY, DEV,NULL},
	{"bMaxDataInSize", "Maximum Data In Size",BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV,NULL},
	{"bMaxDataOutSize", "Maximum Data-Out Size",BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV,NULL},
	{"dDynCapNeeded", "Dynamic Capacity Needed",DWORD, URD, READ_ONLY, DEV,NULL},
	{"bRefClkFreq", "Reference Clock Frequency value",BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV,NULL},
	{"bConfigDescrLock", "Configuration Descriptor Lock",BYTE, (URD|UWRT), (READ_NRML|WRITE_ONCE), DEV,NULL},
	{"bMaxNumOfRTT", "Maximum current number of outstanding RTTs",BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV,NULL},
	{"wExceptionEventControl", "Exception Event Control",WORD, URD, READ_NRML, DEV,NULL},
	{"wExceptionEventStatus", "Exception Event Status",WORD, URD, READ_ONLY, DEV,NULL},
	{"dSecondsPassed", "",DWORD, UWRT, WRITE_ONLY, DEV,NULL},/*Write Only*/
	{"wContextConf", "Context configuration",WORD, (URD|UWRT), (READ_NRML|WRITE_VLT), ARRAY,NULL},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{"bDeviceFFUStatus", "Device FFU Status",BYTE, URD, READ_ONLY, DEV,NULL},
	{"bPSAState", "Production State Awareness State",BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV,NULL},
	{"dPSADataSize", "Production State Awareness Data Size",DDWORD, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV,NULL},
/*JEDEC 3.0*/
/**	{"bRefClkGatingWaitTime", BYTE, URD, READ_ONLY, DEV},
	{"bDeviceCaseRoughTemperaure", BYTE, URD, READ_ONLY, DEV},
	{"bDeviceTooHighTempBoundary", BYTE, URD, READ_ONLY, DEV},
	{"bDeviceTooLowTempBoundary", BYTE, URD, READ_ONLY, DEV},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{ATTR_RSRV()},
	{"bRefreshStatus", BYTE, URD, READ_ONLY, DEV},
	{"bRefreshFreq", BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV},
	{"bRefreshUnit", BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV},
	{"bRefreshMethod", BYTE, (URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV}*/
};


static struct flag_fields ufs_flags[] = {
	{"Reserved", "Reserved",ACC_INVALID, MODE_INVALID, LEVEL_INVALID,NULL},
	{"fDeviceInit", "Device Initialization",(URD|UWRT), (READ_NRML|SET_ONLY), DEV,NULL},
	{"fPermanentWPEn", "Permanent Write Protection Enable",(URD|UWRT), (READ_NRML|WRITE_ONCE), DEV,NULL},
	{"fPowerOnWPEn", "Power On Write Protection Enable",(URD|UWRT), (READ_NRML|WRITE_PWR), DEV,NULL},
	{"fBackgroundOpsEn", "Background Operations Enable",(URD|UWRT), (READ_NRML|WRITE_VLT), DEV,NULL},
	{"fDeviceLifeSpanModeEn", "Device Life Span Mode",(URD|UWRT), (READ_NRML|WRITE_VLT), DEV,NULL},
	{"fPurgeEnable", "Purge Enable",UWRT, (WRITE_ONLY|WRITE_VLT), DEV,NULL},
	{"Reserved", "Reserved",ACC_INVALID, MODE_INVALID, LEVEL_INVALID,NULL},
	{"fPhyResourceRemoval", "Physical Resource Removal",(URD|UWRT), (READ_NRML|WRITE_PRSIST), DEV,NULL},
	{"fBusyRTC", "Busy Real Time Clock",URD, READ_ONLY, DEV,NULL},
	{"Reserved", "Reserved for Unified Memory Extension standard",ACC_INVALID, MODE_INVALID, LEVEL_INVALID,NULL},
	{"fPermanentlyDisableFw", "Permanently Disable Firmware Update",(URD|UWRT), (READ_NRML|WRITE_ONCE), DEV,NULL},
	{"Reserved", "Reserved for Unified Memory Extension standard",ACC_INVALID, MODE_INVALID, LEVEL_INVALID,NULL},
	{"Reserved", "Reserved for Unified Memory Extension standard",ACC_INVALID, MODE_INVALID, LEVEL_INVALID,NULL},
};

/* Vendor Spceific Information's */

/*{{{ MICRON */

struct micron_health_offset {
	_Uint16t	u16FactoryBBCnt; 	// Initial(Factory) Bad Block count
	_Uint16t	u16RunTimeBBCnt; 	// Run time bad blocks count
	_Uint16t	u16SpareBlkCnt; 	// Spare blocks count
	_Uint8t		u8Reserved[5];
	_Uint8t		u8ExhaustedLife4Normal; //Exhausted life for TLC/MLC(Normal)
	_Uint16t	u16MetadataCorruption; // Meta data corruption
	_Uint16t	u16Reserved;
	_Uint32t	u32MinBlkEraseCntTLC; // Minimum virtual block erase count for TLC
	_Uint32t	u32MaxBlkEraseCntTLC; // Maximum virtual block erase count for TLC
	_Uint32t	u32AvgBlkEraseCntTLC; // Average virtual block erase count for TLC
	_Uint32t	u32Reserved[5]; 
	_Uint32t	u32InitCntWithPON; 	  // Initialization count (with PON)
	_Uint32t	u32InitCntWithoutPON; // Initialization count (w/o PON)
	_Uint32t	u32Reserved1;
	_Uint32t	u32ReadReclaimCnt4TLC;	// Read reclaim count for TLC
	_Uint32t	u32ReadDataSizeIn100MB; // Read data size [Unit 100MB] 
	_Uint32t	u32WrittenDataSizeIn100MB; // Written data size [Unit 100MB] 
	_Uint32t	u32SPORwriteFailCnt; // SPOR write fail count
	_Uint32t	u32SPORCnt; // SPOR count
	_Uint32t	u32VDETCnt; // VDET recovery count
	_Uint32t	u32UECCCnt; // UECC count
	_Uint32t	u32ReadRetryCnt; // Read retry count
	_Uint32t	u32TemperatureInfo; // Temperature Infomration
	_Uint16t	u16Reserved1;
	_Uint8t		u8ExhaustLifeEM1; // Exhausted Life for EM1
	_Uint8t		u8Reserved1;
	_Uint32t	u32Reserved2[2]; 
	_Uint32t	u32ReadDataSizeEM1In100MB; // Read data size for EM1 [Unit 100MB]
	_Uint32t	u32WrittenDataSizeEM1In100MB; // Written data size for EM1 [Unit 100MB]
	_Uint32t	u32MinBlkEraseEM1; // Minimum Block Erase for EM1
	_Uint32t	u32MaxBlkEraseEM1; // Maximum Block Erase for EM1
	_Uint32t	u32AvgBlkEraseEM1; // Average Block Erase for EM1
	_Uint32t	u32ReadReclaimCntEM1; // Read Reclaim Count EM1
	_Uint32t	u32Reserved3[4];
};
/*}}}*/

/*{{{ TOSHIBA */
#define TOSHIBA_VPD_UPIU_OPCODE						0x12
#define TOSHIBA_VPD_D0_PAGE_CODE					0xD0
#define TOSHIBA_VPD_D0_PAGE_CODE_PASSWORD			0x1A
#define TOSHIBA_VPD_D1_PAGE_CODE					0xD1
#define TOSHIBA_VPD_D2_PAGE_CODE					0xD2
#define TOSHIBA_VPD_CMD_UPIU_SIZE					0x06
#define TOSHIBA_VPD_ALLOCATION_LEN					0x200
#define TOSHIBA_VPD_EVPD_EN							(1<<0)
#define TOSHIBA_HEALTH_DESC_WEAR_LEVEL				0x03
#define TOSHIBA_HEALTH_DESC_BLOCK_ERASE				0x04
#define TOSHIBA_HEALTH_DESC_REFRESH_TOTAL_CNT		0x11
#define TOSHIBA_HEALTH_DESC_REFRESH_PROGRESS		0x15


struct toshiba_vpd_D0_response
{
	_Uint8t		u8Opcode;
	_Uint8t		u8PageCode;
	_Uint16t	u16PageLen;
	_Uint32t	u32MaxEraseCountSLC;
	_Uint32t	u32MinEraseCountSLC;
	_Uint32t	u32AvgEraseCountSLC;
	_Uint32t	u32MaxEraseCountEM;
	_Uint32t	u32MinEraseCountEM;
	_Uint32t	u32AvgEraseCountEM;
	_Uint32t	u32ManagedBlocks;
	_Uint64t	u64TotalEraseCntSLC;
	_Uint64t	u64TotalEraseCntMLC;
	_Uint64t	u64TotalWriteAmount;
	_Uint64t	u64TotalReadAmount;
	_Uint32t	u32PowerOnRepair;
	_Uint32t	u32PowerOnCnt;
	_Uint32t	u32CommunicationErrors;
	_Uint32t	u32ECCErrCnt;
	_Uint32t	u32ECCErrRate;
	_Uint32t	u32SpareBlks;
	_Uint32t	u32RetiredBlks;
};

struct toshiba_vpd_D1_response
{
	_Uint8t		u8Opcode;
	_Uint8t		u8PageCode;
	_Uint16t	u16PageLen;
	_Uint32t	u32CurrentTemperature;
	_Uint32t	u32HighTempDetectionCnt;
};

struct toshiba_vpd_D2_response
{
	_Uint8t		u8Opcode;
	_Uint8t		u8PageCode;
	_Uint16t	u16PageLen;
	_Uint8t		u8UniqueID[508];
};

struct toshiba_vendor_info {	
	struct toshiba_vpd_D0_response	vpd_d0;
	struct toshiba_vpd_D1_response	vpd_d1;
	struct toshiba_vpd_D2_response  vpd_d2;
};

/*}}}*/


/*{{{ SAMSUNG */
/*OSV Report*/
#define SAMSUNG_OSV_REPORT_CMD_UPIU_OPCODE						0xC0
#define SAMSUNG_OSV_REPORT_VENDOR_OPCODE						0x40
#define SAMSUNG_OSV_REPORT_OPCODE								0x01
#define SAMSUNG_OSV_REPORT_DESC_IDN								0x0C
#define SAMSUNG_OSV_REPORT_ALLOC_LEN							0x1C
#define SAMSUNG_OSV_REPORT_CMD_LEN								15
#define SAMSUNG_OSV_REPORT_ALLOC_LEN_OFFSET						12

/*NAND Information Report*/
#define SAMSUNG_NAND_INFO_UPIU_OPCODE							0xC0
#define SAMSUNG_NAND_INFO_VENDOR_OPCODE							0x40
#define SAMSUNG_NAND_INFO_OPCODE								0x01
#define SAMSUNG_NAND_INFO_DESC_IDN								0x0A
#define SAMSUNG_NAND_INFO_ALLOC_LEN								0x4C
#define SAMSUNG_NAND_INFO_CMD_LEN								15
#define SAMSUNG_NAND_INFO_ALLOC_LEN_OFFSET						12


#define SAMSUNG_VENDOR_MODE_UPIU_OPCODE							0xC0
#define SAMSUNG_ENTRY_VENDOR_MODE_VENDOR_OPCODE					0x00
#define SAMSUNG_EXIT_VENDOR_MODE_VENDOR_OPCODE					0x01
#define SAMSUNG_AUTOMOTIVE_CUSTOMER_SIGNATURE					0x38FE0018
#define SAMSUNG_VENDOR_MODE_CMD_LEN								15
#define SAMSUNG_VENDOR_MODE_ENTRY_CMD_SIGNATURE_OFFSET			2

#define QUERY_DESC_IDN_HEALTH									0x09
#define SAMSUNG_AUTOMOTIVE_HEALTH_DESC_INDEX					0xF0

struct sumsung_OSV_report {
	_Uint32t	u32Legth;				//Length of thisDescriptor
	_Uint8t		u8DescriptorType;		//Descriptor Index
	_Uint8t		u8Reserved[3];		
	_Uint32t	u32UECCError;			//This fieldindicates the error occurrence of the user area
											//If the value is 0, it will pass. 
											//If the value is 1, it will fail"
	_Uint32t	u32MeteDataCorruption;	//This fieldindicates the error occurrence of the meta area. 
											//If the value is 0, it will pass. 
											//If the value is 1, it will fail"
	_Uint32t	u32RuntimeBBLimitOver;	//If �Remain Reserved BlockCount� more than1, the value is 1.
											//If "Remain Reserved BlockCount� equalto0, the value is 0."
	_Uint32t	u32TotalWrittenData;	//Total Amount of write by host (Unit : 100MB)
	_Uint32t	u32PowerDropCnt;		//NAND VCC power drop count
};

struct samsung_nand_info {
	_Uint32t	u32Legth;				//Length of Descriptor
	_Uint8t		u8DescriptorType;		//Descriptor Type,IDN : 0Ah
	_Uint8t		u8Reserved[3];
	_Uint32t	u32SLCMaxEraseCycle;	//The Max erase count of all SLC Blocks
	_Uint32t	u32SLCMinEraseCycle;	//The Min erase count of all SLC Blocks
	_Uint32t	u32SLCAvgEraseCycle;	//The AVG erase count of all SLC Blocks
	_Uint32t	u32MLCMaxEraseCycle;	//The Max erase count of all MLC/TLC Blocks
	_Uint32t	u32MLCMinEraseCycle;	//The Min erase count of all MLC/TLC Blocks
	_Uint32t	u32MLCAvgEraseCycle;	//The AVG erase count of all MLC/TLC Blocks
	_Uint32t	u32ReadReclaimCount;	//The count of read Reclaim performed
	_Uint32t	u32InitialBBCnt;		//The number of initial bad block in the device
	_Uint32t	u32RunTimeBB;			//The number of run time bad block in the device
	_Uint32t	u32RemainRservedBlk;	//The number of remained reserved block
	_Uint8t		u8Reserved1[4];			
	_Uint8t 	u8Reserved2[4];
	_Uint32t	u32TotalWrittenData;	//Total Amount of write by host (Unit : 100MB)
	_Uint32t	u32TotalInitSuccess;	//The count of F-device init success
	_Uint32t	u32FWUpdateCnt;			//The count of F/W Update Success
	_Uint32t	u32Reserved1;
	_Uint32t	u32Reserved2;	
};

struct samsung_automotive_health{
	_Uint8t		u8bLength;				//	Size of this descriptor
	_Uint8t 	u8bDescriptorIDN;		//Device Health Descriptor Type Identifier
	_Uint8t		u8Reserved[2];		
	_Uint32t	u32dMlcMaxEraseCycle;	//Maximum erase count in MLC Blocks
	_Uint32t	u32dMlcAvgEraseCycle;	//Average erase count in MLC Blocks. 
										  //This value indicates to 2 places of decimals. (ex. 77607 -> 776.07)
	_Uint32t	u32dMlcMinEraseCycle;	//Minimum erase count in MLC Blocks
	_Uint32t	u32dSlcMaxEraseCycle;	//Maximum erase count in SLC Blocks
	_Uint32t	u32dSlcAvgEraseCycle;	//Average erase count in SLC Blocks. 
										  //This value indicates to 2 places of decimals. (ex. 77607h -> 776.07)
	_Uint32t	u32dSlcMinEraseCycle;	//Minimum erase count in SLC Blocks
	_Uint32t	u32dDeviceLifeTime;		//Device lifetime estimation is counted by 1%
	_Uint32t	u32dRemainReservedBlock;//This field provides the count of remaining reserved block in device
	_Uint32t	u32dReadReclaimCount;	//This field provides the count of read reclaim performed by the device
	_Uint32t	u32dHostWrittenDataSize;//This field provides total data size required by host. 
										  //The size expressed in unit of 100MB
	_Uint32t	u32dDeviceFFUStatus;	//Device FFU Status
};

/*}}}*/

/* Common Vendor Informations */

/* SAMSUNG specific Device Information's */
struct samsung_Health_info {
	/* Device lifetime estimation is counted by 1%
	 * Unit : %
	 * Ex: u32dDeviceLifeTime = 27, 27% of device life time has been used
	 */
	_Uint32t	u32dDeviceLifeTime;

	/* If "Remain Reserved/Spare BlockCount" more than 1, the value is 1.
	 * If "Remain Reserved/Spare BlockCount" equal to 0, the value is 0."
	 * Unit : -
	 */
	_Uint32t	u32RunTimeBBLimitOver;

	/* The number of remained reserved/spare blocks
	 * Unit : 1 Block
	 */
	_Uint32t	u32RemainRservedBlk;

	/* UFS Field Firmware Update Status 
	 * 00h: No information
	 * 01h: Successful microcode update
	 * 02h: Microcode corruption error
	 * 03h: Internal error
	 * 04h: Microcode version mismatch
	 * 05h-FEh: Reserved
	 * FFh: General Error
	 */
	_Uint32t	u32dDeviceFFUStatus;

	/* The count of F/W Update Success
	 * Unit : -
	 */
	_Uint32t	u32FWUpdateCnt;
};

/* MICRON specific Device Information's */
struct micron_Health_info {
	/* Exhausted life for normal memory type is applicable to TLC, including system blocks
	 * of pointers table and TLC LUNs; percentage increment with granularity of 1%.
	 * Unit - %
	 */
	_Uint8t 	u8ExhaustedLife4Normal;

	/* Exhausted life for EM1 memory type is applicable to the SLC memory type; percentage
	 * increment with granularity of 1%.
	 * Unit : %
	 */
	_Uint8t 	u8ExhaustLifeEM1;

	/* The sudden power off recovery (SPOR) count increments in case of power-down without
	 * PON. SPOR write fail count includes only power loss in NAND programming.
	 * Unit : -
   	 */
	_Uint32t	u32SPORwriteFailCnt; 

	/* The sudden power off recovery (SPOR) count increments in case of power-down without PON.
	 * Unit : -
   	 */
	_Uint32t	u32SPORCnt;

	/* This count increments with the activation of the internal read recovery algorithm.
	 * Unit : -
	 */
	_Uint32t	u32ReadRetryCnt;

	/* This count contains four bytes, indicating the maximum/minimum temperature from
	 * first-time power on, and the maximum/minimum temperature from current power cycle,
	 * respectively. The temperature (degC) is calculated as the byte content (decimal) minus 80.
	 *
	 * Example: Four temperature data are indicated by byte 0x5C, 0x5D, 0x5E, 0x5F, which
	 * are: 
	 * 0x80 -> 128 - 80 = 48 degC (max temp, from the first time power on); 
	 * 0x76 -> 118 - 80 = 38 degC (min temp, from the first time power on); 
	 * 0x7a -> 122 - 80 = 42 degC (max temp, from the most recent power on); 
	 * 0x7a -> 122 - 80 = 42 degC (min temp, from the most recent power on)
	 */
	_Uint32t	u32TemperatureInfo;

	/* These counters indicate the host cumulative written data (units of 100MB) in SLC Memory. 
	 * Written data is calculated as host cumulative written data x 100MB.
	 */
	_Uint32t	u32ReadDataSizeEM1In100MB; 

	/* These counters indicate the host cumulative read data (units of 100MB) in SLC Memory. 
	 * read data is calculated as host cumulative read data x 100MB.
	 */
	_Uint32t	u32WrittenDataSizeEM1In100MB;

	/* The count of read Reclaim performed in SLC Memory.
	 * Read Reclaim : 	When a read shows the number of flip bits are greater than 
	 *					the ECC threshold for the NAND memory,A REFRESH operation
	 *					executes to restore data retention
	 * Unit : -
	 */
	_Uint32t	u32ReadReclaimCntEM1;

	/* counters indicate the number of successful initializations; the increment is triggered
	 * by power down with power-off notification (PON).
	 * Increment is visible after the next successful power on.
	 * Unit : -
	 */
	_Uint32t	u32InitCntWithPON;

	/* Two counters indicate the number of successful initializations; the increment is triggered
	 * by power down without PON in the other case. 
	 * Increment is visible after the next successful power on.
	 * Unit : -
	 */
	_Uint32t	u32InitCntWithoutPON;
	
};

/* TOSHIBA specific Device Information's */
struct toshiba_Health_info {
	/* Total Available User Blocks 
	 * Unit : 512 Bytes 
	 * Ex: u32ManagedBlocks = 0x7738000, Total User Area = 0x7738000 * 512 Bytes = 64005079040 (i.e 59.6GB )
	 */
	_Uint32t	u32ManagedBlocks;

	/* Cumulative Block Erase Count in SLC Memory
	 * Unit : -
	 */
	_Uint64t	u64TotalEraseCntSLC;

	
	/* Cumulative Block Erase Count in Normal Memory
	 * Unit : -
	 */
	_Uint64t	u64TotalEraseCntMLC;

	/* Total Number of communication errors. M-PHY Communication 
	 * error which UniPro layer recognizes
	 * Unit : -
	 */
	_Uint32t	u32CommunicationErrors;

	/* Percentage of ECC error, Error rate of all read command
	 * Unit : %
	 */
	_Uint32t	u32ECCErrRate;

	/* Reports the temperature of thermal sensor. This value is updated at data read/write operation
	 *  The temperature (degC) is calculated as the byte content (decimal) minus 80.
	 * Unit : degC
	 */
	_Uint32t	u32CurrentTemperature;

	/* Report the count if temperature is over +105 deg.C
	 * Unit : -
	 */
	_Uint32t	u32HighTempDetectionCnt;

	/* Unique ID means unique serial ID for each devices. Toshiba Memory might use the value for lot trace.
	 * Unit : -
	 */
	_Uint8t 	u8UniqueID[508];
};

struct ufs_health {
	_Uint8t 	u8ByteStreamVersionNo;
	
	/* Structure Pading */
	_Uint8t    u8Reserved[3];
	
	/* Product Details */
	/* vendor Name */
	_Uint8t 	u8VendorName[INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_LEN+4];

	/* vendor Product ID */
	_Uint8t 	u8productID[INQUIRY_CMD_RESP_UFS_PRODUCT_IDENTIFICATION_LEN+4];

	/* Device Revision Level */
	_Uint8t 	u8RevLevel[INQUIRY_CMD_RESP_UFS_PRODUCT_REV_LEVEL_LEN+4];

	/* OEM Configured ID */
	_Uint8t 	u8OemID[INQUIRY_CMD_RESP_UFS_OEM_ID_LEN+2];

	/* Device Serial Number*/
	_Uint8t 	u8SerialNo[INQUIRY_CMD_RESP_UFS_SERIAL_NO_LEN+2];

	/* Pre End of Life Information : This field provides indication about 
	 * 								 device life time reflected by average 
	 *								 reserved/spare blocks.
	 *
	 * 00h: Not defined 
	 * 01h:Normal 
	 * 02h:Warning. Consumed 80% of reserved blocks. 
	 * 03h: Critical. Consumed 90% of reserved blocks. 
	 * Others: Reserved
	 *
 	 * Unit : %
	 */
	 _Uint8t	u8bPreEOLInfo;

	/* This field provides an indication of the device life time based on 
	 * the amount of performed program/erase cycles. The calculation method 
	 * is vendor specific and referred as method A.
	 *
	 * 00h: Information not available
	 * 01h: 0% - 10% device life time used
	 * 02h: 10% - 20% device life time used
	 * 03h: 20% - 30% device life time used
	 * 04h: 30% - 40% device life time used
	 * 05h: 40% - 50% device life time used
	 * 06h: 50% - 60% device life time used
	 * 07h: 60% - 70% device life time used
	 * 08h: 70% - 80% device life time used
	 * 09h: 80% - 90% device life time used
	 * 0Ah: 90% - 100% device life time used
	 * 0Bh: Exceeded its maximum estimated device life time
	 * Others: Reserved
	 *
 	 * Unit : %
	 */	
	_Uint8t    u8bDeviceLifeTimeEstA;

	/* This field provides an indication of the device life time based on 
	 * the amount of performed program/erase cycles. The calculation method 
	 * is vendor specific and referred as method B.
	 *
	 * 00h: Information not available
	 * 01h: 0% - 10% device life time used
	 * 02h: 10% - 20% device life time used
	 * 03h: 20% - 30% device life time used
	 * 04h: 30% - 40% device life time used
	 * 05h: 40% - 50% device life time used
	 * 06h: 50% - 60% device life time used
	 * 07h: 60% - 70% device life time used
	 * 08h: 70% - 80% device life time used
	 * 09h: 80% - 90% device life time used
	 * 0Ah: 90% - 100% device life time used
	 * 0Bh: Exceeded its maximum estimated device life time
	 * Others: Reserved
	 *
 	 * Unit : %
	 */
	_Uint8t    u8bDeviceLifeTimeEstB;

	/* Structure Pading */
	_Uint8t    u8Reserved1;

	/*
	 * Total Refresh CountIndicate how many times the device complete refresh for 
	 * the entire device. Incremented by 1 when dRefreshProgress reach 100000 (100.000%).
	 */
	_Uint32t    u32dRefreshTotalCount;

	/*
	 * Refresh ProgressIndicate the refresh progress in %.
	 * dRefreshProgress will indicate 0.000% ~ 100.000% in decimal.
	 * dRefreshProgress = 100000 (dec) when it complete 100.000%.
	 * dRefreshProgress = 1000 (dec) when it complete 1.000%.
	 * When this value reach 100000 (100.000%) 
	 * 	1. Device stops refreshing even if it did not complete the number of  units specified by bRefreshUnit
	 *	2. dRefreshProgress shall be reset to 0
	 *  3. dRefreshTotalCount shall be incremented by 1 When bRefreshMethod = 02h (Manual-Selective), 
	 *	   even though some of physical blocks are not refreshed by device choice, 
	 *	   dRefreshProgress should be incremented just as much as bRefreshUnit.
	 */
	_Uint32t    u32dRefreshProgress;

	/* Maximum/Minimum/Average Erase count for Normal Memory(TLC/MLC) Blocks 
	 * Unit : Integer
	 *
	 * Average erase count in Normal Memory Blocks. 
	 * This value indicates to 2 places of decimals. (ex. 77607 = 776.07)
	 */
	_Uint32t	u32NormalMemMaxEraseCycle;	
	_Uint32t	u32NormalMemAvgEraseCycle;
	_Uint32t	u32NormalMemMinEraseCycle;	

	/* Maximum/Minimum/Average Erase count for SLC Blocks 
	 * Unit : Integer
	 *
	 * Average erase count in Normal Memory Blocks. 
	 * This value indicates to 2 places of decimals. (ex. 77607 = 776.07)
	 */
	_Uint32t	u32MaxEraseCountSLC;	
	_Uint32t	u32AvgEraseCountSLC;
	_Uint32t	u32MinEraseCountSLC;	

	/* These counters indicate the total number of bad blocks identified 
	 * after out from the Factory 	 
 	 * Unit : Integer
	 * Ex: u32FactoryBBCnt = 2 means, number of initial Bad Block is 2 blocks
	 */	
	_Uint32t	u32FactoryBBCnt;	//Not Available in Toshiba

	/* Number of run time bad block count in run time : 
	 * Unit : Integer
	 */
	_Uint32t	u32RunTimeBBCnt;	

	/* This field provides total data size Written by host. 
	 * The size expressed in unit of 100MB
	 * Example : u64TotalWriteAmount = 0x153
	 * Actual Data Written by the Host is = 0x153 * 100 * 1024 * 1024 = 35546726400 Bytes(i.e. 33.10GB)
	 */
	_Uint64t	u64TotalWriteAmount;

	/* This field provides total data size Read by host. 
	 * The size expressed in unit of 100MB
	 * Example : u64TotalReadAmount = 0x153
	 * Actual Data Read by the Host is = 0x153 * 100 * 1024 * 1024 = 35546726400 Bytes(i.e. 33.10GB)
	 */
	_Uint64t	u64TotalReadAmount; //Not Available in Samsung

	/* Remaining reserved/spare blocks in device
	 * Unit : 1 block
	 */
	_Uint32t	u32dRemainReservedBlock;	

	/* This counters indicate the number of successful device initialization
	 * Unit : -
	 * Ex: u32PowerOnCnt = 2 means, Device Successfully initialized 2 times 
	 */
	_Uint32t	u32PowerOnCnt;	// For Micron add Power On count with and without PON

	/* This count provides information about uncorrectable UECC events
	 * Unit : -
	 * Ex: u32UECCCnt = 2 means, Total Uncorrectable error count is 2
	 */	
	_Uint32t	u32UECCCnt; 

	/* The count of read Reclaim performed.
	 * Read Reclaim : 	When a read shows the number of flip bits are greater than 
	 *					the ECC threshold for the NAND memory,A REFRESH operation
	 *					executes to restore data retention
	 * Unit : -
	 */
	_Uint32t	u32ReadReclaimCount;	//Not Available in Toshiba

	/* Power-Off-Times in  any other state then UFS-PowerDown (i.e. Sudden Power Loss VCC Drop)"
	 * Unit : -
	 * Ex: u32PowerDropCnt = 2 means, UFS power Dropped for  2times
	 */
	_Uint32t	u32PowerDropCnt;

	/*
	 * bRefreshStatus:
	 *      00h: Idle (REFRESH operation disabled)
	 *		01h: REFRESH operation in progress
	 *		02h: REFRESH operation stopped prematurely
	 *		03h: REFRESH operation completed successfully
	 *		04h: REFRESH operation failed due to logical unit queue not empty
	 *		05h: REFRESH operation general failure
	 *		Others: Reserved
	 *
	 *	When the bRefreshStatus is equal to the values 02h, 03h, 04h, or 05h, 
	 *	the bRefresh- Status is automatically cleared to 00h (idle) the first time that it is read.
	 */
	_Uint8t	u8dRefershStatus;
	
	/* Structure Pading */
	_Uint8t    u8Reserved2[3];

	/* In the unlikely event of a firmware crash, this unique code can identify what error occurred
	 *	(all zero signifies no errors).
	 * Unit : -
	 */
	_Uint32t	u32MeteDataCorruption;	//Not Available in Toshiba

	/* Structure Pading */
	_Uint8t    u8Reserved4[16];

	/*** unique information for each suppliers ***/	
/*{{{ SAMSUNG Individual Data*/
	/* Device lifetime estimation is counted by 1%
	 * Unit : %
	 * Ex: u32dDeviceLifeTime = 27, 27% of device life time has been used
	 */
	_Uint32t	u32dDeviceLifeTime;

	/* If "Remain Reserved/Spare BlockCount" more than 1, the value is 1.
	 * If "Remain Reserved/Spare BlockCount" equal to 0, the value is 0."
	 * Unit : -
	 */
	_Uint32t	u32RunTimeBBLimitOver;

	/* The number of remained reserved/spare blocks
	 * Unit : 1 Block
	 */
	_Uint32t	u32RemainRservedBlk;

	/* UFS Field Firmware Update Status 
	 * 00h: No information
	 * 01h: Successful microcode update
	 * 02h: Microcode corruption error
	 * 03h: Internal error
	 * 04h: Microcode version mismatch
	 * 05h-FEh: Reserved
	 * FFh: General Error
	 */
	_Uint32t	u32dDeviceFFUStatus;

	/* The count of F/W Update Success
	 * Unit : -
	 */
	_Uint32t	u32FWUpdateCnt;
/*}}}*/

/*{{{ MICRON  Individual Data */
	/* Exhausted life for normal memory type is applicable to TLC, including system blocks
	 * of pointers table and TLC LUNs; percentage increment with granularity of 1%.
	 * Unit - %
	 */
	_Uint8t 	u8ExhaustedLife4Normal;

	/* Exhausted life for EM1 memory type is applicable to the SLC memory type; percentage
	 * increment with granularity of 1%.
	 * Unit : %
	 */
	_Uint8t 	u8ExhaustLifeEM1;

	/* Structure Pading */
	_Uint8t    u8Reserved3[2];

	/* The sudden power off recovery (SPOR) count increments in case of power-down without
	 * PON. SPOR write fail count includes only power loss in NAND programming.
	 * Unit : -
	 */
	_Uint32t	u32SPORwriteFailCnt; 

	/* The sudden power off recovery (SPOR) count increments in case of power-down without PON.
	 * Unit : -
	 */
	_Uint32t	u32SPORCnt;

	/* This count increments with the activation of the internal read recovery algorithm.
	 * Unit : -
	 */
	_Uint32t	u32ReadRetryCnt;

	/* This count contains four bytes, indicating the maximum/minimum temperature from
	 * first-time power on, and the maximum/minimum temperature from current power cycle,
	 * respectively. The temperature (degC) is calculated as the byte content (decimal) minus 80.
	 *
	 * Example: Four temperature data are indicated by byte 0x5C, 0x5D, 0x5E, 0x5F, which are: 
	 * 0x80 -> 128 - 80 = 48 degC (max temp, from the first time power on); 
	 * 0x76 -> 118 - 80 = 38 degC (min temp, from the first time power on); 
	 * 0x7a -> 122 - 80 = 42 degC (max temp, from the most recent power on); 
	 * 0x7a -> 122 - 80 = 42 degC (min temp, from the most recent power on)
	 */
	_Uint32t	u32TemperatureInfo;

	/* These counters indicate the host cumulative written data (units of 100MB) in SLC Memory. 
	 * Written data is calculated as host cumulative written data x 100MB.
	 */
	_Uint32t	u32ReadDataSizeEM1In100MB; 

	/* These counters indicate the host cumulative read data (units of 100MB) in SLC Memory. 
	 * read data is calculated as host cumulative read data x 100MB.
	 */
	_Uint32t	u32WrittenDataSizeEM1In100MB;

	/* The count of read Reclaim performed in SLC Memory.
	 * Read Reclaim :	When a read shows the number of flip bits are greater than 
	 *					the ECC threshold for the NAND memory,A REFRESH operation
	 *					executes to restore data retention
	 * Unit : -
	 */
	_Uint32t	u32ReadReclaimCntEM1;

	/* counters indicate the number of successful initializations; the increment is triggered
	 * by power down with power-off notification (PON).
	 * Increment is visible after the next successful power on.
	 * Unit : -
	 */
	_Uint32t	u32InitCntWithPON;

	/* Two counters indicate the number of successful initializations; the increment is triggered
	 * by power down without PON in the other case. 
	 * Increment is visible after the next successful power on.
	 * Unit : -
	 */
	_Uint32t	u32InitCntWithoutPON;

/*}}}*/

/*{{{ TOSHIBA Individual Data */
	/* Total Available User Blocks 
	 * Unit : 512 Bytes 
	 * Ex: u32ManagedBlocks = 0x7738000, Total User Area = 0x7738000 * 512 Bytes = 64005079040 (i.e 59.6GB )
	 */
	_Uint32t	u32ManagedBlocks;

	/* Total Number of communication errors. M-PHY Communication 
	 * error which UniPro layer recognizes
	 * Unit : -
	 */
	_Uint32t	u32CommunicationErrors;

	/* Cumulative Block Erase Count in SLC Memory
	 * Unit : -
	 */
	_Uint64t	u64TotalEraseCntSLC;


	/* Cumulative Block Erase Count in Normal Memory
	 * Unit : -
	 */
	_Uint64t	u64TotalEraseCntMLC;

	/* Percentage of ECC error, Error rate of all read command
	 * Unit : %
	 */
	_Uint32t	u32ECCErrRate;

	/* Reports the temperature of thermal sensor. This value is updated at data read/write operation
	 * The temperature (degC) is calculated as the byte content (decimal) minus 80.
	 * Unit : degC
	 */
	_Uint32t	u32CurrentTemperature;

	/* Report the count if temperature is over +105 deg.C
	 * Unit : -
	 */
	_Uint32t	u32HighTempDetectionCnt;

	/* Unique ID means unique serial ID for each devices. Toshiba Memory might use the value for lot trace.
	 * Unit : -
	 */
	_Uint8t 	u8UniqueID[508];

/*}}}*/

};

// Refer to UFS JEDEC Standard No. 220C for QUERY REQUEST UPIU packets.
typedef struct _ufs_query {
#define UFS_QUERY_OPCODE_READ_DESC		0x1
#define UFS_QUERY_OPCODE_WRITE_DESC		0x2
#define UFS_QUERY_OPCODE_READ_ATTR		0x3
#define UFS_QUERY_OPCODE_WRITE_ATTR		0x4
#define UFS_QUERY_OPCODE_READ_FLAG		0x5
#define UFS_QUERY_OPCODE_SET_FLAG		0x6
#define UFS_QUERY_OPCODE_CLEAR_FLAG		0x7
#define UFS_QUERY_OPCODE_TOGGLE_FLAG	0x8
	_Uint8t		opcode;
	_Uint8t		idn;
	_Uint8t		index;
	_Uint8t		selector;
	_Uint8t		retries;

#define UFS_QUERY_RSP_SUCCESS				0x00
#define UFS_QUERY_RSP_NOT_READABLE			0xF6
#define UFS_QUERY_RSP_NOT_WRITEABLE			0xF7
#define UFS_QUERY_RSP_ALREADY_WRITTEN		0xF8
#define UFS_QUERY_RSP_INVAL_LENGTH			0xF9
#define UFS_QUERY_RSP_INVAL_VALUE			0xFA
#define UFS_QUERY_RSP_INVAL_SELECTOR		0xFB
#define UFS_QUERY_RSP_INVAL_INDEX			0xFC
#define UFS_QUERY_RSP_INVAL_IDN				0xFD
#define UFS_QUERY_RSP_INVAL_OPCODE			0xFE
#define UFS_QUERY_RSP_GENERAL_FAILURE		0xFF
	_Uint8t		rsp;
	_Uint16t	desc_len;	// descriptor length to read/write, read/written returned
	_Uint64t	timeout;
	_Uint32t	data;		// returned attribute or flag data
	_Uint32t	rsvd[7];
/*	_Uint8t		desc[]; */	// variable length descrptor, Note:  data in BIG ENDIAN format
} UFS_QUERY;

/* UTP QUERY Transaction Specific Fields OpCode */
enum query_opcode {
	UPIU_QUERY_OPCODE_NOP		= 0x0,
	UPIU_QUERY_OPCODE_READ_DESC	= 0x1,
	UPIU_QUERY_OPCODE_WRITE_DESC	= 0x2,
	UPIU_QUERY_OPCODE_READ_ATTR	= 0x3,
	UPIU_QUERY_OPCODE_WRITE_ATTR	= 0x4,
	UPIU_QUERY_OPCODE_READ_FLAG	= 0x5,
	UPIU_QUERY_OPCODE_SET_FLAG	= 0x6,
	UPIU_QUERY_OPCODE_CLEAR_FLAG	= 0x7,
	UPIU_QUERY_OPCODE_TOGGLE_FLAG	= 0x8,
	UPIU_QUERY_OPCODE_MAX,
};



/* Inline Functions */
static inline void put_unaligned_be24(_Uint32t val, void *p)
{
	((_Uint8t *)p)[0] = (val >> 16) & 0xff;
	((_Uint8t *)p)[1] = (val >> 8) & 0xff;
	((_Uint8t *)p)[2] = val & 0xff;
}

static inline void put_unaligned_be32(_Uint32t val, void *p)
{
	((_Uint8t *)p)[0] = (val >> 24) & 0xff;
	((_Uint8t *)p)[1] = (val >> 16) & 0xff;
	((_Uint8t *)p)[2] = (val >> 8) & 0xff;
	((_Uint8t *)p)[3] = val & 0xff;
}

/* Export Function Prototype */
int s32ReadUfsInfo (ufsRegisterType enDevOpt, uint8_t *pu8Buffer, int32_t s32Length);
int read_ufsVendorName(_Uint8t *name);
int read_micron_health_data (struct micron_health_offset *pstMicronData);
int read_samsung_AutomotiveHealthDescriptor (struct samsung_automotive_health	*pstSamsungAutoHealthDesc);
int read_samsung_OSVReport (struct sumsung_OSV_report	*pstOSVReport);
int read_samsung_NANDInfo (struct samsung_nand_info *pstNANDInfo);
int read_toshiba_health_data (struct toshiba_vendor_info *pstToshibaVendorInfo);
int get_ufs_health_monitor_data (unsigned char *pUfsHealthInfo, int s32BufferLength, int *s32DevicesNo, int s32IsBufferByteOrderBigEndien);

#ifdef __cplusplus
}
#endif /*__cplusplus*/
//#define DEBUG
#endif
