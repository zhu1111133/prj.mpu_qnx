/*
 * Copyright (c) 2019, Chips&Media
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

#include "config.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <time.h>
#include "common/common_regdefine.h"
#include "wave/wave4_regdefine.h"
#include "wave/wave5_regdefine.h"
#include "wave/wave5.h"
#if defined(PLATFORM_LINUX) || defined(PLATFORM_QNX)
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>
#endif
#include "main_helper.h"
#include "misc/debug.h"
#include "vpuconfig.h"

#define FILE_TAG "[DEBUG]"
enum { False, True };

void ExecuteDebugger(void)
{
    VLOG(INFO, "Starting the debugger....\n");
}

void InitializeDebugEnv(Uint32  option)
{
    switch(option) {
    case CNMQC_ENV_GDBSERVER: ExecuteDebugger(); break;
    default: break;
    }
}

void ReleaseDebugEnv(void)
{
}

Int32 checkLineFeedInHelp(
    struct OptionExt *opt
    )
{
    int i;

    for (i=0;i<MAX_GETOPT_OPTIONS;i++) {
        if (opt[i].name==NULL)
            break;
        if (!strstr(opt[i].help, "\n")) {
            VLOG(INFO, "(%s) doesn't have \\n in options struct in main function. please add \\n\n", opt[i].help);
            return FALSE;
        }
    }
    return TRUE;
}

RetCode PrintVpuProductInfo(
    Uint32   coreIdx,
    VpuAttr* productInfo
    )
{
//    BOOL verbose = FALSE;
    RetCode ret = RETCODE_SUCCESS;

    if ((ret = VPU_GetProductInfo(coreIdx, productInfo)) != RETCODE_SUCCESS) {
        return ret;
    }

    VLOG(INFO, "%s VPU coreNum : [%d]\n", FILE_TAG, coreIdx);
    VLOG(INFO, "%s Firmware       : CustomerCode: %04x | version : rev.%d\n", FILE_TAG, productInfo->customerId, productInfo->fwVersion);
    VLOG(INFO, "%s Hardware       : %04x\n", FILE_TAG, productInfo->productId);
    VLOG(INFO, "%s Internal API   : %d.%d.%d\n", FILE_TAG, API_VERSION_MAJOR, API_VERSION_MINOR, API_VERSION_PATCH);
#ifdef USER_API_VERSION_MAJOR
#ifdef USER_API_VERSION_MINOR
#ifdef USER_API_VERSION_PATCH
    VLOG(INFO, "%s User     API   : %d.%d.%d\n", FILE_TAG, USER_API_VERSION_MAJOR,
        USER_API_VERSION_MINOR, USER_API_VERSION_PATCH);
#endif
#endif
#endif
    if (PRODUCT_ID_W_SERIES(productInfo->productId))
    {
        VLOG(INFO, "%s productId       : %08x\n", FILE_TAG, productInfo->productId);
        VLOG(INFO, "%s fwVersion       : %08x(r%d)\n", FILE_TAG, productInfo->fwVersion, productInfo->fwVersion);
        VLOG(INFO, "%s productName     : %s%4x\n", FILE_TAG, productInfo->productName, productInfo->productVersion);
/*
        if ( verbose == TRUE )
        {
            Uint32 stdDef0          = productInfo->hwConfigDef0;
            Uint32 stdDef1          = productInfo->hwConfigDef1;
            Uint32 confFeature      = productInfo->hwConfigFeature;
            BOOL supportDownScaler  = FALSE;
            BOOL supportAfbce       = FALSE;
            char ch_ox[2]           = {'X', 'O'};

            VLOG(INFO, "==========================\n");
            VLOG(INFO, "stdDef0           : %08x\n", stdDef0);
            // checking ONE AXI BIT FILE 
            VLOG(INFO, "MAP CONVERTER REG : %d\n", (stdDef0>>31)&1);
            VLOG(INFO, "MAP CONVERTER SIG : %d\n", (stdDef0>>30)&1);
            VLOG(INFO, "PVRIC FBC EN      : %d\n", (stdDef0>>27)&1);
            VLOG(INFO, "PVRIC FBC ID      : %d\n", (stdDef0>>24)&7);
            VLOG(INFO, "SCALER 2ALIGNED   : %d\n", (stdDef0>>23)&1);
            VLOG(INFO, "VCORE BACKBONE    : %d\n", (stdDef0>>22)&1);
            VLOG(INFO, "STD SWITCH EN     : %d\n", (stdDef0>>21)&1);
            VLOG(INFO, "BG_DETECT         : %d\n", (stdDef0>>20)&1);
            VLOG(INFO, "3D NR             : %d\n", (stdDef0>>19)&1);
            VLOG(INFO, "ONE-PORT AXI      : %d\n", (stdDef0>>18)&1);
            VLOG(INFO, "2nd AXI           : %d\n", (stdDef0>>17)&1);
            VLOG(INFO, "GDI               : %d\n", !((stdDef0>>16)&1));//no-gdi
            VLOG(INFO, "AFBC              : %d\n", (stdDef0>>15)&1);
            VLOG(INFO, "AFBC VERSION      : %d\n", (stdDef0>>12)&7);
            VLOG(INFO, "FBC               : %d\n", (stdDef0>>11)&1);
            VLOG(INFO, "FBC  VERSION      : %d\n", (stdDef0>>8)&7);
            VLOG(INFO, "SCALER            : %d\n", (stdDef0>>7)&1);
            VLOG(INFO, "SCALER VERSION    : %d\n", (stdDef0>>4)&7);
            VLOG(INFO, "BWB               : %d\n", (stdDef0>>3)&1);
            VLOG(INFO, "==========================\n");
            VLOG(INFO, "stdDef1           : %08x\n", stdDef1);
            VLOG(INFO, "REF RINGBUFFER    : %d\n", (stdDef1>>31)&1);
            VLOG(INFO, "SKIP VLC EN       : %d\n", (stdDef1>>30)&1);
            VLOG(INFO, "CyclePerTick      : %d\n", (stdDef1>>27)&1); //0:32768, 1:256
            VLOG(INFO, "MULTI CORE EN     : %d\n", (stdDef1>>26)&1);
            VLOG(INFO, "GCU EN            : %d\n", (stdDef1>>25)&1);
            VLOG(INFO, "CU REPORT         : %d\n", (stdDef1>>24)&1);
            VLOG(INFO, "RDO REPORT        : %d\n", (stdDef1>>23)&1);
            VLOG(INFO, "MV HISTOGRAM      : %d\n", (stdDef1>>22)&1);
            VLOG(INFO, "INPUT RINGBUFFER  : %d\n", (stdDef1>>21)&1);
            VLOG(INFO, "ENT OPT ENABLED   : %d\n", (stdDef1>>20)&1);
            VLOG(INFO, "VCORE ID 3        : %d\n", (stdDef1>>19)&1);
            VLOG(INFO, "VCORE ID 2        : %d\n", (stdDef1>>18)&1);
            VLOG(INFO, "VCORE ID 1        : %d\n", (stdDef1>>17)&1);
            VLOG(INFO, "VCORE ID 0        : %d\n", (stdDef1>>16)&1);
            VLOG(INFO, "BW OPT            : %d\n", (stdDef1>>15)&1);
            VLOG(INFO, "CODEC STD AV1     : %d\n", (stdDef1>>4)&1);
            VLOG(INFO, "CODEC STD AVS2    : %d\n", (stdDef1>>3)&1);
            VLOG(INFO, "CODEC STD AVC     : %d\n", (stdDef1>>2)&1);
            VLOG(INFO, "CODEC STD VP9     : %d\n", (stdDef1>>1)&1);
            VLOG(INFO, "CODEC STD HEVC    : %d\n", (stdDef1>>0)&1);

            VLOG(INFO, "==========================\n");
            VLOG(INFO, "confFeature       : %08x\n", confFeature);
            if ( productInfo->hwConfigRev > 167455 ) {//20190321
                VLOG(INFO, "AVC  ENC MAIN10   : %d\n", (confFeature>>11)&1);
                VLOG(INFO, "AVC  ENC MAIN     : %d\n", (confFeature>>10)&1);
                VLOG(INFO, "AVC  DEC MAIN10   : %d\n", (confFeature>>9)&1);
                VLOG(INFO, "AVC  DEC MAIN     : %d\n", (confFeature>>8)&1);
            }
            else {
                VLOG(INFO, "AVC  ENC          : %d\n", (confFeature>>9)&1);
                VLOG(INFO, "AVC  DEC          : %d\n", (confFeature>>8)&1);
            }
            VLOG(INFO, "AV1  ENC PROF     : %d\n", (confFeature>>14)&1);
            VLOG(INFO, "AV1  DEC HIGH     : %d\n", (confFeature>>13)&1);
            VLOG(INFO, "AV1  DEC MAIN     : %d\n", (confFeature>>12)&1);

            VLOG(INFO, "AVC  ENC MAIN10   : %d\n", (confFeature>>11)&1);
            VLOG(INFO, "AVC  ENC MAIN     : %d\n", (confFeature>>10)&1);
            VLOG(INFO, "AVC  DEC MAIN10   : %d\n", (confFeature>>9)&1);
            VLOG(INFO, "AVC  DEC MAIN     : %d\n", (confFeature>>8)&1);

            VLOG(INFO, "VP9  ENC Profile2 : %d\n", (confFeature>>7)&1);
            VLOG(INFO, "VP9  ENC Profile0 : %d\n", (confFeature>>6)&1);
            VLOG(INFO, "VP9  DEC Profile2 : %d\n", (confFeature>>5)&1);
            VLOG(INFO, "VP9  DEC Profile0 : %d\n", (confFeature>>4)&1);
            VLOG(INFO, "HEVC ENC MAIN10   : %d\n", (confFeature>>3)&1);
            VLOG(INFO, "HEVC ENC MAIN     : %d\n", (confFeature>>2)&1);
            VLOG(INFO, "HEVC DEC MAIN10   : %d\n", (confFeature>>1)&1);
            VLOG(INFO, "HEVC DEC MAIN     : %d\n", (confFeature>>0)&1);
            VLOG(INFO, "==========================\n");
            VLOG(INFO, "configDate        : %d\n", productInfo->hwConfigDate);
            VLOG(INFO, "HW version        : r%d\n", productInfo->hwConfigRev);

            supportDownScaler = (BOOL)((stdDef0>>7)&1);
            supportAfbce      = (BOOL)((stdDef0>>15)&1);

            VLOG (INFO, "------------------------------------\n");
            VLOG (INFO, "VPU CONF| SCALER | AFBCE  |\n");
            VLOG (INFO, "        |   %c    |    %c   |\n", ch_ox[supportDownScaler], ch_ox[supportAfbce]);
            VLOG (INFO, "------------------------------------\n");
        }
		*/
        VLOG(INFO, "%s ==========================\n", FILE_TAG);
        VLOG(INFO, "%s stdDef0          : %08x\n", FILE_TAG, productInfo->hwConfigDef0);
        VLOG(INFO, "%s stdDef1          : %08x\n", FILE_TAG, productInfo->hwConfigDef1);
        VLOG(INFO, "%s confFeature      : %08x\n", FILE_TAG, productInfo->hwConfigFeature);
        VLOG(INFO, "%s configDate       : %08x\n", FILE_TAG, productInfo->hwConfigDate);
        VLOG(INFO, "%s configRevision   : %08x\n", FILE_TAG, productInfo->hwConfigRev);
        VLOG(INFO, "%s configType       : %08x\n", FILE_TAG, productInfo->hwConfigType);
        VLOG(INFO, "%s ==========================\n", FILE_TAG);
    }
    return ret;
}

#define FIO_DBG_IRB_ADDR    0x8074
#define FIO_DBG_IRB_DATA    0x8078
#define FIO_DBG_IRB_STATUS  0x807C
void vdi_irb_write_register(
    unsigned long coreIdx,
    unsigned int  vcore_idx,
    unsigned int  irb_addr,
    unsigned int  irb_data)
{
    vdi_fio_write_register(coreIdx, FIO_DBG_IRB_DATA + 0x1000*vcore_idx, irb_data);
    vdi_fio_write_register(coreIdx, FIO_DBG_IRB_ADDR + 0x1000*vcore_idx, irb_addr);
}

unsigned int vdi_irb_read_register(
    unsigned long coreIdx,
    unsigned int  vcore_idx,
    unsigned int  irb_addr
    )
{
    unsigned int irb_rdata = 0;

    unsigned int irb_rd_cmd = 0;

    irb_rd_cmd = (1<<20)| (1<<16) | irb_addr; // {dbgMode, Read, Addr}
    vdi_fio_write_register(coreIdx, FIO_DBG_IRB_ADDR + 0x1000*vcore_idx, irb_rd_cmd);
    while((vdi_fio_read_register(coreIdx, FIO_DBG_IRB_STATUS + 0x1000*vcore_idx) & 0x1) == 0);

    irb_rdata = vdi_fio_read_register(coreIdx, FIO_DBG_IRB_DATA + 0x1000*vcore_idx);
    return irb_rdata;
}

char dumpTime[200];

/******************************************************************************
* help function                                                               *
******************************************************************************/

void DisplayHex(void *mem, Uint32 len, char* name)
{
    Uint32   i, j;

    VLOG(INFO, "  addr  : 00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F %s \n", name);
    for(i = 0; i < len + ((len % HEXDUMP_COLS) ? (HEXDUMP_COLS - len % HEXDUMP_COLS) : 0); i++) {
        /* print offset */
        if(i % HEXDUMP_COLS == 0) {
            VLOG(INFO, "0x%06x: ", i);
        }

        /* print hex data */
        if(i < len) {
            VLOG(INFO, "%02x ", 0xFF & ((char*)mem)[i]);
        }
        else /* end of block, just aligning for ASCII dump */ {
            VLOG(INFO, "   ");
        }

        /* print ASCII dump */
        if(i % HEXDUMP_COLS == (HEXDUMP_COLS - 1)) {
            for(j = i - (HEXDUMP_COLS - 1); j <= i; j++) {
                if (j >= len) { /* end of block, not really printing */
                    VLOG(INFO, " ");
                } else if (isprint((unsigned char)((char*)mem)[j])) { /* printable char */
                    VLOG(INFO, "%c", 0xFF & ((char*)mem)[j]);
                } else { /* other char */
                    VLOG(INFO, ".");
                }
            }
            VLOG(INFO, "\n");
        }
    }
}


Uint32 ReadRegVCE(
    Uint32 coreIdx,
    Uint32 vce_core_idx,
    Uint32 vce_addr
    )
{//lint !e18
    int     vcpu_reg_addr;
    int     udata;
    int     vce_core_base = 0x8000 + 0x1000*vce_core_idx;

    SetClockGate(coreIdx, 1);
    vdi_fio_write_register(coreIdx, VCORE_DBG_READY(vce_core_idx), 0);

    vcpu_reg_addr = vce_addr >> 2;

    vdi_fio_write_register(coreIdx, VCORE_DBG_ADDR(vce_core_idx),vcpu_reg_addr + vce_core_base);

    if (vdi_fio_read_register(0, VCORE_DBG_READY(vce_core_idx)) == 1)
        udata= vdi_fio_read_register(0, VCORE_DBG_DATA(vce_core_idx));
    else {
        VLOG(ERR, "failed to read VCE register: %d, 0x%04x\n", vce_core_idx, vce_addr);
        udata = -2;//-1 can be a valid value
    }

    SetClockGate(coreIdx, 0);
    return udata;
}

void WriteRegVCE(
    Uint32   coreIdx,
    Uint32   vce_core_idx,
    Uint32   vce_addr,
    Uint32   udata
    )
{
    int vcpu_reg_addr;

    SetClockGate(coreIdx, 1);

    vdi_fio_write_register(coreIdx, VCORE_DBG_READY(vce_core_idx),0);

    vcpu_reg_addr = vce_addr >> 2;

    vdi_fio_write_register(coreIdx, VCORE_DBG_DATA(vce_core_idx),udata);
    vdi_fio_write_register(coreIdx, VCORE_DBG_ADDR(vce_core_idx),(vcpu_reg_addr) & 0x00007FFF);

    while (vdi_fio_read_register(0, VCORE_DBG_READY(vce_core_idx)) == 0xffffffff) {
        VLOG(ERR, "failed to write VCE register: 0x%04x\n", vce_addr);
    }
    SetClockGate(coreIdx, 0);
}

#define VCE_DEC_CHECK_SUM0         0x110
#define VCE_DEC_CHECK_SUM1         0x114
#define VCE_DEC_CHECK_SUM2         0x118
#define VCE_DEC_CHECK_SUM3         0x11C
#define VCE_DEC_CHECK_SUM4         0x120
#define VCE_DEC_CHECK_SUM5         0x124
#define VCE_DEC_CHECK_SUM6         0x128
#define VCE_DEC_CHECK_SUM7         0x12C
#define VCE_DEC_CHECK_SUM8         0x130
#define VCE_DEC_CHECK_SUM9         0x134
#define VCE_DEC_CHECK_SUM10        0x138
#define VCE_DEC_CHECK_SUM11        0x13C

#define READ_BIT(val,high,low) ((((high)==31) && ((low) == 0)) ?  (val) : (((val)>>(low)) & (((1<< ((high)-(low)+1))-1))))


static void	DisplayVceEncDebugCommon521(int coreIdx, int vcore_idx, int set_mode, int debug0, int debug1, int debug2)
{
    int reg_val;
    VLOG(ERR, "---------------Common Debug INFO-----------------\n");

    WriteRegVCE(coreIdx, vcore_idx, set_mode, 0);

    reg_val = ReadRegVCE(coreIdx, vcore_idx, debug0);
    VLOG(ERR,"\t- subblok_done    :  0x%x\n", READ_BIT(reg_val,30,23));
    VLOG(ERR,"\t- pipe_on[4]      :  0x%x\n", READ_BIT(reg_val,20,20));
    VLOG(ERR,"\t- cur_s2ime       :  0x%x\n", READ_BIT(reg_val,19,16));
    VLOG(ERR,"\t- cur_pipe        :  0x%x\n", READ_BIT(reg_val,15,12));
    VLOG(ERR,"\t- pipe_on[3:0]    :  0x%x\n", READ_BIT(reg_val,11, 8));

    reg_val = ReadRegVCE(coreIdx, vcore_idx, debug1);
    VLOG(ERR,"\t- i_avc_rdo_debug :  0x%x\n", READ_BIT(reg_val,31,31));
    VLOG(ERR,"\t- curbuf_prp      :  0x%x\n", READ_BIT(reg_val,28,25));
    VLOG(ERR,"\t- curbuf_s2       :  0x%x\n", READ_BIT(reg_val,24,21));
    VLOG(ERR,"\t- curbuf_s0       :  0x%x\n", READ_BIT(reg_val,20,17));
    VLOG(ERR,"\t- cur_s2ime_sel   :  0x%x\n", READ_BIT(reg_val,16,16));
    VLOG(ERR,"\t- cur_mvp         :  0x%x\n", READ_BIT(reg_val,15,14));
    VLOG(ERR,"\t- cmd_ready       :  0x%x\n", READ_BIT(reg_val,13,13));
    VLOG(ERR,"\t- rc_ready        :  0x%x\n", READ_BIT(reg_val,12,12));
    VLOG(ERR,"\t- pipe_cmd_cnt    :  0x%x\n", READ_BIT(reg_val,11, 9));
    VLOG(ERR,"\t- subblok_done    :  LF_PARAM 0x%x SFU 0x%x LF 0x%x RDO 0x%x IMD 0x%x FME 0x%x IME 0x%x\n",
        READ_BIT(reg_val, 6, 6), READ_BIT(reg_val, 5, 5), READ_BIT(reg_val, 4, 4), READ_BIT(reg_val, 3, 3),
        READ_BIT(reg_val, 2, 2), READ_BIT(reg_val, 1, 1), READ_BIT(reg_val, 0, 0));

    reg_val = ReadRegVCE(coreIdx, vcore_idx, debug2);
    //VLOG(ERR,"\t- reserved          :  0x%x\n", READ_BIT(reg_val,31, 23));
    VLOG(ERR,"\t- cur_prp_dma_state :  0x%x\n", READ_BIT(reg_val,22, 20));
    VLOG(ERR,"\t- cur_prp_state     :  0x%x\n", READ_BIT(reg_val,19, 18));
    VLOG(ERR,"\t- main_ctu_xpos     :  0x%x\n", READ_BIT(reg_val,17,  9));
    VLOG(ERR,"\t- main_ctu_ypos     :  0x%x(HEVC:*32, AVC:*16)\n", READ_BIT(reg_val, 8,  0));
}

static void	DisplayVceEncDebugMode2(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 2 : ----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode, 2);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[7]);
    VLOG(ERR,"\t- s2fme_info_full    :  0x%x\n", READ_BIT(reg_val,26,26));
    VLOG(ERR,"\t- ime_cmd_ref_full   :  0x%x\n", READ_BIT(reg_val,25,25));
    VLOG(ERR,"\t- ime_cmd_ctb_full   :  0x%x\n", READ_BIT(reg_val,24,24));
    VLOG(ERR,"\t- ime_load_info_full :  0x%x\n", READ_BIT(reg_val,23,23));
    VLOG(ERR,"\t- mvp_nb_info_full   :  0x%x\n", READ_BIT(reg_val,22,22));
    VLOG(ERR,"\t- ime_final_mv_full  :  0x%x\n", READ_BIT(reg_val,21,21));
    VLOG(ERR,"\t- ime_mv_full        :  0x%x\n", READ_BIT(reg_val,20,20));
    VLOG(ERR,"\t- cur_fme_fsm[3:0]   :  0x%x\n", READ_BIT(reg_val,19,16));
    VLOG(ERR,"\t- cur_s2me_fsm[3:0]  :  0x%x\n", READ_BIT(reg_val,15,12));
    VLOG(ERR,"\t- cur_s2mvp_fsm[3:0] :  0x%x\n", READ_BIT(reg_val,11, 8));
    VLOG(ERR,"\t- cur_ime_fsm[3:0]   :  0x%x\n", READ_BIT(reg_val, 7, 4));
    VLOG(ERR,"\t- cur_sam_fsm[3:0]   :  0x%x\n", READ_BIT(reg_val, 3, 0));
}

#define VCE_BUSY                   0xA04
#define VCE_LF_PARAM               0xA6c
#define VCE_BIN_WDMA_CUR_ADDR      0xB1C
#define VCE_BIN_PIC_PARAM          0xB20
#define VCE_BIN_WDMA_BASE          0xB24
#define VCE_BIN_WDMA_END           0xB28
static void	DisplayVceEncReadVCE(int coreIdx, int vcore_idx)
{
    int reg_val;

    VLOG(ERR, "---------------DisplayVceEncReadVCE-----------------\n");
    reg_val = ReadRegVCE(coreIdx, vcore_idx, VCE_BUSY);
    VLOG(ERR,"\t- VCE_BUSY                 :  0x%x\n", reg_val);
    reg_val = ReadRegVCE(coreIdx, vcore_idx, VCE_LF_PARAM);
    VLOG(ERR,"\t- VCE_LF_PARAM             :  0x%x\n", reg_val);
    reg_val = ReadRegVCE(coreIdx, vcore_idx, VCE_BIN_WDMA_CUR_ADDR);
    VLOG(ERR,"\t- VCE_BIN_WDMA_CUR_ADDR    :  0x%x\n", reg_val);
    reg_val = ReadRegVCE(coreIdx, vcore_idx, VCE_BIN_PIC_PARAM);
    VLOG(ERR,"\t- VCE_BIN_PIC_PARAM        :  0x%x\n", reg_val);
    reg_val = ReadRegVCE(coreIdx, vcore_idx, VCE_BIN_WDMA_BASE);
    VLOG(ERR,"\t- VCE_BIN_WDMA_BASE        :  0x%x\n", reg_val);
    reg_val = ReadRegVCE(coreIdx, vcore_idx, VCE_BIN_WDMA_END);
    VLOG(ERR,"\t- VCE_BIN_WDMA_END         :  0x%x\n", reg_val);
}


void PrintWave5xxDecSppStatus(
    Uint32 coreIdx
    )
{
    Uint32  regVal;
    //DECODER SDMA INFO
    VLOG(INFO,"[+] SDMA REG Dump\n");
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5000);
    VLOG(INFO,"C_SDMA_LOAD_CMD      = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5004);
    VLOG(INFO,"C_SDMA_AUTO_MODE     = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5008);
    VLOG(INFO,"C_SDMA_START_ADDR    = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x500C);
    VLOG(INFO,"C_SDMA_END_ADDR      = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5010);
    VLOG(INFO,"C_SDMA_ENDIAN        = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5014);
    VLOG(INFO,"C_SDMA_IRQ_CLEAR     = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5018);
    VLOG(INFO,"C_SDMA_BUSY          = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x501C);
    VLOG(INFO,"C_SDMA_LAST_ADDR     = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5020);
    VLOG(INFO,"C_SDMA_SC_BASE_ADDR  = 0x08%x\n",regVal);
    VLOG(INFO,"[-] SMDA REG Dump\n");

    VLOG(INFO,"[+] SHU REG Dump\n");
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5400);
    VLOG(INFO,"C_SHU_INIT           = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5404);
    VLOG(INFO,"C_SHU_SEEK_NXT_NAL   = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x540C);
    VLOG(INFO,"C_SHU_RD_NAL_ADDR    = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x540C);
    VLOG(INFO,"C_SHU_STATUS         = 0x%08x\n",regVal);

    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5478);
    VLOG(INFO,"C_SHU_REMAIN_BYTE    = 0x%08x\n",regVal);
    VLOG(INFO,"[-] SHU REG Dump\n");

    VLOG(INFO,"[+] GBU REG Dump\n");
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5800);
    VLOG(INFO,"C_GBU_INIT           = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5804);
    VLOG(INFO,"GBU_STATUS           = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5808);
    VLOG(INFO,"GBU_TCNT             = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x580C);
    VLOG(INFO,"GBU_NCNT             = 0x%08x\n",regVal);
    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x5478);
    VLOG(INFO,"GBU_REMAIN_BIT       = 0x%08x\n",regVal);
    VLOG(INFO,"[-] GBU REG Dump\n");
}


void PrintWave5xxDecPrescanStatus(
    Uint32 coreIdx
    )
{
    Uint32  regVal;
    //DECODER SDMA INFO
    VLOG(INFO,"[+] PRESCAN REG Dump\n");

    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x61a0);
    VLOG(INFO,"V_PRESCAN_CQ_BS_START_ADDR   = 0x%08x\n",regVal);

    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x61a4);
    VLOG(INFO,"V_PRESCAN_CQ_BS_END_ADDR     = 0x%08x\n",regVal);

    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x61ac);
    VLOG(INFO,"V_PRESCAN_CQ_DEC_CODEC_STD   = 0x%08x\n",regVal);

    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x6200);
    VLOG(INFO,"V_PRESCAN_AVC_SEQ_PARAM      = 0x%08x\n",regVal);

    regVal = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x6204);
    VLOG(INFO,"V_PRESCAN_AVC_PIC_PARAM     = 0x%08x\n",regVal);

    VLOG(INFO,"[-] PRESCAN REG Dump\n");
}



void PrintDecVpuStatus(DecHandle handle)
{
    Int32       coreIdx;

    if (NULL == handle) {
        VLOG(ERR, "<%s:%d> Handle is NULL\n", __FUNCTION__, __LINE__);
        return;
    }
    coreIdx = handle->coreIdx;

    if (TRUE == PRODUCT_ID_NOT_W_SERIES(handle->productId)) {
        SetClockGate(coreIdx, TRUE);
    }

    vdi_print_vpu_status(coreIdx);
    if(handle->codecMode ==W_AV1_DEC)
    {
        vdi_print_vpu_status_dec(coreIdx);
    }
    if (TRUE == PRODUCT_ID_NOT_W_SERIES(handle->productId)) {
        SetClockGate(coreIdx, FALSE);
    }
}

void PrintEncVpuStatus(EncHandle   handle)
{
    Int32       coreIdx;
    coreIdx   = handle->coreIdx;

    SetClockGate(coreIdx, 1);
    vdi_print_vpu_status(coreIdx);
    vdi_print_vpu_status_enc(coreIdx);
    SetClockGate(coreIdx, 0);
}


void HandleEncoderError(
    EncHandle       handle,
    Uint32          encPicCnt,
    EncOutputInfo*  outputInfo
    )
{
/*lint -save -e527 */
    UNREFERENCED_PARAMETER(handle);
    /*lint -restore */
}

void DumpMemory(const char* path, Uint32 coreIdx, PhysicalAddress addr, Uint32 size, EndianMode endian)
{
    FILE*   ofp;
    Uint8*  buffer;

    VLOG(ERR, "DUMP MEMORY ADDR(0x%16llx) SIZE(%u) FILE(%s)\n", addr, size, path);
    if (NULL == (ofp=osal_fopen(path, "wb"))) {
        VLOG(ERR,"[FAIL]\n");
        return;
    }

    if (NULL == (buffer=(Uint8*)osal_malloc(size))) {
        VLOG(ERR, "<%s:%d> Failed to allocate memory(%d)\n", __FUNCTION__, __LINE__, size);
        osal_fclose(ofp);
        return;
    }

    VpuReadMem(coreIdx, addr, buffer, size, endian);
    osal_fwrite(buffer, 1, size, ofp);
    osal_free(buffer);
    osal_fclose(ofp);
}

void DumpCodeBuffer(const char* path)
{
    Uint8*          buffer;
    vpu_buffer_t    vb;
    PhysicalAddress addr;
    osal_file_t     ofp;

    VLOG(ERR,"DUMP CODE AREA into %s ", path);

    buffer = (Uint8*)osal_malloc(WAVE5_MAX_CODE_BUF_SIZE);
    if ((ofp=osal_fopen(path, "wb")) == NULL) {
        VLOG(ERR,"[FAIL]\n");
    }
    else {
        osal_memset(&vb, 0x00, sizeof(vpu_buffer_t));
        vdi_get_common_memory(0, &vb);

        addr   = vb.phys_addr;
        VpuReadMem(0, addr, buffer, WAVE5_MAX_CODE_BUF_SIZE, VDI_128BIT_LITTLE_ENDIAN);
        osal_fwrite(buffer, 1, WAVE5_MAX_CODE_BUF_SIZE, ofp);
        osal_fclose(ofp);
        VLOG(ERR,"[OK]\n");
    }
    osal_free(buffer);
}

void DumpBitstreamBuffer(Uint32 coreIdx, PhysicalAddress addr, Uint32 size, EndianMode endian, const char* prefix)
{
    char    path[1024];
    FILE*   ofp;

    sprintf(path, "./%s_dump_bitstream_buffer.bin", prefix);
    VLOG(ERR,"DUMP BITSTREAMBUFFER into %s ", path);
    if ((ofp=osal_fopen(path, "wb")) == NULL) {
        VLOG(ERR,"[FAIL]\n");
    }
    else {
        if (size > 0) {
            Uint8* buffer = (Uint8*)osal_malloc(size);
            if (NULL == buffer) {
                osal_fclose(ofp);
                VLOG(ERR, "<%s:%d> Failed to allocate memory(%d)\n", __FUNCTION__, __LINE__, size);
                return;
            }
            VpuReadMem(coreIdx, addr, buffer, size, endian);
            osal_fwrite(buffer, 1, size, ofp);
            osal_free(buffer);
        }
        else {
            VLOG(ERR,">> NO BITSTREAM BUFFER\n");
        }
        osal_fclose(ofp);
        VLOG(ERR,"[OK]\n");
    }
}

void HandleDecoderError(
    DecHandle       handle,
    Uint32          frameIdx,
    DecOutputInfo*  outputInfo
    )
{
    UNREFERENCED_PARAMETER(handle);
    UNREFERENCED_PARAMETER(outputInfo);
}

void PrintMemoryAccessViolationReason(
    Uint32          coreIdx,
    void            *outp
    )
{
    UNREFERENCED_PARAMETER(coreIdx);
    UNREFERENCED_PARAMETER(outp);
}

/**
* \brief           Handle error cases depending on product
* \return  -1      SEQUENCE ERROR
*/
Int32 HandleDecInitSequenceError(DecHandle handle, Uint32 productId, DecOpenParam* openParam, DecInitialInfo* seqInfo, RetCode apiErrorCode)
{
    if (apiErrorCode == RETCODE_MEMORY_ACCESS_VIOLATION) {
        PrintMemoryAccessViolationReason(handle->coreIdx, NULL);
        return -1;
    }

    if (PRODUCT_ID_W_SERIES(productId)) {
        if (seqInfo->seqInitErrReason == HEVC_ETCERR_INIT_SEQ_SPS_NOT_FOUND) {
            return -2;
        } else {
            if (seqInfo->seqInitErrReason == HEVC_SPECERR_OVER_PICTURE_WIDTH_SIZE) {
                VLOG(ERR, "Not supported picture width: MAX_SIZE(8192): %d\n", seqInfo->picWidth);
            }
            if (seqInfo->seqInitErrReason == HEVC_SPECERR_OVER_PICTURE_HEIGHT_SIZE) {
                VLOG(ERR, "Not supported picture height: MAX_SIZE(8192): %d\n", seqInfo->picHeight);
            }
            if (seqInfo->seqInitErrReason == HEVC_SPECERR_OVER_CHROMA_FORMAT) {
                VLOG(ERR, "Not supported chroma idc: %d\n", seqInfo->chromaFormatIDC);
            }
            if (seqInfo->seqInitErrReason == HEVC_SPECERR_OVER_BIT_DEPTH) {
                VLOG(ERR, "Not supported Luma or Chroma bitdepth: L(%d), C(%d)\n", seqInfo->lumaBitdepth, seqInfo->chromaBitdepth);
            }
            if (seqInfo->warnInfo == HEVC_SPECWARN_OVER_PROFILE) {
                VLOG(INFO, "SPEC over profile: %d\n", seqInfo->profile);
            }
            if (seqInfo->warnInfo == HEVC_ETCWARN_INIT_SEQ_VCL_NOT_FOUND) {
                VLOG(INFO, "VCL Not found : RD_PTR(0x%llx), WR_PTR(0x%llx)\n", seqInfo->rdPtr, seqInfo->wrPtr);
            }
            return -1;
        }
    }
    else {
        if (openParam->bitstreamMode == BS_MODE_PIC_END && (seqInfo->seqInitErrReason&(1UL<<31))) {
            VLOG(ERR, "SEQUENCE HEADER NOT FOUND\n");
            return -1;
        }
        else {
            return -1;
        }
    }
}



enum {
    VDI_PRODUCT_ID_980,
    VDI_PRODUCT_ID_960
};

#ifdef CODA9
static int read_pinfo_buffer(int coreIdx, int addr)
{
    int ack;
    int rdata;
#define VDI_LOG_GDI_PINFO_ADDR  (0x1068)
#define VDI_LOG_GDI_PINFO_REQ   (0x1060)
#define VDI_LOG_GDI_PINFO_ACK   (0x1064)
#define VDI_LOG_GDI_PINFO_DATA  (0x106c)
    //------------------------------------------
    // read pinfo - indirect read
    // 1. set read addr     (GDI_PINFO_ADDR)
    // 2. send req          (GDI_PINFO_REQ)
    // 3. wait until ack==1 (GDI_PINFO_ACK)
    // 4. read data         (GDI_PINFO_DATA)
    //------------------------------------------
    vdi_write_register(coreIdx, VDI_LOG_GDI_PINFO_ADDR, addr);
    vdi_write_register(coreIdx, VDI_LOG_GDI_PINFO_REQ, 1);

    ack = 0;
    while (ack == 0)
    {
        ack = vdi_read_register(coreIdx, VDI_LOG_GDI_PINFO_ACK);
    }

    rdata = vdi_read_register(coreIdx, VDI_LOG_GDI_PINFO_DATA);

    //VLOG(INFO, "[READ PINFO] ADDR[%x], DATA[%x]", addr, rdata);
    return rdata;
}

static void printf_gdi_info(int coreIdx, int num, int reset)
{
    int i;
    int bus_info_addr;
    int tmp;
    int val;
    int productId = 0;

    val = vdi_read_register(coreIdx, VPU_PRODUCT_CODE_REGISTER);
    if ((val&0xff00) == 0x3200) val = 0x3200;

    if (PRODUCT_CODE_W_SERIES(val)) {
        return;
    }
    else if (PRODUCT_CODE_NOT_W_SERIES(val)) {
        if (val == CODA960_CODE || val == BODA950_CODE)
            productId = VDI_PRODUCT_ID_960;
        else if (val == CODA980_CODE)
            productId = VDI_PRODUCT_ID_980;
        else
            return;
    }
    else {
        VLOG(ERR, "Unknown product id : %08x\n", val);
        return;
    }

    if (productId == VDI_PRODUCT_ID_980)
        VLOG(INFO, "\n**GDI information for GDI_20\n");
    else
        VLOG(INFO, "\n**GDI information for GDI_10\n");

    for (i=0; i < num; i++)
    {

#define VDI_LOG_GDI_INFO_CONTROL 0x1400
        if (productId == VDI_PRODUCT_ID_980)
            bus_info_addr = VDI_LOG_GDI_INFO_CONTROL + i*(0x20);
        else
            bus_info_addr = VDI_LOG_GDI_INFO_CONTROL + i*0x14;
        if (reset)
        {
            vdi_write_register(coreIdx, bus_info_addr, 0x00);
            bus_info_addr += 4;
            vdi_write_register(coreIdx, bus_info_addr, 0x00);
            bus_info_addr += 4;
            vdi_write_register(coreIdx, bus_info_addr, 0x00);
            bus_info_addr += 4;
            vdi_write_register(coreIdx, bus_info_addr, 0x00);
            bus_info_addr += 4;
            vdi_write_register(coreIdx, bus_info_addr, 0x00);

            if (productId == VDI_PRODUCT_ID_980)
            {
                bus_info_addr += 4;
                vdi_write_register(coreIdx, bus_info_addr, 0x00);

                bus_info_addr += 4;
                vdi_write_register(coreIdx, bus_info_addr, 0x00);

                bus_info_addr += 4;
                vdi_write_register(coreIdx, bus_info_addr, 0x00);
            }

        }
        else
        {
            VLOG(INFO, "index = %02d", i);

            tmp = read_pinfo_buffer(coreIdx, bus_info_addr);	//TiledEn<<20 ,GdiFormat<<17,IntlvCbCr,<<16 GdiYuvBufStride
            VLOG(INFO, " control = 0x%08x", tmp);

            bus_info_addr += 4;
            tmp = read_pinfo_buffer(coreIdx, bus_info_addr);
            VLOG(INFO, " pic_size = 0x%08x", tmp);

            bus_info_addr += 4;
            tmp = read_pinfo_buffer(coreIdx, bus_info_addr);
            VLOG(INFO, " y-top = 0x%08x", tmp);

            bus_info_addr += 4;
            tmp = read_pinfo_buffer(coreIdx, bus_info_addr);
            VLOG(INFO, " cb-top = 0x%08x", tmp);

            bus_info_addr += 4;
            tmp = read_pinfo_buffer(coreIdx, bus_info_addr);
            VLOG(INFO, " cr-top = 0x%08x", tmp);
            if (productId == VDI_PRODUCT_ID_980)
            {
                bus_info_addr += 4;
                tmp = read_pinfo_buffer(coreIdx, bus_info_addr);
                VLOG(INFO, " y-bot = 0x%08x", tmp);

                bus_info_addr += 4;
                tmp = read_pinfo_buffer(coreIdx, bus_info_addr);
                VLOG(INFO, " cb-bot = 0x%08x", tmp);

                bus_info_addr += 4;
                tmp = read_pinfo_buffer(coreIdx, bus_info_addr);
                VLOG(INFO, " cr-bot = 0x%08x", tmp);
            }
            VLOG(INFO, "\n");
        }
    }
}
#endif

void vdi_make_log(unsigned long coreIdx, int productId, const char *str, int step)
{ //lint !e578
    Uint32 val;
    int addr;

    if (productId == PRODUCT_ID_521) {
        addr = W5_CMD_INSTANCE_INFO;
    } else if (productId == PRODUCT_ID_420) {
        addr = W4_INST_INDEX;
    } else {
        VLOG(INFO, "%s Invalid product id.\n", FILE_TAG);
        return;
    }
    val = VpuReadReg(coreIdx, addr);
    val &= 0xffff;
    if (step == 1)
        VLOG(INFO, "\n**%s start(%d)\n", str, val);
    else if (step == 2)	//
        VLOG(INFO, "\n**%s timeout(%d)\n", str, val);
    else
        VLOG(INFO, "\n**%s end(%d)\n", str, val);
}

void vdi_log(unsigned long coreIdx, int cmd, int step)
{ //lint !e578
    int i;
    int productId;

    if (coreIdx >= MAX_NUM_VPU_CORE)
        return ;

    productId = VPU_GetProductId(coreIdx);

    if (productId == PRODUCT_ID_420) {
        switch(cmd)
        {
        case INIT_VPU:
            vdi_make_log(coreIdx, productId, "INIT_VPU", step);
            break;
        case DEC_PIC_HDR: //SET_PARAM for ENC
            vdi_make_log(coreIdx, productId, "SET_PARAM(ENC), DEC_PIC_HDR(DEC)", step);
            break;
        case FINI_SEQ:
            vdi_make_log(coreIdx, productId, "FINI_SEQ", step);
            break;
        case DEC_PIC://ENC_PIC for ENC
            vdi_make_log(coreIdx, productId, "DEC_PIC, ENC_PIC", step);
            break;
        case SET_FRAMEBUF:
            vdi_make_log(coreIdx, productId, "SET_FRAMEBUF", step);
            break;
        case FLUSH_DECODER:
            vdi_make_log(coreIdx, productId, "FLUSH_DECODER", step);
            break;
        case GET_FW_VERSION:
            vdi_make_log(coreIdx, productId, "GET_FW_VERSION", step);
            break;
        case QUERY_DECODER:
            vdi_make_log(coreIdx, productId, "QUERY_DECODER", step);
            break;
        case SLEEP_VPU:
            vdi_make_log(coreIdx, productId, "SLEEP_VPU", step);
            break;
        case CREATE_INSTANCE:
            vdi_make_log(coreIdx, productId, "CREATE_INSTANCE", step);
            break;
        case RESET_VPU:
            vdi_make_log(coreIdx, productId, "RESET_VPU", step);
            break;
        default:
            vdi_make_log(coreIdx, productId, "ANY_CMD", step);
            break;
        }
    } else if (productId == PRODUCT_ID_521)
    {
        switch(cmd)
        {
        case W5_INIT_VPU:
            vdi_make_log(coreIdx, productId, "INIT_VPU", step);
            break;
        case W5_ENC_SET_PARAM:
            vdi_make_log(coreIdx, productId, "ENC_SET_PARAM", step);
            break;
        case W5_INIT_SEQ:
            vdi_make_log(coreIdx, productId, "DEC INIT_SEQ", step);
            break;
        case W5_DESTROY_INSTANCE:
            vdi_make_log(coreIdx, productId, "DESTROY_INSTANCE", step);
            break;
        case W5_DEC_PIC://ENC_PIC for ENC
            vdi_make_log(coreIdx, productId, "DEC_PIC(ENC_PIC)", step);
            break;
        case W5_SET_FB:
            vdi_make_log(coreIdx, productId, "SET_FRAMEBUF", step);
            break;
        case W5_FLUSH_INSTANCE:
            vdi_make_log(coreIdx, productId, "FLUSH INSTANCE", step);
            break;
        case W5_QUERY:
            vdi_make_log(coreIdx, productId, "QUERY", step);
            break;
        case W5_SLEEP_VPU:
            vdi_make_log(coreIdx, productId, "SLEEP_VPU", step);
            break;
        case W5_WAKEUP_VPU:
            vdi_make_log(coreIdx, productId, "WAKEUP_VPU", step);
            break;
        case W5_UPDATE_BS:
            vdi_make_log(coreIdx, productId, "UPDATE_BS", step);
            break;
        case W5_CREATE_INSTANCE:
            vdi_make_log(coreIdx, productId, "CREATE_INSTANCE", step);
            break;
        case W5_RESET_VPU:
            vdi_make_log(coreIdx, productId, "RESET_VPU", step);
            break;
        default:
            vdi_make_log(coreIdx, productId, "ANY_CMD", step);
            break;
        }
    }
#ifdef CODA9
    else if (PRODUCT_ID_NOT_W_SERIES(productId))
    {
        switch(cmd)
        {
        case ENC_SEQ_INIT://DEC_SEQ_INNT
            vdi_make_log(coreIdx, "SEQ_INIT", step);
            break;
        case ENC_SEQ_END://DEC_SEQ_END
            vdi_make_log(coreIdx, "SEQ_END", step);
            break;
        case PIC_RUN:
            vdi_make_log(coreIdx, "PIC_RUN", step);
            break;
        case SET_FRAME_BUF:
            vdi_make_log(coreIdx, "SET_FRAME_BUF", step);
            break;
        case ENCODE_HEADER:
            vdi_make_log(coreIdx, "ENCODE_HEADER", step);
            break;
        case ENC_CHANGE_PARAMETER:
            vdi_make_log(coreIdx, "ENC_CHANGE_PARAMETER", step);
            break;
        case DEC_BUF_FLUSH:
            vdi_make_log(coreIdx, "DEC_BUF_FLUSH", step);
            break;
        case FIRMWARE_GET:
            vdi_make_log(coreIdx, "FIRMWARE_GET", step);
            break;
        case ENC_PARA_SET:
            vdi_make_log(coreIdx, "ENC_PARA_SET", step);
            break;
        case DEC_PARA_SET:
            vdi_make_log(coreIdx, "DEC_PARA_SET", step);
            break;
        default:
            vdi_make_log(coreIdx, "ANY_CMD", step);
            break;
        }
    }
#endif

    for (i=0x0; i<0x200; i=i+16) { // host IF register 0x100 ~ 0x200
        VLOG(INFO, "0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", i,
            vdi_read_register(coreIdx, i), vdi_read_register(coreIdx, i+4),
            vdi_read_register(coreIdx, i+8), vdi_read_register(coreIdx, i+0xc));
    }

    if (productId == PRODUCT_ID_521)
    {
        if (cmd == W5_INIT_VPU || cmd == W5_RESET_VPU || cmd == W5_CREATE_INSTANCE)
        {
            vdi_print_vpu_status(coreIdx);
        }
    } else if (productId == PRODUCT_ID_420) {
        if (cmd == INIT_VPU || cmd == RESET_VPU || cmd == CREATE_INSTANCE)
        {
            vdi_print_vpu_status(coreIdx);
        }
    }
#ifdef CODA9
    else if (PRODUCT_ID_NOT_W_SERIES(productId))
    {
        if (cmd == PIC_RUN && step== 0)
        {
            printf_gdi_info(coreIdx, 32, 0);

#define VDI_LOG_MBC_BUSY 0x0440
#define VDI_LOG_MC_BASE	 0x0C00
#define VDI_LOG_MC_BUSY	 0x0C04
#define VDI_LOG_GDI_BUS_STATUS (0x10F4)
#define VDI_LOG_ROT_SRC_IDX	 (0x400 + 0x10C)
#define VDI_LOG_ROT_DST_IDX	 (0x400 + 0x110)

            VLOG(INFO, "MBC_BUSY = %x\n", vdi_read_register(coreIdx, VDI_LOG_MBC_BUSY));
            VLOG(INFO, "MC_BUSY = %x\n", vdi_read_register(coreIdx, VDI_LOG_MC_BUSY));
            VLOG(INFO, "MC_MB_XY_DONE=(y:%d, x:%d)\n", (vdi_read_register(coreIdx, VDI_LOG_MC_BASE) >> 20) & 0x3F, (vdi_read_register(coreIdx, VDI_LOG_MC_BASE) >> 26) & 0x3F);
            VLOG(INFO, "GDI_BUS_STATUS = %x\n", vdi_read_register(coreIdx, VDI_LOG_GDI_BUS_STATUS));

            VLOG(INFO, "ROT_SRC_IDX = %x\n", vdi_read_register(coreIdx, VDI_LOG_ROT_SRC_IDX));
            VLOG(INFO, "ROT_DST_IDX = %x\n", vdi_read_register(coreIdx, VDI_LOG_ROT_DST_IDX));

            VLOG(INFO, "P_MC_PIC_INDEX_0 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x200));
            VLOG(INFO, "P_MC_PIC_INDEX_1 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x20c));
            VLOG(INFO, "P_MC_PIC_INDEX_2 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x218));
            VLOG(INFO, "P_MC_PIC_INDEX_3 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x230));
            VLOG(INFO, "P_MC_PIC_INDEX_3 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x23C));
            VLOG(INFO, "P_MC_PIC_INDEX_4 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x248));
            VLOG(INFO, "P_MC_PIC_INDEX_5 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x254));
            VLOG(INFO, "P_MC_PIC_INDEX_6 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x260));
            VLOG(INFO, "P_MC_PIC_INDEX_7 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x26C));
            VLOG(INFO, "P_MC_PIC_INDEX_8 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x278));
            VLOG(INFO, "P_MC_PIC_INDEX_9 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x284));
            VLOG(INFO, "P_MC_PIC_INDEX_a = %x\n", vdi_read_register(coreIdx, MC_BASE+0x290));
            VLOG(INFO, "P_MC_PIC_INDEX_b = %x\n", vdi_read_register(coreIdx, MC_BASE+0x29C));
            VLOG(INFO, "P_MC_PIC_INDEX_c = %x\n", vdi_read_register(coreIdx, MC_BASE+0x2A8));
            VLOG(INFO, "P_MC_PIC_INDEX_d = %x\n", vdi_read_register(coreIdx, MC_BASE+0x2B4));

            VLOG(INFO, "P_MC_PICIDX_0 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x028));
            VLOG(INFO, "P_MC_PICIDX_1 = %x\n", vdi_read_register(coreIdx, MC_BASE+0x02C));
        }
    }
#endif
    else {
        VLOG(ERR, "Unknown product id : %08x\n", productId);
        return;
    }
}

void print_busy_timeout_status(Uint32 coreIdx, Uint32 product_code, Uint32 pc)
{
    if (PRODUCT_CODE_W_SERIES(product_code) && product_code != WAVE420_CODE) {
        wave5xx_vcpu_status(coreIdx);
    } else {
        Uint32 idx;
        for (idx=0; idx<1; idx++) {
            VLOG(ERR, "[VDI] vdi_wait_vpu_busy timeout, PC=0x%x\n", vdi_read_register(coreIdx, pc));
            {
                Uint32 vcpu_reg[31]= {0,};
                int i;
                // --------- VCPU register Dump
                VLOG(INFO, "[+] VCPU REG Dump\n");
                VLOG(INFO, "INT REASON %x\n",
                    vdi_read_register(coreIdx, W5_VPU_VINT_REASON));
                for (i = 0; i < 25; i++)
                {
                    vdi_write_register(coreIdx, 0x14, (1 << 9) | (i & 0xff));
                    vcpu_reg[i] = vdi_read_register(coreIdx, 0x1c);

                    if (i < 16)
                    {
                        VLOG(INFO, "0x%08x\n", vcpu_reg[i]);
                        if ((i % 4) == 3)
                            VLOG(INFO, "\n");
                    }
                    else
                    {
                        switch (i)
                        {
                        case 16:
                            VLOG(INFO, "CR0: 0x%08x\n", vcpu_reg[i]);
                            break;
                        case 17:
                            VLOG(INFO, "CR1: 0x%08x\n", vcpu_reg[i]);
                            break;
                        case 18:
                            VLOG(INFO, "ML:  0x%08x\n", vcpu_reg[i]);
                            break;
                        case 19:
                            VLOG(INFO, "MH:  0x%08x\n", vcpu_reg[i]);
                            break;
                        case 21:
                            VLOG(INFO, "LR:  0x%08x\n", vcpu_reg[i]);
                            break;
                        case 22:
                            VLOG(INFO, "PC:  0x%08x\n", vcpu_reg[i]);
                            break;
                        case 23:
                            VLOG(INFO, "SR:  0x%08x\n", vcpu_reg[i]);
                            break;
                        case 24:
                            VLOG(INFO, "SSP: 0x%08x\n", vcpu_reg[i]);
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
}

void wave5xx_vcore_status(
    Uint32 coreIdx
    )
{
    Uint32 i;
    Uint32 temp;

    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(INFO,"------                            VCORE BPU STATUS                        -----\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");

    VLOG(INFO,"[+] BPU REG Dump\n");
    for (i=0;i < 20; i++) {
        temp = vdi_fio_read_register(coreIdx, (W5_REG_BASE + 0x8000 + 0x18));
        VLOG(INFO,"BITPC = 0x%08x\n", temp);
    }

/*
    VLOG(INFO, "r0 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x0) );
    VLOG(INFO, "r1 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x1) );
    VLOG(INFO, "r2 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x2) );
    VLOG(INFO, "r3 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x3) );

    VLOG(INFO, "r4 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x4) );
    VLOG(INFO, "r5 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x5) );
    VLOG(INFO, "r6 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x6) );
    VLOG(INFO, "r7 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x7) );

    VLOG(INFO, "stack0 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x10) );
    VLOG(INFO, "stack1 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x11) );
    VLOG(INFO, "stack2 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x12) );
    VLOG(INFO, "stack3 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x13) );

    VLOG(INFO, "stack4 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x14) );
    VLOG(INFO, "stack5 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x15) );
    VLOG(INFO, "stack6 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x16) );
    VLOG(INFO, "stack7 : 0x%08x \n", vdi_irb_read_register(coreIdx, 0, 0x17) );
*/

    VLOG(INFO,"[+] BPU Debug message REG Dump\n");
    VLOG(INFO,"[MSG_0:0x%08x], [MSG_1:0x%08x],[MSG_2:0x%08x],[MSG_3:0x%08x],[MSG_4:0x%08x],[MSG_5:0x%08x] \n",
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1A8),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1AC),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1B0),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1B4),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1B8),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1BC));

    VLOG(INFO,"[-] BPU Debug message REG Dump\n");
    VLOG(INFO,"[+] BPU interface REG Dump\n");
    for(i = 0x8000; i < 0x80FC; i += 16) {
        VLOG(INFO,"0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", (W5_REG_BASE + i),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i)),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 4 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 8 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 12)));
    }
    VLOG(INFO,"[-] BPU interfrace REG Dump\n");



    VLOG(INFO,"[+] MIB REG Dump\n");
    temp  = vdi_irb_read_register(coreIdx, 0, 0x110);
    VLOG(INFO,"MIB_EXTADDR        : 0x%08x , External base address \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x111);
    VLOG(INFO,"MIB_INT_ADDR       : 0x%08x , Internal base address (MIBMEM) \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x112);
    VLOG(INFO,"MIB_DATA_CNT       : 0x%08x , Length (8-byte unit) \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x113);
    VLOG(INFO,"MIB_COMMAND        : 0x%08x , COMMAND[load, save] \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x114);
    VLOG(INFO,"MIB_BUSY           : 0x%08x , Busy status \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x116);
    VLOG(INFO,"MIB_WREQ           : 0x%08x , Write response done \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x117);
    VLOG(INFO,"MIB_BUSID          : 0x%08x , GDI bus ID for core \n", temp);
    VLOG(INFO,"[-] MIB REG Dump\n");

    VLOG(INFO,"[+] RDMA REG Dump\n");
    temp  = vdi_irb_read_register(coreIdx, 0, 0x120);
    VLOG(INFO,"RDMA_WR_SEL          : 0x%08x , [0] : selection flag for writing register, 0 - for GBIN0, 1- for GBIN1 \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x121);
    VLOG(INFO,"RDMA_RD_SEL          : 0x%08x , [0] : selection flag for reading register,  \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x122);
    VLOG(INFO,"RDMA_INIT            : 0x%08x , (WO) 1 - init RDMA, (RO) 1 - init_busy during RDMA initialize  \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x123);
    VLOG(INFO,"RDMA_LOAD_CMD        : 0x%08x , [0] auto_mode,[1] manual_mode  \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x125);
    VLOG(INFO,"RDMA_BASE_ADDR       : 0x%08x , Base address after init, should be 16byte align \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x126);
    VLOG(INFO,"RDMA_END_ADDR        : 0x%08x , RDMA end address, if current >= rdma end addr, empty intterupt is occrured \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x127);
    VLOG(INFO,"RDMA_ENDIAN          : 0x%08x , ENDIAN setting for RDMA \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x128);
    VLOG(INFO,"RDMA_CUR_ADDR        : 0x%08x , RDMA current addr, after loading, current addr is increased with load Bytes \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x129);;
    VLOG(INFO,"RDMA_STATUS          : 0x%08x , [0] if 1, RMDA busy [30:28] load command count [31] if 1, bin_rmda_empty \n", temp);
    temp  = vdi_irb_read_register(coreIdx, 0, 0x12A);;
    VLOG(INFO,"RDMA_DBG_INFO        : 0x%08x , RDMA debug info \n", temp);
    VLOG(INFO,"[+] RDMA REG Dump\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(INFO,"------                            VCORE STATUS                              -----\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    // --------- VCE register Dump
    VLOG(INFO,"[+] VCE REG Dump Core0\n");
    for (i=0x000; i<0x1fc; i+=16) {
        VLOG(INFO,"0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", i,
            ReadRegVCE(coreIdx, 0, (i+0x00)),
            ReadRegVCE(coreIdx, 0, (i+0x04)),
            ReadRegVCE(coreIdx, 0, (i+0x08)),
            ReadRegVCE(coreIdx, 0, (i+0x0c)));
    }
    VLOG(INFO,"[-] VCE REG Dump\n");
}


void wave5xx_PP_status(
    Uint32 coreIdx
    )
{
    Uint32 temp;

    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(INFO,"------                            PP STATUS                               -----\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");

    VLOG(INFO,"[+] PP COMMAND REG Dump\n");
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x0);
    VLOG(INFO,"PP_CMD               : 0x%08x , [0] pic_init_c, [1] soft_reset_c \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x4);
    VLOG(INFO,"PP_CTB_SIZE          : 0x%08x , 0:CTB16, 1:CTB32, 2:CTB64, 3:CTB128 \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x48);
    VLOG(INFO,"PP_LF_CRTL           : 0x%08x , [0] bwb_chroma_out_disable \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x4C);
    VLOG(INFO,"PP_BWB_OUT_FORMAT    : 0x%08x , \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x50);
    VLOG(INFO,"PP_BWB_STRIDE        : 0x%08x , [15: 0] bwb_chr_stride [31:16] bwb_lum_stride \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x54);
    VLOG(INFO,"PP_BWB_SIZE          : 0x%08x , [15: 0] bwb_pic_height [31:16] bwb_pic_width \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x80);
    VLOG(INFO,"PP_STATUS            : 0x%08x \n ", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x84);
    VLOG(INFO,"PP_BWB_DEBUG0        : 0x%08x \n ", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x88);
    VLOG(INFO,"PP_BWB_DEBUG1        : 0x%08x \n ", temp);
    VLOG(INFO,"[-] PP COMMAND REG Dump\n");

    VLOG(INFO,"[+] PP SCALER REG Dump\n");
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x14);
    VLOG(INFO,"PP_SCL_PARAM         : 0x%08x , 0:scaler enable \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x18);
    VLOG(INFO,"PP_SCL_IN_DISP_SIZE  : 0x%08x , [15: 0] scl_in_disp_pic_height, [31:16] scl_in_disp_pic_width \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x1C);
    VLOG(INFO,"PP_SCL_IN_SIZE       : 0x%08x , [15: 0] scl_in_pic_height, [31:16] scl_in_disp_pic_width \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x20);
    VLOG(INFO,"PP_SCL_OUT_SIZE      : 0x%08x , [15: 0] scl_out_pic_height, [31:16] scl_out_pic_width \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x20);
    VLOG(INFO,"PP_SCL_OUT_SIZE      : 0x%08x , [15: 0] scl_out_pic_height, [31:16] scl_out_pic_width \n", temp);
    VLOG(INFO,"[-] PP SCALER REG Dump\n");

    VLOG(INFO,"[+] PP IFBC REG Dump\n");
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x58);
    VLOG(INFO,"IFBC_NO_MORE_REQ     : 0x%08x , [0] ifbc_no_more_req [31] soft_reset_ready  \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x5C);
    VLOG(INFO,"IFBC_PICSIZE         : 0x%08x , [15: 0] ifbc_pic_height [31:16]ifbc_pic_width \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x60);
    VLOG(INFO,"IFBC_BYTE_FORMAT     : 0x%08x , [1:0] ifbc_byte_format \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x64);
    VLOG(INFO,"IFBC_RUN_MODE        : 0x%08x , [0] ifbc_enable [1] pp_out_disable \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x68);
    VLOG(INFO,"IFBC_Y_BASE          : 0x%08x , [25:0] base_ifbc_y \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x6C);
    VLOG(INFO,"IFBC_UV_BASE         : 0x%08x , [25:0] base_ifbc_uv \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x70);
    VLOG(INFO,"IFBC_TILE_INFO       : 0x%08x \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x74);
    VLOG(INFO,"IFBC_PIC_WIDTH_MOD96 : 0x%08x \n", temp);
    temp  = vdi_fio_read_register(coreIdx, W5_REG_BASE + 0xD000 + 0x78);
    VLOG(INFO,"IFBC_TILE_STRIDE     : 0x%08x \n", temp);
    VLOG(INFO,"[-] PP IFBC REG Dump\n");
}

void wave5xx_bpu_status(
    Uint32 coreIdx
    )
{
    Uint32 i;
    Uint32 temp;

    VLOG(INFO,"[+] BPU REG Dump\n");
    for (i=0;i < 20; i++) {
        temp = vdi_fio_read_register(coreIdx, (W5_REG_BASE + 0x8000 + 0x18));
        VLOG(ERR,"BITPC = 0x%08x\n", temp);
    }

    temp = vdi_fio_read_register(coreIdx, (W5_REG_BASE + 0x8000 + 0x30));
    VLOG(ERR,"BIT_BUSY Core0=0x%08x \n", temp);

    for (i=0; i < 8; i += 4 ) {
        temp = vdi_fio_read_register(coreIdx, (W5_REG_BASE + 0x8000 + 0x80 + i));
        VLOG(ERR, "stack[%d] Core0=0x%08x\n", i, temp);
    }



    for(i = 0x8000; i < 0x81FC; i += 16) {
        VLOG(INFO,"0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", (W5_REG_BASE + i),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i)),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 4 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 8 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 12)));
    }

    VLOG(INFO,"[-] BPU REG Dump\n");

    VLOG(INFO,"[+] MIB REG Dump\n");
    for (i=0x110 ; i < 0x118 ; i++) {
        temp  = vdi_irb_read_register(coreIdx, 0, i);
        VLOG(ERR,"MIB 0x%08x Core0=0x%08x\n", i, temp);
    }
    VLOG(INFO,"[-] MIB REG Dump\n");


    VLOG(INFO,"[-] BPU MSG REG Dump\n");

    VLOG(INFO,"[MSG_0:0x%08x], [MSG_1:0x%08x],[MSG_2:0x%08x],[MSG_3:0x%08x],[MSG_4:0x%08x],[MSG_5:0x%08x] \n",
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1A8),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1AC),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1B0),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1B4),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1B8),
        vdi_fio_read_register(coreIdx, W5_REG_BASE + 0x8000 + 0x1BC));

    VLOG(INFO,"[-] BPU MSG REG Dump\n");

}

void vdi_print_vpu_status_enc(unsigned long coreIdx)
{
    int       vce_enc_debug[12] = {0, };
    int       set_mode;
    int       vcore_num, vcore_idx;
    int i;

    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(INFO,"------                           Encoder only                                                         -----\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(ERR,"BS_OPT: 0x%08x\n", VpuReadReg(coreIdx, W5_BS_OPTION));

    VLOG(ERR,"[+] VCPU DMA Dump\n");
    for(i = 0x2000; i < 0x2018; i += 16) {
        VLOG(INFO,"0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", (W5_REG_BASE + i),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i)),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 4 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 8 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 12)));
    }
    VLOG(ERR,"[-] VCPU DMA Dump\n");

    VLOG(ERR,"[+] VCPU HOST REG Dump\n");
    for(i = 0x3000; i < 0x30fc; i += 16) {
        VLOG(INFO,"0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", (W5_REG_BASE + i),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i)),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 4 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 8 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 12)));
    }
    VLOG(ERR,"[-] VCPU HOST REG Dump\n");

    VLOG(ERR,"[+] VCPU ENT ENC REG Dump\n");
    for(i = 0x6800; i < 0x7000; i += 16) {
        VLOG(INFO,"0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", (W5_REG_BASE + i),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i)),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 4 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 8 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 12)));
    }
    VLOG(ERR,"[-] VCPU ENT ENC REG Dump\n");

    VLOG(ERR,"[+] VCPU HOST MEM Dump\n");
    for(i = 0x7000; i < 0x70fc; i += 16) {
        VLOG(INFO,"0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", (W5_REG_BASE + i),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i)),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 4 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 8 )),
            vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 12)));
    }
    VLOG(ERR,"[-] VCPU SPP Dump\n");

    VLOG(ERR,"vce run flag = %d\n", VpuReadReg(coreIdx, 0x1E8));


    VLOG(ERR,"-------------------------------------------------------------------------------\n");
    VLOG(ERR,"------                            VCE DUMP(ENC)                           -----\n");
    VLOG(ERR,"-------------------------------------------------------------------------------\n");
    vce_enc_debug[0] = 0x0ba0;//MODE SEL //parameter VCE_ENC_DEBUG0            = 9'h1A0;
    vce_enc_debug[1] = 0x0ba4;
    vce_enc_debug[2] = 0x0ba8;
    vce_enc_debug[3] = 0x0bac;
    vce_enc_debug[4] = 0x0bb0;
    vce_enc_debug[5] = 0x0bb4;
    vce_enc_debug[6] = 0x0bb8;
    vce_enc_debug[7] = 0x0bbc;
    vce_enc_debug[8] = 0x0bc0;
    vce_enc_debug[9] = 0x0bc4;
    set_mode              = 0x0ba0;
    vcore_num            = 1;


    for (vcore_idx = 0; vcore_idx < vcore_num ; vcore_idx++) {
        VLOG(ERR,"==========================================\n");
        VLOG(ERR,"[+] VCE REG Dump VCORE_IDX : %d\n",vcore_idx);
        VLOG(ERR,"==========================================\n");
        DisplayVceEncReadVCE             (coreIdx, vcore_idx);
        DisplayVceEncDebugCommon521      (coreIdx, vcore_idx, set_mode, vce_enc_debug[0], vce_enc_debug[1], vce_enc_debug[2]);
        DisplayVceEncDebugMode2          (coreIdx, vcore_idx, set_mode, vce_enc_debug);
    }
}

void vdi_print_vpu_status_dec(unsigned long coreIdx)
{
        Uint32 i;

        VLOG(INFO,"-------------------------------------------------------------------------------\n");
        VLOG(INFO,"------                           Decoder only                             -----\n");
        VLOG(INFO,"-------------------------------------------------------------------------------\n");

        /// -- VCPU ENTROPY PERI DECODE Common
        VLOG(INFO,"[+] VCPU ENT DEC REG Dump\n");
        for(i = 0x6000; i < 0x6800; i += 16) {
            VLOG(INFO,"0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", (W5_REG_BASE + i),
                vdi_fio_read_register(coreIdx, (W5_REG_BASE + i)),
                vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 4 )),
                vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 8 )),
                vdi_fio_read_register(coreIdx, (W5_REG_BASE + i + 12)));
        }
        VLOG(INFO,"[-] VCPU ENT DEC REG Dump\n");
}


void wave5xx_vcpu_status (unsigned long coreIdx)
{
#ifdef MCTS_RC_TEST
    return;
#endif //MCTS_RC_TEST

    Uint32 vcpu_reg[31]= {0,};
    Uint32 i;

    Uint32 que_status;
    Uint32 stage_1;
    Uint32 stage_2;
    Uint32 stage_3;
    Uint32 instance_done;

    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(INFO,"------                            Scheduler STATUS                        -----\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    {
        que_status = vdi_read_register(coreIdx,  0x1e0);
        VLOG(INFO, "COMMAND_QUE_CNT %d  : REPORT_QUE_CNT : %d \n", que_status >> 16, que_status & 0xffff);
        stage_1 = vdi_read_register(coreIdx, 0x1f0);
        VLOG(INFO, "PARSING_INSTANCE     : 0x%08x \n", stage_1);
        stage_2 = vdi_read_register(coreIdx, 0x1f4);
        VLOG(INFO, "DECODING_INSTANCE     : 0x%08x \n", stage_2);
        stage_3 = vdi_read_register(coreIdx, 0x1f8);
        VLOG(INFO, "ENCODING_INSTANCE     : 0x%08x \n", stage_3);
        instance_done = vdi_read_register(coreIdx, 0x1fC);
        VLOG(INFO, "QUEUED_COMMAND_DONE : 0x%08x \n", instance_done);
    }

    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(INFO,"------                            VCPU CORE STATUS                        -----\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
   // --------- VCPU register Dump
    VLOG(INFO,"[+] VCPU REG Dump\n");
    for (i = 0; i < 25; i++) {
        VpuWriteReg (coreIdx, 0x14, (1<<9) | (i & 0xff));
        vcpu_reg[i] = VpuReadReg (coreIdx, 0x1c);

        if (i < 16) {
            VLOG(INFO,"0x%08x\n",  vcpu_reg[i]);
            if ((i % 4) == 3) VLOG(INFO,"\n");
        }
        else {
            switch (i) {
            case 16: VLOG(INFO,"CR0: 0x%08x\n", vcpu_reg[i]); break;
            case 17: VLOG(INFO,"CR1: 0x%08x\n", vcpu_reg[i]); break;
            case 18: VLOG(INFO,"ML:  0x%08x\n", vcpu_reg[i]); break;
            case 19: VLOG(INFO,"MH:  0x%08x\n", vcpu_reg[i]); break;
            case 21: VLOG(INFO,"LR:  0x%08x\n", vcpu_reg[i]); break;
            case 22: VLOG(INFO,"PC:  0x%08x\n", vcpu_reg[i]); break;
            case 23: VLOG(INFO,"SR:  0x%08x\n", vcpu_reg[i]); break;
            case 24: VLOG(INFO,"SSP: 0x%08x\n", vcpu_reg[i]); break;
            default: break;
            }
        }
    }

    for ( i = 0 ; i < 20 ; i++) {
        VLOG(INFO, "LR=0x%x, PC=0x%x\n", vdi_read_register(coreIdx, W5_VCPU_CUR_LR), vdi_read_register(coreIdx, W5_VCPU_CUR_PC));
    }
    VLOG(INFO, "VCPU_BUSY_STATUS    : 0x%08x , VPU command re-enterance check \n", vdi_read_register(coreIdx, 0x70) );
    VLOG(INFO, "VCPU_HALT_STATUS    : 0x%08x , [3:0] VPU bus transaction [4] halt status \n", vdi_read_register(coreIdx, 0x74) );
    VLOG(INFO,"[-] VCPU CORE REG Dump\n");

    VLOG(INFO,"[-] VCPU REG Dump\n");
    /// -- VCPU PERI DECODE Common
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(INFO,"------                            VCPU PERI(SPP)                          -----\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    PrintWave5xxDecSppStatus(coreIdx);
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    VLOG(INFO,"------                            VCPU PERI(PRESCAN)                      -----\n");
    VLOG(INFO,"-------------------------------------------------------------------------------\n");
    PrintWave5xxDecPrescanStatus(coreIdx);
}

void wave420_vcpu_status(unsigned long coreIdx)
{
	int      rd, wr;
	unsigned int    tq, ip, mc, lf;
	unsigned int    avail_cu, avail_tu, avail_tc, avail_lf, avail_ip;
	unsigned int    ctu_fsm, nb_fsm, cabac_fsm, cu_info, mvp_fsm, tc_busy, lf_fsm, bs_data, bbusy, fv;
	unsigned int    reg_val;
	unsigned int    index;
	unsigned int    vcpu_reg[31]= {0,};

	VLOG(INFO, "-------------------------------------------------------------------------------\n");
	VLOG(INFO, "------                            VCPU STATUS                             -----\n");
	VLOG(INFO, "-------------------------------------------------------------------------------\n");
	rd = VpuReadReg(coreIdx, W4_BS_RD_PTR);
	wr = VpuReadReg(coreIdx, W4_BS_WR_PTR);
	VLOG(INFO, "RD_PTR: 0x%08x WR_PTR: 0x%08x BS_OPT: 0x%08x BS_PARAM: 0x%08x\n",
		rd, wr, VpuReadReg(coreIdx, W4_BS_OPTION), VpuReadReg(coreIdx, W4_BS_PARAM));

	// --------- VCPU register Dump
	VLOG(INFO, "[+] VCPU REG Dump\n");
	for (index = 0; index < 25; index++) {
		VpuWriteReg (coreIdx, 0x14, (1<<9) | (index & 0xff));
		vcpu_reg[index] = VpuReadReg (coreIdx, 0x1c);

		if (index < 16) {
			VLOG(INFO, "0x%08x\n",  vcpu_reg[index]);
			if ((index % 4) == 3) VLOG(INFO, "\n");
		}
		else {
			switch (index) {
			case 16: VLOG(INFO, "CR0: 0x%08x\n", vcpu_reg[index]); break;
			case 17: VLOG(INFO, "CR1: 0x%08x\n", vcpu_reg[index]); break;
			case 18: VLOG(INFO, "ML:  0x%08x\n", vcpu_reg[index]); break;
			case 19: VLOG(INFO, "MH:  0x%08x\n", vcpu_reg[index]); break;
			case 21: VLOG(INFO, "LR:  0x%08x\n", vcpu_reg[index]); break;
			case 22: VLOG(INFO, "PC:  0x%08x\n", vcpu_reg[index]);break;
			case 23: VLOG(INFO, "SR:  0x%08x\n", vcpu_reg[index]);break;
			case 24: VLOG(INFO, "SSP: 0x%08x\n", vcpu_reg[index]);break;
			}
		}
	}
	VLOG(INFO, "[-] VCPU REG Dump\n");
	// --------- BIT register Dump
	VLOG(INFO, "[+] BPU REG Dump\n");
	VLOG(INFO, "BITPC = 0x%08x\n", vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x18)));
	VLOG(INFO, "BIT START=0x%08x, BIT END=0x%08x\n", vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x11c)),
		vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x120)) );

	VLOG(INFO, "CODE_BASE			%x \n", vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x7000 + 0x18)));
	VLOG(INFO, "VCORE_REINIT_FLAG	%x \n", vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x7000 + 0x0C)));

	// --------- BIT HEVC Status Dump
	ctu_fsm		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x48));
	nb_fsm		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x4c));
	cabac_fsm	= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x50));
	cu_info		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x54));
	mvp_fsm		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x58));
	tc_busy		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x5c));
	lf_fsm		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x60));
	bs_data		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x64));
	bbusy		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x68));
	fv		    = vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x6C));

	VLOG(INFO, "[DEBUG-BPUHEVC] CTU_X: %4d, CTU_Y: %4d\n",  vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x40)), vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x44)));
	VLOG(INFO, "[DEBUG-BPUHEVC] CTU_FSM>   Main: 0x%02x, FIFO: 0x%1x, NB: 0x%02x, DBK: 0x%1x\n", ((ctu_fsm >> 24) & 0xff), ((ctu_fsm >> 16) & 0xff), ((ctu_fsm >> 8) & 0xff), (ctu_fsm & 0xff));
	VLOG(INFO, "[DEBUG-BPUHEVC] NB_FSM:	0x%02x\n", nb_fsm & 0xff);
	VLOG(INFO, "[DEBUG-BPUHEVC] CABAC_FSM> SAO: 0x%02x, CU: 0x%02x, PU: 0x%02x, TU: 0x%02x, EOS: 0x%02x\n", ((cabac_fsm>>25) & 0x3f), ((cabac_fsm>>19) & 0x3f), ((cabac_fsm>>13) & 0x3f), ((cabac_fsm>>6) & 0x7f), (cabac_fsm & 0x3f));
	VLOG(INFO, "[DEBUG-BPUHEVC] CU_INFO value = 0x%04x \n\t\t(l2cb: 0x%1x, cux: %1d, cuy; %1d, pred: %1d, pcm: %1d, wr_done: %1d, par_done: %1d, nbw_done: %1d, dec_run: %1d)\n", cu_info,
		((cu_info>> 16) & 0x3), ((cu_info>> 13) & 0x7), ((cu_info>> 10) & 0x7), ((cu_info>> 9) & 0x3), ((cu_info>> 8) & 0x1), ((cu_info>> 6) & 0x3), ((cu_info>> 4) & 0x3), ((cu_info>> 2) & 0x3), (cu_info & 0x3));
	VLOG(INFO, "[DEBUG-BPUHEVC] MVP_FSM> 0x%02x\n", mvp_fsm & 0xf);
	VLOG(INFO, "[DEBUG-BPUHEVC] TC_BUSY> tc_dec_busy: %1d, tc_fifo_busy: 0x%02x\n", ((tc_busy >> 3) & 0x1), (tc_busy & 0x7));
	VLOG(INFO, "[DEBUG-BPUHEVC] LF_FSM>  SAO: 0x%1x, LF: 0x%1x\n", ((lf_fsm >> 4) & 0xf), (lf_fsm  & 0xf));
	VLOG(INFO, "[DEBUG-BPUHEVC] BS_DATA> ExpEnd=%1d, bs_valid: 0x%03x, bs_data: 0x%03x\n", ((bs_data >> 31) & 0x1), ((bs_data >> 16) & 0xfff), (bs_data & 0xfff));
	VLOG(INFO, "[DEBUG-BPUHEVC] BUS_BUSY> mib_wreq_done: %1d, mib_busy: %1d, sdma_bus: %1d\n", ((bbusy >> 2) & 0x1), ((bbusy >> 1) & 0x1) , (bbusy & 0x1));
	VLOG(INFO, "[DEBUG-BPUHEVC] FIFO_VALID> cu: %1d, tu: %1d, iptu: %1d, lf: %1d, coff: %1d\n\n", ((fv >> 4) & 0x1), ((fv >> 3) & 0x1), ((fv >> 2) & 0x1), ((fv >> 1) & 0x1), (fv & 0x1));
	VLOG(INFO, "[-] BPU REG Dump\n");

	// --------- VCE register Dump
	VLOG(INFO, "[+] VCE REG Dump\n");
	tq = ReadRegVCE(0, 0, 0xd0);
	ip = ReadRegVCE(0, 0, 0xd4);
	mc = ReadRegVCE(0, 0, 0xd8);
	lf = ReadRegVCE(0, 0, 0xdc);
	avail_cu = (ReadRegVCE(0, 0, 0x11C)>>16) - (ReadRegVCE(0, 0, 0x110)>>16);
	avail_tu = (ReadRegVCE(0, 0, 0x11C)&0xFFFF) - (ReadRegVCE(0, 0, 0x110)&0xFFFF);
	avail_tc = (ReadRegVCE(0, 0, 0x120)>>16) - (ReadRegVCE(0, 0, 0x114)>>16);
	avail_lf = (ReadRegVCE(0, 0, 0x120)&0xFFFF) - (ReadRegVCE(0, 0, 0x114)&0xFFFF);
	avail_ip = (ReadRegVCE(0, 0, 0x124)>>16) - (ReadRegVCE(0, 0, 0x118)>>16);
	VLOG(INFO, "       TQ            IP              MC             LF      GDI_EMPTY          ROOM \n");
	VLOG(INFO, "------------------------------------------------------------------------------------------------------------\n");
	VLOG(INFO, "| %d %04d %04d | %d %04d %04d |  %d %04d %04d | %d %04d %04d | 0x%08x | CU(%d) TU(%d) TC(%d) LF(%d) IP(%d)\n",
		(tq>>22)&0x07, (tq>>11)&0x3ff, tq&0x3ff,
		(ip>>22)&0x07, (ip>>11)&0x3ff, ip&0x3ff,
		(mc>>22)&0x07, (mc>>11)&0x3ff, mc&0x3ff,
		(lf>>22)&0x07, (lf>>11)&0x3ff, lf&0x3ff,
		vdi_fio_read_register(0, 0x88f4),                      /* GDI empty */
		avail_cu, avail_tu, avail_tc, avail_lf, avail_ip);
	/* CU/TU Queue count */
	reg_val = ReadRegVCE(0, 0, 0x12C);
	VLOG(INFO, "[DCIDEBUG] QUEUE COUNT: CU(%5d) TU(%5d) ", (reg_val>>16)&0xffff, reg_val&0xffff);
	reg_val = ReadRegVCE(0, 0, 0x1A0);
	VLOG(INFO, "TC(%5d) IP(%5d) ", (reg_val>>16)&0xffff, reg_val&0xffff);
	reg_val = ReadRegVCE(0, 0, 0x1A4);
	VLOG(INFO, "LF(%5d)\n", (reg_val>>16)&0xffff);
	VLOG(INFO, "VALID SIGNAL : CU0(%d)  CU1(%d)  CU2(%d) TU(%d) TC(%d) IP(%5d) LF(%5d)\n"
		"               DCI_FALSE_RUN(%d) VCE_RESET(%d) CORE_INIT(%d) SET_RUN_CTU(%d) \n",
		(reg_val>>6)&1, (reg_val>>5)&1, (reg_val>>4)&1, (reg_val>>3)&1,
		(reg_val>>2)&1, (reg_val>>1)&1, (reg_val>>0)&1,
		(reg_val>>10)&1, (reg_val>>9)&1, (reg_val>>8)&1, (reg_val>>7)&1);

	VLOG(INFO, "State TQ: 0x%08x IP: 0x%08x MC: 0x%08x LF: 0x%08x\n",
		ReadRegVCE(0, 0, 0xd0), ReadRegVCE(0, 0, 0xd4),
		ReadRegVCE(0, 0, 0xd8), ReadRegVCE(0, 0, 0xdc));
	VLOG(INFO, "BWB[1]: RESPONSE_CNT(0x%08x) INFO(0x%08x)\n", ReadRegVCE(0, 0, 0x194), ReadRegVCE(0, 0, 0x198));
	VLOG(INFO, "BWB[2]: RESPONSE_CNT(0x%08x) INFO(0x%08x)\n", ReadRegVCE(0, 0, 0x194), ReadRegVCE(0, 0, 0x198));
	VLOG(INFO, "DCI INFO\n");
	VLOG(INFO, "READ_CNT_0 : 0x%08x\n", ReadRegVCE(0, 0, 0x110));
	VLOG(INFO, "READ_CNT_1 : 0x%08x\n", ReadRegVCE(0, 0, 0x114));
	VLOG(INFO, "READ_CNT_2 : 0x%08x\n", ReadRegVCE(0, 0, 0x118));
	VLOG(INFO, "WRITE_CNT_0: 0x%08x\n", ReadRegVCE(0, 0, 0x11c));
	VLOG(INFO, "WRITE_CNT_1: 0x%08x\n", ReadRegVCE(0, 0, 0x120));
	VLOG(INFO, "WRITE_CNT_2: 0x%08x\n", ReadRegVCE(0, 0, 0x124));
	reg_val = ReadRegVCE(0, 0, 0x128);
	VLOG(INFO, "LF_DEBUG_PT: 0x%08x\n", reg_val & 0xffffffff);
	VLOG(INFO, "cur_main_state %2d, r_lf_pic_deblock_disable %1d, r_lf_pic_sao_disable %1d\n",
		(reg_val >> 16) & 0x1f,
		(reg_val >> 15) & 0x1,
		(reg_val >> 14) & 0x1);
	VLOG(INFO, "para_load_done %1d, i_rdma_ack_wait %1d, i_sao_intl_col_done %1d, i_sao_outbuf_full %1d\n",
		(reg_val >> 13) & 0x1,
		(reg_val >> 12) & 0x1,
		(reg_val >> 11) & 0x1,
		(reg_val >> 10) & 0x1);
	VLOG(INFO, "lf_sub_done %1d, i_wdma_ack_wait %1d, lf_all_sub_done %1d, cur_ycbcr %1d, sub8x8_done %2d\n",
		(reg_val >> 9) & 0x1,
		(reg_val >> 8) & 0x1,
		(reg_val >> 6) & 0x1,
		(reg_val >> 4) & 0x1,
		reg_val & 0xf);
	VLOG(INFO, "[-] VCE REG Dump\n");
	VLOG(INFO, "[-] VCE REG Dump\n");

	VLOG(INFO, "-------------------------------------------------------------------------------\n");
}

void vdi_print_vpu_status(unsigned long coreIdx)
{
    Uint32 productCode;

    productCode = vdi_read_register(coreIdx, VPU_PRODUCT_CODE_REGISTER);

    if (productCode == WAVE420_CODE) {
        wave420_vcpu_status(coreIdx);
    } else if (PRODUCT_CODE_W_SERIES(productCode)) {
        wave5xx_vcpu_status(coreIdx);
        wave5xx_vcore_status(coreIdx);
        VLOG(INFO,"-------------------------------------------------------------------------------\n");
    } else if (PRODUCT_CODE_NOT_W_SERIES(productCode)) {
    } else {
        VLOG(ERR, "Unknown product id : %08x\n", productCode);
    }
}

void ChekcAndPrintDebugInfo(VpuHandle handle, BOOL isEnc, RetCode result)
{
    if ( result == RETCODE_VPU_RESPONSE_TIMEOUT ) {
        VPUDebugInfo DebugInfo = {0, };
        if ( isEnc == TRUE )
            VPU_EncGiveCommand(handle, GET_DEBUG_INFORM, &DebugInfo);
        else
            VPU_DecGiveCommand(handle, GET_DEBUG_INFORM, &DebugInfo);
        VLOG(ERR, "result=%x, priReason:%d \n", result, DebugInfo.priReason);
    }
}

typedef struct {
    Uint32 regs[0xC0]; /**< The value of debug register. The meaning of each register is different for PRODUCT.*/
} VpuDebugInfo;
#define PRODUCT_ID_W5_SERIES(x)     (x == PRODUCT_ID_521 || x == PRODUCT_ID_511 || x == PRODUCT_ID_517)
static void make_log2(int32_t instIdx, const char *str, int32_t step)
{ //lint !e578
    if (step == 1)
        VLOG(INFO, "\n**%s start(%d)\n", str, instIdx);
    else if (step == 2)	//
        VLOG(INFO, "\n**%s timeout(%d)\n", str, instIdx);
    else
        VLOG(INFO, "\n**%s end(%d)\n", str, instIdx);
}

static void vdi_log2(int32_t coreIdx, int32_t instIdx, int32_t cmd, int32_t step)
{ //lint !e578
    int i;
    int productId;
    int start_addr = 0x200;
    int end_addr = 0x600;

    if (coreIdx >= MAX_NUM_VPU_CORE)
        return ;

    productId = VPU_GetProductId(coreIdx);

    if (PRODUCT_ID_W5_SERIES(productId))
    {
        switch(cmd)
        {
        case W5_INIT_VPU:
            make_log2(instIdx, "INIT_VPU", step);
            break;
        case W5_ENC_SET_PARAM:
            make_log2(instIdx, "ENC_SET_PARAM", step);
            break;
        case W5_INIT_SEQ:
            make_log2(instIdx, "DEC INIT_SEQ", step);
            break;
        case W5_DESTROY_INSTANCE:
            make_log2(instIdx, "DESTROY_INSTANCE", step);
            break;
        case W5_DEC_PIC://ENC_PIC for ENC
            make_log2(instIdx, "DEC_PIC(ENC_PIC)", step);
            break;
        case W5_SET_FB:
            make_log2(instIdx, "SET_FRAMEBUF", step);
            break;
        case W5_FLUSH_INSTANCE:
            make_log2(instIdx, "FLUSH INSTANCE", step);
            break;
        case W5_QUERY:
            make_log2(instIdx, "QUERY", step);
            break;
        case W5_SLEEP_VPU:
            make_log2(instIdx, "SLEEP_VPU", step);
            break;
        case W5_WAKEUP_VPU:
            make_log2(instIdx, "WAKEUP_VPU", step);
            break;
        case W5_UPDATE_BS:
            make_log2(instIdx, "UPDATE_BS", step);
            break;
        case W5_CREATE_INSTANCE:
            make_log2(instIdx, "CREATE_INSTANCE", step);
            break;
        default:
            make_log2(instIdx, "ANY_CMD", step);
            break;
        }
    } else {
        VLOG(ERR, "Unknown product id : %08x\n", productId);
        return;
    }

    // FOR WAVE5
    start_addr = 0x0;
    end_addr = 0x200;
    for (i=start_addr; i<end_addr; i=i+16) { // host IF register 0x100 ~ 0x200
        VLOG(INFO, "0x%04xh: 0x%08x 0x%08x 0x%08x 0x%08x\n", i,
            vdi_read_register(coreIdx, i), vdi_read_register(coreIdx, i+4),
            vdi_read_register(coreIdx, i+8), vdi_read_register(coreIdx, i+0xc));
    }
}

void CheckAndPrintDebugInfo2(VpuHandle handle, BOOL bEncoder, RetCode result)
{
    if (NULL == handle) {
        VLOG(ERR, "<%s:%d> Handle is NULL\n", __FUNCTION__, __LINE__);
        return;
    }
    VLOG(INFO, "+%s core=%d, inst=%d, bEncoder=%d, result=%d\n", __FUNCTION__, handle->coreIdx, handle->instIndex, bEncoder, result);

    // 1. dump code buffer to file
    char dumpPath[MAX_FILE_PATH];
    vpu_buffer_t vb;
    (void)snprintf(dumpPath, sizeof(dumpPath), "code_buffer_inst_%02d.bin", handle->instIndex);
    vdi_get_common_memory(handle->coreIdx, &vb);
    {
        osal_file_t   fp = NULL;
        unsigned char *buf;
        size_t size;
        size = WAVE5_MAX_CODE_BUF_SIZE;

        VLOG(INFO, "+Save %s From 0x%lx, size = %lu\n", dumpPath, vb.phys_addr, size);
        fp = osal_fopen(dumpPath, "wb");
        if (fp != NULL) {
            buf = osal_malloc(size);
            if (buf != NULL) {
                memset(buf, 0, size);
                vdi_read_memory(handle->coreIdx, vb.phys_addr, buf, size, VDI_128BIT_LITTLE_ENDIAN);
                osal_fwrite((void *)buf, sizeof(Uint8), size, fp);
                osal_free(buf);
            }
            osal_fclose(fp);
        }
        VLOG(INFO, "+Save %s Done\n", dumpPath);
    }

    // 2. dump host registers
    vdi_log2(handle->coreIdx, handle->instIndex, 0, 1);

#if 0
    // 3. dump register and parse info
    RetCode cmd_ret;
    VpuDebugInfo debugInfo;
    osal_memset(&debugInfo, 0x00, sizeof(VpuDebugInfo));
    /*
        1. ret = SendQuery(instance, GET_DEBUG_INFO);
        2. info->regs[idx++] = VpuReadReg(coreIdx, 0x100 + i);   // for (i = 0; i < 0x40*4; i = i + 4)
    */
    if (bEncoder == TRUE)
        cmd_ret = VPU_EncGiveCommand(handle, GET_DEBUG_INFORM, &debugInfo);
    else {
        cmd_ret = RETCODE_SUCCESS;
        //cmd_ret = VPU_DecGiveCommand(handle, GET_DEBUG_INFORM, &debugInfo);
    }
    if (cmd_ret != RETCODE_SUCCESS) {
        VLOG(ERR, "-%s:%d GET_DEBUG_INFOM command fail \n", __FUNCTION__, __LINE__);
        return;
    }

    VLOG(TRACE, "++ interrupt flags \n");
    VLOG(TRACE, "     pend_intrpt_idc = 0x%x \n", (debugInfo.regs[0x0c]>>16)&0xffff);
    VLOG(TRACE, "     multi_int_reason = 0x%x \n", debugInfo.regs[0x0c]&0xffff);
    VLOG(TRACE, "     last interrupt reason = 0x%x \n", debugInfo.regs[0x0d]);
    VLOG(TRACE, "-- interrupt flags \n\n");

    VLOG(TRACE, "++ available core flags \n");
    VLOG(TRACE, "     STAGE_SEEK      core_avail_idc = %d \n", ((debugInfo.regs[0x0e] >> 0)&0x0f));
    VLOG(TRACE, "     STAGE_PARSING   core_avail_idc = %d \n", ((debugInfo.regs[0x0e] >> 4)&0x0f));
    VLOG(TRACE, "     STAGE_DEC/ENC   core_avail_idc = %d \n", ((debugInfo.regs[0x0e] >> 8)&0x0f));
    VLOG(TRACE, "     STAGE_PACKAGING core_avail_idc = %d \n", ((debugInfo.regs[0x0e] >> 12)&0x0f));
    VLOG(TRACE, "-- available core flags \n\n");

    VLOG(TRACE, "++ the number of the allocated queue and commands in report queue\n");
    VLOG(TRACE, "     inst0={que_cnt=%d, rq_cnt=%d} inst1={que_cnt=%d, rq_cnt=%d} inst2={que_cnt=%d, rq_cnt=%d} inst3={que_cnt=%d, rq_cnt=%d}\n",
        ((((debugInfo.regs[0x06] >> 0)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x06] >> 0)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x06] >> 8)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x06] >> 8)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x06] >> 16)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x06] >> 16)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x06] >> 24)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x06] >> 24)&0xff)>>0) & 0xf));
    VLOG(TRACE, "     inst4={que_cnt=%d, rq_cnt=%d} inst5={que_cnt=%d, rq_cnt=%d} inst6={que_cnt=%d, rq_cnt=%d} inst7={que_cnt=%d, rq_cnt=%d}\n",
        ((((debugInfo.regs[0x07] >> 0)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x07] >> 0)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x07] >> 8)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x07] >> 8)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x07] >> 16)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x07] >> 16)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x07] >> 24)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x07] >> 24)&0xff)>>0) & 0xf));
    VLOG(TRACE, "     inst7={que_cnt=%d, rq_cnt=%d} inst9={que_cnt=%d, rq_cnt=%d} inst10={que_cnt=%d, rq_cnt=%d} inst11={que_cnt=%d, rq_cnt=%d}\n",
        ((((debugInfo.regs[0x08] >> 0)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x08] >> 0)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x08] >> 8)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x08] >> 8)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x08] >> 16)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x08] >> 16)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x08] >> 24)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x08] >> 24)&0xff)>>0) & 0xf));
    VLOG(TRACE, "     inst12={que_cnt=%d, rq_cnt=%d} inst13={que_cnt=%d, rq_cnt=%d} inst14={que_cnt=%d, rq_cnt=%d} inst15={que_cnt=%d, rq_cnt=%d}\n",
        ((((debugInfo.regs[0x09] >> 0)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x09] >> 0)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x09] >> 8)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x09] >> 8)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x09] >> 16)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x09] >> 16)&0xff)>>0) & 0xf),
        ((((debugInfo.regs[0x09] >> 24)&0xff)>>4) & 0xf), ((((debugInfo.regs[0x09] >> 24)&0xff)>>0) & 0xf));
    VLOG(TRACE, "-- the number of the allocated queue and commands in report queue\n\n");


    VLOG(TRACE, "++ status of instance handle\n");
    VLOG(TRACE, "     inst0 status=%d, inst1 status=%d, inst2 status=%d, inst3 status=%d \n",
        ((debugInfo.regs[0x0A] >> 0)&0xf), ((debugInfo.regs[0x0A] >> 4)&0xf), ((debugInfo.regs[0x0A] >> 8)&0xf), ((debugInfo.regs[0x0A] >> 12)&0xf));
    VLOG(TRACE, "     inst4 status=%d, inst5 status=%d, inst6 status=%d, inst7 status=%d \n",
        ((debugInfo.regs[0x0A] >> 16)&0xf), ((debugInfo.regs[0x0A] >> 20)&0xf), ((debugInfo.regs[0x0A] >> 24)&0xf), ((debugInfo.regs[0x0A] >> 28)&0xf));

    VLOG(TRACE, "     inst8 status=%d, inst9 status=%d, inst10 status=%d, inst11 status=%d \n",
        ((debugInfo.regs[0x0B] >> 0)&0xf), ((debugInfo.regs[0x0B] >> 4)&0xf), ((debugInfo.regs[0x0B] >> 8)&0xf), ((debugInfo.regs[0x0B] >> 12)&0xf));

    VLOG(TRACE, "     inst12 status=%d, inst13 status=%d, inst14 status=%d, inst15 status=%d \n",
        ((debugInfo.regs[0x0B] >> 16)&0xf), ((debugInfo.regs[0x0B] >> 20)&0xf), ((debugInfo.regs[0x0B] >> 24)&0xf), ((debugInfo.regs[0x0B] >> 28)&0xf));
    VLOG(TRACE, "-- status of instance handle\n\n");

    VLOG(TRACE, "++ active command in each stage\n");
    VLOG(TRACE, "     STAGE_SEEK, CMD_INST_ID = %d \n", (debugInfo.regs[0x10]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_QUE_CNT = %d \n", (debugInfo.regs[0x10]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_IDX = %d \n", (debugInfo.regs[0x11]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_BUF_IDX = %d \n", (debugInfo.regs[0x11]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_QUEUE_STATUS = %d \n", (debugInfo.regs[0x12]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_STATUS = %d \n", (debugInfo.regs[0x12]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_CMD = %d \n", (debugInfo.regs[0x13]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_USE_TASKBUF = %d \n", (debugInfo.regs[0x13]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_SCHED_STATUS = %d \n", (debugInfo.regs[0x14]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_SEEK, CMD_MAX_QUEUE_DEPTH = %d \n", (debugInfo.regs[0x14]>>0)&0xffff);

    VLOG(TRACE, "     STAGE_PARSING, CMD_INST_ID = %d \n", (debugInfo.regs[0x15]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_QUE_CNT = %d \n", (debugInfo.regs[0x15]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_IDX = %d \n", (debugInfo.regs[0x16]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_BUF_IDX = %d \n", (debugInfo.regs[0x16]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_QUEUE_STATUS = %d \n", (debugInfo.regs[0x17]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_STATUS = %d \n", (debugInfo.regs[0x17]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_CMD = %d \n", (debugInfo.regs[0x18]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_USE_TASKBUF = %d \n", (debugInfo.regs[0x18]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_SCHED_STATUS = %d \n", (debugInfo.regs[0x19]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PARSING, CMD_MAX_QUEUE_DEPTH = %d \n", (debugInfo.regs[0x19]>>0)&0xffff);

    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_INST_ID = %d \n", (debugInfo.regs[0x1a]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_QUE_CNT = %d \n", (debugInfo.regs[0x1a]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_IDX = %d \n", (debugInfo.regs[0x1b]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_BUF_IDX = %d \n", (debugInfo.regs[0x1b]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_QUEUE_STATUS = %d \n", (debugInfo.regs[0x1c]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_STATUS = %d \n", (debugInfo.regs[0x1c]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_CMD = %d \n", (debugInfo.regs[0x1d]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_USE_TASKBUF = %d \n", (debugInfo.regs[0x1d]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_SCHED_STATUS = %d \n", (debugInfo.regs[0x1e]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_DEC/ENCODING, CMD_MAX_QUEUE_DEPTH = %d \n", (debugInfo.regs[0x1e]>>0)&0xffff);

    VLOG(TRACE, "     STAGE_PACKAGING, CMD_INST_ID = %d \n", (debugInfo.regs[0x1f]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_QUE_CNT = %d \n", (debugInfo.regs[0x1f]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_IDX = %d \n", (debugInfo.regs[0x20]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_BUF_IDX = %d \n", (debugInfo.regs[0x20]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_QUEUE_STATUS = %d \n", (debugInfo.regs[0x21]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_STATUS = %d \n", (debugInfo.regs[0x21]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_CMD = %d \n", (debugInfo.regs[0x22]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_USE_TASKBUF = %d \n", (debugInfo.regs[0x22]>>0)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_SCHED_STATUS = %d \n", (debugInfo.regs[0x23]>>16)&0xffff);
    VLOG(TRACE, "     STAGE_PACKAGING, CMD_MAX_QUEUE_DEPTH = %d \n", (debugInfo.regs[0x23]>>0)&0xffff);
    VLOG(TRACE, "-- active command in each stage\n\n");

    VLOG(TRACE, "++ queued commands in each stage\n");
    VLOG(TRACE, "     STAGE_SEEK      inst0->cmd_cnt=%d, inst1->cmt_cmd=%d, inst2->cmd_cnt=%d, inst3=>cmd_cnt=%d inst4=>cmd_cnt=%d, inst5=>cmd_cnt=%d, inst6=>cmd_cnt=%d, inst7=>cmd_cnt=%d \n",
        ((debugInfo.regs[0x30] >> 0) & 0xf), ((debugInfo.regs[0x30] >> 4) & 0xf),
        ((debugInfo.regs[0x30] >> 8) & 0xf), ((debugInfo.regs[0x30] >> 12) & 0xf),
        ((debugInfo.regs[0x30] >> 16) & 0xf), ((debugInfo.regs[0x30] >> 20) & 0xf),
        ((debugInfo.regs[0x30] >> 24) & 0xf), ((debugInfo.regs[0x30] >> 28) & 0xf));
    VLOG(TRACE, "     STAGE_SEEK      inst8->cmd_cnt=%d, inst9->cmt_cmd=%d, inst10->cmd_cnt=%d, inst11=>cmd_cnt=%d inst12=>cmd_cnt=%d, inst13=>cmd_cnt=%d, inst14=>cmd_cnt=%d, inst15=>cmd_cnt=%d \n",
        ((debugInfo.regs[0x31] >> 0) & 0xf), ((debugInfo.regs[0x31] >> 4) & 0xf),
        ((debugInfo.regs[0x31] >> 8) & 0xf), ((debugInfo.regs[0x31] >> 12) & 0xf),
        ((debugInfo.regs[0x31] >> 16) & 0xf), ((debugInfo.regs[0x31] >> 20) & 0xf),
        ((debugInfo.regs[0x31] >> 24) & 0xf), ((debugInfo.regs[0x31] >> 28) & 0xf));
    VLOG(TRACE, "     STAGE_PARSING      inst0->cmd_cnt=%d, inst1->cmt_cmd=%d, inst2->cmd_cnt=%d, inst3=>cmd_cnt=%d inst4=>cmd_cnt=%d, inst5=>cmd_cnt=%d, inst6=>cmd_cnt=%d, inst7=>cmd_cnt=%d \n",
        ((debugInfo.regs[0x32] >> 0) & 0xf), ((debugInfo.regs[0x32] >> 4) & 0xf),
        ((debugInfo.regs[0x32] >> 8) & 0xf), ((debugInfo.regs[0x32] >> 12) & 0xf),
        ((debugInfo.regs[0x32] >> 16) & 0xf), ((debugInfo.regs[0x32] >> 20) & 0xf),
        ((debugInfo.regs[0x32] >> 24) & 0xf), ((debugInfo.regs[0x32] >> 28) & 0xf));
    VLOG(TRACE, "     STAGE_PARSING      inst8->cmd_cnt=%d, inst9->cmt_cmd=%d, inst10->cmd_cnt=%d, inst11=>cmd_cnt=%d inst12=>cmd_cnt=%d, inst13=>cmd_cnt=%d, inst14=>cmd_cnt=%d, inst15=>cmd_cnt=%d \n",
        ((debugInfo.regs[0x33] >> 0) & 0xf), ((debugInfo.regs[0x33] >> 4) & 0xf),
        ((debugInfo.regs[0x33] >> 8) & 0xf), ((debugInfo.regs[0x33] >> 12) & 0xf),
        ((debugInfo.regs[0x33] >> 16) & 0xf), ((debugInfo.regs[0x33] >> 20) & 0xf),
        ((debugInfo.regs[0x33] >> 24) & 0xf), ((debugInfo.regs[0x33] >> 28) & 0xf));
    VLOG(TRACE, "     STAGE_DEC/ENCODING      inst0->cmd_cnt=%d, inst1->cmt_cmd=%d, inst2->cmd_cnt=%d, inst3=>cmd_cnt=%d inst4=>cmd_cnt=%d, inst5=>cmd_cnt=%d, inst6=>cmd_cnt=%d, inst7=>cmd_cnt=%d \n",
        ((debugInfo.regs[0x34] >> 0) & 0xf), ((debugInfo.regs[0x34] >> 4) & 0xf),
        ((debugInfo.regs[0x34] >> 8) & 0xf), ((debugInfo.regs[0x34] >> 12) & 0xf),
        ((debugInfo.regs[0x34] >> 16) & 0xf), ((debugInfo.regs[0x34] >> 20) & 0xf),
        ((debugInfo.regs[0x34] >> 24) & 0xf), ((debugInfo.regs[0x34] >> 28) & 0xf));
    VLOG(TRACE, "     STAGE_DEC/ENCODING      inst8->cmd_cnt=%d, inst9->cmt_cmd=%d, inst10->cmd_cnt=%d, inst11=>cmd_cnt=%d inst12=>cmd_cnt=%d, inst13=>cmd_cnt=%d, inst14=>cmd_cnt=%d, inst15=>cmd_cnt=%d \n",
        ((debugInfo.regs[0x35] >> 0) & 0xf), ((debugInfo.regs[0x35] >> 4) & 0xf),
        ((debugInfo.regs[0x35] >> 8) & 0xf), ((debugInfo.regs[0x35] >> 12) & 0xf),
        ((debugInfo.regs[0x35] >> 16) & 0xf), ((debugInfo.regs[0x35] >> 20) & 0xf),
        ((debugInfo.regs[0x35] >> 24) & 0xf), ((debugInfo.regs[0x35] >> 28) & 0xf));
    VLOG(TRACE, "     STAGE_PACKAGING      inst0->cmd_cnt=%d, inst1->cmt_cmd=%d, inst2->cmd_cnt=%d, inst3=>cmd_cnt=%d inst4=>cmd_cnt=%d, inst5=>cmd_cnt=%d, inst6=>cmd_cnt=%d, inst7=>cmd_cnt=%d \n",
        ((debugInfo.regs[0x36] >> 0) & 0xf), ((debugInfo.regs[0x36] >> 4) & 0xf),
        ((debugInfo.regs[0x36] >> 8) & 0xf), ((debugInfo.regs[0x36] >> 12) & 0xf),
        ((debugInfo.regs[0x36] >> 16) & 0xf), ((debugInfo.regs[0x36] >> 20) & 0xf),
        ((debugInfo.regs[0x36] >> 24) & 0xf), ((debugInfo.regs[0x36] >> 28) & 0xf));
    VLOG(TRACE, "     STAGE_PACKAGING      inst8->cmd_cnt=%d, inst9->cmt_cmd=%d, inst10->cmd_cnt=%d, inst11=>cmd_cnt=%d inst12=>cmd_cnt=%d, inst13=>cmd_cnt=%d, inst14=>cmd_cnt=%d, inst15=>cmd_cnt=%d \n",
        ((debugInfo.regs[0x37] >> 0) & 0xf), ((debugInfo.regs[0x37] >> 4) & 0xf),
        ((debugInfo.regs[0x37] >> 8) & 0xf), ((debugInfo.regs[0x37] >> 12) & 0xf),
        ((debugInfo.regs[0x37] >> 16) & 0xf), ((debugInfo.regs[0x37] >> 20) & 0xf),
        ((debugInfo.regs[0x37] >> 24) & 0xf), ((debugInfo.regs[0x37] >> 28) & 0xf));
    VLOG(TRACE, "-- queued commands in each stage\n\n");

    VLOG(TRACE, "-- vp9 vcore wtl status \n\n");
    VLOG(TRACE, "DEBUG_SCHED_VCORE_STATUS %08x \n", (debugInfo.regs[0x38]));
    VLOG(TRACE, "DEBUG_FBC_AVAIL          %08x \n", (debugInfo.regs[0x39]));
    VLOG(TRACE, "DEBUG_WTL_AVAIL          %08x \n", (debugInfo.regs[0x3A]));
    VLOG(TRACE, "-- vp9 vcore wtl status \n\n");
    VLOG(INFO, "-%s core=%d, inst=%d, bEncoder=%d\n", __FUNCTION__, handle->coreIdx, handle->instIndex, bEncoder);
#endif

}

unsigned int CalcFileSize(const char *path)
{
    unsigned int fileSize = 0;
    FILE* fp = NULL;

    fp = osal_fopen(path, "r");
    if (NULL != fp) {
        osal_fseek(fp, 0, SEEK_END);
        fileSize = osal_ftell(fp);
        //VLOG(INFO, "file size : %d\n", fileSize);
        osal_fclose(fp);
    }
    return fileSize;
}

int ExistOfFile(const char* path)
{
    int resOf = -1;
    if(NULL != path) {
        resOf = access(path, 0);
    }
    return resOf;
}

// wave420
static void	DisplayVceEncDebugCommon(int core_idx, int vcore_idx, int set_mode, int debug0, int debug1, int debug2)
{
    int reg_val;
    VLOG(ERR, "---------------Common Debug INFO-----------------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,0 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug0);
    VLOG(ERR,"\t- pipe_on       :  0x%x\n", ((reg_val >> 8) & 0xf));
    VLOG(ERR,"\t- cur_pipe      :  0x%x\n", ((reg_val >> 12) & 0xf));
    VLOG(ERR,"\t- cur_s2ime     :  0x%x\n", ((reg_val >> 16) & 0xf));
    VLOG(ERR,"\t- cur_s2cache   :  0x%x\n", ((reg_val >> 20) & 0x7));
    VLOG(ERR,"\t- subblok_done  :  0x%x\n", ((reg_val >> 24) & 0x7f));

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug1);
    VLOG(ERR,"\t- subblok_done  :  SFU 0x%x LF 0x%x RDO 0x%x IMD 0x%x FME 0x%x IME 0x%x\n", ((reg_val >> 5) & 0x1), ((reg_val >> 4) & 0x1), ((reg_val >> 3) & 0x1), ((reg_val >> 2) & 0x1), ((reg_val >> 1) & 0x1), ((reg_val >> 0) & 0x1));
    VLOG(ERR,"\t- pipe_on       :  0x%x\n", ((reg_val >> 8) & 0xf));
    VLOG(ERR,"\t- cur_pipe      :  0x%x\n", ((reg_val >> 12) & 0xf));
    VLOG(ERR,"\t- cur_s2cache   :  0x%x\n", ((reg_val >> 16) & 0x7));
    VLOG(ERR,"\t- cur_s2ime     :  0x%x\n", ((reg_val >> 24) & 0xf));

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug2);
    VLOG(ERR,"\t- main_ctu_ypos :  0x%x\n", ((reg_val >> 0) & 0xff));
    VLOG(ERR,"\t- main_ctu_xpos :  0x%x\n", ((reg_val >> 8) & 0xff));
    VLOG(ERR,"\t- o_prp_ctu_ypos:  0x%x\n", ((reg_val >> 16) & 0xff));
    VLOG(ERR,"\t- o_prp_ctu_xpos:  0x%x\n", ((reg_val >> 24) & 0xff));

    SetClockGate(0, 1);
    reg_val  = vdi_fio_read_register(core_idx, W4_GDI_VCORE0_BUS_STATUS);
    VLOG(ERR,"\t- =========== GDI_BUS_STATUS ==========  \n");
    VLOG(ERR,"\t- pri_bus_busy:  0x%x\n", ((reg_val >> 0) & 0x1));
    VLOG(ERR,"\t- sec_bus_busy:  0x%x\n", ((reg_val >> 16) & 0x1));
    reg_val= VpuReadReg(core_idx, W4_RET_ENC_PIC_TYPE);
    VLOG(ERR,"[DEBUG] ret_core1_init : %d\n", (reg_val >> 16) & 0x3ff);
    reg_val = VpuReadReg(core_idx, W4_RET_ENC_PIC_FLAG);
    VLOG(ERR,"[DEBUG] ret_core0_init : %d\n", (reg_val >> 5) & 0x3ff);
    SetClockGate(0, 0);
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugDCI(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 0 : DCI DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,0 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);
    VLOG(ERR,"\t- i_cnt_dci_rd_tuh       :  0x%x\n", ((reg_val >> 16) & 0xffff));
    VLOG(ERR,"\t- i_cnt_dci_wd_tuh       :  0x%x\n", ((reg_val >>  0) & 0xffff));

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- i_cnt_dci_rd_cu        :  0x%x\n", ((reg_val >> 16) & 0xffff));
    VLOG(ERR,"\t- i_cnt_dci_wd_cu        :  0x%x\n", ((reg_val >>  0) & 0xffff));

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- i_cnt_dci_rd_ctu       :  0x%x\n", ((reg_val >> 16) & 0xffff));
    VLOG(ERR,"\t- i_cnt_dci_2d_ctu       :  0x%x\n", ((reg_val >>  0) & 0xffff));

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[6]);
    VLOG(ERR,"\t- i_cnt_dci_rd_coef      :  0x%x\n", ((reg_val >> 16) & 0xffff));
    VLOG(ERR,"\t- i_cnt_dci_wd_coef      :  0x%x\n", ((reg_val >>  0) & 0xffff));

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[7]);
    VLOG(ERR,"\t- i_dci_full_empty_flag  :  0x%x\n", reg_val);

    VLOG(ERR,"----------- MODE 0 : VCE_CTRL DEBUG INFO----------\n");
    // HW_PARAM
    reg_val = ReadRegVCE(core_idx, vcore_idx, 0x0b08);
    VLOG(ERR,"\t- r_cnt_enable           :  0x%x\n", (reg_val >> 8) & 0x1);
    VLOG(ERR,"\t- r_pic_done_sel         :  0x%x\n", (reg_val >> 9) & 0x1);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[8]);
    VLOG(ERR,"\t- vce_cnt                :  0x%x\n", reg_val);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[8]);
    VLOG(ERR,"\t- prp_cnt                :  0x%x\n", reg_val);
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugRDO(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    int reg_val_sub;

    VLOG(ERR,"----------- MODE 1 : RDO DEBUG INFO ----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,1 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);
    VLOG(ERR,"\t- o_rdo_cu_root_cb                    :  0x%x\n", ((reg_val >>  0) & 0x1));
    VLOG(ERR,"\t- o_rdo_tu_cbf_y                      :  0x%x\n", ((reg_val >>  1) & 0x1));
    VLOG(ERR,"\t- o_rdo_tu_cbf_u                      :  0x%x\n", ((reg_val >>  2) & 0x1));
    VLOG(ERR,"\t- o_rdo_tu_cbf_v                      :  0x%x\n", ((reg_val >>  3) & 0x1));
    VLOG(ERR,"\t- w_rdo_wdma_wait                     :  0x%x\n", ((reg_val >>  4) & 0x1));
    VLOG(ERR,"\t- |o_rdo_tu_sb_luma_csbf[63: 0]       :  0x%x\n", ((reg_val >>  5) & 0x1));
    VLOG(ERR,"\t- |o_rdo_tu_sb_chro_csbf[31:16]       :  0x%x\n", ((reg_val >>  6) & 0x1));
    VLOG(ERR,"\t- |o_rdo_tu_sb_chro_csbf[15: 0]       :  0x%x\n", ((reg_val >>  7) & 0x1));
    VLOG(ERR,"\t- o_sub_ctu_coe_ready                 :  0x%x\n", ((reg_val >>  8) & 0x1));
    VLOG(ERR,"\t- o_sub_ctu_rec_ready                 :  0x%x\n", ((reg_val >>  9) & 0x1));
    VLOG(ERR,"\t- o_rdo_wdma_busy                     :  0x%x\n", ((reg_val >> 10) & 0x1));
    VLOG(ERR,"\t- w_rdo_rdma_wait                     :  0x%x\n", ((reg_val >> 11) & 0x1));
    VLOG(ERR,"\t- o_log2_cu_size[07:06]               :  0x%x\n", ((reg_val >> 12) & 0x3));
    VLOG(ERR,"\t- o_log2_cu_size[15:14]               :  0x%x\n", ((reg_val >> 14) & 0x3));
    VLOG(ERR,"\t- o_log2_cu_size[23:22]               :  0x%x\n", ((reg_val >> 16) & 0x3));
    VLOG(ERR,"\t- o_log2_cu_size[31:30]               :  0x%x\n", ((reg_val >> 18) & 0x3));
    VLOG(ERR,"\t- o_rdo_dbk_valid                     :  0x%x\n", ((reg_val >> 20) & 0x1));

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- debug_status_ctrl                   :  0x%x\n", ((reg_val >>  0) & 0xff));
    reg_val_sub = (reg_val >>  0) & 0xff; 
    VLOG(ERR,"\t- debug_status_ctrl.fsm_main_cur      :  0x%x\n", ((reg_val_sub >>  0) & 0x7));
    VLOG(ERR,"\t- debug_status_ctrl.i_rdo_wdma_wait   :  0x%x\n", ((reg_val_sub >>  3) & 0x1));
    VLOG(ERR,"\t- debug_status_ctrl.fsm_cu08_cur      :  0x%x\n", ((reg_val_sub >>  4) & 0x7));
    VLOG(ERR,"\t- debug_status_ctrl.init_hold         :  0x%x\n", ((reg_val_sub >>  7) & 0x1));

    VLOG(ERR,"\t- debug_status_nb                     :  0x%x\n", ((reg_val >>  8) & 0xff));
    reg_val_sub =(reg_val >>  8) & 0xff; 
    VLOG(ERR,"\t- debug_status_nb.fsm_save_cur        :  0x%x\n", ((reg_val_sub >>  0) & 0x7));
    VLOG(ERR,"\t- debug_status_nb.fsm_load_cur        :  0x%x\n", ((reg_val_sub >>  4) & 0x7));

    VLOG(ERR,"\t- debug_status_rec                    :  0x%x\n", ((reg_val >> 16) & 0xf));
    reg_val_sub = (reg_val >> 16) & 0xf; 
    VLOG(ERR,"\t- debug_status_rec.fsm_obuf_cur       :  0x%x\n", ((reg_val_sub >>  0) & 0x7));

    VLOG(ERR,"\t- debug_status_coe                    :  0x%x\n", ((reg_val >> 20) & 0xf));
    reg_val_sub = (reg_val >> 20) & 0xf; 
    VLOG(ERR,"\t- debug_status_coe.fsm_obuf_cur       :  0x%x\n", ((reg_val_sub >> 0) & 0x7));

    VLOG(ERR,"\t- debug_status_para                   :  0x%x\n", ((reg_val >> 24) & 0xff));
    reg_val_sub = (reg_val >> 24) & 0xff; 
    VLOG(ERR,"\t- debug_status_para.cur_sfu_rd_state  :  0x%x\n", ((reg_val_sub >> 0) & 0xf));
    VLOG(ERR,"\t- debug_status_para.cur_para_state    :  0x%x\n", ((reg_val_sub >> 4) & 0xf));

    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugLF(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 2 : LF DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,2 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);

    VLOG(ERR,"\t- cur_enc_main_state   : 0x%x \n", (reg_val>>27)&0x1F);
    VLOG(ERR,"\t- i_sao_para_valie     : 0x%x \n", (reg_val>>26)&0x1);
    VLOG(ERR,"\t- i_sao_fetch_done     : 0x%x \n", (reg_val>>25)&0x1);
    VLOG(ERR,"\t- i_global_encode_en   : 0x%x \n", (reg_val>>24)&0x1);
    VLOG(ERR,"\t- i_bs_valid           : 0x%x \n", (reg_val>>23)&0x1);
    VLOG(ERR,"\t- i_rec_buf_rdo_ready  : 0x%x \n", (reg_val>>22)&0x1);
    VLOG(ERR,"\t- o_rec_buf_dbk_hold   : 0x%x \n", (reg_val>>21)&0x1);
    VLOG(ERR,"\t- cur_main_state       : 0x%x \n", (reg_val>>16)&0x1F);
    VLOG(ERR,"\t- r_lf_pic_dbk_disable : 0x%x \n", (reg_val>>15)&0x1);
    VLOG(ERR,"\t- r_lf_pic_sao_disable : 0x%x \n", (reg_val>>14)&0x1);
    VLOG(ERR,"\t- para_load_done       : 0x%x \n", (reg_val>>13)&0x1);
    VLOG(ERR,"\t- i_rdma_ack_wait      : 0x%x \n", (reg_val>>12)&0x1);
    VLOG(ERR,"\t- i_sao_intl_col_done  : 0x%x \n", (reg_val>>11)&0x1);
    VLOG(ERR,"\t- i_sao_outbuf_full    : 0x%x \n", (reg_val>>10)&0x1);
    VLOG(ERR,"\t- lf_sub_done          : 0x%x \n", (reg_val>>9)&0x1);
    VLOG(ERR,"\t- i_wdma_ack_wait      : 0x%x \n", (reg_val>>8)&0x1);
    VLOG(ERR,"\t- lf_all_sub_done      : 0x%x \n", (reg_val>>6)&0x1);
    VLOG(ERR,"\t- cur_ycbcr            : 0x%x \n", (reg_val>>5)&0x3);
    VLOG(ERR,"\t- sub8x8_done          : 0x%x \n", (reg_val>>0)&0xF);

    VLOG(ERR,"----------- MODE 2 : SYNC_Y_POS DEBUG INFO----------\n");
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);

    VLOG(ERR,"\t- fbc_y_pos            : 0x%x \n", (reg_val>>0)&0xff);
    VLOG(ERR,"\t- bwb_y_pos            : 0x%x \n", (reg_val>>16)&0xff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- trace_frame		   :  0x%x\n", ((reg_val >> 0) & 0xffff));

    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugSFU(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 3 : SFU DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,3 );

    reg_val = ReadRegVCE(0, vcore_idx, debug[3]);
    VLOG(ERR,"\t- i_sub_ctu_pos_y         : 0x%x \n", (reg_val>>0)&0xff);
    VLOG(ERR,"\t- i_sub_ctu_pos_x         : 0x%x \n", (reg_val>>8)&0xff);
    VLOG(ERR,"\t- i_cu_fifo_wvalid        : 0x%x \n", (reg_val>>16)&0x1);
    VLOG(ERR,"\t- i_ctu_busy              : 0x%x \n", (reg_val>>20)&0x1);
    VLOG(ERR,"\t- i_cs_sctu               : 0x%x \n", (reg_val>>24)&0x7);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- i_ctu_pos_y             : 0x%x \n", (reg_val>>0)&0xff);
    VLOG(ERR,"\t- i_ctu_pos_x             : 0x%x \n", (reg_val>>8)&0xff);
    VLOG(ERR,"\t- i_sao_rdo_valid         : 0x%x \n", (reg_val>>16)&0x1);
    VLOG(ERR,"\t- i_sao_en_r              : 0x%x \n", (reg_val>>20)&0x1);
    VLOG(ERR,"\t- i_ctu_fifo_wvalid       : 0x%x \n", (reg_val>>24)&0x1);
    VLOG(ERR,"\t- cs_sfu_ctu              : 0x%x \n", (reg_val>>28)&0x3);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- i_cu_fifo_wvalid        : 0x%x \n", (reg_val>>0)&0x1);
    VLOG(ERR,"\t- i_rdo_cu_rd_valid       : 0x%x \n", (reg_val>>4)&0x1);
    VLOG(ERR,"\t- i_cu_size_r             : 0x%x \n", (reg_val>>8)&0x3);
    VLOG(ERR,"\t- i_cu_idx_r              : 0x%x \n", (reg_val>>12)&0xf);
    VLOG(ERR,"\t- cs_cu                   : 0x%x \n", (reg_val>>16)&0x7);
    VLOG(ERR,"\t- cs_fifo                 : 0x%x \n", (reg_val>>20)&0x7);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[6]);
    VLOG(ERR,"\t- w_dbg_tu_fifo_fsm       : 0x%x \n", (reg_val>>0)&0xff);
    VLOG(ERR,"\t- i_coff_fifo_wvalid      : 0x%x \n", (reg_val>>8)&0x1);
    VLOG(ERR,"\t- i_tuh_fifo_wvalid       : 0x%x \n", (reg_val>>12)&0x1);
    VLOG(ERR,"\t- w_dbg_tu_ctrl_fsm       : 0x%x \n", (reg_val>>16)&0xf);
    VLOG(ERR,"\t- i_rdo_tc_ready          : 0x%x \n", (reg_val>>20)&0x1);
    VLOG(ERR,"\t- w_dbg_coef_st_in_pic    : 0x%x \n", (reg_val>>24)&0x7);
    VLOG(ERR,"\t- i_rdo_tu_rd-valid       : 0x%x \n", (reg_val>>28)&0x1);
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugDCI2(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 4 : DCI2 DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,4 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);
    VLOG(ERR,"\t- i_cnt_dci_rd_tuh2       : 0x%x \n", (reg_val>>16)&0xffff);
    VLOG(ERR,"\t- i_cnt_dci_wd_tuh2       : 0x%x \n", (reg_val>> 0)&0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- i_cnt_dci_rd_cu2        : 0x%x \n", (reg_val>>16)&0xffff);
    VLOG(ERR,"\t- i_cnt_dci_wd_cu2        : 0x%x \n", (reg_val>> 0)&0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- i_cnt_dci_rd_ctu2       : 0x%x \n", (reg_val>>16)&0xffff);
    VLOG(ERR,"\t- i_cnt_dci_wd_ctu2       : 0x%x \n", (reg_val>> 0)&0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[6]);
    VLOG(ERR,"\t- i_cnt_dci_rd_coef2      : 0x%x \n", (reg_val>>16)&0xffff);
    VLOG(ERR,"\t- i_cnt_dci_wd_coef2      : 0x%x \n", (reg_val>> 0)&0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[7]);
    VLOG(ERR,"\t- i_dci_full_empty_flag   : 0x%x \n", reg_val);
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugDCILast(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 5 : DCI LAST DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,5 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);
    VLOG(ERR,"\t- i_cnt_dci_last_rdata[143:112]    : 0x%x \n", reg_val);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- i_cnt_dci_last_rdata[111: 96]    : 0x%x \n", reg_val & 0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- i_cnt_dci_last_rdata[ 95: 64]    : 0x%x \n", reg_val);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[6]);
    VLOG(ERR,"\t- i_cnt_dci_last_rdata[ 63: 32]    : 0x%x \n", reg_val);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[7]);
    VLOG(ERR,"\t- i_cnt_dci_last_rdata[ 31:  0]    : 0x%x \n", reg_val);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[8]);
    VLOG(ERR,"\t- i_wr_read_point                  : 0x%x \n", (reg_val >> 16) & 0x7ff );
    VLOG(ERR,"\t- i_wr_read_point_limit            : 0x%x \n", (reg_val >>  0) & 0x7ff );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[9]);
    VLOG(ERR,"\t- i_sbuf_raddr_store               : 0x%x \n", (reg_val >>  0) & 0x3f );
    VLOG(ERR,"\t- i_read_point                     : 0x%x \n", (reg_val >>  8) & 0x1f );
    VLOG(ERR,"\t- i_dci_write_addr_b               : 0x%x \n", (reg_val >> 16) & 0x3f );
    VLOG(ERR,"\t- i_dci_write_addr_c               : 0x%x \n", (reg_val >> 24) & 0x1f );
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugBigBufferCnt(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 6 : BIG BUFFER CNT DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,6 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);
    VLOG(ERR,"\t- i_cnt_bbuf_read_tuh    : 0x%x \n", (reg_val >> 16) & 0xffff);
    VLOG(ERR,"\t- i_cnt_bbuf_write_tuh   : 0x%x \n", (reg_val >>  0) & 0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- i_cnt_bbuf_read_cu     : 0x%x \n", (reg_val >> 16) & 0xffff);
    VLOG(ERR,"\t- i_cnt_bbuf_write_cu    : 0x%x \n", (reg_val >>  0) & 0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- i_cnt_bbuf_read_coef   : 0x%x \n", (reg_val >> 16) & 0xffff);
    VLOG(ERR,"\t- i_cnt_bbuf_write_coef  : 0x%x \n", (reg_val >>  0) & 0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[6]);
    VLOG(ERR,"\t- i_cnt_sbuf_read_tuh    : 0x%x \n", (reg_val >> 16) & 0xffff);
    VLOG(ERR,"\t- i_cnt_sbuf_write_tuh   : 0x%x \n", (reg_val >>  0) & 0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[7]);
    VLOG(ERR,"\t- i_cnt_sbuf_read_cu     : 0x%x \n", (reg_val >> 16) & 0xffff);
    VLOG(ERR,"\t- i_cnt_sbuf_write_cu    : 0x%x \n", (reg_val >>  0) & 0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[8]);
    VLOG(ERR,"\t- i_cnt_sbuf_read_ctu    : 0x%x \n", (reg_val >> 16) & 0xffff);
    VLOG(ERR,"\t- i_cnt_sbuf_write_tcu   : 0x%x \n", (reg_val >>  0) & 0xffff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[9]);
    VLOG(ERR,"\t- i_cnt_sbuf_read_coef   : 0x%x \n", (reg_val >> 16) & 0xffff);
    VLOG(ERR,"\t- i_cnt_sbuf_write_coef  : 0x%x \n", (reg_val >>  0) & 0xffff);
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugBigBufferAddr(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 6 : BIG BUFFER ADDR DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,7 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);
    VLOG(ERR,"\t- i_cnt_bbuf_raddr_read_tuh    : 0x%x \n", (reg_val >> 16) & 0x7ff);
    VLOG(ERR,"\t- i_cnt_bbuf_raddr_write_tuh   : 0x%x \n", (reg_val >>  0) & 0x7ff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- i_cnt_bbuf_raddr_read_cu     : 0x%x \n", (reg_val >> 16) & 0x1ff);
    VLOG(ERR,"\t- i_cnt_bbuf_raddr_write_cu    : 0x%x \n", (reg_val >>  0) & 0x1ff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- i_cnt_bbuf_raddr_read_coef   : 0x%x \n", (reg_val >> 16) & 0xfff);
    VLOG(ERR,"\t- i_cnt_bbuf_raddr_write_coef  : 0x%x \n", (reg_val >>  0) & 0xfff);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[6]);
    VLOG(ERR,"\t- i_cnt_sbuf_raddr_read_tuh    : 0x%x \n", (reg_val >> 16) & 0x1f);
    VLOG(ERR,"\t- i_cnt_sbuf_raddr_write_tuh   : 0x%x \n", (reg_val >>  0) & 0x1f);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[7]);
    VLOG(ERR,"\t- i_cnt_sbuf_raddr_read_cu     : 0x%x \n", (reg_val >> 16) & 0x1f);
    VLOG(ERR,"\t- i_cnt_sbuf_raddr_write_cu    : 0x%x \n", (reg_val >>  0) & 0x1f);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[8]);
    VLOG(ERR,"\t- i_cnt_sbuf_raddr_read_ctu    : 0x%x \n", (reg_val >> 16) & 0x1f);
    VLOG(ERR,"\t- i_cnt_sbuf_raddr_write_tcu   : 0x%x \n", (reg_val >>  0) & 0x1f);

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[9]);
    VLOG(ERR,"\t- i_cnt_sbuf_raddr_read_coef   : 0x%x \n", (reg_val >> 16) & 0x1f);
    VLOG(ERR,"\t- i_cnt_sbuf_raddr_write_coef  : 0x%x \n", (reg_val >>  0) & 0x1f);
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugSubWb(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 7 : SUB_WB DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,8 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);
    VLOG(ERR,"\t- subwb_debug_0              : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- subwb_debug_1              : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- subwb_debug_2              : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[6]);
    VLOG(ERR,"\t- subwb_debug_3              : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[7]);
    VLOG(ERR,"\t- subwb_debug_4              : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[8]);
    VLOG(ERR,"\t- int_sync_ypos              : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[9]);
    VLOG(ERR,"\t- pic_run_cnt                : 0x%x \n", ((reg_val) >> 0) & 0xffff);
    VLOG(ERR,"\t- pic_init_ct                : 0x%x \n", ((reg_val) >> 16) & 0xffff);

    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

static void	DisplayVceEncDebugFBC(int core_idx, int vcore_idx, int set_mode, int* debug)
{
    int reg_val;
    VLOG(ERR,"----------- MODE 8 : FBC DEBUG INFO----------\n");

    WriteRegVCE(core_idx,vcore_idx, set_mode,9 );

    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[3]);
    VLOG(ERR,"\t- ofs_request_count            : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[4]);
    VLOG(ERR,"\t- ofs_bvalid_count             : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[5]);
    VLOG(ERR,"\t- dat_request_count            : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[6]);
    VLOG(ERR,"\t- dat_bvalid_count             : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[7]);
    VLOG(ERR,"\t- fbc_debug                    : 0x%x \n", ((reg_val) >> 0) &  0x3FFFFFFF);
    VLOG(ERR,"\t- fbc_cr_idle_3d               : 0x%x \n", ((reg_val) >> 30) & 0x1);
    VLOG(ERR,"\t- fbc_cr_busy_3d               : 0x%x \n", ((reg_val) >> 31) & 0x1);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[8]);
    VLOG(ERR,"\t- outbuf_debug                 : 0x%x \n", reg_val);
    reg_val = ReadRegVCE(core_idx, vcore_idx, debug[9]);
    VLOG(ERR,"\t- fbcif_debug                  : 0x%x \n", reg_val);

    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
    VLOG(ERR, "\n");
}

void PrintVpuStatus(
    Uint32 coreIdx, 
    Uint32 productId
    )
{
    SetClockGate(coreIdx, 1);
    if (PRODUCT_ID_W_SERIES(productId))
    {
        int      rd, wr;
        Uint32    tq, ip, mc, lf;
        Uint32    avail_cu, avail_tu, avail_tc, avail_lf, avail_ip;
        Uint32	 ctu_fsm, nb_fsm, cabac_fsm, cu_info, mvp_fsm, tc_busy, lf_fsm, bs_data, bbusy, fv;
        Uint32    reg_val;
        Uint32    index;
        Uint32    vcpu_reg[31]= {0,};

        VLOG(ERR,"-------------------------------------------------------------------------------\n");
        VLOG(ERR,"------                            VCPU STATUS(DEC)                        -----\n");
        VLOG(ERR,"-------------------------------------------------------------------------------\n");
        rd = VpuReadReg(coreIdx, W4_BS_RD_PTR);
        wr = VpuReadReg(coreIdx, W4_BS_WR_PTR);
        VLOG(ERR,"RD_PTR: 0x%08x WR_PTR: 0x%08x BS_OPT: 0x%08x BS_PARAM: 0x%08x\n", 
            rd, wr, VpuReadReg(coreIdx, W4_BS_OPTION), VpuReadReg(coreIdx, W4_BS_PARAM));

        // --------- VCPU register Dump 
        VLOG(ERR,"[+] VCPU REG Dump\n");
        for (index = 0; index < 25; index++) {
            VpuWriteReg (coreIdx, 0x14, (1<<9) | (index & 0xff));
            vcpu_reg[index] = VpuReadReg (coreIdx, 0x1c);

            if (index < 16) {
                VLOG(ERR,"0x%08x\n",  vcpu_reg[index]);
                if ((index % 4) == 3) VLOG(ERR,"\n");
            }
            else {
                switch (index) {
                case 16: VLOG(ERR,"CR0: 0x%08x\n", vcpu_reg[index]); break;
                case 17: VLOG(ERR,"CR1: 0x%08x\n", vcpu_reg[index]); break;
                case 18: VLOG(ERR,"ML:  0x%08x\n", vcpu_reg[index]); break;
                case 19: VLOG(ERR,"MH:  0x%08x\n", vcpu_reg[index]); break;
                case 21: VLOG(ERR,"LR:  0x%08x\n", vcpu_reg[index]); break;
                case 22: VLOG(ERR,"PC:  0x%08x\n", vcpu_reg[index]);break;
                case 23: VLOG(ERR,"SR:  0x%08x\n", vcpu_reg[index]);break;
                case 24: VLOG(ERR,"SSP: 0x%08x\n", vcpu_reg[index]);break;
                }
            }
        }

        VLOG(ERR,"[-] VCPU REG Dump\n");
        // --------- BIT register Dump 
        VLOG(ERR,"[+] BPU REG Dump\n");
        for (index=0;index < 30; index++)
        {
            int temp;
            temp = vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x18));
            VLOG(ERR,"BITPC = 0x%08x\n", temp);
            if ( temp == 0xffffffff)
                return;
        }
        VLOG(ERR,"BIT START=0x%08x, BIT END=0x%08x\n", vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x11c)), 
            vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x120)) );

        //DECODER SDMA INFO
        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x120);
        while((vdi_fio_read_register(0,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(0,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_LOAD_CMD    = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x121);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_AURO_MODE  = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x122);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_BASE_ADDR  = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x123);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_ENC_ADDR   = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x124);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_ENDIAN     = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x125);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_IRQ_CLEAR  = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x126);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_BUSY       = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x127);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_LAST_ADDR  = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x128);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_SC_BASE_ADDR = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x129);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_RD_SEL      = 0x%x\n",reg_val);

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x130);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SDMA_WR_SEL      = 0x%x\n",reg_val); 

        //DECODER SHU INFO
        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x140);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_INIT         = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x141);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_SEEK_NXT_NAL = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x142);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_RD_NAL_ADDR  = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x143);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_STATUS       = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x144);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_GBYTE0       = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x145);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_GBYTE1       = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x146);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_GBYTE2       = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x147);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_GBYTE3       = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x148);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_GBYTE4       = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x14C);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_SBYTE_LOW   = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x14D);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_SBYTE_HIGH  = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x14E);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_ST_PAT_DIS  = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x150);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_NBUF0      = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x151);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_NBUF1      	= 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x152);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_NBUF2      	= 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x153);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_NBUF3      	= 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x15C);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_NBUF_RPTR   = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x15D);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_NBUF_WPTR   = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x15E);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_REMAIN_BYTE = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x15F);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_CONSUME_BYTE= 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x160);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_RD_SEL     = 0x%x\n",reg_val); 

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x161);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"C_SHU_WR_SEL     = 0x%x\n",reg_val); 

        // --------- BIT HEVC Status Dump 
        ctu_fsm		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x48));
        nb_fsm		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x4c));
        cabac_fsm	= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x50));
        cu_info		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x54));
        mvp_fsm		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x58));
        tc_busy		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x5c));
        lf_fsm		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x60));
        bs_data		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x64));
        bbusy		= vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x68));
        fv		    = vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x6C));

        VLOG(ERR,"[DEBUG-BPUHEVC] CTU_X: %4d, CTU_Y: %4d\n",  vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x40)), vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x44))); 
        VLOG(ERR,"[DEBUG-BPUHEVC] CTU_FSM>   Main: 0x%02x, FIFO: 0x%1x, NB: 0x%02x, DBK: 0x%1x\n", ((ctu_fsm >> 24) & 0xff), ((ctu_fsm >> 16) & 0xff), ((ctu_fsm >> 8) & 0xff), (ctu_fsm & 0xff));
        VLOG(ERR,"[DEBUG-BPUHEVC] NB_FSM:	0x%02x\n", nb_fsm & 0xff);
        VLOG(ERR,"[DEBUG-BPUHEVC] CABAC_FSM> SAO: 0x%02x, CU: 0x%02x, PU: 0x%02x, TU: 0x%02x, EOS: 0x%02x\n", ((cabac_fsm>>25) & 0x3f), ((cabac_fsm>>19) & 0x3f), ((cabac_fsm>>13) & 0x3f), ((cabac_fsm>>6) & 0x7f), (cabac_fsm & 0x3f));
        VLOG(ERR,"[DEBUG-BPUHEVC] CU_INFO value = 0x%04x \n\t\t(l2cb: 0x%1x, cux: %1d, cuy; %1d, pred: %1d, pcm: %1d, wr_done: %1d, par_done: %1d, nbw_done: %1d, dec_run: %1d)\n", cu_info, 
            ((cu_info>> 16) & 0x3), ((cu_info>> 13) & 0x7), ((cu_info>> 10) & 0x7), ((cu_info>> 9) & 0x3), ((cu_info>> 8) & 0x1), ((cu_info>> 6) & 0x3), ((cu_info>> 4) & 0x3), ((cu_info>> 2) & 0x3), (cu_info & 0x3));
        VLOG(ERR,"[DEBUG-BPUHEVC] MVP_FSM> 0x%02x\n", mvp_fsm & 0xf);
        VLOG(ERR,"[DEBUG-BPUHEVC] TC_BUSY> tc_dec_busy: %1d, tc_fifo_busy: 0x%02x\n", ((tc_busy >> 3) & 0x1), (tc_busy & 0x7));
        VLOG(ERR,"[DEBUG-BPUHEVC] LF_FSM>  SAO: 0x%1x, LF: 0x%1x\n", ((lf_fsm >> 4) & 0xf), (lf_fsm  & 0xf));
        VLOG(ERR,"[DEBUG-BPUHEVC] BS_DATA> ExpEnd=%1d, bs_valid: 0x%03x, bs_data: 0x%03x\n", ((bs_data >> 31) & 0x1), ((bs_data >> 16) & 0xfff), (bs_data & 0xfff));
        VLOG(ERR,"[DEBUG-BPUHEVC] BUS_BUSY> mib_wreq_done: %1d, mib_busy: %1d, sdma_bus: %1d\n", ((bbusy >> 2) & 0x1), ((bbusy >> 1) & 0x1) , (bbusy & 0x1));
        VLOG(ERR,"[DEBUG-BPUHEVC] FIFO_VALID> cu: %1d, tu: %1d, iptu: %1d, lf: %1d, coff: %1d\n\n", ((fv >> 4) & 0x1), ((fv >> 3) & 0x1), ((fv >> 2) & 0x1), ((fv >> 1) & 0x1), (fv & 0x1));
        VLOG(ERR,"[-] BPU REG Dump\n");

        // --------- VCE register Dump 
        VLOG(ERR,"[+] VCE REG Dump\n");
        tq = ReadRegVCE(coreIdx, 0, 0xd0);
        ip = ReadRegVCE(coreIdx, 0, 0xd4); 
        mc = ReadRegVCE(coreIdx, 0, 0xd8);
        lf = ReadRegVCE(coreIdx, 0, 0xdc);
        avail_cu = (ReadRegVCE(coreIdx, 0, 0x11C)>>16) - (ReadRegVCE(coreIdx, 0, 0x110)>>16);
        avail_tu = (ReadRegVCE(coreIdx, 0, 0x11C)&0xFFFF) - (ReadRegVCE(coreIdx, 0, 0x110)&0xFFFF);
        avail_tc = (ReadRegVCE(coreIdx, 0, 0x120)>>16) - (ReadRegVCE(coreIdx, 0, 0x114)>>16);
        avail_lf = (ReadRegVCE(coreIdx, 0, 0x120)&0xFFFF) - (ReadRegVCE(coreIdx, 0, 0x114)&0xFFFF);
        avail_ip = (ReadRegVCE(coreIdx, 0, 0x124)>>16) - (ReadRegVCE(coreIdx, 0, 0x118)>>16);
        VLOG(ERR,"       TQ            IP              MC             LF      GDI_EMPTY          ROOM \n");
        VLOG(ERR,"------------------------------------------------------------------------------------------------------------\n");
        SetClockGate(coreIdx, 1);
        VLOG(ERR,"| %d %04d %04d | %d %04d %04d |  %d %04d %04d | %d %04d %04d | 0x%08x | CU(%d) TU(%d) TC(%d) LF(%d) IP(%d)\n",
            (tq>>22)&0x07, (tq>>11)&0x3ff, tq&0x3ff,
            (ip>>22)&0x07, (ip>>11)&0x3ff, ip&0x3ff,
            (mc>>22)&0x07, (mc>>11)&0x3ff, mc&0x3ff,
            (lf>>22)&0x07, (lf>>11)&0x3ff, lf&0x3ff,
            vdi_fio_read_register(coreIdx, 0x88f4),                      /* GDI empty */
            avail_cu, avail_tu, avail_tc, avail_lf, avail_ip);
        /* CU/TU Queue count */
        reg_val = ReadRegVCE(coreIdx, 0, 0x12C);
        VLOG(ERR,"[DCIDEBUG] QUEUE COUNT: CU(%5d) TU(%5d) ", (reg_val>>16)&0xffff, reg_val&0xffff);
        reg_val = ReadRegVCE(coreIdx, 0, 0x1A0);
        VLOG(ERR,"TC(%5d) IP(%5d) ", (reg_val>>16)&0xffff, reg_val&0xffff);
        reg_val = ReadRegVCE(coreIdx, 0, 0x1A4);
        VLOG(ERR,"LF(%5d)\n", (reg_val>>16)&0xffff);
        VLOG(ERR,"VALID SIGNAL : CU0(%d)  CU1(%d)  CU2(%d) TU(%d) TC(%d) IP(%5d) LF(%5d)\n" 
            "               DCI_FALSE_RUN(%d) VCE_RESET(%d) CORE_INIT(%d) SET_RUN_CTU(%d) \n",
            (reg_val>>6)&1, (reg_val>>5)&1, (reg_val>>4)&1, (reg_val>>3)&1, 
            (reg_val>>2)&1, (reg_val>>1)&1, (reg_val>>0)&1,
            (reg_val>>10)&1, (reg_val>>9)&1, (reg_val>>8)&1, (reg_val>>7)&1);

        VLOG(ERR,"State TQ: 0x%08x IP: 0x%08x MC: 0x%08x LF: 0x%08x\n", 
            ReadRegVCE(coreIdx, 0, 0xd0), ReadRegVCE(coreIdx, 0, 0xd4), ReadRegVCE(coreIdx, 0, 0xd8), ReadRegVCE(coreIdx, 0, 0xdc));
        VLOG(ERR,"BWB[1]: RESPONSE_CNT(0x%08x) INFO(0x%08x)\n", ReadRegVCE(coreIdx, 0, 0x194), ReadRegVCE(coreIdx, 0, 0x198));
        VLOG(ERR,"BWB[2]: RESPONSE_CNT(0x%08x) INFO(0x%08x)\n", ReadRegVCE(coreIdx, 0, 0x194), ReadRegVCE(coreIdx, 0, 0x198));
        VLOG(ERR,"DCI INFO\n");
        VLOG(ERR,"READ_CNT_0 : 0x%08x\n", ReadRegVCE(coreIdx, 0, 0x110));
        VLOG(ERR,"READ_CNT_1 : 0x%08x\n", ReadRegVCE(coreIdx, 0, 0x114));
        VLOG(ERR,"READ_CNT_2 : 0x%08x\n", ReadRegVCE(coreIdx, 0, 0x118));
        VLOG(ERR,"WRITE_CNT_0: 0x%08x\n", ReadRegVCE(coreIdx, 0, 0x11c));
        VLOG(ERR,"WRITE_CNT_1: 0x%08x\n", ReadRegVCE(coreIdx, 0, 0x120));
        VLOG(ERR,"WRITE_CNT_2: 0x%08x\n", ReadRegVCE(coreIdx, 0, 0x124));
        reg_val = ReadRegVCE(coreIdx, 0, 0x128);
        VLOG(ERR,"LF_DEBUG_PT: 0x%08x\n", reg_val & 0xffffffff);
        VLOG(ERR,"cur_main_state %2d, r_lf_pic_deblock_disable %1d, r_lf_pic_sao_disable %1d\n",
            (reg_val >> 16) & 0x1f, 
            (reg_val >> 15) & 0x1, 
            (reg_val >> 14) & 0x1);
        VLOG(ERR,"para_load_done %1d, i_rdma_ack_wait %1d, i_sao_intl_col_done %1d, i_sao_outbuf_full %1d\n",
            (reg_val >> 13) & 0x1, 
            (reg_val >> 12) & 0x1, 
            (reg_val >> 11) & 0x1, 
            (reg_val >> 10) & 0x1);
        VLOG(ERR,"lf_sub_done %1d, i_wdma_ack_wait %1d, lf_all_sub_done %1d, cur_ycbcr %1d, sub8x8_done %2d\n", 
            (reg_val >> 9) & 0x1, 
            (reg_val >> 8) & 0x1, 
            (reg_val >> 6) & 0x1, 
            (reg_val >> 4) & 0x1, 
            reg_val & 0xf);
        VLOG(ERR,"[-] VCE REG Dump\n");

        VLOG(ERR,"-------------------------------------------------------------------------------\n");
    }
    if (productId == PRODUCT_ID_420 || productId == PRODUCT_ID_420L)
    {
        int       rd, wr;
        Uint32    reg_val, num;
        int       vce_enc_debug[12] = {0, };
        int		  set_mode = 0;
        int       vcore_num, vcore_idx;
        Uint32    index;
        Uint32    vcpu_reg[31]= {0,};

        SetClockGate(coreIdx, 1);
        VLOG(ERR,"-------------------------------------------------------------------------------\n");
        VLOG(ERR,"------                            VCPU STATUS(ENC)                        -----\n");
        VLOG(ERR,"-------------------------------------------------------------------------------\n");
        rd = VpuReadReg(coreIdx, W4_BS_RD_PTR);
        wr = VpuReadReg(coreIdx, W4_BS_WR_PTR);
        VLOG(ERR,"RD_PTR: 0x%08x WR_PTR: 0x%08x BS_OPT: 0x%08x BS_PARAM: 0x%08x\n", 
            rd, wr, VpuReadReg(coreIdx, W4_BS_OPTION), VpuReadReg(coreIdx, W4_BS_PARAM));

        // --------- VCPU register Dump 
        VLOG(ERR,"[+] VCPU REG Dump\n");
        for (index = 0; index < 25; index++) {
            VpuWriteReg (coreIdx, W4_VPU_PDBG_IDX_REG, (1<<9) | (index & 0xff));
            vcpu_reg[index] = VpuReadReg (coreIdx, W4_VPU_PDBG_RDATA_REG);

            if (index < 16) {
                VLOG(ERR,"0x%08x\n",  vcpu_reg[index]);
                if ((index % 4) == 3) VLOG(ERR,"\n");
            }
            else {
                switch (index) {
                case 16: VLOG(ERR,"CR0: 0x%08x\n", vcpu_reg[index]); break;
                case 17: VLOG(ERR,"CR1: 0x%08x\n", vcpu_reg[index]); break;
                case 18: VLOG(ERR,"ML:  0x%08x\n", vcpu_reg[index]); break;
                case 19: VLOG(ERR,"MH:  0x%08x\n", vcpu_reg[index]); break;
                case 21: VLOG(ERR,"LR:  0x%08x\n", vcpu_reg[index]); break;
                case 22: VLOG(ERR,"PC:  0x%08x\n", vcpu_reg[index]);break;
                case 23: VLOG(ERR,"SR:  0x%08x\n", vcpu_reg[index]);break;
                case 24: VLOG(ERR,"SSP: 0x%08x\n", vcpu_reg[index]);break;
                }
            }
        }
        VLOG(ERR,"[-] VCPU REG Dump\n");
        VLOG(ERR,"vce run flag = %d\n", VpuReadReg(coreIdx, 0x1E8));
        // --------- BIT register Dump 
        VLOG(ERR,"[+] BPU REG Dump\n");
        for (index=0;index < 30; index++)
        {
            int temp;
            temp = vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x18));
            VLOG(ERR,"BITPC = 0x%08x\n", temp);
            if ( temp == 0xffffffff)
                return;
        }

        // --------- BIT HEVC Status Dump 
        VLOG(ERR,"==================================\n");
        VLOG(ERR,"[-] BPU REG Dump\n");
        VLOG(ERR,"==================================\n");

        VLOG(ERR,"DBG_FIFO_VALID		[%08x]\n",vdi_fio_read_register(coreIdx, (W4_REG_BASE + 0x8000 + 0x6C)));

        //SDMA debug information
        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20) | (1<<16)| 0x13c);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"SDMA_DBG_INFO		[%08x]\n", reg_val);
        VLOG(ERR,"\t- [   28] need_more_update  : 0x%x \n", (reg_val>>28)&0x1 );
        VLOG(ERR,"\t- [27:25] tr_init_fsm       : 0x%x \n", (reg_val>>25)&0x7 );
        VLOG(ERR,"\t- [24:18] remain_trans_size : 0x%x \n", (reg_val>>18)&0x7F);
        VLOG(ERR,"\t- [17:13] wdata_out_cnt     : 0x%x \n", (reg_val>>13)&0x1F);
        VLOG(ERR,"\t- [12:10] wdma_wd_fsm       : 0x%x \n", (reg_val>>10)&0x1F);
        VLOG(ERR,"\t- [ 9: 7] wdma_wa_fsm       : 0x%x ", (reg_val>> 7)&0x7 );
        if (((reg_val>>7) &0x7) == 3)
            VLOG(ERR,"-->WDMA_WAIT_ADDR  \n");
        else
            VLOG(ERR,"\n");
        VLOG(ERR,"\t- [ 6: 5] sdma_init_fsm     : 0x%x \n", (reg_val>> 5)&0x3 );
        VLOG(ERR,"\t- [ 4: 1] save_fsm          : 0x%x \n", (reg_val>> 1)&0xF );
        VLOG(ERR,"\t- [    0] unalign_written   : 0x%x \n", (reg_val>> 0)&0x1 );

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16)| 0x13b);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"SDMA_NAL_MEM_INF	[%08x]\n", reg_val);
        VLOG(ERR,"\t- [ 7: 1] nal_mem_empty_room : 0x%x \n", (reg_val>> 1)&0x3F);
        VLOG(ERR,"\t- [    0] ge_wnbuf_size      : 0x%x \n", (reg_val>> 0)&0x1 );

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x131);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"SDMA_IRQ		[%08x]: [1]sdma_irq : 0x%x, [2]enable_sdma_irq : 0x%x\n",reg_val, (reg_val >> 1)&0x1,(reg_val &0x1));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x134);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"SDMA_BS_BASE_ADDR [%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x135);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"SDMA_NAL_STR_ADDR [%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x136);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"SDMA_IRQ_ADDR     [%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x137);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"SDMA_BS_END_ADDR	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x13A);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"SDMA_CUR_ADDR		[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x139);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"SDMA_STATUS			[%08x]\n",reg_val);
        VLOG(ERR,"\t- [2] all_wresp_done : 0x%x \n", (reg_val>> 2)&0x1);
        VLOG(ERR,"\t- [1] sdma_init_busy : 0x%x \n", (reg_val>> 1)&0x1 );
        VLOG(ERR,"\t- [0] save_busy      : 0x%x \n", (reg_val>> 0)&0x1 );

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x164);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"SHU_DBG				[%08x] : shu_unaligned_num (0x%x)\n",reg_val, reg_val);

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x169);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"SHU_NBUF_WPTR		[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x16A);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"SHU_NBUF_RPTR		[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x16C);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78));
        VLOG(ERR,"SHU_NBUF_INFO		[%08x]\n",reg_val);
        VLOG(ERR,"\t- [5:1] nbuf_remain_byte : 0x%x \n", (reg_val>> 1)&0x1F);
        VLOG(ERR,"\t- [  0] nbuf_wptr_wrap   : 0x%x \n", (reg_val>> 0)&0x1 );

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x184);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"CTU_LAST_ENC_POS	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x187);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"CTU_POS_IN_PIC		[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x110);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"MIB_EXTADDR			[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x111);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"MIB_INTADDR			[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x113);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"MIB_CMD				[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        vdi_fio_write_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x74),(1<<20)| (1<<16) | 0x114);
        while((vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x7c))& 0x1) ==0 );
        VLOG(ERR,"MIB_BUSY			[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x78)));

        VLOG(ERR,"DBG_BPU_ENC_NB0		[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x40)));
        VLOG(ERR,"DBG_BPU_CTU_CTRL0	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x44)));
        VLOG(ERR,"DBG_BPU_CAB_FSM0	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x48)));
        VLOG(ERR,"DBG_BPU_BIN_GEN0	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x4C)));
        VLOG(ERR,"DBG_BPU_CAB_MBAE0	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x50)));
        VLOG(ERR,"DBG_BPU_BUS_BUSY	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x68)));
        VLOG(ERR,"DBG_FIFO_VALID		[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x6C)));
        VLOG(ERR,"DBG_BPU_CTU_CTRL1	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x54)));
        VLOG(ERR,"DBG_BPU_CTU_CTRL2	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x58)));
        VLOG(ERR,"DBG_BPU_CTU_CTRL3	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x5C)));

        for (index=0x80; index<0xA0; index+=4) {
            reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + index));
            num     = (index - 0x80)/2;
            VLOG(ERR,"DBG_BIT_STACK		[%08x] : Stack%02d (0x%04x), Stack%02d(0x%04x) \n",reg_val, num, reg_val>>16, num+1, reg_val & 0xffff);
        }

        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0xA0));
        VLOG(ERR,"DGB_BIT_CORE_INFO	[%08x] : pc_ctrl_id (0x%04x), pfu_reg_pc(0x%04x)\n",reg_val,reg_val>>16, reg_val & 0xffff);
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0xA4));
        VLOG(ERR,"DGB_BIT_CORE_INFO	[%08x] : ACC0 (0x%08x)\n",reg_val, reg_val);
        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0xA8));
        VLOG(ERR,"DGB_BIT_CORE_INFO	[%08x] : ACC1 (0x%08x)\n",reg_val, reg_val);

        reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0xAC));
        VLOG(ERR,"DGB_BIT_CORE_INFO	[%08x] : pfu_ibuff_id(0x%04x), pfu_ibuff_op(0x%04x)\n",reg_val,reg_val>>16, reg_val & 0xffff);

        for (num=0; num<5; num+=1) {
            reg_val = vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0xB0));
            VLOG(ERR,"DGB_BIT_CORE_INFO	[%08x] : core_pram_rd_en(0x%04x), core_pram_rd_addr(0x%04x)\n",reg_val,reg_val>>16, reg_val & 0xffff);
        }

        VLOG(ERR,"SAO_LUMA_OFFSET	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0xB4)));
        VLOG(ERR,"SAO_CB_OFFSET	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0xB8)));
        VLOG(ERR,"SAO_CR_OFFSET	[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0xBC)));

        VLOG(ERR,"GDI_NO_MORE_REQ		[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x8f0)));
        VLOG(ERR,"GDI_EMPTY_FLAG		[%08x]\n",vdi_fio_read_register(coreIdx,(W4_REG_BASE + 0x8000 + 0x8f4)));

        if ( productId == PRODUCT_ID_420) {
            VLOG(ERR,"WAVE420_CODE VCE DUMP\n");
            vce_enc_debug[0] = 0x0bc8;//MODE SEL
            vce_enc_debug[1] = 0x0be0;
            vce_enc_debug[2] = 0x0bcc;
            vce_enc_debug[3] = 0x0be4;
            vce_enc_debug[4] = 0x0be8;
            vce_enc_debug[5] = 0x0bec;
            vce_enc_debug[6] = 0x0bc0;
            vce_enc_debug[7] = 0x0bc4;
            vce_enc_debug[8] = 0x0bf0;
            vce_enc_debug[9] = 0x0bf4;
            set_mode         = 0x0bc8;
            vcore_num        = 1;
        } 
        else if (productId == PRODUCT_ID_420L) {
            VLOG(ERR,"WAVE420L_CODE VCE DUMP\n");
            vce_enc_debug[0] = 0x0bd0;//MODE SEL
            vce_enc_debug[1] = 0x0bd4;
            vce_enc_debug[2] = 0x0bd8;
            vce_enc_debug[3] = 0x0bdc;
            vce_enc_debug[4] = 0x0be0;
            vce_enc_debug[5] = 0x0be4;
            vce_enc_debug[6] = 0x0be8;
            vce_enc_debug[7] = 0x0bc4;
            vce_enc_debug[8] = 0x0bf0;
            vce_enc_debug[9] = 0x0bf4;
            set_mode         = 0x0bd0;
            vcore_num        = 1;
        } 

        for (vcore_idx = 0; vcore_idx < vcore_num ; vcore_idx++)
        {
            VLOG(ERR,"==========================================\n");
            VLOG(ERR,"[+] VCE REG Dump VCORE_IDX : %d\n",vcore_idx);
            VLOG(ERR,"==========================================\n");
            DisplayVceEncDebugCommon         (coreIdx, vcore_idx, set_mode, vce_enc_debug[0], vce_enc_debug[1], vce_enc_debug[2]);
            DisplayVceEncDebugDCI            (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugRDO            (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugLF             (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugSFU            (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugDCI2           (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugDCILast        (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugBigBufferCnt   (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugBigBufferAddr  (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugSubWb			 (coreIdx, vcore_idx, set_mode, vce_enc_debug);
            DisplayVceEncDebugFBC			 (coreIdx, vcore_idx, set_mode, vce_enc_debug);
        }

    }
    if ( productId == PRODUCT_ID_520 )
    {
        int       rd, wr;
        SetClockGate(coreIdx, 1);
        VLOG(ERR,"-------------------------------------------------------------------------------\n");
        VLOG(ERR,"------                            VCPU STATUS(ENC)                        -----\n");
        VLOG(ERR,"-------------------------------------------------------------------------------\n");
        rd = VpuReadReg(coreIdx, W4_BS_RD_PTR);
        wr = VpuReadReg(coreIdx, W4_BS_WR_PTR);
        VLOG(ERR,"RD_PTR: 0x%08x WR_PTR: 0x%08x BS_OPT: 0x%08x BS_PARAM: 0x%08x\n", 
            rd, wr, VpuReadReg(coreIdx, W4_BS_OPTION), VpuReadReg(coreIdx, W4_BS_PARAM));

        VLOG(ERR,"=========Need to add debug code here =========\n");
    }
    else
    {
    }
    SetClockGate(coreIdx, 0);
}

