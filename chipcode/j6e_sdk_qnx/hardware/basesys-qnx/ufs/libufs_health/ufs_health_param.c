// Test program for UFS interfaces.

#include <ufs_health_param.h>

#define _CAM_SIM						2000
#define _SIM_UFS                        _CAM_SIM + ( 6 * 100)

#define DCMD_SIM_UFS_QUERY				__DIOTF(_DCMD_CAM, _SIM_UFS + 1, struct _ufs_query)

static int32_t getUFSDiskFD (void)
{
	int32_t 		fd;
	uint8_t			dpath[] = "/dev/hd0";

	if( ( fd = open( (const char*)dpath, O_RDONLY ) ) == -1 ) 
	{ 
		fprintf( stderr, "Could not open:  %s, (%s)\n", dpath, strerror( errno ) );
		return -1;
	}
	return fd;
}

static void putUFSDiskFD (int32_t 		fd)
{
	close(fd);
}

static void s32GetAsciiBuf (int32_t s32Offset, 
							_Uint32t s32Len, 
							_Uint8t *s8In, 
							_Uint8t *s8Out, 
							_Uint8t u8UfsUniCode)
{
	int32_t temp,strcnt;

	for (temp=s32Offset, strcnt=0; temp<s32Offset + s32Len; temp++, strcnt++)
	{	
		if (u8UfsUniCode)
			temp++;
		sprintf ((char*)&s8Out [strcnt], "%c", s8In[temp]);
	}
}

static void str_trim(_Uint8t *str)
{
    int32_t 		count;
 	const char		*seps= "\t\n\v\f\r ?";
		
    count = strlen((const char*)str) - 1;

	while (count >= 0 && strchr((const char*)seps, str[count]) != NULL) 
	{
        str[count] = '\0';
        count--;
    }
}

static int32_t send_scsi_cmd_upiu (_Uint8t *cdb,
							_Uint8t cdb_len,
							int32_t fd,
							_Uint8t *data_ptr,
							int32_t data_len,
							int32_t timeout,
							_Uint8t write)
{

	int32_t 		icnt=2,k,status;
	iov_t			iov[3] = {0};
	CAM_PASS_THRU	cpt = {0};
	_Uint8t 		sense_buffer[32]={0};

	cpt.cam_timeout = timeout;
	cpt.cam_cdb_len = cdb_len;

	memcpy(cpt.cam_cdb, cdb, cdb_len);
	
	cpt.cam_sense_len	= sizeof(sense_buffer); 	
	cpt.cam_sense_ptr	= sizeof (cpt); /* XXX Offset from start of struct to data ??? */

	SETIOV(&iov[0], &cpt, sizeof (cpt));	
	SETIOV(&iov[1], &sense_buffer, cpt.cam_sense_len);
	
	if (data_ptr != NULL)
	{
		if (write)
			cpt.cam_flags |= CAM_DIR_OUT;
		else
			cpt.cam_flags |= CAM_DIR_IN;

		cpt.cam_data_ptr	= (paddr_t)sizeof (cpt) + cpt.cam_sense_len;
		icnt++;
		cpt.cam_dxfer_len	= data_len;
		SETIOV(&iov[2], data_ptr, cpt.cam_dxfer_len);
	}
	else
		cpt.cam_flags |= CAM_DIR_NONE;

	status = devctlv (fd, DCMD_CAM_PASS_THRU, icnt, icnt, iov, iov, NULL);
	if (status) 
	{
		fprintf( stderr, "Fail devctlv :  %s %d\n", strerror(errno),status);
		return -1;
	}

	if (cpt.cam_scsi_status)
	{
		printf("Sense data: cam_scsi_status:%X \n",cpt.cam_scsi_status);
		for (k = 0; k < sizeof(sense_buffer); ++k) {
			if ((k > 0) && (0 == (k % 10)))
				printf("\n	");
			printf("0x%02x ", sense_buffer[k]);
		}
		printf("\n");
		return -1;
	}

	return 0;
}

static int32_t ufs_query( int32_t fd, uint8_t opcode, uint8_t idn, uint8_t index, uint8_t selector, uint8_t *desc,
					uint16_t *dlen, uint32_t *data, int32_t retries, uint64_t timeout )
{
	int32_t				icnt;
	int32_t				status;
	iov_t  				iov[3];
	UFS_QUERY			query;

	memset (&query, 0, sizeof(query));
	query.opcode	= opcode;
	query.idn		= idn;
	query.index		= index;
	query.selector	= selector;
	query.desc_len	= dlen ? *dlen : 0;
	query.retries	= retries;
	query.timeout	= timeout;

	icnt			= 1;
	SETIOV( &iov[0], &query, sizeof( query ) );

	if( dlen && *dlen ) {
		SETIOV( &iov[1], (void *)desc, *dlen );
		icnt++;
	}

	if ((status = devctlv (fd, 
							DCMD_SIM_UFS_QUERY, 
							icnt, icnt, 
							iov, iov, NULL))) 
	{
		printf( "DCMD_SIM_UFS_QUERY devctl:  cmd %x, %s (%d)\n", query.opcode, strerror( status ), status );
	}
	else 
	{
		if( query.rsp != UFS_QUERY_RSP_SUCCESS ) {
			return( query.rsp );
		}

		if( dlen ) {
			*dlen = query.desc_len;
		}

		if( data ) {
			*data = query.data;
		}
	}

	return( status );
}


static int32_t readFlags (int32_t fd, uint8_t idn, int32_t idx, uint32_t offset, uint8_t *dbuf, uint32_t size )
{
	uint32_t	attr;
	uint8_t		*desc;
	uint16_t	dlen;	
	int32_t		status;
	
	desc = NULL;
	dlen = size;

	if ((desc = malloc (dlen)) == NULL) {
		return (ENOMEM);
	}
	
	if ((status = ufs_query (fd, UFS_QUERY_OPCODE_READ_FLAG, 
							idn, idx, 0, 
							desc, &dlen, &attr, 1, 
							CAM_TIME_DEFAULT)) == EOK)
	{
		memcpy( dbuf, &attr, size);
	}
	else {
		printf( "%s:  idn %d, idx %d, offset %d, %s status %d\n", __FUNCTION__, idn, idx, offset, status < 0 ? "query" : "errno", status < 0 ? -status : status );
	}
	
	free( desc );

	return( status );

}


static int32_t readAttributes (int32_t fd, 
						uint8_t idn, 
						int32_t idx, 
						uint32_t offset, 
						uint8_t *dbuf, 
						uint32_t size )
{
	uint32_t	attr = 0;
	uint8_t		*desc;
	uint16_t	dlen;	
	int32_t		status;
	
	desc = NULL;
	dlen = size;

	if ((desc = malloc (dlen)) == NULL) 
	{
		return (ENOMEM);
	}
	
	if ((status = ufs_query (fd,
							UFS_QUERY_OPCODE_READ_ATTR, 
							idn, idx, 0, 
							desc, &dlen, &attr, 1, 
							CAM_TIME_DEFAULT ) ) == EOK ) 
	{
		memcpy (dbuf, &attr, size);
	}
	else 
	{
		printf( "%s:  idn 0x%X, idx 0x%X, offset 0x%X, %s status 0x%X\n",
					__func__, idn, idx, 
					offset, status < 0 ? "query" : "errno", 
					status < 0 ? -status : status );
	}
	
	free( desc );

	return( status );

}

static int32_t ufs_read_desc (int32_t fd, uint8_t idn, int32_t idx, uint32_t offset, uint8_t *dbuf, uint32_t size )
{
	uint8_t		*desc;
	uint16_t	dlen;
	int			status;

	desc = NULL;
	dlen = QUERY_DESC_MAX_SIZE;

	if (( desc = calloc( 1, QUERY_DESC_MAX_SIZE ) ) == NULL) 
	{
		return( ENOMEM );
	}

	if ( ( status = ufs_query( fd, UFS_QUERY_OPCODE_READ_DESC, idn, idx, 0, desc, &dlen, NULL, 1, CAM_TIME_DEFAULT ) ) == EOK ) {
		memcpy( dbuf, &desc[offset], size );
	}
	else {
		printf( "%s:  idn %d, idx %d, offset %d, %s status %d\n", __FUNCTION__, idn, idx, offset, status < 0 ? "query" : "errno", status < 0 ? -status : status );
	}
	
	free( desc );

	return( status );
}

static int32_t ufs_read_desc_string (int32_t fd, int32_t idx, uint8_t *desc, int32_t size)
{
	uint8_t		str_desc[QUERY_DESC_MAX_SIZE + 1] = {0};
	int32_t		status;

	if( ( status = ufs_read_desc( fd, QUERY_DESC_IDN_STRING, idx, 0, str_desc, sizeof( str_desc ) ) ) == EOK ) {
		s32GetAsciiBuf(2,str_desc[0]-2,str_desc,desc,1);
	}

	return( status );
}

/*
 * Function : s32ReadDeviceDescriptor (int32_t fd, uint8_t *u8DeviceDesc, int32_t s32Length)
 * Description : This function used to read Descriptors(Devie Configuration information) from the UFS device
 * Parameters :
 *		fd 			- 	Any of UFS LUN opened file handle
 *		pu8Buffer	- 	Buffer to filled up with register information 
 *		s32Length	-	Registers Length
 * Return :
 *		Success - Actual Requested Length 
 *		Failure - -1
*/
static int32_t s32ReadDeviceDescriptor (int32_t fd, uint8_t *u8DeviceDesc, int32_t s32Length)
{	
	int32_t			status;
	uint8_t		dev_desc [QUERY_DESC_MAX_SIZE] = {0};

	
	if ((status = ufs_read_desc (fd,
								 QUERY_DESC_IDN_DEVICE, 
								 0, 0, dev_desc, 
								 QUERY_DESC_MAX_SIZE)) == EOK )
	{
#ifdef DEBUG
		printf ("Read Device Desc Success\n");
#endif /* DEBUG */
		memcpy(u8DeviceDesc,&dev_desc,s32Length);
	}
	else {
		printf ("%s:  Error reading Health descriptor - status %d\n", __FUNCTION__, status);
		s32Length = -1;
	}

	return s32Length;
}

/*
 * Function : s32ReadDeviceGeometricDescriptor (int32_t fd, uint8_t *u8GeoDesc, int32_t s32Length)
 * Description : This function used to read Descriptors(Devie Geometric information) from the UFS device
 * Parameters :
 *		fd 			- 	Any of UFS LUN opened file handle
 *		pu8Buffer	- 	Buffer to filled up with register information 
 *		s32Length	-	Registers Length
 * Return :
 *		Success - Actual Requested Length 
 *		Failure - -1
*/
static int32_t s32ReadDeviceGeometricDescriptor (int32_t fd, uint8_t *u8GeoDesc, int32_t s32Length)
{
	int32_t			status;
	uint8_t		geo_desc [QUERY_DESC_MAX_SIZE] = {0};

	if ((status = ufs_read_desc (fd,
								QUERY_DESC_IDN_GEOMETRY, 
								0, 0, geo_desc, 
								QUERY_DESC_MAX_SIZE)) == EOK) 
	{
#ifdef DEBUG
		printf ("Geometry Desc Success\n");
#endif /* DEBUG */
		memcpy(u8GeoDesc,&geo_desc,s32Length);
	}
	else 
	{
		printf ("%s:  Error reading Health descriptor - status %d\n", __FUNCTION__, status);
		s32Length = -1;
	}
	
	return s32Length;
}

/*
 * Function : s32ReadDeviceHealthDescriptor (int32_t fd, char *u8HealthDesc, int32_t s32Length)
 * Description : This function used to read Descriptors(Devie Health information) from the UFS device
 * Parameters :
 *		fd 			- 	Any of UFS LUN opened file handle
 *		pu8Buffer	- 	Buffer to filled up with register information 
 *		s32Length	-	Registers Length
 * Return :
 *		Success - Actual Requested Length 
 *		Failure - -1
*/
static int32_t s32ReadDeviceHealthDescriptor (int32_t fd, uint8_t *u8HealthDesc, int32_t s32Length)
{	
	int			status;
	uint8_t 	health_desc[QUERY_DESC_MAX_SIZE] = {0};

	if ((status = ufs_read_desc (fd, 
								 QUERY_DESC_IDN_HEALTH, 
								 0, 0, health_desc, 
								 QUERY_DESC_MAX_SIZE)) == EOK)
	{
#ifdef DEBUG
		printf ("Health Desc Success\n");
#endif /* DEBUG */
		memcpy(u8HealthDesc,&health_desc,s32Length);
	}
	else 
	{
		printf ("%s:  Error reading Health descriptor - status %d\n", __FUNCTION__, status);
		s32Length = -1;
	}
	return s32Length;

}

/*
 * Function : s32ReadDeviceInterConnectDescriptor (int32_t fd, char *u8UicDesc, int32_t s32Length)
 * Description : This function used to read Descriptors(Unipro and M-PHY version) from the UFS device
 * Parameters :
 *		fd 			- 	Any of UFS LUN opened file handle
 *		pu8Buffer	- 	Buffer to filled up with register information 
 *		s32Length	-	Registers Length
 * Return :
 *		Success - Actual Requested Length 
 *		Failure - -1
*/
static int32_t s32ReadDeviceInterConnectDescriptor (int32_t fd, uint8_t *u8UicDesc, int32_t s32Length)
{
	int32_t			status;	
	uint8_t 	uic_desc[QUERY_DESC_MAX_SIZE] = {0};

	if ((status = ufs_read_desc (fd, 
								 QUERY_DESC_IDN_INTERCONNECT, 
								 0, 0, uic_desc, 
								 QUERY_DESC_MAX_SIZE)) == EOK)
	{
#ifdef DEBUG
		printf ("UIC Desc Success\n");
#endif /* DEBUG */
		memcpy(u8UicDesc,&uic_desc,s32Length);
	}
	else 
	{
		printf ("%s:  Error reading Health descriptor - status %d\n", __FUNCTION__, status);
		s32Length = -1;
	}
	return s32Length;
}

/*
 * Function : s32ReadAttributes  (int32_t fd, char *pu8Attributes, int32_t s32Length)
 * Description : This function used to read attributes from the UFS device
 * Parameters :
 *		fd 			- 	Any of UFS LUN opened file handle
 *		pu8Buffer	- 	Buffer to filled up with register information 
 *		s32Length	-	Registers Length
 * Return :
 *		Success - Actual Requested Length 
 *		Failure - -1
*/
static int32_t s32ReadAttributes  (int32_t fd, uint8_t *pu8Attributes, int32_t s32Length)
{
	uint8_t 	u8AttrIdn=0;
	uint64_t 	buf;
	uint8_t 	*tempBuf = pu8Attributes;

	while (u8AttrIdn < ARRAY_SIZE(ufs_attrs))
	{
		buf = 0;
		if (!(ufs_attrs[u8AttrIdn].acc_type & ACC_INVALID) &&
			!(ufs_attrs[u8AttrIdn].acc_mode & WRITE_ONLY))
		{
			readAttributes(fd,u8AttrIdn,0,0,(uint8_t*)&buf,ufs_attrs[u8AttrIdn].width_in_bytes);
			memcpy (tempBuf,&buf,ufs_attrs[u8AttrIdn].width_in_bytes);
		}
		tempBuf += ufs_attrs[u8AttrIdn].width_in_bytes;
		u8AttrIdn++;
	}

	return s32Length;
}

/*
 * Function : s32ReadFlags  (int32_t fd, char *pu8Flags, int32_t s32Length)
 * Description : This function used to read Flags from the UFS device
 * Parameters :
 *		fd 			- 	Any of UFS LUN opened file handle
 *		pu8Buffer	- 	Buffer to filled up with register information 
 *		s32Length	-	Registers Length
 * Return :
 *		Success - Actual Requested Length 
 *		Failure - -1
*/
static int32_t s32ReadFlags  (int32_t fd, uint8_t *pu8Flags, int32_t s32Length)
{
	uint8_t		u8FlagIdn = 0;
	uint8_t		*tempBuf = pu8Flags;

	/*Read all the Flags*/
	while (u8FlagIdn < ARRAY_SIZE(ufs_flags))	
	{
		if (!(ufs_flags[u8FlagIdn].acc_type & ACC_INVALID) &&
			!(ufs_flags[u8FlagIdn].acc_mode & WRITE_ONLY)) 
		{
			readFlags(fd,u8FlagIdn,0,0,tempBuf,1);
		}
		tempBuf++; //Flags always has 1 bytes length (i.e. Either TRUE/FALSE)
		u8FlagIdn++;		
	}
	return s32Length;
}

/*
 * Function : int32_t read_micron_health_data (struct micron_health_offset *pstMicronData)
 * Description : This function used to read Micron health data
 * Parameters :
 *		pstMicronData	- 	Call be refference, this structure hold the Micron health data
 * Return :
 *		Success - 0
 *		Failure - -1
 */
int32_t read_micron_health_data (struct micron_health_offset *pstMicronData)
{
	_Uint8t 		u8WriteBufferCDB [WRITE_BUF_CMDLEN] = {WRITE_BUFFER_CMD},
					u8ReadBufferCDB [READ_BUF_CMDLEN] = {READ_BUFFER_CMD},
					u8DataBuf [MICORN_VENDOR_DATA_R_BUF_LEN] = {0};
	int32_t 		timeout=10,fd,ret=0;

	/* Open UFS file descriptor */
	if ((fd = getUFSDiskFD()) == -1)
	{ 
		printf( "Could not open: (%s)\n", strerror( errno ) );
		return -1;
	}
	
	memset(pstMicronData,0,sizeof(struct micron_health_offset));

	/*Micron Health data should read after write the marker*/
	/*Mode is vendor specific */
	u8WriteBufferCDB[1] = MICRON_VENDOR_WRITE_MODE;
	u8WriteBufferCDB[2] = 0;//buffer ID
	put_unaligned_be24(MICORN_VENDOR_DATA_W_BUF_LEN, u8WriteBufferCDB + RW_CDB_BUFFER_LENGHT_OFFSET);

	/*Fill the marker suggested by Micron doc*/
	u8DataBuf [ 0 ] = MICRON_HEALTH_MARKER_1;
	u8DataBuf [ 1 ] = MICRON_HEALTH_MARKER_2;

	/*Write the marker to the device using the WRITE BUFFER Command*/
	if (0 != send_scsi_cmd_upiu (u8WriteBufferCDB,
								sizeof(u8WriteBufferCDB),
								fd,
								u8DataBuf,
								MICORN_VENDOR_DATA_W_BUF_LEN,
								timeout,1))
	{
		printf ("Send Write Buffer Fails\n");		
		putUFSDiskFD(fd);
		return -1;
	}
#ifdef DEBUG
	else
	{
		printf ("Send Write Buffer Success\n");
	}
#endif /* DEBUG */

	memset(&u8DataBuf,0,sizeof(u8DataBuf)); 

	/*Mode is Vendor specific*/ 
	u8ReadBufferCDB[1] = MICRON_VENDOR_READ_MODE;
	u8ReadBufferCDB[2] = 0;//buffer ID
	/*Read 512 bytes*/
	put_unaligned_be24(MICORN_VENDOR_DATA_R_BUF_LEN, u8ReadBufferCDB + RW_CDB_BUFFER_LENGHT_OFFSET);

	/*Read Health data using READ BUFFER command*/
	if (0 != send_scsi_cmd_upiu (u8ReadBufferCDB,
								sizeof(u8ReadBufferCDB),
								fd,
								u8DataBuf,
								sizeof(u8DataBuf),
								timeout,0))
	{
		printf ("Send Read Buffer Fails\n");		
		putUFSDiskFD(fd);
		return -1;
	}
	else
	{
		memcpy(pstMicronData,&u8DataBuf,sizeof(struct micron_health_offset));
#ifdef DEBUG
		
		printf ("Send Read Buffer Success\n");
		printf ("\t\t\t\t                    \n");
		printf ("\t\t\t\t MICRON HEALTH DATA \n");
		printf ("\t\t\t\t                    \n");
		printf("0x%x\t:",0);	
		for(count=0;count<MICORN_VENDOR_DATA_R_BUF_LEN;count++)
		{
			printf("0x%.02X ",u8DataBuf[count]);
			if (((count%16) == 15) && (!((count+1) == MICORN_VENDOR_DATA_R_BUF_LEN)))
				printf("\n0x%.03X\t:\t",count+1);
		}	
		printf("\n");

		printf ("Initial(Factory) Bad Block count : %X\n",be16toh(pstMicronData->u16FactoryBBCnt));
		printf ("Run time bad blocks count : %X\n",be16toh(pstMicronData->u16RunTimeBBCnt));
		printf ("Spare blocks count : %X\n",be16toh(pstMicronData->u16SpareBlkCnt));
		printf ("Exhausted life for TLC : %X\n",pstMicronData->u8ExhaustedLife4Normal);
		printf ("Meta data corruption : %X\n",be16toh(pstMicronData->u16MetadataCorruption));
		printf ("Minimum virtual block erase count for TLC : %X\n",be32toh(pstMicronData->u32MinBlkEraseCntTLC));
		printf ("Maximum virtual block erase count for TLC : %X\n",be32toh(pstMicronData->u32MaxBlkEraseCntTLC));
		printf ("Average virtual block erase count for TLC : %X\n",be32toh(pstMicronData->u32AvgBlkEraseCntTLC));
		printf ("Initialization count (w/ PON) : %X\n",be32toh(pstMicronData->u32InitCntWithPON));
		printf ("Initialization count (w/o PON) : %X\n",be32toh(pstMicronData->u32InitCntWithoutPON));
		printf ("Read reclaim count for TLC : %X\n",be32toh(pstMicronData->u32ReadReclaimCnt4TLC));
		printf ("Read data size [Unit 100MB]  : %X\n",be32toh(pstMicronData->u32ReadDataSizeIn100MB));
		printf ("Written data size [Unit 100MB]  : %X\n",be32toh(pstMicronData->u32WrittenDataSizeIn100MB));
		printf ("SPOR write fail count : %X\n",be32toh(pstMicronData->u32SPORwriteFailCnt));
		printf ("SPOR count : %X\n",be32toh(pstMicronData->u32SPORCnt));
		printf ("VDET count : %X\n",be32toh(pstMicronData->u32VDETCnt));
		printf ("UECC count : %X\n",be32toh(pstMicronData->u32UECCCnt));
		printf ("Read retry count : %X\n",be32toh(pstMicronData->u32ReadRetryCnt));
		printf ("Temperature Infomration : %X\n",be32toh(pstMicronData->u32TemperatureInfo));
		printf ("Exhausted Life for EM1 : %X\n",pstMicronData->u8ExhaustLifeEM1);
		printf ("Read data size for EM1 [Unit 100MB] : %X\n",be32toh(pstMicronData->u32ReadDataSizeEM1In100MB));
		printf ("Written data size for EM1 [Unit 100MB]  : %X\n",be32toh(pstMicronData->u32WrittenDataSizeEM1In100MB));
		printf ("Minimum Block Erase for EM1 : %X\n",be32toh(pstMicronData->u32MinBlkEraseEM1));
		printf ("Maximum Block Erase for EM1 : %X\n",be32toh(pstMicronData->u32MaxBlkEraseEM1));
		printf ("Average Block Erase for EM1 : %X\n",be32toh(pstMicronData->u32AvgBlkEraseEM1));
		printf ("Read Reclaim Count for EM1 : %X\n",be32toh(pstMicronData->u32ReadReclaimCntEM1));
#endif /* DEBUG */
	}

	/*Close the UFS file descriptor*/
	putUFSDiskFD(fd);
	return ret;
}

/*
 * Function : int32_t read_samsung_AutomotiveHealthDescriptor (struct samsung_automotive_health	*pstSamsungAutoHealthDesc)
 * Description : This function used to read Samsung Automotive health descriptors
 * Parameters :
 *		pstSamsungAutoHealthDesc	- 	Call be refference, this structure hold the Samsung Automotive health descriptors
 * Return :
 *		Success - 0
 *		Failure - -1
 */
int32_t read_samsung_AutomotiveHealthDescriptor (struct samsung_automotive_health	*pstSamsungAutoHealthDesc)
{
	int32_t 		fd;
	_Uint8t 		u8Buf [QUERY_DESC_MAX_SIZE] =	{0};

	/* Open UFS file descriptor */
	if ((fd = getUFSDiskFD()) == -1) 
	{ 
		printf( "Could not open: (%s)\n", strerror( errno ) );
		return -1;
	}

	/* Read Automotive health descriptor */
	if (ufs_read_desc (fd, 
						QUERY_DESC_IDN_HEALTH, 
						SAMSUNG_AUTOMOTIVE_HEALTH_DESC_INDEX, 
						0, u8Buf, QUERY_DESC_MAX_SIZE )!= EOK )
	{
		printf ("Error reading Automotive Health descriptor - status\n");
		putUFSDiskFD(fd);
		return -1;
	}
	
	memset(pstSamsungAutoHealthDesc,0,sizeof(struct samsung_automotive_health));
	memcpy(pstSamsungAutoHealthDesc,&u8Buf,sizeof(struct samsung_automotive_health));

	
#ifdef DEBUG
	printf("[Automotive Health Desc] bLength = 0x%x \n",pstSamsungAutoHealthDesc->u8bLength);
	printf("[Automotive Health Desc] bDescriptorIDN = 0x%x \n",(pstSamsungAutoHealthDesc->u8bDescriptorIDN));
	printf("[Automotive Health Desc] dMlcMaxEraseCycle = 0x%x \n",be32toh(pstSamsungAutoHealthDesc->u32dMlcMaxEraseCycle));
	printf("[Automotive Health Desc] dMlcAvgEraseCycle = %2.2f \n",be32toh(pstSamsungAutoHealthDesc->u32dMlcAvgEraseCycle)/(double)100);
	printf("[Automotive Health Desc] dMlcMinEraseCycle = 0x%x \n",be32toh(pstSamsungAutoHealthDesc->u32dMlcMinEraseCycle));
	printf("[Automotive Health Desc] dSlcMaxEraseCycle = 0x%x \n",be32toh(pstSamsungAutoHealthDesc->u32dSlcMaxEraseCycle));
	printf("[Automotive Health Desc] dSlcAvgEraseCycle = %2.2f \n",be32toh(pstSamsungAutoHealthDesc->u32dSlcAvgEraseCycle)/(double)100);
	printf("[Automotive Health Desc] dSlcMinEraseCycle = 0x%x \n",be32toh(pstSamsungAutoHealthDesc->u32dSlcMinEraseCycle));
	printf("[Automotive Health Desc] dDeviceLifeTime = 0x%x \n",be32toh(pstSamsungAutoHealthDesc->u32dDeviceLifeTime));
	printf("[Automotive Health Desc] dRemainReservedBlock = 0x%x \n",be32toh(pstSamsungAutoHealthDesc->u32dRemainReservedBlock));
	printf("[Automotive Health Desc] dReadReclaimCount = 0x%x \n",be32toh(pstSamsungAutoHealthDesc->u32dReadReclaimCount));
	printf("[Automotive Health Desc] dHostWrittenDataSize = 0x%x \n",be32toh(pstSamsungAutoHealthDesc->u32dHostWrittenDataSize));
	printf("[Automotive Health Desc] dDeviceFFUStatus = 0x%x \n\n",be32toh(pstSamsungAutoHealthDesc->u32dDeviceFFUStatus));
#endif /* DEBUG */

	/*Close the UFS file descriptor*/
	putUFSDiskFD(fd);

	return 0;
}

/*
 * Function : int32_t read_samsung_OSVReport (struct sumsung_OSV_report	*pstOSVReport)
 * Description : This function used to read Samsung OSV information
 * Parameters :
 *		pstOSVReport	- 	Call be refference, this structure hold the Samsung OSV Report
 * Return :
 *		Success - 0
 *		Failure - -1
 */
int32_t read_samsung_OSVReport (struct sumsung_OSV_report	*pstOSVReport)
{
	int32_t 		fd;
	_Uint8t 		u8Buf [QUERY_DESC_MAX_SIZE] =	{0},
    	 			u8OSVReportCmdBlk[SAMSUNG_OSV_REPORT_CMD_LEN] ={0};

	/* Open UFS file descriptor */
	if ((fd = getUFSDiskFD()) == -1) 
	{ 
		printf( "Could not open: (%s)\n", strerror( errno ) );
		return -1;
	}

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
		putUFSDiskFD(fd);
		return -1;
	}
	else
	{	
		memset(pstOSVReport,0,sizeof(struct sumsung_OSV_report));
		memcpy(pstOSVReport,&u8Buf,sizeof(struct sumsung_OSV_report));
#ifdef DEBUG
		printf("[OSV Report] Length : 0x%x\n",be32toh(pstOSVReport->u32Legth));
		printf("[OSV Report] Desc Type : 0x%x\n",pstOSVReport->u8DescriptorType);
		printf("[OSV Report] UECC Error : 0x%x\n",be32toh(pstOSVReport->u32UECCError));
		printf("[OSV Report] Meta Data Corruption : 0x%x\n",be32toh(pstOSVReport->u32MeteDataCorruption));
		printf("[OSV Report] RunTime BB Limit Over : 0x%x\n",be32toh(pstOSVReport->u32RuntimeBBLimitOver));
		printf("[OSV Report] Total Data Written(Unit 100MB): 0x%x\n",be32toh(pstOSVReport->u32TotalWrittenData));
		printf("[OSV Report] NAND VCC Power Drop Count: 0x%x\n\n",be32toh(pstOSVReport->u32PowerDropCnt)); 	
#endif /* DEBUG */
	}

	/*Close the UFS file descriptor*/
	putUFSDiskFD(fd);
	return 0;
}

/*
 * Function : int32_t read_samsung_NANDInfo (struct samsung_nand_info *pstNANDInfo)
 * Description : This function used to read Samsung NAND health information
 *				 This includes the password protection and the PASSWORD was set once and can't be changed
 * Parameters :
 *		pstNANDInfo	- 	Call be refference, this structure hold the Samsung NAND information 
 * Return :
 *		Success - 0
 *		Failure - -1
 */
int32_t read_samsung_NANDInfo (struct samsung_nand_info *pstNANDInfo)
{
	int32_t 		fd;
	_Uint8t 		u8Buf [QUERY_DESC_MAX_SIZE] =	{0};
    _Uint8t 		u8NandInfoCmdBlk[SAMSUNG_NAND_INFO_CMD_LEN] ={0};
	_Uint8t			u8VendorModeEntryCmdBlk [SAMSUNG_VENDOR_MODE_CMD_LEN] =
												{SAMSUNG_VENDOR_MODE_UPIU_OPCODE,
												SAMSUNG_ENTRY_VENDOR_MODE_VENDOR_OPCODE},
					u8VendorModeExitCmdBlk [SAMSUNG_VENDOR_MODE_CMD_LEN] =
											{SAMSUNG_VENDOR_MODE_UPIU_OPCODE,
											SAMSUNG_EXIT_VENDOR_MODE_VENDOR_OPCODE},
					u8SetPassword [SAMSUNG_VENDOR_MODE_CMD_LEN] = 
											{SAMSUNG_VENDOR_MODE_UPIU_OPCODE,
											0x03,0xDE,0xAD,0xBE,0xEB};
	/* Open UFS file descriptor */
	if ((fd = getUFSDiskFD()) == -1) 
	{ 
		printf( "Could not open: (%s)\n", strerror( errno ) );
		return -1;
	}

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
		putUFSDiskFD(fd);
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
		putUFSDiskFD(fd);
		return -1;
		
	}
	memset(pstNANDInfo,0,sizeof(struct samsung_nand_info));
	memcpy(pstNANDInfo,&u8Buf,sizeof(struct samsung_nand_info));
#ifdef DEBUG
	printf("[NAND Info] Length : 0x%x\n",be32toh(pstNANDInfo->u32Legth));
	printf("[NAND Info] Desc Type : 0x%x\n",pstNANDInfo->u8DescriptorType);
	printf("[NAND Info] SLC Max Erase CycleType : 0x%x\n",be32toh(pstNANDInfo->u32SLCMaxEraseCycle));
	printf("[NAND Info] SLC Min Erase CycleType : 0x%x\n",be32toh(pstNANDInfo->u32SLCMinEraseCycle));
	printf("[NAND Info] SLC Avg Erase CycleType : 0x%x\n",be32toh(pstNANDInfo->u32SLCAvgEraseCycle));
	printf("[NAND Info] MLC Max Erase CycleType : 0x%x\n",be32toh(pstNANDInfo->u32MLCMaxEraseCycle));
	printf("[NAND Info] MLC Min Erase CycleType : 0x%x\n",be32toh(pstNANDInfo->u32MLCMinEraseCycle));
	printf("[NAND Info] MLC Avg Erase CycleType : 0x%x\n",be32toh(pstNANDInfo->u32MLCAvgEraseCycle));
	printf("[NAND Info] Read Reclaim Count : 0x%x\n",be32toh(pstNANDInfo->u32ReadReclaimCount));
	printf("[NAND Info] Initial Bad Block : 0x%x\n",be32toh(pstNANDInfo->u32InitialBBCnt));
	printf("[NAND Info] RunTime Bad Block : 0x%x\n",be32toh(pstNANDInfo->u32RunTimeBB));
	printf("[NAND Info] Remain Reserved Block : 0x%x\n",be32toh(pstNANDInfo->u32RemainRservedBlk));
	printf("[NAND Info] Total Data Written(Unit 100MB) : 0x%x\n",be32toh(pstNANDInfo->u32TotalWrittenData));
	printf("[NAND Info] F-Device Init Success : 0x%x\n",be32toh(pstNANDInfo->u32TotalInitSuccess));
	printf("[NAND Info] Firmware Success Count : 0x%x\n\n",be32toh(pstNANDInfo->u32FWUpdateCnt));
#endif /* DEBUG */

	/* Exit from the vendor mode */
	if (0 != send_scsi_cmd_upiu (u8VendorModeExitCmdBlk,
								sizeof(u8VendorModeExitCmdBlk),
								fd,
								NULL,
								0,
								10,1))

	{
		printf ("SAMSUNG EXIT Into Vendor Mode\n");			
		putUFSDiskFD(fd);
		return -1;
		
	}	
	printf("Exit Vendor Mode\n");

	/*Close the UFS file descriptor*/
	putUFSDiskFD(fd);
	return 0;
}

/*
 * Function : int32_t read_toshiba_health_data (struct toshiba_vendor_info *pstToshibaVendorInfo)
 * Description : This function used to read Toshiba health information
 * Parameters :
 *		pstToshibaVendorInfo 	- 	Call be refference, this structure hold the toshiba health information 
 * Return :
 *		Success - 0
 *		Failure - -1
 */
int32_t read_toshiba_health_data (struct toshiba_vendor_info *pstToshibaVendorInfo)
{
	_Uint8t 						u8VPDBuf [TOSHIBA_VPD_ALLOCATION_LEN] =	{0};
	_Uint8t 						u8NandInfoCmdBlk [TOSHIBA_VPD_CMD_UPIU_SIZE] = {TOSHIBA_VPD_UPIU_OPCODE};
	int32_t							fd;

	/* Open UFS file descriptor */
	if ((fd = getUFSDiskFD()) == -1) 
	{ 
		printf( "Could not open: (%s)\n", strerror( errno ) );
		return -1;
	}

	u8NandInfoCmdBlk [1] = (TOSHIBA_VPD_D0_PAGE_CODE_PASSWORD << 2)|TOSHIBA_VPD_EVPD_EN;
	u8NandInfoCmdBlk [2] = TOSHIBA_VPD_D0_PAGE_CODE;
	u8NandInfoCmdBlk [3] = (TOSHIBA_VPD_ALLOCATION_LEN >> 8) & 0xFF;
	u8NandInfoCmdBlk [4] = TOSHIBA_VPD_ALLOCATION_LEN & 0xFF;
	u8NandInfoCmdBlk [5] = 0;
	
	/*Read Health data VPD0*/
	if (0 != send_scsi_cmd_upiu (u8NandInfoCmdBlk,
								sizeof(u8NandInfoCmdBlk),
								fd,
								u8VPDBuf,
								sizeof(u8VPDBuf),
								10,0))
	{
		printf ("TOSHIBA VPD0 Read Fail\n");
		return -1;
	}
	else
	{	
		memcpy(&pstToshibaVendorInfo->vpd_d0,&u8VPDBuf,sizeof(struct toshiba_vpd_D0_response));
#ifdef DEBUG
		printf("[VPD D0] UPIU Opcode : 0x%x\n",pstToshibaVendorInfo->vpd_d0.u8Opcode); 
		printf("[VPD D0] Page Code : 0x%x\n",pstToshibaVendorInfo->vpd_d0.u8PageCode);
		printf("[VPD D0] Page Length : 0x%x \n",be16toh(pstToshibaVendorInfo->vpd_d0.u16PageLen));
		printf("[VPD D0] EM Erase Count Max : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32MaxEraseCountSLC));
		printf("[VPD D0] EM Erase Count Min : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32MinEraseCountSLC));
		printf("[VPD D0] EM Erase Count Avg : %2.2f\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32AvgEraseCountSLC)/(double)100);
		printf("[VPD D0] Normal Memory Erase Count Max : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32MaxEraseCountEM));
		printf("[VPD D0] Normal Memory Erase Count Min : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32MinEraseCountEM));
		printf("[VPD D0] Normal Memory Erase Count Avg : %2.2f\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32AvgEraseCountEM)/(double)100);
		printf("[VPD D0] Managed Blks : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32ManagedBlocks));
		printf("[VPD D0] Total Erase count EM  : 0x%llx\n",(_Uint64t)be64toh(pstToshibaVendorInfo->vpd_d0.u64TotalEraseCntSLC));
		printf("[VPD D0] Total Erase count Noram  : 0x%llx\n",(_Uint64t)be64toh(pstToshibaVendorInfo->vpd_d0.u64TotalEraseCntMLC));
		printf("[VPD D0] Total Written Bytes(Unit 100MB) : 0x%llx\n",(_Uint64t)be64toh(pstToshibaVendorInfo->vpd_d0.u64TotalWriteAmount));
		printf("[VPD D0] Total Read Bytes(Unit 100MB) : 0x%llx\n",(_Uint64t)be64toh(pstToshibaVendorInfo->vpd_d0.u64TotalReadAmount));
		printf("[VPD D0] Sudden Power-loss count : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32PowerOnRepair));
		printf("[VPD D0] Normal Power-down count : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32PowerOnCnt));
		printf("[VPD D0] Communication error count(M-PHY) : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32CommunicationErrors));
		printf("[VPD D0] ERR Error count : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32ECCErrCnt));
		printf("[VPD D0] ERR Error rate : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32ECCErrRate));
		printf("[VPD D0] Spare blocks : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32SpareBlks));
		printf("[VPD D0] Retired blocks : 0x%x\n\n",be32toh(pstToshibaVendorInfo->vpd_d0.u32RetiredBlks));
#endif /* DEBUG */
	}

	memset (u8VPDBuf,0,TOSHIBA_VPD_ALLOCATION_LEN);
	u8NandInfoCmdBlk [2] = TOSHIBA_VPD_D1_PAGE_CODE;
	/*Read Health data VPD1*/
	if (0 != send_scsi_cmd_upiu (u8NandInfoCmdBlk,
								sizeof(u8NandInfoCmdBlk),
								fd,
								u8VPDBuf,
								sizeof(u8VPDBuf),
								10,0))
	{
		printf ("TOSHIBA VPD1 Read Fail\n");
		return -1;
	}
	else
	{
		memcpy(&pstToshibaVendorInfo->vpd_d1,&u8VPDBuf,sizeof(struct toshiba_vpd_D1_response));
#ifdef DEBUG
		printf("[VPD D1] UPIU Opcode : 0x%x\n",pstToshibaVendorInfo->vpd_d1.u8Opcode);	
		printf("[VPD D1] Page Code : 0x%x\n",pstToshibaVendorInfo->vpd_d1.u8PageCode);
		printf("[VPD D1] Page Length : 0x%x \n",be16toh(pstToshibaVendorInfo->vpd_d1.u16PageLen));
		printf("[VPD D1] Current Temperature : 0x%x\n",be32toh(pstToshibaVendorInfo->vpd_d1.u32CurrentTemperature));
		printf("[VPD D1] High Temperature Detection count : 0x%x\n\n",be32toh(pstToshibaVendorInfo->vpd_d1.u32HighTempDetectionCnt));
#endif /* DEBUG */
	}

	
	
	memset (u8VPDBuf,0,TOSHIBA_VPD_ALLOCATION_LEN); 	
	u8NandInfoCmdBlk [2] = TOSHIBA_VPD_D2_PAGE_CODE;	
	/*Read Health data VPD2*/
	if (0 != send_scsi_cmd_upiu (u8NandInfoCmdBlk,
								sizeof(u8NandInfoCmdBlk),
								fd,
								u8VPDBuf,
								sizeof(u8VPDBuf),
								10,0))
	{
		printf ("TOSHIBA VPD2 Read Fail\n");
		return -1;
	}
	else
	{
		memcpy(&pstToshibaVendorInfo->vpd_d2,&u8VPDBuf,sizeof(struct toshiba_vpd_D2_response));
#ifdef DEBUG
		printf("[VPD D2] UPIU Opcode : 0x%x\n",pstToshibaVendorInfo->vpd_d2.u8Opcode);	
		printf("[VPD D2] Page Code : 0x%x\n",pstToshibaVendorInfo->vpd_d2.u8PageCode);	
		printf("[VPD D2] Page Length : 0x%x \n",be16toh(pstToshibaVendorInfo->vpd_d2.u16PageLen));
		printf("[VPD D2] Unique ID :\n");
		for (i = 0; i < sizeof(pstToshibaVendorInfo->vpd_d2.u8UniqueID); i++)
		{
			printf("0x%02x ", pstToshibaVendorInfo->vpd_d2.u8UniqueID[i]);
			if((i%32)==31)
				printf("\n");
		}
		printf("\n");	
#endif /* DEBUG */
	}

	/*Close the UFS file descriptor*/
	putUFSDiskFD(fd);
	return 0;
}

/*
 * Function : int32_t read_ufsVendorName(_Uint8t *name)
 * Description : This function reads UFS device vendor name and 
 *				 fills it in the function Parameters
 * Parameters :
 *		name 	- 	Call be refference for vendor name
 * Return :
 *		Success - 0
 *		Failure - -1
 */
int32_t read_ufsVendorName(_Uint8t *name)
{
	int32_t		fd;
	_Uint8t		u8InqQueryCmdBlk[INQ_CMD_LEN] =	{INQ_CMD_CODE, 0, 0, 0, INQ_REPLY_LEN, 0},
    			u8InqBuff[INQ_REPLY_LEN] = {0},
				u8Vendor[INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_LEN+1]={0};

	/* Open UFS file descriptor */
	if ((fd = getUFSDiskFD()) == -1) 
	{ 
		printf( "Could not open: (%s)\n", strerror( errno ) );
		return -1;
	}

	/* Send UFS Query command and parse the vendor name */
	if (0 != send_scsi_cmd_upiu(u8InqQueryCmdBlk,sizeof(u8InqQueryCmdBlk),fd,u8InqBuff,sizeof(u8InqBuff),10,0))
	{
		printf( "CMD Falied - Dev Info:  (%s)\n", strerror( errno ) );
		return -1;
	}

	/* Get ASCII from BSD codes */
	s32GetAsciiBuf(INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_OFFSET,
					INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_LEN,
					u8InqBuff,
					u8Vendor,0);
	str_trim(u8Vendor);	
#ifdef DEBUG
	printf("Vendor Name: [%s]\n",u8Vendor);
#endif /* DEBUG */
	strcpy((char*)name,(const char*)u8Vendor);

	/*Close the UFS file descriptor*/
	putUFSDiskFD(fd);
	return 0;
}

/*
 * Function :  int32_t read_GetProductInfo(struct productInfo  *vendor)
 * Description : This function reads Product details by sending UFS query cmd
 * Parameters :
 *		vendor 	- 	product details
 * Return :
 *		Success - 0
 *		Failure - -1
 */
int32_t read_GetProductInfo(struct ufs_health	*vendor)
{
	int32_t		fd;
	_Uint8t		u8InqQueryCmdBlk[INQ_CMD_LEN] =	{INQ_CMD_CODE, 0, 0, 0, INQ_REPLY_LEN, 0},
    			u8InqBuff[INQ_REPLY_LEN] = {0},
				dev_desc [QUERY_DESC_MAX_SIZE] = {0};

	/* Open UFS file descriptor */
	if ((fd = getUFSDiskFD()) == -1) 
	{ 
		printf( "Could not open: (%s)\n", strerror( errno ) );
		return -1;
	}

	/* Send UFS Query command and parse the vendor name */
	if (0 != send_scsi_cmd_upiu(u8InqQueryCmdBlk,sizeof(u8InqQueryCmdBlk),fd,u8InqBuff,sizeof(u8InqBuff),10,0))
	{
		printf( "CMD Falied - Dev Info:  (%s)\n", strerror( errno ) );
		return -1;
	}

	/* Get ASCII from BSD codes */
	s32GetAsciiBuf(INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_OFFSET,
					INQUIRY_CMD_RESP_UFS_VENDOR_IDENTIFICATION_LEN,
					u8InqBuff,
					vendor->u8VendorName,0);
	s32GetAsciiBuf(INQUIRY_CMD_RESP_UFS_PRODUCT_IDENTIFICATION_OFFSET,
					INQUIRY_CMD_RESP_UFS_PRODUCT_IDENTIFICATION_LEN,
					u8InqBuff,
					vendor->u8productID,0);
	s32GetAsciiBuf(INQUIRY_CMD_RESP_UFS_PRODUCT_REV_LEVEL_OFFSET,
					INQUIRY_CMD_RESP_UFS_PRODUCT_REV_LEVEL_LEN,
					u8InqBuff,
					vendor->u8RevLevel,0);
	str_trim(vendor->u8VendorName);
	str_trim(vendor->u8productID);
	str_trim(vendor->u8RevLevel);
	
	/* Read Device descriptor to idendify the String descriptor index for OEM id and device serial number */
	if (QUERY_DESC_DEVICE_MAX_SIZE != s32ReadUfsInfo (READ_DEVICE_INFO,
											dev_desc,
											QUERY_DESC_DEVICE_MAX_SIZE))
	{
		printf ("ERR:Device Info Failed\n");
	}
	
	ufs_read_desc_string(fd,dev_desc[INQUIRY_CMD_RESP_UFS_OEM_ID_OFFSET],vendor->u8OemID,sizeof(vendor->u8OemID));
	ufs_read_desc_string(fd,dev_desc[INQUIRY_CMD_RESP_UFS_SERIAL_NO_OFFSET],vendor->u8SerialNo,sizeof(vendor->u8SerialNo));

#ifdef DEBUG
	printf("Vendor Name: [%s]\n",vendor->u8VendorName);
	printf("Product ID: [%s]\n",vendor->u8productID);
	printf("PRODUCT REVISION : [%s]\n",vendor->u8RevLevel);
	printf("OEM ID : %s\n",vendor->u8OemID);
	printf("Serial No : %s\n",vendor->u8SerialNo);
#endif /* DEBUG */

	/*Close the UFS file descriptor*/
	putUFSDiskFD(fd);
	return 0;
}

/*
 * Function : s32ReadUfsInfo (ufsInfo enDevOpt, uint8_t *pu8Buffer, int32_t s32Length)
 * Description : This function used to read descriptors and attributes from the UFS device
 * Parameters :
 *		enDevOpt 	- 	Type of the information
 *		pu8Buffer	- 	Buffer to fill up with register information 
 *		s32Length	-	Registers Length
 * Return :
 *		Success - Actual Requested Length (i.e return_value == s32Length)
 *		Failure - -1
*/
int32_t s32ReadUfsInfo (ufsRegisterType enDevOpt, uint8_t *pu8Buffer, int32_t s32Length)
{
	int32_t			status,fd;
	
	/* Open UFS file descriptor */
	if ((fd = getUFSDiskFD()) == -1) 
	{ 
		printf( "Could not open: (%s)\n", strerror(errno));
		return -1;
	}

	switch (enDevOpt)
	{
		case READ_DEVICE_INFO:
		{
			status = s32ReadDeviceDescriptor (fd, pu8Buffer, s32Length);
		}
			break;
		case READ_GEOMATRIC_INFO:
		{
			status = s32ReadDeviceGeometricDescriptor (fd, pu8Buffer, s32Length);
		}
			break;
		case READ_HEALTH_INFO:
		{
			status = s32ReadDeviceHealthDescriptor (fd, pu8Buffer, s32Length);
		}
			break;
		case READ_UIC_INFO:
		{
			status = s32ReadDeviceInterConnectDescriptor (fd, pu8Buffer, s32Length);
		}
			break;
		case READ_ATTRIBUTES:
		{
			status = s32ReadAttributes (fd, pu8Buffer, s32Length);
		}
			break;
		case READ_FLAGS:
		{
			status = s32ReadFlags (fd, pu8Buffer, s32Length);
		}
			break;
	}

	/*Close the UFS file descriptor*/
	putUFSDiskFD(fd);
	return status;
}

/*
 * Function : int get_ufs_health_monitor_data (	unsigned char *pUfsHealthInfo, 
 *									int s32BufferLength, 
 *									int *s32DevicesNo, 
 *									int s32IsBufferByteOrderBigEndien)
 * Description : This function reads all UFS health information and fill it in byte streams
 * Parameters :
 *		stUfsHealthInfo	-	Byte Stream buffer holds all UFS health information's.(Both JEDEC and vendor specific)
 *		s32BufferLength	-	Buffer Length
 *		s32DevicesNo	-	Number of UFS device connceted in the system
 *		s32IsBufferByteOrderBigEndien	-	It should be set to 1 if caller wants buffer data in Big endien format
 *Functionality:
 *		> Send command and identify the product details
 *		> Send command to read Health data given in JEDEC specification 
 *		> Send vendor specific command set and read vendor health data
 *		> All the data is copied into buffered shared by the caller(stUfsHealthInfo)
 *		> Decoding order is available in the link:
 *			https://inside-share-hosted-apps.bosch.com/DMS/GetDocumentService/Document.svc/GetDocumentURL?documentID=P01S037869-1628924616-1064
 *		> If more one UFS device connected in the system will notified  in the parameter s32DevicesNo,
 *		  if more than one UFS device connected, each device the health information's is append in the 
 *		  buffer stUfsHealthInfo
 * Return :
 *		Success - Amount of data copied into the Buffer
 *		Failure - -1
 */
int get_ufs_health_monitor_data (	unsigned char *pUfsHealthInfo, 
									int s32BufferLength, 
									int *s32DevicesNo, 
									int s32IsBufferByteOrderBigEndien)
{
	int32_t								ret = 0;
	uint8_t								health_desc [QUERY_DESC_MAX_SIZE] = {0};
	uint32_t							u32MicronPowerOnCnt;
	struct micron_health_offset 		stMicronData = {0};
	struct samsung_automotive_health	stSamsungAutoHealthDesc = {0};
	struct sumsung_OSV_report			stOSVReport = {0};
	struct samsung_nand_info			stNANDInfo = {0};
	struct toshiba_vendor_info 			stToshibaVendorInfo = {0};
	struct ufs_health 					stUfsHealthInfo = {0};

	if ((pUfsHealthInfo == NULL) || (s32BufferLength <= 0))
	{
		printf ("ERR:Invalid Aragument\n");
		ret|=-1;
	}
	else
	{
		if(NULL != s32DevicesNo)
			*s32DevicesNo = 1;

		stUfsHealthInfo.u8ByteStreamVersionNo = HEALTH_DATA_VERSION_NO;

		/* Read Health Descriptor */
		if (QUERY_DESC_HEALTH_MAX_SIZE != s32ReadUfsInfo (	READ_HEALTH_INFO,
															health_desc,
															QUERY_DESC_HEALTH_MAX_SIZE))
		{
			printf ("ERR:Health Info Failed\n");
			ret|=-1;
		}
		
		stUfsHealthInfo.u8bPreEOLInfo = health_desc[2];
		stUfsHealthInfo.u8bDeviceLifeTimeEstA = health_desc[3];
		stUfsHealthInfo.u8bDeviceLifeTimeEstB = health_desc[4];
		
		/* Read Product details, this includes vendor name, Product ID and device revision level */
		read_GetProductInfo(&stUfsHealthInfo);

		if (strlen((const char*)stUfsHealthInfo.u8VendorName))
		{
#ifdef DEBUG
			printf("Reading [%s] Health Data \n",stUfsHealthInfo.u8VendorName);
#endif /* DEBUG */
			if (NULL != strstr((const char*)stUfsHealthInfo.u8VendorName,MICRON_VENDOR_ID))
			{
				stUfsHealthInfo.u32dRefreshTotalCount 	=	s32IsBufferByteOrderBigEndien ? (*(uint32_t *)&health_desc[0x25]) : be32toh(*(uint32_t *)&health_desc[0x25]); 
				stUfsHealthInfo.u32dRefreshProgress		=	s32IsBufferByteOrderBigEndien ? (*(uint32_t *)&health_desc[0x29]) : be32toh(*(uint32_t *)&health_desc[0x29]);	
				if( 0 == read_micron_health_data (&stMicronData))
				{
					stUfsHealthInfo.u8ExhaustedLife4Normal 			= stMicronData.u8ExhaustedLife4Normal;
					stUfsHealthInfo.u8ExhaustLifeEM1 				= stMicronData.u8ExhaustLifeEM1;
					stUfsHealthInfo.u32SPORwriteFailCnt 			= s32IsBufferByteOrderBigEndien ? stMicronData.u32SPORwriteFailCnt : be32toh(stMicronData.u32SPORwriteFailCnt);
					stUfsHealthInfo.u32SPORCnt						= s32IsBufferByteOrderBigEndien ? stMicronData.u32SPORCnt : be32toh(stMicronData.u32SPORCnt);
					stUfsHealthInfo.u32ReadRetryCnt					= s32IsBufferByteOrderBigEndien ? stMicronData.u32ReadRetryCnt : be32toh(stMicronData.u32ReadRetryCnt);
					stUfsHealthInfo.u32TemperatureInfo				= s32IsBufferByteOrderBigEndien ? stMicronData.u32TemperatureInfo : be32toh(stMicronData.u32TemperatureInfo);
					stUfsHealthInfo.u32ReadDataSizeEM1In100MB		= s32IsBufferByteOrderBigEndien ? stMicronData.u32ReadDataSizeEM1In100MB : be32toh(stMicronData.u32ReadDataSizeEM1In100MB);
					stUfsHealthInfo.u32WrittenDataSizeEM1In100MB	= s32IsBufferByteOrderBigEndien ? stMicronData.u32WrittenDataSizeEM1In100MB : be32toh(stMicronData.u32WrittenDataSizeEM1In100MB);
					stUfsHealthInfo.u32ReadReclaimCntEM1			= s32IsBufferByteOrderBigEndien ? stMicronData.u32ReadReclaimCntEM1 : be32toh(stMicronData.u32ReadReclaimCntEM1);
					stUfsHealthInfo.u32InitCntWithPON				= s32IsBufferByteOrderBigEndien ? stMicronData.u32InitCntWithPON : be32toh(stMicronData.u32InitCntWithPON);
					stUfsHealthInfo.u32InitCntWithoutPON			= s32IsBufferByteOrderBigEndien ? stMicronData.u32InitCntWithoutPON : be32toh(stMicronData.u32InitCntWithoutPON);
					
					stUfsHealthInfo.u32MaxEraseCountSLC				= s32IsBufferByteOrderBigEndien ? stMicronData.u32MaxBlkEraseEM1 : be32toh(stMicronData.u32MaxBlkEraseEM1);
					stUfsHealthInfo.u32MinEraseCountSLC				= s32IsBufferByteOrderBigEndien ? stMicronData.u32MinBlkEraseEM1 : be32toh(stMicronData.u32MinBlkEraseEM1);
					stUfsHealthInfo.u32AvgEraseCountSLC				= s32IsBufferByteOrderBigEndien ? stMicronData.u32AvgBlkEraseEM1 : be32toh(stMicronData.u32AvgBlkEraseEM1);					 
					stUfsHealthInfo.u32NormalMemMaxEraseCycle		= s32IsBufferByteOrderBigEndien ? stMicronData.u32MaxBlkEraseCntTLC : be32toh(stMicronData.u32MaxBlkEraseCntTLC);
					stUfsHealthInfo.u32NormalMemMinEraseCycle		= s32IsBufferByteOrderBigEndien ? stMicronData.u32MinBlkEraseCntTLC : be32toh(stMicronData.u32MinBlkEraseCntTLC);
					stUfsHealthInfo.u32NormalMemAvgEraseCycle		= s32IsBufferByteOrderBigEndien ? stMicronData.u32AvgBlkEraseCntTLC : be32toh(stMicronData.u32AvgBlkEraseCntTLC);					 
					stUfsHealthInfo.u64TotalWriteAmount				= s32IsBufferByteOrderBigEndien ? stMicronData.u32WrittenDataSizeIn100MB : be32toh(stMicronData.u32WrittenDataSizeIn100MB);
					stUfsHealthInfo.u32RunTimeBBCnt					= s32IsBufferByteOrderBigEndien ? stMicronData.u16RunTimeBBCnt : be16toh(stMicronData.u16RunTimeBBCnt);
					stUfsHealthInfo.u32dRemainReservedBlock			= s32IsBufferByteOrderBigEndien ? stMicronData.u16SpareBlkCnt : be16toh(stMicronData.u16SpareBlkCnt);
					stUfsHealthInfo.u32PowerDropCnt					= s32IsBufferByteOrderBigEndien ? stMicronData.u32VDETCnt : be32toh(stMicronData.u32VDETCnt);
					stUfsHealthInfo.u32UECCCnt						= s32IsBufferByteOrderBigEndien ? stMicronData.u32UECCCnt : be32toh(stMicronData.u32UECCCnt);
					u32MicronPowerOnCnt								= be32toh(stMicronData.u32InitCntWithPON)+be32toh(stMicronData.u32InitCntWithoutPON);
					stUfsHealthInfo.u32PowerOnCnt					= s32IsBufferByteOrderBigEndien ? htobe32(u32MicronPowerOnCnt) : u32MicronPowerOnCnt;
					stUfsHealthInfo.u64TotalReadAmount				= s32IsBufferByteOrderBigEndien ? stMicronData.u32ReadDataSizeIn100MB : be32toh(stMicronData.u32ReadDataSizeIn100MB);
					stUfsHealthInfo.u32MeteDataCorruption			= s32IsBufferByteOrderBigEndien ? stMicronData.u16MetadataCorruption : be16toh(stMicronData.u16MetadataCorruption);
					stUfsHealthInfo.u32ReadReclaimCount				= s32IsBufferByteOrderBigEndien ? stMicronData.u32ReadReclaimCnt4TLC : be32toh(stMicronData.u32ReadReclaimCnt4TLC);
					stUfsHealthInfo.u32FactoryBBCnt					= s32IsBufferByteOrderBigEndien ? stMicronData.u16FactoryBBCnt : be16toh(stMicronData.u16FactoryBBCnt);
					
				}
				else
				{
					printf ("ERR: Micron Health Param Read Fail...\n");
					ret |=-1;
				}
			}
			else if (NULL != strstr((const char*)stUfsHealthInfo.u8VendorName,SAMSUNG_VENDOR_ID))
			{
				stUfsHealthInfo.u32dRefreshTotalCount =	s32IsBufferByteOrderBigEndien ? (*(uint32_t *)&health_desc[0x08]) : be32toh(*(uint32_t *)&health_desc[0x08]); 
				stUfsHealthInfo.u32dRefreshProgress	  =	s32IsBufferByteOrderBigEndien ? (*(uint32_t *)&health_desc[0x0C]) : be32toh(*(uint32_t *)&health_desc[0x0C]);	

				if (0 != read_samsung_AutomotiveHealthDescriptor(&stSamsungAutoHealthDesc))
				{
					printf ("ERR: Samsung Automotive Health Descriptor Read Fail...\n");
					ret |=-1;
				}
				
				if (0 != read_samsung_OSVReport (&stOSVReport))
				{
					printf ("ERR: Samsung OSV Report Read Fail...\n");
					ret |=-1;
				}

				if (0 != read_samsung_NANDInfo (&stNANDInfo))
				{
					printf ("ERR: Samsung NAND Info Read Fail...\n");
					ret |=-1;
				}
				
				stUfsHealthInfo.u32dDeviceLifeTime			= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dDeviceLifeTime : be32toh(stSamsungAutoHealthDesc.u32dDeviceLifeTime);
				stUfsHealthInfo.u32RunTimeBBLimitOver		= s32IsBufferByteOrderBigEndien ? stOSVReport.u32RuntimeBBLimitOver : be32toh(stOSVReport.u32RuntimeBBLimitOver);
				stUfsHealthInfo.u32RemainRservedBlk			= s32IsBufferByteOrderBigEndien ? stNANDInfo.u32RemainRservedBlk : be32toh(stNANDInfo.u32RemainRservedBlk);
				stUfsHealthInfo.u32dDeviceFFUStatus			= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dDeviceFFUStatus : be32toh(stSamsungAutoHealthDesc.u32dDeviceFFUStatus);
				stUfsHealthInfo.u32FWUpdateCnt				= s32IsBufferByteOrderBigEndien ? stNANDInfo.u32FWUpdateCnt : be32toh(stNANDInfo.u32FWUpdateCnt);

				stUfsHealthInfo.u32MaxEraseCountSLC			= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dSlcMaxEraseCycle : be32toh(stSamsungAutoHealthDesc.u32dSlcMaxEraseCycle);
				stUfsHealthInfo.u32MinEraseCountSLC			= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dSlcMinEraseCycle : be32toh(stSamsungAutoHealthDesc.u32dSlcMinEraseCycle);
				stUfsHealthInfo.u32AvgEraseCountSLC			= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dSlcAvgEraseCycle : be32toh(stSamsungAutoHealthDesc.u32dSlcAvgEraseCycle);
				stUfsHealthInfo.u32NormalMemMaxEraseCycle 	= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dMlcMaxEraseCycle : be32toh(stSamsungAutoHealthDesc.u32dMlcMaxEraseCycle);
				stUfsHealthInfo.u32NormalMemMinEraseCycle 	= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dMlcMinEraseCycle : be32toh(stSamsungAutoHealthDesc.u32dMlcMinEraseCycle);
				stUfsHealthInfo.u32NormalMemAvgEraseCycle 	= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dMlcAvgEraseCycle : be32toh(stSamsungAutoHealthDesc.u32dMlcAvgEraseCycle);
				stUfsHealthInfo.u64TotalWriteAmount			= s32IsBufferByteOrderBigEndien ? stOSVReport.u32TotalWrittenData : be32toh(stOSVReport.u32TotalWrittenData);
				stUfsHealthInfo.u32RunTimeBBCnt				= s32IsBufferByteOrderBigEndien ? stNANDInfo.u32RunTimeBB : be32toh(stNANDInfo.u32RunTimeBB);
				stUfsHealthInfo.u32dRemainReservedBlock		= s32IsBufferByteOrderBigEndien ? stSamsungAutoHealthDesc.u32dRemainReservedBlock : be32toh(stSamsungAutoHealthDesc.u32dRemainReservedBlock);
				stUfsHealthInfo.u32PowerDropCnt				= s32IsBufferByteOrderBigEndien ? stOSVReport.u32PowerDropCnt : be32toh(stOSVReport.u32PowerDropCnt);
				stUfsHealthInfo.u32UECCCnt					= s32IsBufferByteOrderBigEndien ? stOSVReport.u32UECCError : be32toh(stOSVReport.u32UECCError);
				stUfsHealthInfo.u32PowerOnCnt 				= s32IsBufferByteOrderBigEndien ? stNANDInfo.u32TotalInitSuccess : be32toh(stNANDInfo.u32TotalInitSuccess);
				stUfsHealthInfo.u64TotalReadAmount			= 0; // Not supported in SAMSUNG device
				stUfsHealthInfo.u32MeteDataCorruption 		= s32IsBufferByteOrderBigEndien ? stOSVReport.u32MeteDataCorruption : be32toh(stOSVReport.u32MeteDataCorruption);
				stUfsHealthInfo.u32ReadReclaimCount			= s32IsBufferByteOrderBigEndien ? stNANDInfo.u32ReadReclaimCount : be32toh(stNANDInfo.u32ReadReclaimCount);
				stUfsHealthInfo.u32FactoryBBCnt				= s32IsBufferByteOrderBigEndien ? stNANDInfo.u32InitialBBCnt : be32toh(stNANDInfo.u32InitialBBCnt);				
			}
			else if (NULL != strstr((const char*)stUfsHealthInfo.u8VendorName,TOSHIBA_VENDOR_ID))
			{
				stUfsHealthInfo.u32dRefreshTotalCount 	= s32IsBufferByteOrderBigEndien ? (*(uint32_t *)&health_desc[0x11]) :	be32toh(*(uint32_t *)&health_desc[0x11]); 
				stUfsHealthInfo.u32dRefreshProgress		= s32IsBufferByteOrderBigEndien ? (*(uint32_t *)&health_desc[0x15]) :	be32toh(*(uint32_t *)&health_desc[0x15]);

				if (0 != read_toshiba_health_data (&stToshibaVendorInfo))
				{
					printf ("ERR: Samsung Toshiba Health Read Fail...\n");					
					ret |=-1;
				}
				stUfsHealthInfo.u32ManagedBlocks			= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32ManagedBlocks : be32toh(stToshibaVendorInfo.vpd_d0.u32ManagedBlocks);
				stUfsHealthInfo.u64TotalEraseCntSLC			= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u64TotalEraseCntSLC : be64toh(stToshibaVendorInfo.vpd_d0.u64TotalEraseCntSLC);
				stUfsHealthInfo.u64TotalEraseCntMLC			= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u64TotalEraseCntMLC : be64toh(stToshibaVendorInfo.vpd_d0.u64TotalEraseCntMLC);
				stUfsHealthInfo.u32CommunicationErrors		= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32CommunicationErrors : be32toh(stToshibaVendorInfo.vpd_d0.u32CommunicationErrors);
				stUfsHealthInfo.u32ECCErrRate				= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32ECCErrRate : be32toh(stToshibaVendorInfo.vpd_d0.u32ECCErrRate);
				stUfsHealthInfo.u32CurrentTemperature		= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d1.u32CurrentTemperature : be32toh(stToshibaVendorInfo.vpd_d1.u32CurrentTemperature);
				stUfsHealthInfo.u32HighTempDetectionCnt		= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d1.u32HighTempDetectionCnt : be32toh(stToshibaVendorInfo.vpd_d1.u32HighTempDetectionCnt);
				memcpy(&stUfsHealthInfo.u8UniqueID,stToshibaVendorInfo.vpd_d2.u8UniqueID,sizeof(stUfsHealthInfo.u8UniqueID));

				stUfsHealthInfo.u32MaxEraseCountSLC			= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32MaxEraseCountSLC : be32toh(stToshibaVendorInfo.vpd_d0.u32MaxEraseCountSLC);
				stUfsHealthInfo.u32MinEraseCountSLC			= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32MinEraseCountSLC : be32toh(stToshibaVendorInfo.vpd_d0.u32MinEraseCountSLC);
				stUfsHealthInfo.u32AvgEraseCountSLC			= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32AvgEraseCountSLC : be32toh(stToshibaVendorInfo.vpd_d0.u32AvgEraseCountSLC);
				stUfsHealthInfo.u32NormalMemMaxEraseCycle 	= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32MaxEraseCountEM : be32toh(stToshibaVendorInfo.vpd_d0.u32MaxEraseCountEM);
				stUfsHealthInfo.u32NormalMemMinEraseCycle 	= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32MinEraseCountEM : be32toh(stToshibaVendorInfo.vpd_d0.u32MinEraseCountEM);
				stUfsHealthInfo.u32NormalMemAvgEraseCycle 	= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32AvgEraseCountEM : be32toh(stToshibaVendorInfo.vpd_d0.u32AvgEraseCountEM);
				stUfsHealthInfo.u64TotalWriteAmount			= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u64TotalWriteAmount : be64toh(stToshibaVendorInfo.vpd_d0.u64TotalWriteAmount);
				stUfsHealthInfo.u32RunTimeBBCnt				= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32RetiredBlks : be32toh(stToshibaVendorInfo.vpd_d0.u32RetiredBlks);
				stUfsHealthInfo.u32dRemainReservedBlock		= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32SpareBlks : be32toh(stToshibaVendorInfo.vpd_d0.u32SpareBlks);
				stUfsHealthInfo.u32PowerDropCnt				= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32PowerOnRepair : be32toh(stToshibaVendorInfo.vpd_d0.u32PowerOnRepair);
				stUfsHealthInfo.u32UECCCnt					= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32ECCErrCnt : be32toh(stToshibaVendorInfo.vpd_d0.u32ECCErrCnt);
				stUfsHealthInfo.u32PowerOnCnt 				= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u32PowerOnCnt : be32toh(stToshibaVendorInfo.vpd_d0.u32PowerOnCnt);
				stUfsHealthInfo.u64TotalReadAmount			= s32IsBufferByteOrderBigEndien ? stToshibaVendorInfo.vpd_d0.u64TotalReadAmount : be64toh(stToshibaVendorInfo.vpd_d0.u64TotalReadAmount);
				stUfsHealthInfo.u32MeteDataCorruption 		= 0;// Not supported in TOSHIBA device
				stUfsHealthInfo.u32ReadReclaimCount			= 0;// Not supported in TOSHIBA device
				stUfsHealthInfo.u32FactoryBBCnt				= 0;// Not supported in TOSHIBA device				
			}
			else
			{
				printf("ERR: Unknown Vendor:[%s]\n",stUfsHealthInfo.u8VendorName);				
				ret |=-1;
			}
		}
		else
		{
			printf("ERR:Vendor Name Identification Fail...\n");			
			ret|=-1;
		}

		if (sizeof(struct ufs_health) < s32BufferLength)
			s32BufferLength = sizeof(struct ufs_health);
		
		memcpy (pUfsHealthInfo, &stUfsHealthInfo, s32BufferLength);

		if (ret == 0)
			ret = s32BufferLength;
	}
	return ret;
}

