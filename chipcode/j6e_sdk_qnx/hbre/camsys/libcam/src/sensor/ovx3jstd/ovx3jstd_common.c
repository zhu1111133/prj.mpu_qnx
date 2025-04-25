#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/mman.h>
#include <string.h>

#include "cam_common.h"
#include "../../inc/legacy/camera_legacy.h"

#define SCCBS_RETRY_TIME            (4)
#define Chip_PAGE_SIZE              (32)
#define X3J_PAGE_SIZE                Chip_PAGE_SIZE
#define SF_PAGE_SIZE                0x100
#define SECT_SIZE                   (4*1024)
#define Chip_HOSTCMD_START_ADDR     0x9000
#define X3J_HOSTCMD_START_ADDR      Chip_HOSTCMD_START_ADDR
#define HOSTCMD_SF_RD_ADDR          0x9300
#define HOSTCMD_STATUS_DONE         0x99
#define MODE_RAM_SPI         0x01

enum BurnToolErrorCode
{
    ERROR_CODE_OK = 0,
    ERROR_CODE_INITRAM = 1001,
    ERROR_CODE_WRITE_BURN_FW,
    ERROR_CODE_RUN_RAM,
    ERROR_CODE_WRITE_FW_BIN,
    ERROR_CODE_CHECK_SPI_DATA,
    ERROR_CODE_SPI_PROTECT,
    ERROR_CODE_FAIL,
};

unsigned int send_host_cmd_chip(sensor_info_t *sensor_info, unsigned char *pBuf, unsigned int size, unsigned int data_start)
{
    unsigned int   nPageAddr = 0;
    unsigned char  nValue[2];
    unsigned short j = 0;
    unsigned char nSegment = 0;
    unsigned char nTryTime = 0;

    //send host command
    for (j = 0; j < size; j += Chip_PAGE_SIZE) {
        nSegment = ((size - j) >= Chip_PAGE_SIZE) ? Chip_PAGE_SIZE : (size - j);
        nPageAddr = (data_start + j);
        hb_vin_i2c_write_block_reg16(sensor_info->bus_num, sensor_info->sensor_addr, nPageAddr, (const char *)(pBuf + j), nSegment);
    }

    unsigned short offset = 0x1760;
    unsigned char value = 0x01;
    hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, offset, value);

    nTryTime = 0;
    nValue[0] = 0x00;
    offset = 0x1780;
    nValue[0] = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, offset);

    while (nValue[0] != HOSTCMD_STATUS_DONE) {
        usleep(10 * 1000);//delay 10ms
        nValue[0] = 0x00;
        nValue[0] = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, offset);
        nTryTime++;
        if(nTryTime >= 100)
            return ERROR_CODE_FAIL;
    }
    return ERROR_CODE_OK;
}

void get_data_from_device_chip(sensor_info_t *sensor_info, unsigned char *pBuf, unsigned int size)
{
    unsigned int   nPageAddr = 0;
    unsigned short j = 0;
    unsigned char nSegment = 0;

    for (j = 0; j < size; j += Chip_PAGE_SIZE) {
        nSegment = ((size - j) >= Chip_PAGE_SIZE) ? Chip_PAGE_SIZE : (size - j);
        nPageAddr = HOSTCMD_SF_RD_ADDR + j;
        hb_vin_i2c_read_block_reg16(sensor_info->bus_num, sensor_info->sensor_addr, nPageAddr, (pBuf + j), nSegment);
    }
    return;
}

unsigned int get_eeprom_chip(sensor_info_t *sensor_info, unsigned int nSect, unsigned int nFWoffset, unsigned char *pBuf)
{
    unsigned int   j = 0;
    unsigned short nSegment = 0;
    unsigned char pCmdBuf[512];

    for (j = 0; j < nSect; j += SF_PAGE_SIZE) {
        nSegment = ((nSect - j) >= SF_PAGE_SIZE) ? SF_PAGE_SIZE : (nSect - j);

        pCmdBuf[0] = 0x00;
        pCmdBuf[1] = 0x00;
        pCmdBuf[2] = 0x81;
        pCmdBuf[3] = 0x00;
        pCmdBuf[4] = 0x00;
        pCmdBuf[5] = 0x0E;
        pCmdBuf[6] = 0x12;
        pCmdBuf[7] = ((nFWoffset + j) >> 16) & 0xff;
        pCmdBuf[8] = ((nFWoffset + j) >> 8) & 0xff;
        pCmdBuf[9] = ((nFWoffset + j) >> 0) & 0xff;
        pCmdBuf[10] = (nSegment >> 8) & 0xff;
        pCmdBuf[11] = (nSegment >> 0) & 0xff;

        if (ERROR_CODE_OK != send_host_cmd_chip(sensor_info, pCmdBuf, (12), Chip_HOSTCMD_START_ADDR)) {
            return ERROR_CODE_FAIL;
        } else {
            get_data_from_device_chip(sensor_info, (pBuf + j), nSegment);
        }
        usleep(10 * 1000); //delay 10ms
    }
    return ERROR_CODE_OK;
}
