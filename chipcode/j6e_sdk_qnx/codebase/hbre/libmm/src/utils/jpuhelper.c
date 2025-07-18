/*
 * Copyright (c) 2018, Chips&Media
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 * list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "regdefine.h"
#include "jpuapi.h"
#include "jpuapifunc.h"
#include "jputable.h"
#include "vdi/vdi_osal.h"
#include "main_helper.h"

// Figure A.6 - Zig-zag sequence of quantized DCT coefficients
const int InvScanTable[64] = {
    0,  1,  5,  6, 14, 15, 27, 28,
    2,  4,  7, 13, 16, 26, 29, 42,
    3,  8, 12, 17, 25, 30, 41, 43,
    9, 11, 18, 24, 31, 40, 44, 53,
    10, 19, 23, 32, 39, 45, 52, 54,
    20, 22, 33, 38, 46, 51, 55, 60,
    21, 34, 37, 47, 50, 56, 59, 61,
    35, 36, 48, 49, 57, 58, 62, 63
};

const int ScanTable[64] = {
    0,  1,  8, 16,  9,  2,  3, 10,
    17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34,
    27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36,
    29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46,
    53, 60, 61, 54, 47, 55, 62, 63
};

/******************************************************************************
DPB Image Data Control
******************************************************************************/
#define MAX_ROW_IN_MCU  8
#if 0
static void TiledToLinear(Uint8* pSrc, Uint8* pDst, Uint32 width, Uint32 height, Uint32 cWidth, Uint32 cHeight, Uint32 lineWidth)
{
    Uint32 picX, picY;
    Uint32 yuvAddr     = 0;
    Uint32 convAddr    = 0;
    Uint32 chromaBase  = 0;
    Uint32 row    = 0;
    Uint32 col    = 0;
    Uint32 ncols  = width / lineWidth;

    // Luma data.
    for (picY = 0; picY < height; picY++) {
        for (picX = 0; picX < width; picX += lineWidth) {
            convAddr = ((picY/MAX_ROW_IN_MCU)*MAX_ROW_IN_MCU*width) + (row*width) + col*lineWidth;
            memcpy(pDst + convAddr, pSrc + yuvAddr, lineWidth);
            yuvAddr += lineWidth;
            row++;
            row %= 8;
            if (row == 0) col++;
            col %= ncols;
        }
    }
    chromaBase = convAddr + lineWidth; // add last line

    // Chroma data.
    // lineWidth*2. only support Cb Cr interleaved format.
    lineWidth *= 2;
    col = row = 0;
    convAddr = 0;
    ncols = cWidth / lineWidth;
    for (picY = 0; picY < cHeight; picY++) {
        for (picX = 0; picX < cWidth; picX += lineWidth) {
            convAddr = ((picY/MAX_ROW_IN_MCU)*MAX_ROW_IN_MCU*cWidth) + (row*cWidth) + col*lineWidth;
            memcpy(pDst + chromaBase + convAddr, pSrc + yuvAddr, lineWidth);
            yuvAddr += lineWidth;
            row++;
            row %= 8;
            if (row == 0) col++;
            col %= ncols;
        }
    }
}
#endif

/******************************************************************************
JPEG specific Helper
******************************************************************************/
static int GetTblElement(FILE *fp, char *str)
{
    while (1) {
        if (fgets(str, 256, fp) == NULL)
            return 0;
        if ((str[0] != ';') && (str[0] != '/'))
            break;
    }
    return 1;
}

static int ParseHuffmanTable(FILE * fp, EncMjpgParam *param, int prec)
{
    char sLine[258] = {0,};
    unsigned int h[8] = {0,};
    BYTE *huffBit;
    BYTE *huffVal;
    int i, j;

    int max_ac = 162;
    if (prec)
        max_ac = 256;

    huffBit = param->huffBits[DC_TABLE_INDEX0];
    huffVal = param->huffVal[DC_TABLE_INDEX0];

    for (i=0; i<2; i++) // Luma DC BitLength
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);

        for (j=0; j<8; j++)
            *huffBit++ = (BYTE)h[j];
    }

    for (i=0; i<(16/8); i++) // Luma DC HuffValue
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);

        for (j=0; j<8; j++)
            *huffVal++ = (BYTE)h[j];
    }

    huffBit = param->huffBits[AC_TABLE_INDEX0];
    huffVal = param->huffVal[AC_TABLE_INDEX0];

    for (i=0; i<(16/8); i++) // Luma AC BitLength
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<8; j++)
            *huffBit++ = (BYTE)h[j];
    }
    for (i=0; i<(max_ac/8); i++) // Luma AC HuffValue
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<8; j++)
            *huffVal++ = (BYTE)h[j];
    }

    if (!prec){
        if (GetTblElement(fp, sLine) == 0)
            return 0;
        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<2; j++)
            *huffVal++ = (BYTE)h[j];
    }

    huffBit = param->huffBits[DC_TABLE_INDEX1];
    huffVal = param->huffVal[DC_TABLE_INDEX1];

    for (i=0; i<(16/8); i++) // Chroma DC BitLength
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<8; j++)
            *huffBit++ = (BYTE)h[j];
    }

    for (i=0; i<(16/8); i++) // Chroma DC HuffValue
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<8; j++)
            *huffVal++ = (BYTE)h[j];
    }

    huffBit = param->huffBits[AC_TABLE_INDEX1];
    huffVal = param->huffVal[AC_TABLE_INDEX1];

    for (i=0; i<(16/8); i++) // Chroma AC BitLength
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<8; j++)
            *huffBit++ = (BYTE)h[j];
    }

    for (i=0; i<(max_ac/8); i++) // Luma AC HuffValue
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<8; j++)
            *huffVal++ = (BYTE)h[j];
    }

    if (!prec){
        if (GetTblElement(fp, sLine) == 0)
            return 0;
        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<2; j++)
            *huffVal++ = (BYTE)h[j];
    }

    return 1;
}

static int ParseQMatrix(FILE * fp, EncMjpgParam *param)
{
    char sLine[256] = {0,};
    int i,j;
    unsigned int h[8] = {0,};
    short temp_dc[64], temp_ac[64];
    short *qTable_dc, *qTable_ac, *qTable;

    qTable = temp_dc;
    for (i=0; i < (64/8); i++)
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<8; j++){
            if (param->lumaQ12bit == TRUE)
                *qTable++ = h[j] & 0xffff;
            else
                *qTable++ = h[j] & 0x00ff;
        }
    }

    qTable = temp_ac;
    for (i=0; i < (64/8); i++)
    {
        if (GetTblElement(fp, sLine) == 0)
            return 0;

        memset(h, 0x00, 8*sizeof(unsigned int));
        sscanf(sLine, "%x %x %x %x %x %x %x %x", &h[0], &h[1], &h[2], &h[3], &h[4], &h[5], &h[6], &h[7]);
        for (j=0; j<8; j++){
            if (param->chromaQ12bit == TRUE)
                *qTable++ = h[j] & 0xffff;
            else
                *qTable++ = h[j] & 0x00ff;
        }
    }

    qTable_dc = param->qMatTab[DC_TABLE_INDEX0];
    qTable_ac = param->qMatTab[AC_TABLE_INDEX0];

    for (i=0; i < 64; i++)
    {
        qTable_dc[InvScanTable[i]] = temp_dc[i];
        qTable_ac[InvScanTable[i]] = temp_ac[i];
    }

    memcpy(param->qMatTab[DC_TABLE_INDEX1], param->qMatTab[DC_TABLE_INDEX0], 64*sizeof(short));
    memcpy(param->qMatTab[AC_TABLE_INDEX1], param->qMatTab[AC_TABLE_INDEX0], 64*sizeof(short));
    return 1;
}


static int GetJpgHuffTable(char *huffFileName, EncMjpgParam *param, int prec)
{
    char huffFilePath[256];
    FILE *huffFp = NULL;
    if (huffFileName[0] != 0) {
        strcpy(huffFilePath, huffFileName);
        huffFp = fopen(huffFilePath, "rt");
        if (huffFp == NULL) {
            JLOG( ERR, "Can't open Huffman Table file %s \n", huffFilePath);
            return 0;
        }
        ParseHuffmanTable(huffFp, param, prec);
        fclose(huffFp);
    }
    else {
        if (prec){
            memcpy(param->huffBits[DC_TABLE_INDEX0], lumaDcBits_ES, 16);	// Luma DC BitLength
            memcpy(param->huffVal[DC_TABLE_INDEX0], lumaDcValue_ES, 16);	// Luma DC HuffValue
            memcpy(param->huffBits[AC_TABLE_INDEX0], lumaAcBits_ES, 16);	// Luma DC BitLength
            memcpy(param->huffVal[AC_TABLE_INDEX0], lumaAcValue_ES, 256);	// Luma DC HuffValue
            memcpy(param->huffBits[DC_TABLE_INDEX1], chromaDcBits_ES, 16);	// Chroma DC BitLength
            memcpy(param->huffVal[DC_TABLE_INDEX1], chromaDcValue_ES, 16);	// Chroma DC HuffValue
            memcpy(param->huffBits[AC_TABLE_INDEX1], chromaAcBits_ES, 16);	// Chroma AC BitLength
            memcpy(param->huffVal[AC_TABLE_INDEX1], chromaAcValue_ES, 256); // Chorma AC HuffValue
        } else {
            memcpy(param->huffBits[DC_TABLE_INDEX0], lumaDcBits, 16);	// Luma DC BitLength
            memcpy(param->huffVal[DC_TABLE_INDEX0], lumaDcValue, 16);	// Luma DC HuffValue
            memcpy(param->huffBits[AC_TABLE_INDEX0], lumaAcBits, 16);	// Luma DC BitLength
            memcpy(param->huffVal[AC_TABLE_INDEX0], lumaAcValue, 162);	// Luma DC HuffValue
            memcpy(param->huffBits[DC_TABLE_INDEX1], chromaDcBits, 16);	// Chroma DC BitLength
            memcpy(param->huffVal[DC_TABLE_INDEX1], chromaDcValue, 16);	// Chroma DC HuffValue
            memcpy(param->huffBits[AC_TABLE_INDEX1], chromaAcBits, 16);	// Chroma AC BitLength
            memcpy(param->huffVal[AC_TABLE_INDEX1], chromaAcValue, 162); // Chorma AC HuffValue
        }
    }

    return 1;
}

static int GetJpgQMatrix(char *qMatFileName, EncMjpgParam *param)
{
    char qMatFilePath[256];
    FILE *qMatFp = NULL;
    int i;

    if ( qMatFileName[0] != 0 ) {
        strcpy(qMatFilePath, qMatFileName);
        qMatFp = fopen(qMatFilePath, "rt" );
        if ( !qMatFp ) {
            JLOG(ERR, "Can't open Q Matrix file %s \n", qMatFilePath);
            return 0;
        }
        ParseQMatrix(qMatFp, param);
        fclose(qMatFp);
    }
    else {
        // Rearrange and insert pre-defined Q-matrix to deticated variable.
        for (i=0; i<64; i++){
            if (param->extendedSequence){
                param->qMatTab[DC_TABLE_INDEX0][InvScanTable[i]] = lumaQ2_ES[i] & 0xffff;
                param->qMatTab[DC_TABLE_INDEX1][InvScanTable[i]] = lumaQ2_ES[i] & 0xffff;
                param->qMatTab[AC_TABLE_INDEX0][InvScanTable[i]] = chromaBQ2_ES[i] & 0xffff;
                param->qMatTab[AC_TABLE_INDEX1][InvScanTable[i]] = chromaBQ2_ES[i] & 0xffff;
            } else {
                param->qMatTab[DC_TABLE_INDEX0][InvScanTable[i]] = std_luminance_quant_tbl[i] & 0x00ff;
                param->qMatTab[DC_TABLE_INDEX1][InvScanTable[i]] = std_luminance_quant_tbl[i] & 0x00ff;
                param->qMatTab[AC_TABLE_INDEX0][InvScanTable[i]] = std_chrominance_quant_tbl[i] & 0x00ff;
                param->qMatTab[AC_TABLE_INDEX1][InvScanTable[i]] = std_chrominance_quant_tbl[i] & 0x00ff;
            }
        }
    }
    if (param->extendedSequence == TRUE) {
        /* CODAJ12 Constraint: The value of DC quantization should be greater or equal than 8. */
        /* FIXME: It might be wrong naming of DC_TABLE_INDEX and AC_TABLE_INDEX */
        if (param->qMatTab[DC_TABLE_INDEX0][0] < 8) {
            param->qMatTab[DC_TABLE_INDEX0][0] = 8;
        }
        if (param->qMatTab[AC_TABLE_INDEX0][0] < 8) {
            param->qMatTab[AC_TABLE_INDEX0][0] = 8;
        }
        if (param->qMatTab[DC_TABLE_INDEX1][0] < 8) {
            param->qMatTab[DC_TABLE_INDEX1][0] = 8;
        }
        if (param->qMatTab[AC_TABLE_INDEX1][0] < 8) {
            param->qMatTab[AC_TABLE_INDEX1][0] = 8;
        }
    }

    return 1;
}

//------------------------------------------------------------------------------
// ENCODE PARAMETER PARSE FUNCSIONS
//------------------------------------------------------------------------------
// Parameter parsing helper
static int GetValue(FILE *fp, char *para, char *value)
{
    char lineStr[256];
    char paraStr[256];
    fseek(fp, 0, SEEK_SET);

    while (1) {
        if (fgets(lineStr, 256, fp) == NULL)
            return 0;
        sscanf(lineStr, "%s %s", paraStr, value);
        if (paraStr[0] != ';') {
            if (strcmp(para, paraStr) == 0)
                return 1;
        }
    }
}

static int ParseJpgCfgFile(JPG_ENC_CFG * pEncCfg, char *FileName)
{
    FILE *Fp;
    char sLine[256] = {0, };
    int res = 0;

    Fp = fopen(FileName, "rt");
    if (Fp == NULL) {
        fprintf(stderr, "   > ERROR: File not exist <%s>, %d\n", FileName, errno);
        goto end;
    }

    // source file name
    if (GetValue(Fp, "YUV_SRC_IMG", sLine) == 0)
        goto end;
    sscanf(sLine, "%s", (char *)pEncCfg->SrcFileName);

    // frame format
    // 	; 0-planar, 1-NV12,NV16(CbCr interleave) 2-NV21,NV61(CbCr alternative)
    // 		; 3-YUYV, 4-UYVY, 5-YVYU, 6-VYUY, 7-YUV packed (444 only)
    if (GetValue(Fp, "FRAME_FORMAT", sLine) == 0)
        goto end;
    sscanf(sLine, "%d", &pEncCfg->FrmFormat);

    // width
    if (GetValue(Fp, "PICTURE_WIDTH", sLine) == 0)
        goto end;
    sscanf(sLine, "%d", &pEncCfg->PicX);

    // height
    if (GetValue(Fp, "PICTURE_HEIGHT", sLine) == 0)
        goto end;
    sscanf(sLine, "%d", &pEncCfg->PicY);

    // frame_rate
    if (GetValue(Fp, "FRAME_RATE", sLine) == 0)
        goto end;
    {
        double frameRate;
        int  timeRes, timeInc;

        frameRate = (double)(int)atoi(sLine);

        timeInc = 1;
        while ((int)frameRate != frameRate) {
            timeInc *= 10;
            frameRate *= 10;
        }
        timeRes = (int) frameRate;
        // divide 2 or 5
        if (timeInc%2 == 0 && timeRes%2 == 0) {
            timeInc /= 2;
            timeRes /= 2;
        }
        if (timeInc%5 == 0 && timeRes%5 == 0) {
            timeInc /= 5;
            timeRes /= 5;
        }

        if (timeRes == 2997 && timeInc == 100) {
            timeRes = 30000;
            timeInc = 1001;
        }
        pEncCfg->FrameRate = (timeInc - 1) << 16;
        pEncCfg->FrameRate |= timeRes;
    }

    // frame count
    if (GetValue(Fp, "FRAME_NUMBER_ENCODED", sLine) == 0)
        goto end;
    sscanf(sLine, "%d", &pEncCfg->NumFrame);

    if (GetValue(Fp, "VERSION_ID", sLine) == 0)
        goto end;
    sscanf(sLine, "%d", &pEncCfg->VersionID);

    if (GetValue(Fp, "RESTART_INTERVAL", sLine) == 0)
        goto end;
    sscanf(sLine, "%d", &pEncCfg->RstIntval);

    if (GetValue(Fp, "IMG_FORMAT", sLine) == 0)
        goto end;
    sscanf(sLine, "%d", (Int32*)&pEncCfg->SrcFormat);

    if (GetValue(Fp, "QMATRIX_TABLE", sLine) == 0)
        goto end;
    sscanf(sLine, "%s", (char *)pEncCfg->QMatTabName);

    if (GetValue(Fp, "QMATRIX_PREC0", sLine) == 0)
        pEncCfg->QMatPrec0 = 0;
    else
        sscanf(sLine, "%d", &pEncCfg->QMatPrec0);

    if (GetValue(Fp, "QMATRIX_PREC1", sLine) == 0)
        pEncCfg->QMatPrec1 = 0;
    else
        sscanf(sLine, "%d", &pEncCfg->QMatPrec1);

    if (GetValue(Fp, "HUFFMAN_TABLE", sLine) == 0)
        goto end;
    sscanf(sLine, "%s", (char *)pEncCfg->HuffTabName);

    res = 1;
end:
    if (Fp)
        fclose(Fp);
    return res;
}


/******************************************************************************
EncOpenParam Initialization
******************************************************************************/
int GetJpgEncOpenParamDefault(JpgEncOpenParam *pEncOP, JpgEncConfig *pEncConfig)
{
    int ret;
    EncMjpgParam mjpgParam;

    memset(&mjpgParam, 0x00, sizeof(EncMjpgParam));

    pEncOP->jpg12bit         = pEncConfig->extendedSequential;
    if (pEncOP->jpg12bit) {
        mjpgParam.lumaQ12bit   = TRUE;
        mjpgParam.chromaQ12bit = TRUE;
        mjpgParam.extendedSequence = TRUE;
        pEncOP->q_prec0          = TRUE;
        pEncOP->q_prec1          = TRUE;
    } else {
        pEncOP->q_prec0          = FALSE;
        pEncOP->q_prec1          = FALSE;
    }
    pEncOP->picWidth         = pEncConfig->picWidth;
    pEncOP->picHeight        = pEncConfig->picHeight;
    pEncOP->tiledModeEnable  = pEncConfig->tiledModeEnable;
    pEncOP->sourceFormat     = pEncConfig->sourceSubsample;
    pEncOP->restartInterval  = 0;
    pEncOP->chromaInterleave = pEncConfig->chromaInterleave;
    pEncOP->packedFormat     = pEncConfig->packedFormat;
    mjpgParam.sourceFormat   = pEncConfig->sourceSubsample;

    ret = GetJpgHuffTable(pEncConfig->huffFileName, &mjpgParam, pEncOP->jpg12bit);
    if (ret == 0) return ret;
    ret = GetJpgQMatrix(pEncConfig->qMatFileName, &mjpgParam);
    if (ret == 0) return ret;

    memcpy(pEncOP->huffVal, mjpgParam.huffVal, 4*256);
    memcpy(pEncOP->huffBits, mjpgParam.huffBits, 4*256);
    memcpy(pEncOP->qMatTab, mjpgParam.qMatTab, 4*64*sizeof(short));

    //Currently only 2DC,2AC huffman table for 12-bit case
    //So, copy them to EX1 to EX2 to modeling rest 2 tables
    if (pEncOP->jpg12bit == TRUE){
        memcpy(&pEncOP->huffVal[4][0], &pEncOP->huffVal[0][0], 4*256);
        memcpy(&pEncOP->huffBits[4][0], &pEncOP->huffBits[0][0], 4*256);
    }

    return 1;
}

/**
* To init EncOpenParam by CFG file
* IN
*	JpgEncConfig *pEncConfig
* OUT
*   EncOpenParam *pEncOP
*   char *srcYuvFileName
* @return   TRUE on success, FALSE on failure.
*/

BOOL GetJpgEncOpenParam(JpgEncOpenParam *pEncOP, JpgEncConfig *pEncConfig)
{
	JPG_ENC_CFG encCfg;
    Int32           ret;
    EncMjpgParam    mjpgParam;
    char            huffmanTablePath[MAX_FILE_PATH];
    char            QMatTabPath[MAX_FILE_PATH];
    char            cfgPath[MAX_FILE_PATH];
    char*           srcYuvFileName = pEncConfig->yuvFileName;

	memset(&encCfg, 0x00, sizeof(JPG_ENC_CFG));
    memset(&mjpgParam, 0x00, sizeof(EncMjpgParam));

    encCfg.prec = pEncConfig->extendedSequential;
    sprintf(cfgPath, "%s/%s", pEncConfig->strCfgDir, pEncConfig->cfgFileName);

    if (ParseJpgCfgFile(&encCfg, cfgPath) == 0) {
        return FALSE;
    }
    if (strlen(srcYuvFileName) == 0) {
        strcpy(srcYuvFileName, encCfg.SrcFileName);
    }

    if (encCfg.FrmFormat == 0) {
        pEncConfig->chromaInterleave= JPG_CBCR_SEPARATED;
    }
    else if (encCfg.FrmFormat == 1) {
        pEncConfig->chromaInterleave = JPG_CBCR_INTERLEAVE;
    }
    else if (encCfg.FrmFormat == 2) {
        pEncConfig->chromaInterleave = JPG_CRCB_INTERLEAVE;
    }
    else {
        pEncConfig->chromaInterleave = JPG_CBCR_SEPARATED;
    }
    pEncConfig->mjpgFramerate = encCfg.FrameRate;

    /* Source format */
    pEncConfig->packedFormat = (PackedFormat)(encCfg.FrmFormat - 2);
    if (pEncConfig->packedFormat >= PACKED_JPG_FORMAT_MAX)
        pEncConfig->packedFormat = PACKED_JPG_FORMAT_NONE;

    pEncConfig->outNum          = encCfg.NumFrame;

    if (pEncConfig->picWidth == 0)  pEncConfig->picWidth  = encCfg.PicX;
    if (pEncConfig->picHeight == 0) pEncConfig->picHeight = encCfg.PicY;
    if (pEncOP) {
        pEncOP->q_prec0          = encCfg.QMatPrec0;
        pEncOP->q_prec1          = encCfg.QMatPrec1;
        pEncOP->picWidth         = encCfg.PicX;
        pEncOP->picHeight        = encCfg.PicY;
        pEncOP->chromaInterleave = pEncConfig->chromaInterleave;
        pEncOP->packedFormat     = pEncConfig->packedFormat;
        pEncOP->restartInterval  = encCfg.RstIntval;
        pEncOP->tiledModeEnable  = pEncConfig->tiledModeEnable;
        pEncOP->sourceFormat     = encCfg.SrcFormat;

        mjpgParam.sourceFormat = encCfg.SrcFormat;
        pEncOP->jpg12bit = pEncConfig->extendedSequential;
        if (pEncOP->jpg12bit) {
            mjpgParam.lumaQ12bit   = (BOOL)encCfg.QMatPrec0;
            mjpgParam.chromaQ12bit = (BOOL)encCfg.QMatPrec1;
            mjpgParam.extendedSequence = TRUE;
        }
        sprintf(huffmanTablePath, "%s/%s", pEncConfig->strCfgDir, encCfg.HuffTabName);
        ret = GetJpgHuffTable(huffmanTablePath, &mjpgParam, pEncOP->jpg12bit);
        if (ret == 0) {
            return ret;
        }

        sprintf(QMatTabPath, "%s/%s", pEncConfig->strCfgDir, encCfg.QMatTabName);
        if ((ret=GetJpgQMatrix(QMatTabPath, &mjpgParam)) == FALSE) {
            return ret;
        }

        memcpy(pEncOP->huffVal,  mjpgParam.huffVal,  4*256);
        memcpy(pEncOP->huffBits, mjpgParam.huffBits, 4*256);
        memcpy(pEncOP->qMatTab,  mjpgParam.qMatTab,  4*64*sizeof(short));

        //Currently only 2DC,2AC huffman table for 12-bit case
        //So, copy them to EX1 to EX2 to modeling rest 2 tables
        if (pEncOP->jpg12bit){
            memcpy(&pEncOP->huffVal[4][0], &pEncOP->huffVal[0][0], 4*256);
            memcpy(&pEncOP->huffBits[4][0], &pEncOP->huffBits[0][0], 4*256);
        }
    }

    return TRUE;
}

int StoreYuvImageBurstFormat_V20(Uint32 coreIdx, int chromaStride, Uint8 * dst, int picWidth, int picHeight, Uint32 bitDepth,
    int addrY, int addrCb, int addrCr, int stride, JpgFrameFormat format, int endian, 
    JpgCbCrInterLeave interLeave, PackedFormat packed)
{
    int size;
    int y, nY = 0, nCb, nCr;
    int addr;
    int lumaSize, chromaSize = 0, chromaWidth = 0, chromaHeight =0;
    Uint8 * puc;
    int chromaStride_i = 0;
    Uint32  bytesPerPixel = (bitDepth + 7) / 8;

    chromaStride_i = chromaStride;

    switch (format)
    {
    case JPG_FORMAT_420:
        nY = picHeight;
        nCb = nCr = picHeight / 2;
        chromaSize  = (picWidth/2) * (picHeight/2);
        chromaWidth = picWidth/2;
        chromaHeight = nY;
        break;
    case JPG_FORMAT_440:
        nY = picHeight;
        nCb = nCr = picHeight / 2;
        chromaSize = (picWidth) * (picHeight / 2);
        chromaWidth = picWidth;
        chromaHeight = nY;
        break;
    case JPG_FORMAT_422:
        nY = picHeight;
        nCb = nCr = picHeight;
        chromaSize = (picWidth/2) * picHeight ;
        chromaWidth = (picWidth/2);
        chromaHeight = nY*2;
        break;
    case JPG_FORMAT_444:
        nY = picHeight;
        nCb = nCr = picHeight;
        chromaSize = picWidth * picHeight;
        chromaWidth = picWidth;
        chromaHeight = nY*2;
        break;
    case JPG_FORMAT_400:
        nY = picHeight;
        nCb = nCr = 0;
        chromaSize = 0;
        chromaWidth = 0;
        chromaHeight = 0;
        break;
    default:
        return 0;
    }

    puc = dst;
    addr = addrY;

    if (packed)
    {
        if (packed == PACKED_JPG_FORMAT_444)
            picWidth *= 3;
        else
            picWidth *= 2;

        chromaSize = 0;
    }

    lumaSize = picWidth * nY;

    size = lumaSize + chromaSize*2;

    lumaSize    *= bytesPerPixel;
    chromaSize  *= bytesPerPixel;
    size        *= bytesPerPixel;
    picWidth    *= bytesPerPixel;
    chromaWidth *= bytesPerPixel;

    if (interLeave){
        chromaSize = chromaSize *2;
        chromaWidth = chromaWidth *2;
        chromaStride_i = chromaStride_i;
    }

    if ((picWidth == stride) && (chromaWidth == chromaStride_i))
    {
        JpuReadMem(coreIdx, addr, (Uint8 *)( puc ), lumaSize, endian);

        if(packed)
            return size;

        if (interLeave)
        {
            puc = dst + lumaSize;
            addr = addrCb;
            JpuReadMem(coreIdx, addr, (Uint8 *)(puc), chromaSize, endian);
        }
        else
        {
            puc = dst + lumaSize;
            addr = addrCb;
            JpuReadMem(coreIdx, addr, (Uint8 *)(puc), chromaSize, endian);

            puc = dst + lumaSize + chromaSize;
            addr = addrCr;
            JpuReadMem(coreIdx, addr, (Uint8 *)(puc), chromaSize, endian);
        }
    }
    else
    {
        for (y = 0; y < nY; ++y) {
            JpuReadMem(coreIdx, addr + stride * y, (Uint8 *)(puc + y * picWidth), picWidth,  endian);
        }

        if(packed)
            return size;

        if (interLeave)
        {

            puc = dst + lumaSize;
            addr = addrCb;
            for (y = 0; y < (chromaHeight/2); ++y) {
                JpuReadMem(coreIdx, addr + (chromaStride_i)*y, (Uint8 *)(puc + y*(chromaWidth)), (chromaWidth), endian);
            }
        }
        else
        {
            puc = dst + lumaSize;
            addr = addrCb;
            for (y = 0; y < nCb; ++y) {
                JpuReadMem(coreIdx, addr + chromaStride_i * y, (Uint8 *)(puc + y * chromaWidth), chromaWidth,  endian);
            }

            puc = dst + lumaSize + chromaSize;
            addr = addrCr;
            for (y = 0; y < nCr; ++y) {
                JpuReadMem(coreIdx, addr + chromaStride_i * y, (Uint8 *)(puc + y * chromaWidth), chromaWidth,  endian);
            }

        }

    }
    return size;
}//lint !e429

void GetMcuUnitSize(int format, int *mcuWidth, int *mcuHeight)
{
    switch(format)
    {
    case JPG_FORMAT_420:
        *mcuWidth = 16;
        *mcuHeight = 16;
        break;
    case JPG_FORMAT_422:
        *mcuWidth = 16;
        *mcuHeight = 8;
        break;
    case JPG_FORMAT_440:
        *mcuWidth = 8;
        *mcuHeight = 16;
        break;
    default://FORMAT_444,400
        *mcuWidth = 8;
        *mcuHeight = 8;
        break;
    }
}

int GetFrameBufSize(int framebufFormat, int picWidth, int picHeight)
{
    int framebufSize = 0;
    int framebufWidth, framebufHeight;
    framebufWidth = picWidth;
    framebufHeight = picHeight;

    switch (framebufFormat)
    {
    case JPG_FORMAT_420:
        framebufSize = framebufWidth * ((framebufHeight+1)/2*2) + ((framebufWidth+1)/2)*((framebufHeight+1)/2)*2;
        break;
    case JPG_FORMAT_440:
        framebufSize = framebufWidth * ((framebufHeight+1)/2*2) + framebufWidth*((framebufHeight+1)/2)*2;
        break;
    case JPG_FORMAT_422:
        framebufSize = framebufWidth * framebufHeight + ((framebufWidth+1)/2)*framebufHeight*2;
        break;
    case JPG_FORMAT_444:
        framebufSize = framebufWidth * framebufHeight * 3;
        break;
    case JPG_FORMAT_400:
        framebufSize = framebufWidth * framebufHeight;
        break;
    }

    framebufSize = ((framebufSize+7)&~7);

    return framebufSize;
}

void GetJpgFrameBufStride(JpgFrameFormat subsample, JpgCbCrInterLeave cbcrIntlv, PackedFormat packed, BOOL scalerOn,
                              Uint32 width, Uint32 height, Uint32 bytePerPixel,
                              Uint32* oLumaStride, Uint32* oLumaHeight, Uint32* oChromaStride, Uint32*
                              oChromaHeight, Uint32* oPreLumaStride, Uint32* oPreChromaStride)
{
    Uint32 lStride, cStride;
    Uint32 lHeight, cHeight;

    lStride = JPU_CEIL(8, width);
    lHeight = height;
    cHeight = height/2;

    if (packed == PACKED_JPG_FORMAT_NONE) {
        Uint32 chromaDouble = (cbcrIntlv == JPG_CBCR_SEPARATED) ? 1 : 2;

        switch (subsample) {
        case JPG_FORMAT_400: cStride = 0;                        cHeight = 0;        break;
        case JPG_FORMAT_420: cStride = (lStride/2)*chromaDouble; cHeight = height/2; break;
        case JPG_FORMAT_422: cStride = (lStride/2)*chromaDouble; cHeight = height;   break;
        case JPG_FORMAT_440: cStride = lStride*chromaDouble;     cHeight = height/2; break;
        case JPG_FORMAT_444: cStride = lStride*chromaDouble;     cHeight = height;   break;
        default:         cStride = 0; lStride = 0; cHeight = 0; break;
        }
    }
    else {
        switch (packed) {
        case PACKED_JPG_FORMAT_422_YUYV:
        case PACKED_JPG_FORMAT_422_UYVY:
        case PACKED_JPG_FORMAT_422_YVYU:
        case PACKED_JPG_FORMAT_422_VYUY: lStride = lStride*2; cStride = 0; cHeight = 0; break;
        case PACKED_JPG_FORMAT_444:      lStride = lStride*3; cStride = 0; cHeight = 0; break;
        default:                     lStride = 0;         cStride  = 0;             break;
        }
    }

    if (oPreLumaStride)   *oPreLumaStride   = lStride * bytePerPixel;
    if (oPreChromaStride) *oPreChromaStride = cStride * bytePerPixel;

    if (scalerOn == TRUE) {
        /* Luma stride */
        if (subsample == JPG_FORMAT_420 || subsample == JPG_FORMAT_422 || (PACKED_JPG_FORMAT_422_YUYV <= packed && packed <= PACKED_JPG_FORMAT_422_VYUY)) {
            lStride = JPU_CEIL(32, lStride);
        }
        else {
            lStride = JPU_CEIL(16, lStride);
        }
        /* Chroma stride */
        if (cbcrIntlv == JPG_CBCR_SEPARATED) {
            if (subsample == JPG_FORMAT_444) {
                cStride = JPU_CEIL(16, cStride);
            }
            else {
                cStride = JPU_CEIL(8, cStride);
            }
        }
        else {
            cStride = JPU_CEIL(32, cStride);

        }
    }
    else {
        lStride = JPU_CEIL(8, lStride);
        if ((subsample == JPG_FORMAT_420 || subsample == JPG_FORMAT_422)
            && cbcrIntlv != JPG_CBCR_SEPARATED){
            cStride = JPU_CEIL(16, cStride);
        }
        else {
            cStride = JPU_CEIL(8, cStride);
        }
    }
    //lHeight = JPU_CEIL(8, lHeight);
    //cHeight = JPU_CEIL(8, cHeight);
    lStride *= bytePerPixel;
    cStride *= bytePerPixel;

    if (oLumaStride)   *oLumaStride   = lStride;
    if (oLumaHeight)   *oLumaHeight   = lHeight;
    if (oChromaStride) *oChromaStride = cStride;
    if (oChromaHeight) *oChromaHeight = cHeight;
}

#if 0
static int GetDPBBufSize(int framebufFormat, int picWidth, int picHeight, int picWidth_C, int interleave)
{
    int framebufSize = 0;
    int framebufWidth, framebufHeight, framebufWidth_C;
    framebufWidth = picWidth;
    framebufHeight = picHeight;
    framebufWidth_C = picWidth_C;

    switch (framebufFormat)
    {
    case JPG_FORMAT_420:
        if (interleave == 0)
            framebufSize = framebufWidth * ((framebufHeight+1)/2*2) + framebufWidth_C *((framebufHeight+1)/2)*2;
        else
            framebufSize = framebufWidth * ((framebufHeight+1)/2*2) + framebufWidth_C *((framebufHeight+1)/2);
        break;
    case JPG_FORMAT_440:
        if (interleave == 0)
            framebufSize = framebufWidth * ((framebufHeight+1)/2*2) + framebufWidth_C*((framebufHeight+1)/2)*2 *2;
        else
            framebufSize = framebufWidth * ((framebufHeight+1)/2*2) + framebufWidth_C*((framebufHeight+1)/2)*2;
        break;
    case JPG_FORMAT_422:
        if (interleave == 0)
            framebufSize = framebufWidth * framebufHeight + framebufWidth_C*framebufHeight*2;
        else
            framebufSize = framebufWidth * framebufHeight + framebufWidth_C*framebufHeight;
        break;
    case JPG_FORMAT_444:
        framebufSize = framebufWidth * framebufHeight * 3;
        break;
    case JPG_FORMAT_400:
        framebufSize = framebufWidth * framebufHeight;
        if (interleave != 0)
            printf("Warning: 400 does not have interleave mode ! \n" );
        break;
    }

    framebufSize = ((framebufSize+7)&~7);

    return framebufSize;
}

static BOOL ParseDecTestLongArgs(void* config, const char* argName, char* value)
{
    BOOL            ret = TRUE;
	JpgDecConfig *dec = (JpgDecConfig *) config;

    if (strcmp(argName, "output") == 0) {
        strcpy(dec->yuvFileName, value);
    }
    else if (strcmp(argName, "input") == 0) {
        strcpy(dec->bitstreamFileName, value);
    }
    else if (strcmp(argName, "stream-endian") == 0) {
        dec->StreamEndian = atoi(value);
    }
    else if (strcmp(argName, "frame-endian") == 0) {
        dec->FrameEndian = atoi(value);
    }
    else if (strcmp(argName, "pixelj") == 0) {
        dec->pixelJustification = atoi(value);
        if (dec->pixelJustification >= PIXEL_16BIT_JUSTIFICATION_MAX) {
            JLOG(ERR, "Invalid pixel justification\n");
            ret = FALSE;
        }
    }
    else if (strcmp(argName, "bs-size") == 0) {
        dec->bsSize = atoi(value);
        if (dec->bsSize == 0) {
            JLOG(ERR, "bitstream buffer size is 0\n");
            ret = FALSE;
        }
    }
    else if (strcmp(argName, "roi") == 0) {
        char* val;
        val = strtok(value, ",");
        if (val == NULL) {
            JLOG(ERR, "Invalid ROI option: %s\n", value);
            ret = FALSE;
        }
        else {
            dec->roiOffsetX = atoi(val);
        }
        val = strtok(NULL, ",");
        if (val == NULL) {
            JLOG(ERR, "Invalid ROI option: %s\n", value);
            ret = FALSE;
        }
        else {
            dec->roiOffsetY = atoi(val);
        }
        val = strtok(NULL, ",");
        if (val == NULL) {
            JLOG(ERR, "Invalid ROI option: %s\n", value);
            ret = FALSE;
        }
        else {
            dec->roiWidth = atoi(val);
        }
        val = strtok(NULL, ",");
        if (val == NULL) {
            JLOG(ERR, "Invalid ROI option: %s\n", value);
            ret = FALSE;
        }
        else {
            dec->roiHeight = atoi(val);
        }
        dec->roiEnable = TRUE;
    }
    else if (strcmp(argName, "subsample") == 0) {
        if (strcasecmp(value, "none") == 0) {
            dec->subsample = JPG_FORMAT_MAX;
        }
        else if (strcasecmp(value, "420") == 0) {
            dec->subsample = JPG_FORMAT_420;
        }
        else if (strcasecmp(value, "422") == 0) {
            dec->subsample = JPG_FORMAT_422;
        }
        else if (strcasecmp(value, "444") == 0) {
            dec->subsample = JPG_FORMAT_444;
        }
        else {
            JLOG(ERR, "Not supported sub-sample: %s\n", value);
            ret = FALSE;
        }
    }
    else if (strcmp(argName, "ordering") == 0) {
        if (strcasecmp(value, "none") == 0) {
            dec->cbcrInterleave = JPG_CBCR_SEPARATED;
            dec->packedFormat   = PACKED_JPG_FORMAT_NONE;
        }
        else if (strcasecmp(value, "nv12") == 0) {
            dec->cbcrInterleave = JPG_CBCR_INTERLEAVE;
            dec->packedFormat   = PACKED_JPG_FORMAT_NONE;
        }
        else if (strcasecmp(value, "nv21") == 0) {
            dec->cbcrInterleave = JPG_CRCB_INTERLEAVE;
            dec->packedFormat   = PACKED_JPG_FORMAT_NONE;
        }
        else if (strcasecmp(value, "yuyv") == 0) {
            dec->cbcrInterleave = JPG_CBCR_SEPARATED;
            dec->packedFormat   = PACKED_JPG_FORMAT_422_YUYV;
        }
        else if (strcasecmp(value, "uyvy") == 0) {
            dec->cbcrInterleave = JPG_CBCR_SEPARATED;
            dec->packedFormat   = PACKED_JPG_FORMAT_422_UYVY;
        }
        else if (strcasecmp(value, "yvyu") == 0) {
            dec->cbcrInterleave = JPG_CBCR_SEPARATED;
            dec->packedFormat   = PACKED_JPG_FORMAT_422_YVYU;
        }
        else if (strcasecmp(value, "vyuy") == 0) {
            dec->cbcrInterleave = JPG_CBCR_SEPARATED;
            dec->packedFormat   = PACKED_JPG_FORMAT_422_VYUY;
        }
        else if (strcasecmp(value, "ayuv") == 0) {
            dec->cbcrInterleave = JPG_CBCR_SEPARATED;
            dec->packedFormat   = PACKED_JPG_FORMAT_444;
        }
        else {
            JLOG(ERR, "Not supported ordering: %s\n", value);
            ret = FALSE;
        }
    }
    else if (strcmp(argName, "rotation") == 0) {
        dec->rotation = atoi(value);
    }
    else if (strcmp(argName, "mirror") == 0) {
        dec->mirror = (JpgMirrorDirection)atoi(value);
    }
    else if (strcmp(argName, "scaleH") == 0) {
        dec->iHorScaleMode = atoi(value);
    }
    else if (strcmp(argName, "scaleV") == 0) {
        dec->iVerScaleMode = atoi(value);
    }
    else {
        JLOG(ERR, "Not defined option: %s\n", argName);
        ret = FALSE;
    }

    return ret;
}

static BOOL ParseEncTestLongArgs(void* config, const char* argName, char* value)
{
    BOOL            ret = TRUE;
	JpgEncConfig *enc = (JpgEncConfig *) config;

    if (strcmp(argName, "output") == 0) {
        strcpy(enc->bitstreamFileName, value);
    }
    else if (strcmp(argName, "input") == 0) {
        strcpy(enc->cfgFileName, value);
    }
    else if (strcmp(argName, "12bit") == 0) {
        enc->extendedSequential = TRUE;
    }
    else if (strcmp(argName, "cfg-dir") == 0) {
        strcpy(enc->strCfgDir, value);
    }
    else if (strcmp(argName, "yuv-dir") == 0) {
        strcpy(enc->strYuvDir, value);
    }
    else if (strcmp(argName, "stream-endian") == 0) {
        enc->StreamEndian = atoi(value);
    }
    else if (strcmp(argName, "frame-endian") == 0) {
        enc->FrameEndian = atoi(value);
    }
    else if (strcmp(argName, "pixelj") == 0) {
        enc->pixelJustification = atoi(value);
        if (enc->pixelJustification >= PIXEL_16BIT_JUSTIFICATION_MAX) {
            JLOG(ERR, "Invalid pixel justification\n");
            ret = FALSE;
        }
    }
    else if (strcmp(argName, "bs-size") == 0) {
        enc->bsSize = atoi(value);
        if (enc->bsSize == 0) {
            JLOG(ERR, "bitstream buffer size is 0\n");
            ret = FALSE;
        }
    }
    else if (strcmp(argName, "quality") == 0) {
        enc->encQualityPercentage = atoi(value);
        if (enc->encQualityPercentage > 100) {
            JLOG(ERR, "Invalid quality factor: %d\n", enc->encQualityPercentage);
            ret = FALSE;
        }
    }
    else if (strcmp(argName, "enable-tiledMode") == 0) {
        enc->tiledModeEnable = (BOOL)atoi(value);
    }
    else if (strcmp(argName, "slice-height") == 0) {
        enc->sliceHeight = atoi(value);
    }
    else if (strcmp(argName, "enable-slice-intr") == 0) {
        enc->sliceInterruptEnable = atoi(value);
    }
    else if (strcmp(argName, "rotation") == 0) {
        enc->rotation = atoi(value);
    }
    else if (strcmp(argName, "mirror") == 0) {
        enc->mirror = (JpgMirrorDirection)atoi(value);
    }
    else {
        JLOG(ERR, "Not defined option: %s\n", argName);
        ret = FALSE;
    }

    return ret;
}

static BOOL ParseNoneTestLongArgs(void* config, const char* argName, char* value)
{
    return FALSE;
}

static BOOL ParseMultipleTestArgs(TestMultiConfig* config, const char* argName, char* value)
{
    char*   tempArg;
    Uint32  i;
    BOOL (*parsers[3])(void* config, const char*, char*) = {
        ParseEncTestLongArgs,
        ParseDecTestLongArgs,
        ParseNoneTestLongArgs,
    };

    tempArg = strtok(value, ",");
    for(i = 0; i < MAX_NUM_INSTANCE; i++) {
        if (parsers[config->type[i]]((void*)&config->u[i], argName, tempArg) == FALSE) {
            return FALSE;
        }
        tempArg = strtok(NULL, ",");
        if (tempArg == NULL) {
            break;
        }
    }

    return TRUE;
}

BOOL ParseMultiLongOptions(TestMultiConfig* config, const char* argName, char* value)
{
    BOOL    ret = TRUE;
    Uint32  i;
    char*   tempArg;

    if (strcmp(argName, "instance-num") == 0) {
        config->numInstances = atoi(value);
    }
    else if (strcmp(argName, "input") == 0) {
        ret = ParseMultipleTestArgs(config, argName, value);
    }
    else if (strcmp(argName, "output") == 0) {
        ret = ParseMultipleTestArgs(config, argName, value);
    }
    else if (strcmp(argName, "stream-endian") == 0) {
        ret = ParseMultipleTestArgs(config, argName, value);
    }
    else if (strcmp(argName, "frame-endian") == 0) {
        ret = ParseMultipleTestArgs(config, argName, value);
    }
    else if (strcmp(argName, "pixelj") == 0) {
        ret = ParseMultipleTestArgs(config, argName, value);
    }
    else if (strcmp(argName, "bs-size") == 0) {
        ret = ParseMultipleTestArgs(config, argName, value);
    }
    else if (strcmp(argName, "cfg-dir") == 0) {
        for (i=0; i<MAX_NUM_INSTANCE; i++) {
            if (config->type[i] == JPU_ENCODER) {
                ParseEncTestLongArgs((void*)&config->u[i], argName, value);
            }
        }
    }
    else if (strcmp(argName, "yuv-dir") == 0) {
        for (i=0; i<MAX_NUM_INSTANCE; i++) {
            if (config->type[i] == JPU_ENCODER) {
                ParseEncTestLongArgs((void*)&config->u[i], argName, value);
            }
        }
    }
    else if (strcmp(argName, "slice-height") == 0) {
        tempArg = strtok(value, ",");
        for(i = 0; i < MAX_NUM_INSTANCE; i++) {
            if (config->type[i] == JPU_ENCODER) {
                ParseEncTestLongArgs((void*)&config->u[i], argName, tempArg);
            }
            else {
                ParseDecTestLongArgs((void*)&config->u[i], argName, tempArg);
            }
            tempArg = strtok(NULL, ",");
            if (tempArg == NULL)
                break;
        }
    }
    else if (strcmp(argName, "enable-slice-intr") == 0) {
        tempArg = strtok(value, ",");
        for(i = 0; i < MAX_NUM_INSTANCE; i++) {
            if (config->type[i] == JPU_ENCODER) {
                ParseEncTestLongArgs((void*)&config->u[i], argName, tempArg);
            }
            else {
                ParseDecTestLongArgs((void*)&config->u[i], argName, tempArg);
            }
            tempArg = strtok(NULL, ",");
            if (tempArg == NULL)
                break;
        }
    }
    else if (strcmp(argName, "enable-tiledMode") == 0) {
        tempArg = strtok(value, ",");
        for(i = 0; i < MAX_NUM_INSTANCE; i++) {
            if (config->type[i] == JPU_ENCODER) {
                ParseEncTestLongArgs((void*)&config->u[i], argName, tempArg);
            }
            tempArg = strtok(NULL, ",");
            if (tempArg == NULL)
                break;
        }
    }
    else {
        JLOG(ERR, "Not defined option: %s\n", argName);
        ret = FALSE;
    }

	return ret;
}
#endif

void DisplayJpgEncodedInformation(
    Uint32 coreIdx,
    JpgEncHandle       handle,
    Uint32          frameNo,
    JpgEncOutputInfo*  encodedInfo,
    Uint32          headerSize,
    Int32           srcEndFlag,
    Int32           releaseSrcIdx)
{
    if (encodedInfo == NULL) {
        VLOG(VERBOSE, "[JPUEncoder]---------------------------------------------------------------------------------------------------------------------------\n");
        VLOG(VERBOSE, "[JPUEncoder]I     NO     RD_PTR     WR_PTR    YPos    BYTES    HSize    SRCIDX    IDC          CYCLE\n");
        VLOG(VERBOSE, "[JPUEncoder]---------------------------------------------------------------------------------------------------------------------------\n");
    } else {
        VLOG(VERBOSE, "[JPUEncoder][core%02d]%02d %5u   %16llx   %16llx   %5u %8u %8u     %2d      %2d      %10u\n",
            coreIdx, handle->instIndex, frameNo, encodedInfo->streamRdPtr,
            encodedInfo->streamWrPtr, encodedInfo->encodedSliceYPos,
            encodedInfo->bitstreamSize, headerSize,
            (srcEndFlag == 1 ? -1 : encodedInfo->encSrcIdx),
            releaseSrcIdx, encodedInfo->frameCycle);
    }
}

void DisplayJpgDecodedInformation(
    Uint32 coreIdx,
    JpgDecHandle       handle,
    Uint32          frameNo,
    JpgDecOutputInfo*  decodedInfo,
    Int32           releaseSrcIdx)
{
    if (decodedInfo == NULL) {
        VLOG(VERBOSE, "[JPUDecoder]---------------------------------------------------------------------------------------------------------------------------\n");
        VLOG(VERBOSE, "[JPUDecoder]I     NO     RD_PTR     WR_PTR    FrameStart    ECS_START    BYTES    WxH    SRCIDX    IDC          CYCLE\n");
        VLOG(VERBOSE, "[JPUDecoder]---------------------------------------------------------------------------------------------------------------------------\n");
    } else {
        VLOG(VERBOSE, "[JPUDecoder][core%02d]%02d %5u   %8x   %8x    %5u      %8u     %8u  %4dx%4d   %2d      %2d      %10u\n",
            coreIdx, handle->instIndex, frameNo, decodedInfo->rdPtr,
            decodedInfo->wrPtr, decodedInfo->bytePosFrameStart,
            decodedInfo->ecsPtr,
            decodedInfo->consumedByte, decodedInfo->decPicWidth,
            decodedInfo->decPicHeight, decodedInfo->indexFrameDisplay,
            releaseSrcIdx, decodedInfo->frameCycle);
    }
}

