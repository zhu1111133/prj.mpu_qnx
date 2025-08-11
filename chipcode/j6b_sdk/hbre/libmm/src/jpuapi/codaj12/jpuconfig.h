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
#ifndef __JPU_CONFIG_H__
#define __JPU_CONFIG_H__

#include "config.h"

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MAX_NUM_JPU_CORE                1
#else
#define MAX_NUM_JPU_CORE                3
#endif

#define JPU_FRAME_ENDIAN                JDI_LITTLE_ENDIAN
#define JPU_STREAM_ENDIAN               JDI_LITTLE_ENDIAN
#define JPU_CHROMA_INTERLEAVE           1        // 0 (chroma separate mode), 1 (cbcr interleave mode), 2 (crcb interleave mode)

#define JPU_STUFFING_BYTE_FF            0        // 0 : ON ("0xFF"), 1 : OFF ("0x00") for stuffing


#define MAX_MJPG_PIC_WIDTH              8192
#define MAX_MJPG_PIC_HEIGHT             8192


#define MAX_FRAME                       (19*MAX_NUM_JPU_INSTANCE)

#define STREAM_FILL_SIZE                0x10000
#define STREAM_END_SIZE                 0U

#define JPU_GBU_SIZE                    256

/// 2Mb => 6Mb for 8192 x 8192 or bigger size
#define JPU_STREAM_BUF_SIZE             (0x600000)

#define JPU_CHECK_WRITE_RESPONSE_BVALID_SIGNAL 0

#ifdef __QNX__
#define JPU_INTERRUPT_TIMEOUT_MS        (8)
#else
#define JPU_INTERRUPT_TIMEOUT_MS        (1)
#endif

#define JPU_INST_CTRL_TIMEOUT_MS        (5000*4)

#define JPU_ENC_TIMEOUT                 20000U
#define JPU_DEC_TIMEOUT                 20000U

#define JPU_BUSY_CHECK_TIMEOUT          120000
#define JPU_LOCK_BUSY_CHECK_CNT         60

#ifdef __QNX__
#define JPU_CLEAR_INT_STATUS_BY_DRIVER
#endif

#endif    /* _JPU_CONFIG_H_ */
