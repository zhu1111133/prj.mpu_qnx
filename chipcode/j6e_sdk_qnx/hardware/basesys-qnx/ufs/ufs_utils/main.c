#include <ufs_health_param.h>

struct desc_field_offset {
	char *name;
	char *desc;
	int32_t offset;
	enum field_width width_in_bytes;
	void (*info)(void*,void*,void*,void*);
};

static struct desc_field_offset device_desc_field_name[] = {
	{"bLength", "Size of this descriptor" 	,0x00, BYTE,NULL},
	{"bDescriptorType", "Device Descriptor Type Identifier",0x01, BYTE,NULL},
	{"bDevice", "Device type",0x02, BYTE,NULL},
	{"bDeviceClass","UFS Device Class",	0x03, BYTE,NULL},
	{"bDeviceSubClass", "UFS Mass Storage Subclass",0x04, BYTE,NULL},
	{"bProtocol",	"Protocol supported by UFS Device",0x05, BYTE,NULL},
	{"bNumberLU",	"Number of Logical Units",0x06, BYTE,NULL},
	{"bNumberWLU",	"Number of Well known Logical Units",0x07, BYTE,NULL},
	{"bBootEnable", "Boot Enable",0x08, BYTE,NULL},
	{"bDescrAccessEn",	"Descriptor Access Enable",0x09, BYTE,NULL},
	{"bInitPowerMode",	"Initial Power Mode",0x0A, BYTE,NULL},
	{"bHighPriorityLUN",  "High Priority LUN",0x0B, BYTE,NULL},
	{"bSecureRemovalType",	"Secure Removal Type",0x0C, BYTE,NULL},
	{"bSecurityLU", "Support for security LU",0x0D, BYTE,NULL},
	{"bBackgroundOpsTermLat","Background Operations Termination Latency",0x0E, BYTE,NULL},
	{"bInitActiveICCLevel", "Initial Active ICC Level",0x0F, BYTE,NULL},
	{"wSpecVersion",	"Specification version",0x10, WORD,NULL},
	{"wManufactureDate", "Manufacturing Date",0x12, WORD,NULL},
	{"iManufactureName", "Manufacturer Name",0x14, BYTE,NULL},
	{"iProductName",	"Product Name",0x15, BYTE,NULL},
	{"iSerialNumber",	"Serial Number",0x16, BYTE,NULL},
	{"iOemID",	"OEM ID",0x17, BYTE,NULL},
	{"wManufacturerID",	"Manufacturer ID",0x18, WORD,NULL},
	{"bUD0BaseOffset",	"Unit Descriptor 0 Base Offset",0x1A, BYTE,NULL},
	{"bUDConfigPLength", "Unit Descr. Config. Param. Length",0x1B, BYTE,NULL},
	{"bDeviceRTTCap",	"RTT Capability of device",0x1C, BYTE,NULL},
	{"wPeriodicRTCUpdate",	"Frequency and method of Real-Time Clock update",0x1D, WORD,NULL},
	{"bUFSFeaturesSupport", "UFS Features Support",0x1F, BYTE,NULL},
	{"bFFUTimeout", "Field Firmware Update Timeout",0x20, BYTE,NULL},
	{"bQueueDepth", "Queue Depth",0x21, BYTE,NULL},
	{"wDeviceVersion",	"Device Version",0x22, WORD,NULL},
	{"bNumSecureWPArea","Number of Secure Write Protect Areas",0x24, BYTE,NULL},
	{"dPSAMaxDataSize", "PSA Maximum Data Size",0x25, DWORD,NULL},
	{"bPSAStateTimeout","PSA State Timeout",0x29, BYTE,NULL},
	{"iProductRevisionLevel","Product Revision Level",0x2A, BYTE,NULL},
	{"Reserved","Reserved",0x2B, 5,NULL},
	{"Reserved","Unified Memory Extension standard",0x30, 16,NULL}
};


static struct desc_field_offset device_geo_desc_conf_field_name[] = {
	{"bLength", "Size of this descriptor",0x00, BYTE,NULL},
	{"bDescriptorType ","Geometry Descriptor Type Identifier",0x01, BYTE,NULL},
	{"bMediaTechnology","Media Technology",0x02, BYTE,NULL},
	{"Reserved","Reserved",0x03, BYTE,NULL},
	{"qTotalRawDeviceCapacity","Total Raw Device Capacity",0x04, DDWORD,NULL},
	{"bMaxNumberLU","Maximum number of Logical Unit supported by the UFS device",0x0C, BYTE,NULL},
	{"dSegmentSize","Segment Size",0x0D, DWORD,NULL},
	{"bAllocationUnitSize","Allocation Unit Size",0x11, BYTE,NULL},
	{"bMinAddrBlockSize","Minimum addressable block size",0x12, BYTE,NULL},
	{"bOptimalReadBlockSize","Optimal Read Block Size",0x13, BYTE,NULL},
	{"bOptimalWriteBlockSize","Optimal Write Block Size",0x14, BYTE,NULL},
	{"bMaxInBufferSize","Max. data-in buffer size", 0x15, BYTE,NULL},
	{"bMaxOutBufferSize","Max. data-out buffer size",	 0x16, BYTE,NULL},
	{"bRPMB_ReadWriteSize","Maximum number of RPMB frames",  0x17, BYTE,NULL},
	{"bDynamicCapacityResourcePolicy","Dynamic Capacity Resource Policy",0x18, BYTE,NULL},
	{"bDataOrdering","Support for out-of-order data transfer",0x19, BYTE,NULL},
	{"bMaxContexIDNumber","Max. available number of contexts",	 0x1A, BYTE,NULL},
	{"bSysDataTagUnitSize", "System data tag unit size",0x1B, BYTE,NULL},
	{"bSysDataTagResSize",  "System Data Tag Resource Size",0x1C, BYTE,NULL},
	{"bSupportedSecRTypes", "Supported Secure Removal Types",0x1D, BYTE,NULL},
	{"wSupportedMemoryTypes","Supported Memory Types",0x1E, WORD,NULL},
	{"dSystemCodeMaxNAllocU","Max Number of Allocation Units for the System Code memory type",0x20, DWORD,NULL},
	{"wSystemCodeCapAdjFac","Capacity Adjustment Factor for the System Code memory type", 0x24, WORD,NULL},
	{"dNonPersistMaxNAllocU","Max Number of Allocation Units for the Non-Persistent memory type",0x26, DWORD,NULL},
	{"wNonPersistCapAdjFac","Capacity Adjustment Factor for the Non-Persistent memory type",0x2A, WORD,NULL},
	{"dEnhanced1MaxNAllocU","Max Number of Allocation Units for the Enhanced memory type 1", 0x2C, DWORD,NULL},
	{"wEnhanced1CapAdjFac", "Capacity Adjustment Factor for the Enhanced memory type 1", 0x30, WORD,NULL},
	{"dEnhanced2MaxNAllocU","Max Number of Allocation Units for the Enhanced memory type 2", 0x32, DWORD,NULL},
	{"wEnhanced2CapAdjFac", "Capacity Adjustment Factor for the Enhanced memory type 2", 0x36, WORD,NULL},
	{"dEnhanced3MaxNAllocU","Max Number of Allocation Units for the Enhanced memory type 3", 0x38, DWORD,NULL},
	{"wEnhanced3CapAdjFac", "Capacity Adjustment Factor for the Enhanced memory type 3", 0x3C, WORD,NULL},
	{"dEnhanced4MaxNAllocU","Max Number of Allocation Units for the Enhanced memory type 4", 0x3E, DWORD,NULL},
	{"wEnhanced4CapAdjFac", "Capacity Adjustment Factor for the Enhanced memory type 4", 0X42, WORD,NULL},
	{"dOptimalLogicalBlockSize","Optimal Logical Block Size", 0X44, DWORD,NULL}
};

static struct desc_field_offset device_health_desc_conf_field_name[] = {
	{"bLength",		"Size of this descriptor",0x00, BYTE,NULL},
	{"bDescriptorType","Device Health Descriptor Type Identifier",	0x01, BYTE,NULL},
	{"bPreEOLInfo",		"Pre End of Life Information",0x02, BYTE,NULL},
	{"bDeviceLifeTimeEstA","Device life time A",	0x03, BYTE,NULL},
	{"bDeviceLifeTimeEstB",	"Device life time B",0x04, BYTE,NULL},
/*JEDEC 3.0*/
/*	
	{"VendorPropInfo",	0x05, 32},
	{"dRefreshTotalCount",	0x25, DWORD},
	{"dRefreshProgress",	0x29, DWORD},*/
};

struct desc_field_offset device_interconnect_desc_conf_field_name[] = {
	{"bLength","",0x00, BYTE,NULL},
	{"bDescriptorType",	"",0x01, BYTE,NULL},
	{"bcdUniproVersion","MIPI UniPro version number",	0x02, WORD,NULL},
	{"bcdMphyVersion ","MIPI M-PHY version numbe",	0x04, WORD,NULL},
};

static void print_descriptors(const char *desc_str, uint8_t *desc_buf,
								struct desc_field_offset *desc_array, int32_t arr_size)
{

	struct desc_field_offset 	*tmp;
	int32_t						i,count;
	uint8_t						str_buf[STR_BUF_LEN];

	for (i = 0; i < arr_size; ++i) {
		tmp = &desc_array[i];
		printf("%d ",tmp->width_in_bytes);
		if (tmp->width_in_bytes == BYTE) {
			printf("%s [Byte offset 0x%x]: %s{%s} = 0x%x\n", desc_str,
				tmp->offset, tmp->name,tmp->desc, desc_buf[tmp->offset]);
		} else if (tmp->width_in_bytes == WORD) {
			printf("%s [Byte offset 0x%x]: %s{%s} = 0x%x\n", desc_str,
				tmp->offset, tmp->name,tmp->desc,
				be16toh(*(uint16_t *)&desc_buf[tmp->offset]));
		} else if (tmp->width_in_bytes == DWORD) {
			printf("%s [Byte offset 0x%x]: %s{%s} = 0x%x\n", desc_str,
				tmp->offset, tmp->name,tmp->desc,
				be32toh(*(uint32_t *)&desc_buf[tmp->offset]));
		} else if (tmp->width_in_bytes == DDWORD) {
			printf("%s [Byte offset 0x%x]: %s{%s} = 0x%lx\n",
				desc_str, tmp->offset, tmp->name,tmp->desc,
				be64toh(*(uint64_t *)&desc_buf[tmp->offset]));
		} else if ((tmp->width_in_bytes > DDWORD) &&
				tmp->width_in_bytes < STR_BUF_LEN) {
			memset(str_buf, 0, STR_BUF_LEN);
			memcpy(str_buf, &desc_buf[tmp->offset],
				tmp->width_in_bytes);
			printf("%s [Byte offset 0x%x]: %s{%s} = %s\n", desc_str,
				tmp->offset, tmp->name,tmp->desc, str_buf);
		} else {
			printf("%s [Byte offset 0x%x Len:%d]: %s{%s}",
				desc_str, tmp->offset, tmp->width_in_bytes,tmp->name,tmp->desc);
			for(count=0;count<tmp->width_in_bytes;count++)
				printf("0x%x ",desc_buf[tmp->offset+count]);
			printf("\n");
				
		}
	}
}

#ifdef STO_TESTING
/*
 * Function : s32ReadDesc (int32_t fd)
 * Description : This is test function to read all UFS registers
 * Parameters :
 *		fd 			- 	Any of UFS LUN , opened file handle
 * Return :
 *		Success - 0
 *		Failure - -1
*/
static int32_t s32ReadDesc (int32_t fd)
{	
	int32_t					status;
	
	uint32_t			u32BufAttr [QUERY_ATTR_IDN_MAX] = {0},
						u32BufFlag [QUERY_FLAG_IDN_MAX];
	uint8_t				dev_desc[QUERY_DESC_MAX_SIZE] = {0},
						geo_desc[QUERY_DESC_MAX_SIZE] = {0},
						health_desc[QUERY_DESC_MAX_SIZE] = {0};
	uint8_t				u8AttrIdn = QUERY_ATTR_IDN_BOOT_LU_EN,
						u8FlagIdn = QUERY_FLAG_IDN_FDEVICEINIT;

	if (( status = ufs_read_desc( fd, QUERY_DESC_IDN_DEVICE, 0, 0, dev_desc, QUERY_DESC_MAX_SIZE ) ) == EOK ) {
		printf ("Device Desc Success\n");
	}
	else {
		printf ("%s:  Error reading Health descriptor - status %d\n", __FUNCTION__, status);
	}

	if (( status = ufs_read_desc( fd, QUERY_DESC_IDN_GEOMETRY, 0, 0, geo_desc, QUERY_DESC_MAX_SIZE ) ) == EOK ) {
		printf ("Geometry Desc Success\n");
	}
	else {
		printf ("%s:  Error reading Health descriptor - status %d\n", __FUNCTION__, status);
	}

	if (( status = ufs_read_desc( fd, QUERY_DESC_IDN_HEALTH, 0, 0, health_desc, QUERY_DESC_MAX_SIZE ) ) == EOK ) {
		printf ("Health Desc Success\n");
	}
	else {
		printf ("%s:  Error reading Health descriptor - status %d\n", __FUNCTION__, status);
	}

	
	print_descriptors("Device Descriptor", dev_desc,
			device_desc_field_name,
			ARRAY_SIZE(device_desc_field_name));
	printf("\n\n");

	print_descriptors("Device Health Descriptor:", health_desc,
		device_health_desc_conf_field_name,
		ARRAY_SIZE(device_health_desc_conf_field_name));
	printf("\n\n");

	print_descriptors("Geometry Descriptor", geo_desc,
		device_geo_desc_conf_field_name,
		ARRAY_SIZE(device_geo_desc_conf_field_name));
	printf("\n\n");

	printf(".............  Reading Attributes ............. \n");
	while (u8AttrIdn < ARRAY_SIZE(ufs_attrs))
	{
		if (ufs_attrs[u8AttrIdn].acc_type == ACC_INVALID ||
			ufs_attrs[u8AttrIdn].acc_mode | WRITE_ONLY)
		{
			u8AttrIdn++;
			continue;
		}
		readAttributes(fd,u8AttrIdn,0,0,(uint8_t*)&u32BufAttr[u8AttrIdn],4);
		printf("[Attributes]%s : 0x%x\n",ufs_attrs[u8AttrIdn].name,u32BufAttr[u8AttrIdn]);
		u8AttrIdn++;
	}

	printf("Reading Flags \n");

	/*Read all the Flags*/
	while (u8FlagIdn < ARRAY_SIZE(ufs_flags)) 	
	{
		if (ufs_flags[u8FlagIdn].acc_type == ACC_INVALID ||
			ufs_flags[u8FlagIdn].acc_mode | WRITE_ONLY) 
		{
			u8FlagIdn++;
			continue;
		}
	
		readFlags(fd,u8FlagIdn,0,0,(uint8_t*)&u32BufFlag[u8FlagIdn],4);	
		
		printf("[Flags]%s : 0x%x\n",ufs_flags[u8FlagIdn].name,u32BufFlag[u8FlagIdn]);

		u8FlagIdn++;		
	}
	return status;
}


static static int32_t ufs_info (int32_t fd )
{
	uint8_t 	str_desc[QUERY_DESC_MAX_SIZE + 1] = {0},
				desc[QUERY_DESC_MAX_SIZE],
    			*mfg_name,
    			*prod_name ,
    			*serial_number;
	int32_t 	status;

	if( ( status = ufs_read_desc(fd , QUERY_DESC_IDN_DEVICE, 0, 0, desc, QUERY_DESC_MAX_SIZE ) ) != EOK ) {
		return( status );
	}

	status = ufs_read_desc_string( fd, desc[DEVICE_DESC_MANFACTURER_NAME], str_desc, sizeof( str_desc ) );
	mfg_name = status == EOK ? strdup( (char *)str_desc ) : strdup( "Unavailable" );

	status = ufs_read_desc_string( fd, desc[DEVICE_DESC_PRODUCT_NAME], str_desc, sizeof( str_desc ) );
	prod_name = status == EOK ? strdup( (char *)str_desc ) : strdup( "Unavailable" );

	status = ufs_read_desc_string( fd, desc[DEVICE_DESC_SERIAL_NUMBER], str_desc, sizeof( str_desc ) );
	serial_number = status == EOK ? strdup( (char *)str_desc ) : strdup( "Unavailable" );

	const uint16_t mfg_id	= ENDIAN_BE16( UNALIGNED_RET16( &desc[DEVICE_DESC_MANFACTURER_ID] ) );
	const int32_t mfg_date	= ENDIAN_BE16( UNALIGNED_RET16( &desc[DEVICE_DESC_MANFACTURER_DATE] ) );

        printf (" mfg_name=%s, prod=%s, serial_num=%s, mfg_id=0x%x, mfg_date=%u\n", 
                mfg_name, prod_name, serial_number, mfg_id, mfg_date);


        free ( mfg_name ) ;
        free ( prod_name ) ;
        free ( serial_number );

	return( status );
}

static int32_t ufs_health_info( int32_t fd )
{
	uint8_t				desc[QUERY_DESC_MAX_SIZE] = {0 };
	int32_t				status;
	static const char	*eol[5] = { "Not Defined", "Normal", "Warning", "Critical", "Reserved" };
	static const char	*est[12] = { "Not Available", "0% - 10%", "10% - 20%", "20% - 30%", "30% - 40%", "40% - 50%",
										"50% - 60%", "60% - 70%", "70% - 80%", "80% - 90%", "90% - 100%", "Exceeded" };

	if( ( status = ufs_read_desc( fd, QUERY_DESC_IDN_HEALTH, 0, 0, desc, QUERY_DESC_MAX_SIZE ) ) == EOK ) {
			printf( "     Health:  Pre EOL Info %s, Device Life Time Est A %s, Device Life Time Est B %s\n",
				eol[ min( desc[HEALTH_DESC_PRE_EOL_INFO], 4 ) ], est[ min( desc[HEALTH_DESC_DEVICE_LIFE_TIME_ESTA], 11 ) ],
				est[ min( desc[HEALTH_DESC_DEVICE_LIFE_TIME_ESTB], 11 ) ] );
	}
	else {
		printf( "%s:  Error reading Health descriptor - status %d\n", __FUNCTION__, status );
	}

	return( status );
}



vendor_name read_ufs_vendorHealthInfo(void *vBuf)
{
	_Uint8t		u8VendorName[INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_LEN+1]={0};
	char		*devName = "/dev/hd0";
	int32_t		fd;
	vendor_name ret;
	
	if( ( fd = open (devName, O_RDONLY ) ) == -1 ) 
	{ 
		printf ("Could not open:  %s, (%s)\n", devName, strerror( errno ));
		ret = VENDOR_INVALID;
	}
	else
	{
		read_ufsVendorName(u8VendorName);

		if (strlen(u8VendorName))
		{
			printf("Reading [%s] Health Data \n",u8VendorName);
			if (NULL != strstr(u8VendorName,MICRON_VENDOR_ID))
			{
				read_micron_health_data (fd, vBuf);
				ret = VENDOR_MICRON;
			}
			else if (NULL != strstr(u8VendorName,SAMSUNG_VENDOR_ID))
			{
				read_samsung_health_data (fd, vBuf);
				ret = VENDOR_SAMSUNG;
			}
			else if (NULL != strstr(u8VendorName,TOSHIBA_VENDOR_ID))
			{	
				read_toshiba_health_data (fd, vBuf);
				ret = VENDOR_TOSHIBA;
			}
			else
			{
				printf("ERR: Unknown Vendor:[%s]\n",u8VendorName);				
				ret = VENDOR_INVALID;
			}
		}
		else
		{
			printf("ERR:Vendor detail not available\n");
			ret = -1;
		}
	}

	return ret;
}


static int32_t read_samsung_health_data (int32_t	fd, void *vBuf)
{
	struct samsung_automotive_health	AutomotiveHealthDesc={0};
	struct sumsung_OSV_report			osv_report={0};
	struct samsung_nand_info			nand_info={0};
    _Uint8t 							u8NandInfoCmdBlk[SAMSUNG_NAND_INFO_CMD_LEN] ={0};
	_Uint8t								u8VendorModeEntryCmdBlk [SAMSUNG_VENDOR_MODE_CMD_LEN] =
																	{SAMSUNG_VENDOR_MODE_UPIU_OPCODE,
																	SAMSUNG_ENTRY_VENDOR_MODE_VENDOR_OPCODE},
										u8VendorModeExitCmdBlk [SAMSUNG_VENDOR_MODE_CMD_LEN] =
																	{SAMSUNG_VENDOR_MODE_UPIU_OPCODE,
																	SAMSUNG_EXIT_VENDOR_MODE_VENDOR_OPCODE},
										u8SetPassword [SAMSUNG_VENDOR_MODE_CMD_LEN] = 
															{SAMSUNG_VENDOR_MODE_UPIU_OPCODE,
															0x03,0xDE,0xAD,0xBE,0xEB};
	_Uint8t 							u8Buf [QUERY_DESC_MAX_SIZE] =	{0},
    	 								u8OSVReportCmdBlk[SAMSUNG_OSV_REPORT_CMD_LEN] ={0};
	/* Read Automotive health descriptor */
	if (ufs_read_desc( fd, QUERY_DESC_IDN_HEALTH, SAMSUNG_AUTOMOTIVE_HEALTH_DESC_INDEX, 0, u8Buf, QUERY_DESC_MAX_SIZE )!= EOK )
	{
		printf ("Error reading Automotive Health descriptor - status %d\n");
		return -1;
	}

	memcpy(&AutomotiveHealthDesc,&u8Buf,sizeof(struct samsung_automotive_health));
	
	printf("[Automotive Health Desc] bLength = 0x%x \n",(AutomotiveHealthDesc.u8bLength));
	printf("[Automotive Health Desc] bDescriptorIDN = 0x%x \n",(AutomotiveHealthDesc.u8bDescriptorIDN));
	printf("[Automotive Health Desc] dMlcMaxEraseCycle = 0x%x \n",be32toh(AutomotiveHealthDesc.u32dMlcMaxEraseCycle));
	printf("[Automotive Health Desc] dMlcAvgEraseCycle = %2.2f \n",be32toh(AutomotiveHealthDesc.u32dMlcAvgEraseCycle)/(double)100);
	printf("[Automotive Health Desc] dMlcMinEraseCycle = 0x%x \n",be32toh(AutomotiveHealthDesc.u32dMlcMinEraseCycle));
	printf("[Automotive Health Desc] dSlcMaxEraseCycle = 0x%x \n",be32toh(AutomotiveHealthDesc.u32dSlcMaxEraseCycle));
	printf("[Automotive Health Desc] dSlcAvgEraseCycle = %2.2f \n",be32toh(AutomotiveHealthDesc.u32dSlcAvgEraseCycle)/(double)100);
	printf("[Automotive Health Desc] dSlcMinEraseCycle = 0x%x \n",be32toh(AutomotiveHealthDesc.u32dSlcMinEraseCycle));
	printf("[Automotive Health Desc] dDeviceLifeTime = 0x%x \n",be32toh(AutomotiveHealthDesc.u32dDeviceLifeTime));
	printf("[Automotive Health Desc] dRemainReservedBlock = 0x%x \n",be32toh(AutomotiveHealthDesc.u32dRemainReservedBlock));
	printf("[Automotive Health Desc] dReadReclaimCount = 0x%x \n",be32toh(AutomotiveHealthDesc.u32dReadReclaimCount));
	printf("[Automotive Health Desc] dHostWrittenDataSize = 0x%x \n",be32toh(AutomotiveHealthDesc.u32dHostWrittenDataSize));
	printf("[Automotive Health Desc] dDeviceFFUStatus = 0x%x \n\n",be32toh(AutomotiveHealthDesc.u32dDeviceFFUStatus));


	u8OSVReportCmdBlk [0] = SAMSUNG_OSV_REPORT_CMD_UPIU_OPCODE;
	u8OSVReportCmdBlk [1] = SAMSUNG_OSV_REPORT_VENDOR_OPCODE;
	u8OSVReportCmdBlk [4] = SAMSUNG_OSV_REPORT_OPCODE;
	u8OSVReportCmdBlk [5] = SAMSUNG_OSV_REPORT_DESC_IDN;
	put_unaligned_be24(SAMSUNG_OSV_REPORT_ALLOC_LEN,u8OSVReportCmdBlk + SAMSUNG_OSV_REPORT_ALLOC_LEN_OFFSET);
	/*Read OSV Report*/
	if (0 != send_scsi_cmd_upiu (u8OSVReportCmdBlk,
								sizeof(u8OSVReportCmdBlk),
								fd,
								u8Buf,
								sizeof(u8Buf),
								10,0))
	{
		printf ("SAMSUNG OSV Report Read Fail\n");
		return -1;
	}
	else
	{	
		memcpy(&osv_report,&u8Buf,sizeof(struct sumsung_OSV_report));
		printf("[OSV Report] Length : 0x%x\n",be32toh(osv_report.u32Legth));
		printf("[OSV Report] Desc Type : 0x%x\n",osv_report.u8DescriptorType);
		printf("[OSV Report] UECC Error : 0x%x\n",be32toh(osv_report.u32UECCError));
		printf("[OSV Report] Meta Data Corruption : 0x%x\n",be32toh(osv_report.u32MeteDataCorruption));
		printf("[OSV Report] RunTime BB Limit Over : 0x%x\n",be32toh(osv_report.u32RuntimeBBLimitOver));
		printf("[OSV Report] Total Data Written(Unit 100MB): 0x%x\n",be32toh(osv_report.u32TotalWrittenData));
		printf("[OSV Report] NAND VCC Power Drop Count: 0x%x\n\n",be32toh(osv_report.u32PowerDropCnt));		
	}
	
	memset (u8Buf,0,sizeof(u8Buf));
	/* Set Password to access the SAMSUNG NAND Info */
	if (0 != send_scsi_cmd_upiu (u8SetPassword,
								sizeof(u8SetPassword),
								fd,
								NULL,
								0,
								10,1))

	{
		printf ("SAMSUNG Set Password Fail\n");
	}
	
	/* Enter into vendor mode to read the SAMSUNG NAND Info */
	put_unaligned_be32(SAMSUNG_AUTOMOTIVE_CUSTOMER_SIGNATURE, u8VendorModeEntryCmdBlk + SAMSUNG_VENDOR_MODE_ENTRY_CMD_SIGNATURE_OFFSET);
	put_unaligned_be32(0xDEADBEEB, u8VendorModeEntryCmdBlk + 6);//password
	if (0 != send_scsi_cmd_upiu (u8VendorModeEntryCmdBlk,
								sizeof(u8VendorModeEntryCmdBlk),
								fd,
								NULL,
								0,
								10,1))
	{
		printf ("Fail:SAMSUNG ENTERED Into Vendor Mode\n");	
		return -1;
		
	}
	
	printf("ENTERED Into Vendor Mode\n");	
	
	/* Read the SAMSUNG NAND Info */
	memset (u8Buf,0,sizeof(u8Buf));
	u8NandInfoCmdBlk [0] = SAMSUNG_NAND_INFO_UPIU_OPCODE;
	u8NandInfoCmdBlk [1] = SAMSUNG_NAND_INFO_VENDOR_OPCODE;
	u8NandInfoCmdBlk [4] = UPIU_QUERY_OPCODE_READ_DESC;
	u8NandInfoCmdBlk [5] = SAMSUNG_NAND_INFO_DESC_IDN;	
	put_unaligned_be24(SAMSUNG_NAND_INFO_ALLOC_LEN,u8NandInfoCmdBlk + SAMSUNG_NAND_INFO_ALLOC_LEN_OFFSET);
	if (0 != send_scsi_cmd_upiu (u8NandInfoCmdBlk,
								sizeof(u8NandInfoCmdBlk),
								fd,
								u8Buf,
								sizeof(u8Buf),
								10,0))

	{
		printf ("Fail:NAND Info Read");
		return -1;
		
	}
	memcpy(&nand_info,&u8Buf,sizeof(struct samsung_nand_info));
	printf("[NAND Info] Length : 0x%x\n",be32toh(nand_info.u32Legth));
	printf("[NAND Info] Desc Type : 0x%x\n",nand_info.u8DescriptorType);
	printf("[NAND Info] SLC Max Erase CycleType : 0x%x\n",be32toh(nand_info.u32SLCMaxEraseCycle));
	printf("[NAND Info] SLC Min Erase CycleType : 0x%x\n",be32toh(nand_info.u32SLCMinEraseCycle));
	printf("[NAND Info] SLC Avg Erase CycleType : 0x%x\n",be32toh(nand_info.u32SLCAvgEraseCycle));
	printf("[NAND Info] MLC Max Erase CycleType : 0x%x\n",be32toh(nand_info.u32MLCMaxEraseCycle));
	printf("[NAND Info] MLC Min Erase CycleType : 0x%x\n",be32toh(nand_info.u32MLCMinEraseCycle));
	printf("[NAND Info] MLC Avg Erase CycleType : 0x%x\n",be32toh(nand_info.u32MLCAvgEraseCycle));
	printf("[NAND Info] Read Reclaim Count : 0x%x\n",be32toh(nand_info.u32ReadReclaimCount));
	printf("[NAND Info] Initial Bad Block : 0x%x\n",be32toh(nand_info.u32InitialBBCnt));
	printf("[NAND Info] RunTime Bad Block : 0x%x\n",be32toh(nand_info.u32RunTimeBB));
	printf("[NAND Info] Remain Reserved Block : 0x%x\n",be32toh(nand_info.u32RemainRservedBlk));
	printf("[NAND Info] Total Data Written(Unit 100MB) : 0x%x\n",be32toh(nand_info.u32TotalWrittenData));
	printf("[NAND Info] F-Device Init Success : 0x%x\n",be32toh(nand_info.u32TotalInitSuccess));
	printf("[NAND Info] Firmware Success Count : 0x%x\n\n",be32toh(nand_info.u32FWUpdateCnt));

	/* Exit from the vendor mode */
	if (0 != send_scsi_cmd_upiu (u8VendorModeExitCmdBlk,
								sizeof(u8VendorModeExitCmdBlk),
								fd,
								NULL,
								0,
								10,1))

	{
		printf ("SAMSUNG EXIT Into Vendor Mode\n");		
		return -1;
		
	}	
	printf("Exit Vendor Mode\n");
}
#endif 

void health_monitor(void) 
{
	unsigned char UfsHealthInfo[4096];
	struct ufs_health stUfsHealthInfo = {0};
	int32_t	i,length;

	length = get_ufs_health_monitor_data (UfsHealthInfo,sizeof(UfsHealthInfo),0,0);
	if (length <= -1)
	{
		printf("Err: Error detected while reading health information's\n");
	}
	printf("Health Parm Length : 0x%X\n",length);
	memcpy(&stUfsHealthInfo,UfsHealthInfo,length < sizeof(struct ufs_health)?length:sizeof(struct ufs_health));
	printf("*******************************************************************\n");
	printf("******************* HEALTH MONITOR INFORMATION ********************\n")	;	
	printf("*******************************************************************\n");

	printf("Vendor Name: [%s]\n",stUfsHealthInfo.u8VendorName);
	printf("Product ID: [%s]\n",stUfsHealthInfo.u8productID);
	printf("PRODUCT REVISION : [%s]\n",stUfsHealthInfo.u8RevLevel);
	printf("OEM ID : %s\n",stUfsHealthInfo.u8OemID);
	printf("Serial No : %s\n",stUfsHealthInfo.u8SerialNo);

	printf("Reading [%s] Health Data \n",stUfsHealthInfo.u8VendorName);	
	printf("Pre End of Life Information : 0x%X\n",stUfsHealthInfo.u8bPreEOLInfo);
	printf("Device life time A : 0x%X\n",stUfsHealthInfo.u8bDeviceLifeTimeEstA);
	printf("Device life time B : 0x%X\n",stUfsHealthInfo.u8bDeviceLifeTimeEstB);	
	printf("Refresh Total Count : 0x%X\n",stUfsHealthInfo.u32dRefreshTotalCount);
	printf("Refresh Progress : 0x%X\n",stUfsHealthInfo.u32dRefreshProgress);

	printf("Maximum Erase Count Enhanced Memory : 0x%X\n",stUfsHealthInfo.u32MaxEraseCountSLC);
	printf("Minimum Erase Count Enhanced Memory : 0x%X\n",stUfsHealthInfo.u32MinEraseCountSLC);
	printf("Average Erase Count Enhanced Memory : 0x%X\n",stUfsHealthInfo.u32AvgEraseCountSLC);
	printf("Maximum Erase Count Normal Memory : 0x%X\n",stUfsHealthInfo.u32NormalMemMaxEraseCycle);
	printf("Minimum Erase Count Normal Memory : 0x%X\n",stUfsHealthInfo.u32NormalMemMinEraseCycle);
	printf("Average Erase Count Normal Memory : 0x%X\n",stUfsHealthInfo.u32NormalMemAvgEraseCycle);
	printf("Total Written Bytes by Host : 0x%lX [100MB]\n",stUfsHealthInfo.u64TotalWriteAmount);
	printf("Run Time Bad Block Count : 0x%X\n",stUfsHealthInfo.u32RunTimeBBCnt);
	printf("Remaining Reserved/Spare blocks : 0x%X\n",stUfsHealthInfo.u32dRemainReservedBlock);
	printf("Sudden Power Loss VCC Drop Times : %X\n",stUfsHealthInfo.u32PowerDropCnt);
	printf("Uncorrectable UECC events : %X\n",stUfsHealthInfo.u32UECCCnt);
	printf("Successful device initialization : %X\n",stUfsHealthInfo.u32PowerOnCnt);
	printf("Total Read Bytes by Host : 0x%lX MB\n",stUfsHealthInfo.u64TotalReadAmount*100);
	printf("Metadata Corruption : 0x%X\n",stUfsHealthInfo.u32MeteDataCorruption);
	printf("Read Reclaim Count : 0x%X\n",stUfsHealthInfo.u32ReadReclaimCount);
	printf("Initial(Factory) Bad Block count : 0x%X\n",stUfsHealthInfo.u32FactoryBBCnt);

	if (NULL != strstr((const char*)stUfsHealthInfo.u8VendorName,MICRON_VENDOR_ID))
	{
		printf ("Exhausted life for TLC : %X\n",stUfsHealthInfo.u8ExhaustedLife4Normal);
		printf ("Exhausted Life for EM1 : %X\n",stUfsHealthInfo.u8ExhaustLifeEM1);
		printf ("SPOR write fail count : %X\n",stUfsHealthInfo.u32SPORwriteFailCnt);
		printf ("SPOR count : %X\n",stUfsHealthInfo.u32SPORCnt);
		printf ("Read retry count : %X\n",stUfsHealthInfo.u32ReadRetryCnt);
		printf ("Temperature Infomration : %X\n",stUfsHealthInfo.u32TemperatureInfo);
		printf ("Read data size for EM1 [Unit 100MB] : %X\n",stUfsHealthInfo.u32ReadDataSizeEM1In100MB);
		printf ("Written data size for EM1 [Unit 100MB]  : %X\n",stUfsHealthInfo.u32WrittenDataSizeEM1In100MB);
		printf ("Read Reclaim Count for EM1 : %X\n",stUfsHealthInfo.u32ReadReclaimCntEM1);
		printf ("Initialization count (w/ PON) : %X\n",stUfsHealthInfo.u32InitCntWithPON);
		printf ("Initialization count (w/o PON) : %X\n",stUfsHealthInfo.u32InitCntWithoutPON);
	}
	else if (NULL != strstr((const char*)stUfsHealthInfo.u8VendorName,SAMSUNG_VENDOR_ID))
	{
		printf("[Automotive Health Desc] dDeviceLifeTime = 0x%X \n",stUfsHealthInfo.u32dDeviceLifeTime);
		printf("[OSV Report] RunTime BB Limit Over : 0x%X\n",stUfsHealthInfo.u32RunTimeBBLimitOver);
		printf("[NAND Info] Remain Reserved Block : 0x%X\n",stUfsHealthInfo.u32RemainRservedBlk);
		printf("[Automotive Health Desc] dDeviceFFUStatus = 0x%X\n",stUfsHealthInfo.u32dDeviceFFUStatus);
		printf("[NAND Info] Firmware Success Count : 0x%X\n",stUfsHealthInfo.u32FWUpdateCnt);
	}
	else if (NULL != strstr((const char*)stUfsHealthInfo.u8VendorName,TOSHIBA_VENDOR_ID))
	{
		printf("[VPD D0] Managed Blks : 0x%X\n",stUfsHealthInfo.u32ManagedBlocks);
		printf("[VPD D0] Total Erase count EM  : 0x%lX\n",stUfsHealthInfo.u64TotalEraseCntMLC);
		printf("[VPD D0] Communication error count(M-PHY) : 0x%X\n",stUfsHealthInfo.u32CommunicationErrors);
		printf("[VPD D0] ERR Error rate : 0x%X\n",stUfsHealthInfo.u32ECCErrRate);
		printf("[VPD D1] Current Temperature : 0x%X\n",stUfsHealthInfo.u32CurrentTemperature);
		printf("[VPD D1] High Temperature Detection count : 0x%X\n",stUfsHealthInfo.u32HighTempDetectionCnt);
		printf("[VPD D2] Unique ID :\n");
		for (i = 0; i < sizeof(stUfsHealthInfo.u8UniqueID); i++)
		{
			printf("0x%02X ", stUfsHealthInfo.u8UniqueID[i]);
			if((i%16)==15)
				printf("\n");
		}
		printf("\n");
	}
	else
	{
		printf("ERR: Unknown Vendor Name ...\n"); 		
	}
	
	printf("*******************************************************************\n\n");
}

/*
 * Example Main function which can be used as a templete 
 * to read the UFS Descriptors and Attributes.
 */
int32_t main (int32_t argc, char **argv)
{
	uint8_t			dev_desc [QUERY_DESC_MAX_SIZE] = {0},
					geo_desc [QUERY_DESC_MAX_SIZE] = {0},
					health_desc [QUERY_DESC_MAX_SIZE] = {0},
					uic_desc [QUERY_DESC_MAX_SIZE] = {0},
					attributes [QUERY_ATTR_MAX_SIZE] = {0},
					flags [QUERY_FLAG_MAX_SIZE] = {0};	
	_Uint8t			u8VendorName[INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_LEN+1]={0},
					u8AttrIdn = 1,
					u8FlagIdn = 1;

	health_monitor();

	if (QUERY_DESC_DEVICE_MAX_SIZE != s32ReadUfsInfo (READ_DEVICE_INFO,
													dev_desc,
													QUERY_DESC_DEVICE_MAX_SIZE))
	{
		printf ("ERR:Device Info Failed\n");
	}
	else
	{
		print_descriptors ("Device Descriptor", 
							dev_desc,
							device_desc_field_name,
							ARRAY_SIZE(device_desc_field_name));
		printf("\n\n");
	}

	if (QUERY_DESC_GEOMETRY_MAX_SIZE != s32ReadUfsInfo (READ_GEOMATRIC_INFO,
													geo_desc,
													QUERY_DESC_GEOMETRY_MAX_SIZE))
	{
		printf ("ERR:Geometric Info Failed\n");
	}
	else
	{
		print_descriptors ("Geometry Descriptor", 
							geo_desc,
							device_geo_desc_conf_field_name,
							ARRAY_SIZE(device_geo_desc_conf_field_name));
		printf("\n\n");
	}

	if (QUERY_DESC_HEALTH_MAX_SIZE != s32ReadUfsInfo (READ_HEALTH_INFO,
													health_desc,
													QUERY_DESC_HEALTH_MAX_SIZE))
	{
		printf ("ERR:Health Info Failed\n");
	}
	else
	{	
		print_descriptors ("Device Health Descriptor:", 
							health_desc,
							device_health_desc_conf_field_name,
							ARRAY_SIZE(device_health_desc_conf_field_name));
		printf("\n\n");
	}

	if (QUERY_DESC_INTERCONNECT_MAX_SIZE != s32ReadUfsInfo (READ_UIC_INFO,
															uic_desc,
															QUERY_DESC_INTERCONNECT_MAX_SIZE))
	{
		printf ("Interconnect Info Failed\n");
	}
	else
	{
		print_descriptors ("Inter Connect Descriptor:", 
						uic_desc,
						device_interconnect_desc_conf_field_name,
						ARRAY_SIZE(device_interconnect_desc_conf_field_name));		
	}

	if (QUERY_ATTR_SIZE != s32ReadUfsInfo (READ_ATTRIBUTES,
											attributes,
											QUERY_ATTR_SIZE))
	{
		printf ("ERR:Attributes Failed\n");
	}
	else
	{
		while (u8AttrIdn < ARRAY_SIZE(ufs_attrs))
		{
			if (ufs_attrs[u8AttrIdn].acc_type == ACC_INVALID ||
				ufs_attrs[u8AttrIdn].acc_mode | WRITE_ONLY)
			{
				u8AttrIdn++;
				continue;
			}
			printf("[Attributes]%s : 0x%x\n",ufs_attrs[u8AttrIdn].name,attributes[u8AttrIdn]);
			u8AttrIdn++;
		}
	}
	
	if (QUERY_FLAG_SIZE != s32ReadUfsInfo (READ_FLAGS,
											flags,
											QUERY_FLAG_SIZE))
	{
		printf ("Flags Failed\n");
	}
	else
	{
		/*Read all the Flags*/
		while (u8FlagIdn < ARRAY_SIZE(ufs_flags)) 	
		{
			if (ufs_flags[u8FlagIdn].acc_type == ACC_INVALID ||
				ufs_flags[u8FlagIdn].acc_mode | WRITE_ONLY) 
			{
				u8FlagIdn++;
				continue;
			}
		
			printf("[Flags]%s : 0x%x\n",ufs_flags[u8FlagIdn].name,flags[u8FlagIdn]);

			u8FlagIdn++;		
		}
	}
	
	read_ufsVendorName(u8VendorName);
	
	if (strlen((const char*)u8VendorName))
	{
		printf("Reading [%s] Health Data \n",u8VendorName);
		if (NULL != strstr((const char*)u8VendorName,MICRON_VENDOR_ID))
		{
			struct micron_health_offset stMicronData = {0};
			if( 0 == read_micron_health_data (&stMicronData))
			{
				printf ("Initial(Factory) Bad Block count : %X\n",be16toh(stMicronData.u16FactoryBBCnt));
				printf ("Run time bad blocks count : %X\n",be16toh(stMicronData.u16RunTimeBBCnt));
				printf ("Spare blocks count : %X\n",be16toh(stMicronData.u16SpareBlkCnt));
				printf ("Exhausted life for TLC : %X\n",stMicronData.u8ExhaustedLife4Normal);
				printf ("Meta data corruption : %X\n",be16toh(stMicronData.u16MetadataCorruption));
				printf ("Minimum virtual block erase count for TLC : %X\n",be32toh(stMicronData.u32MinBlkEraseCntTLC));
				printf ("Maximum virtual block erase count for TLC : %X\n",be32toh(stMicronData.u32MaxBlkEraseCntTLC));
				printf ("Average virtual block erase count for TLC : %X\n",be32toh(stMicronData.u32AvgBlkEraseCntTLC));
				printf ("Initialization count (w/ PON) : %X\n",be32toh(stMicronData.u32InitCntWithPON));
				printf ("Initialization count (w/o PON) : %X\n",be32toh(stMicronData.u32InitCntWithoutPON));
				printf ("Read reclaim count for TLC : %X\n",be32toh(stMicronData.u32ReadReclaimCnt4TLC));
				printf ("Read data size [Unit 100MB]  : %X\n",be32toh(stMicronData.u32ReadDataSizeIn100MB));
				printf ("Written data size [Unit 100MB]  : %X\n",be32toh(stMicronData.u32WrittenDataSizeIn100MB));
				printf ("SPOR write fail count : %X\n",be32toh(stMicronData.u32SPORwriteFailCnt));
				printf ("SPOR count : %X\n",be32toh(stMicronData.u32SPORCnt));
				printf ("VDET count : %X\n",be32toh(stMicronData.u32VDETCnt));
				printf ("UECC count : %X\n",be32toh(stMicronData.u32UECCCnt));
				printf ("Read retry count : %X\n",be32toh(stMicronData.u32ReadRetryCnt));
				printf ("Temperature Infomration : %X\n",be32toh(stMicronData.u32TemperatureInfo));
				printf ("Exhausted Life for EM1 : %X\n",stMicronData.u8ExhaustLifeEM1);
				printf ("Read data size for EM1 [Unit 100MB] : %X\n",be32toh(stMicronData.u32ReadDataSizeEM1In100MB));
				printf ("Written data size for EM1 [Unit 100MB]  : %X\n",be32toh(stMicronData.u32WrittenDataSizeEM1In100MB));
				printf ("Minimum Block Erase for EM1 : %X\n",be32toh(stMicronData.u32MinBlkEraseEM1));
				printf ("Maximum Block Erase for EM1 : %X\n",be32toh(stMicronData.u32MaxBlkEraseEM1));
				printf ("Average Block Erase for EM1 : %X\n",be32toh(stMicronData.u32AvgBlkEraseEM1));
				printf ("Read Reclaim Count for EM1 : %X\n",be32toh(stMicronData.u32ReadReclaimCntEM1));
			}
			else
			{
				printf ("ERR: Micron Health Param Read Fail...\n");
			}
		}
		else if (NULL != strstr((const char*)u8VendorName,SAMSUNG_VENDOR_ID))
		{
			struct samsung_automotive_health	stSamsungAutoHealthDesc = {0};
			struct sumsung_OSV_report			stOSVReport = {0};
			struct samsung_nand_info 			stNANDInfo = {0};

			if (0 == read_samsung_AutomotiveHealthDescriptor(&stSamsungAutoHealthDesc))
			{
				printf("[Automotive Health Desc] bLength = 0x%x \n",stSamsungAutoHealthDesc.u8bLength);
				printf("[Automotive Health Desc] bDescriptorIDN = 0x%x \n",(stSamsungAutoHealthDesc.u8bDescriptorIDN));
				printf("[Automotive Health Desc] dMlcMaxEraseCycle = 0x%x \n",be32toh(stSamsungAutoHealthDesc.u32dMlcMaxEraseCycle));
				printf("[Automotive Health Desc] dMlcAvgEraseCycle = %2.2f \n",be32toh(stSamsungAutoHealthDesc.u32dMlcAvgEraseCycle)/(double)100);
				printf("[Automotive Health Desc] dMlcMinEraseCycle = 0x%x \n",be32toh(stSamsungAutoHealthDesc.u32dMlcMinEraseCycle));
				printf("[Automotive Health Desc] dSlcMaxEraseCycle = 0x%x \n",be32toh(stSamsungAutoHealthDesc.u32dSlcMaxEraseCycle));
				printf("[Automotive Health Desc] dSlcAvgEraseCycle = %2.2f \n",be32toh(stSamsungAutoHealthDesc.u32dSlcAvgEraseCycle)/(double)100);
				printf("[Automotive Health Desc] dSlcMinEraseCycle = 0x%x \n",be32toh(stSamsungAutoHealthDesc.u32dSlcMinEraseCycle));
				printf("[Automotive Health Desc] dDeviceLifeTime = 0x%x \n",be32toh(stSamsungAutoHealthDesc.u32dDeviceLifeTime));
				printf("[Automotive Health Desc] dRemainReservedBlock = 0x%x \n",be32toh(stSamsungAutoHealthDesc.u32dRemainReservedBlock));
				printf("[Automotive Health Desc] dReadReclaimCount = 0x%x \n",be32toh(stSamsungAutoHealthDesc.u32dReadReclaimCount));
				printf("[Automotive Health Desc] dHostWrittenDataSize = 0x%x \n",be32toh(stSamsungAutoHealthDesc.u32dHostWrittenDataSize));
				printf("[Automotive Health Desc] dDeviceFFUStatus = 0x%x \n\n",be32toh(stSamsungAutoHealthDesc.u32dDeviceFFUStatus));
			}
			else
			{
				printf ("ERR: Samsung Automotive Health Descriptor Read Fail...\n");
			}

			if (0 == read_samsung_OSVReport (&stOSVReport))
			{
				printf("[OSV Report] Length : 0x%x\n",be32toh(stOSVReport.u32Legth));
				printf("[OSV Report] Desc Type : 0x%x\n",stOSVReport.u8DescriptorType);
				printf("[OSV Report] UECC Error : 0x%x\n",be32toh(stOSVReport.u32UECCError));
				printf("[OSV Report] Meta Data Corruption : 0x%x\n",be32toh(stOSVReport.u32MeteDataCorruption));
				printf("[OSV Report] RunTime BB Limit Over : 0x%x\n",be32toh(stOSVReport.u32RuntimeBBLimitOver));
				printf("[OSV Report] Total Data Written(Unit 100MB): 0x%x\n",be32toh(stOSVReport.u32TotalWrittenData));
				printf("[OSV Report] NAND VCC Power Drop Count: 0x%x\n\n",be32toh(stOSVReport.u32PowerDropCnt));
			}
			else
			{
				printf ("ERR: Samsung OSV Report Read Fail...\n");
			}

			if (0 == read_samsung_NANDInfo (&stNANDInfo))
			{
				printf("[NAND Info] Length : 0x%x\n",be32toh(stNANDInfo.u32Legth));
				printf("[NAND Info] Desc Type : 0x%x\n",stNANDInfo.u8DescriptorType);
				printf("[NAND Info] SLC Max Erase CycleType : 0x%x\n",be32toh(stNANDInfo.u32SLCMaxEraseCycle));
				printf("[NAND Info] SLC Min Erase CycleType : 0x%x\n",be32toh(stNANDInfo.u32SLCMinEraseCycle));
				printf("[NAND Info] SLC Avg Erase CycleType : 0x%x\n",be32toh(stNANDInfo.u32SLCAvgEraseCycle));
				printf("[NAND Info] MLC Max Erase CycleType : 0x%x\n",be32toh(stNANDInfo.u32MLCMaxEraseCycle));
				printf("[NAND Info] MLC Min Erase CycleType : 0x%x\n",be32toh(stNANDInfo.u32MLCMinEraseCycle));
				printf("[NAND Info] MLC Avg Erase CycleType : 0x%x\n",be32toh(stNANDInfo.u32MLCAvgEraseCycle));
				printf("[NAND Info] Read Reclaim Count : 0x%x\n",be32toh(stNANDInfo.u32ReadReclaimCount));
				printf("[NAND Info] Initial Bad Block : 0x%x\n",be32toh(stNANDInfo.u32InitialBBCnt));
				printf("[NAND Info] RunTime Bad Block : 0x%x\n",be32toh(stNANDInfo.u32RunTimeBB));
				printf("[NAND Info] Remain Reserved Block : 0x%x\n",be32toh(stNANDInfo.u32RemainRservedBlk));
				printf("[NAND Info] Total Data Written(Unit 100MB) : 0x%x\n",be32toh(stNANDInfo.u32TotalWrittenData));
				printf("[NAND Info] F-Device Init Success : 0x%x\n",be32toh(stNANDInfo.u32TotalInitSuccess));
				printf("[NAND Info] Firmware Success Count : 0x%x\n\n",be32toh(stNANDInfo.u32FWUpdateCnt));
			}
			else
			{
				printf ("ERR: Samsung NAND Info Read Fail...\n");
			}
		}
		else if (NULL != strstr((const char*)u8VendorName,TOSHIBA_VENDOR_ID))
		{
			struct toshiba_vendor_info stToshibaVendorInfo = {0};
			int32_t	i;
			if (0 == read_toshiba_health_data (&stToshibaVendorInfo))
			{
				printf("[VPD D0] UPIU Opcode : 0x%x\n",stToshibaVendorInfo.vpd_d0.u8Opcode); 
				printf("[VPD D0] Page Code : 0x%x\n",stToshibaVendorInfo.vpd_d0.u8PageCode);
				printf("[VPD D0] Page Length : 0x%x \n",be16toh(stToshibaVendorInfo.vpd_d0.u16PageLen));
				printf("[VPD D0] EM Erase Count Max : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32MaxEraseCountSLC));
				printf("[VPD D0] EM Erase Count Min : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32MinEraseCountSLC));
				printf("[VPD D0] EM Erase Count Avg : %2.2f\n",be32toh(stToshibaVendorInfo.vpd_d0.u32AvgEraseCountSLC)/(double)100);
				printf("[VPD D0] Normal Memory Erase Count Max : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32MaxEraseCountEM));
				printf("[VPD D0] Normal Memory Erase Count Min : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32MinEraseCountEM));
				printf("[VPD D0] Normal Memory Erase Count Avg : %2.2f\n",be32toh(stToshibaVendorInfo.vpd_d0.u32AvgEraseCountEM)/(double)100);
				printf("[VPD D0] Managed Blks : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32ManagedBlocks));
				printf("[VPD D0] Total Erase count EM  : 0x%lx\n",(_Uint64t)be64toh(stToshibaVendorInfo.vpd_d0.u64TotalEraseCntSLC));
				printf("[VPD D0] Total Erase count Noram  : 0x%lx\n",(_Uint64t)be64toh(stToshibaVendorInfo.vpd_d0.u64TotalEraseCntMLC));
				printf("[VPD D0] Total Written Bytes(Unit 100MB) : 0x%lx\n",(_Uint64t)be64toh(stToshibaVendorInfo.vpd_d0.u64TotalWriteAmount));
				printf("[VPD D0] Total Read Bytes(Unit 100MB) : 0x%lx\n",(_Uint64t)be64toh(stToshibaVendorInfo.vpd_d0.u64TotalReadAmount));
				printf("[VPD D0] Sudden Power-loss count : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32PowerOnRepair));
				printf("[VPD D0] Normal Power-down count : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32PowerOnCnt));
				printf("[VPD D0] Communication error count(M-PHY) : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32CommunicationErrors));
				printf("[VPD D0] ERR Error count : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32ECCErrCnt));
				printf("[VPD D0] ERR Error rate : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32ECCErrRate));
				printf("[VPD D0] Spare blocks : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d0.u32SpareBlks));
				printf("[VPD D0] Retired blocks : 0x%x\n\n",be32toh(stToshibaVendorInfo.vpd_d0.u32RetiredBlks));

				printf("[VPD D1] UPIU Opcode : 0x%x\n",stToshibaVendorInfo.vpd_d1.u8Opcode);	
				printf("[VPD D1] Page Code : 0x%x\n",stToshibaVendorInfo.vpd_d1.u8PageCode);
				printf("[VPD D1] Page Length : 0x%x \n",be16toh(stToshibaVendorInfo.vpd_d1.u16PageLen));
				printf("[VPD D1] Current Temperature : 0x%x\n",be32toh(stToshibaVendorInfo.vpd_d1.u32CurrentTemperature));
				printf("[VPD D1] High Temperature Detection count : 0x%x\n\n",be32toh(stToshibaVendorInfo.vpd_d1.u32HighTempDetectionCnt));

				printf("[VPD D2] UPIU Opcode : 0x%x\n",stToshibaVendorInfo.vpd_d2.u8Opcode);	
				printf("[VPD D2] Page Code : 0x%x\n",stToshibaVendorInfo.vpd_d2.u8PageCode);	
				printf("[VPD D2] Page Length : 0x%x \n",be16toh(stToshibaVendorInfo.vpd_d2.u16PageLen));
				printf("[VPD D2] Unique ID :\n");
				for (i = 0; i < sizeof(stToshibaVendorInfo.vpd_d2.u8UniqueID); i++)
				{
					printf("0x%02x ", stToshibaVendorInfo.vpd_d2.u8UniqueID[i]);
					if((i%16)==15)
						printf("\n");
				}

			}
			else
			{
				printf ("ERR: Samsung Toshiba Health Read Fail...\n");
			}
		}
		else
		{
			printf("ERR: Unknown Vendor:[%s]\n",u8VendorName);				
		}
	}
	else
	{
		printf("ERR:Vendor Name read Fail...\n");
	}

	exit( EXIT_SUCCESS );
}

