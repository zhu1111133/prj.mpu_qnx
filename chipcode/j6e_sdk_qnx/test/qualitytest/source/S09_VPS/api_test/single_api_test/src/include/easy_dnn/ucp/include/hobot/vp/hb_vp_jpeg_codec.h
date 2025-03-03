// Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef VP_HB_VP_JPEG_CODEC_H_
#define VP_HB_VP_JPEG_CODEC_H_

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

#include "hb_vp.h"

#define HB_VP_INITIALIZE_JPEG_ENC_PARAM(param) \
  {                                            \
    (param)->qualityFactor = 50;               \
    (param)->huffOptimize = false;             \
    (param)->huffTable = nullptr;              \
    (param)->quantTable = nullptr;             \
  }

/**
 * the DC huffman table
 * dcBits: the BitLength values for the DC Huffman table
 * dcValue: the HuffValue values for the DC Huffman table
*/
typedef struct {
  uint8_t dcBits[16];
  uint8_t dcValue[16];
} hbVPJPEGDCHuffTable;

/**
 * the AC huffman table
 * dcBits: the BitLength values for the AC Huffman table
 * dcValue: the HuffValue values for the AC Huffman table
*/
typedef struct {
  uint8_t acBits[16];
  uint8_t acValue[256];
} hbVPJPEGACHuffTable;

/**
 * the huffman table
 * dCHuffTables: the DC huffman table of luminance and chrominance component
 * aCHuffTables: the AC huffman table of luminance and chrominance component
*/
typedef struct {
  hbVPJPEGDCHuffTable dCHuffTables[2];
  hbVPJPEGACHuffTable aCHuffTables[2];
} hbVPJPEGHuffTable;

/**
 * the quantization table
 * lumaQuant: the set of 64 quantization values of luma component
 * chromaQuant: the set of 64 quantization values of chroma component
*/
typedef struct {
  uint16_t lumaQuant[64];
  uint16_t chromaQuant[64];
} hbVPJPEGQuantTable;

/**
 * the jpeg encoding parameters
 * qualityFactor: quality factor, values[0, 100]
 * huffOptimize: enable 12bit Huffman encoding method
 * hbVPJPEGHuffTable: the huffman encoding table,
 *                    nullptr means use the default huffman table  of codec
 * hbVPJPEGQuantTable: the quantization encoding table,
 *                     nullptr means use the default quantization table of codec
*/
typedef struct {
  uint8_t qualityFactor;
  uint8_t huffOptimize;
  hbVPJPEGHuffTable *huffTable;
  hbVPJPEGQuantTable *quantTable;
} hbVPJPEGEncParam;

typedef void *hbVPJPEGContext;

/**
 * @brief generate JPEG encoding context
 *
 * @param[out] context: JPEG encoding context, dispatched on JPU
 * @param[in] param: encoding parameters,
 *                   nullptr means use the default parameters of codec
 * @param[in] dstBufSize: the size of output buffer,
 *                        values[8*1024, 2^31-1] for JPEG data, align with 4096,
 *                        values 0 means codec calculates the size
 * @param[in] imageWidth: the width of input image
 * @param[in] imageHeight: the height of input image
 * @param[in] imageFormat: the format of input image
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbVPCreateJPEGEncContext(hbVPJPEGContext *context,
                                 hbVPJPEGEncParam *param, uint32_t dstBufSize,
                                 int32_t imageWidth, int32_t imageHeight,
                                 uint8_t imageFormat);

/**
 * @brief release JPEG encoding context
 *
 * @param[in] context: JPEG encoding context 
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbVPReleaseJPEGEncContext(hbVPJPEGContext context);

/**
 * @brief Encode YUV or Y image to JPEG
 * 
 * @param[out] taskHandle: task handle
 * @param[out] dstBuf: the buffer to store the encoded JPEG data.
 *                     If buffer from codec, it's only valid after the waitdone 
 *                     interface is invoked
 * @param[in] srcImg: the image to be encoded
 * @param[in] context: JPEG encode context
 * @return 0 if success
 */
int32_t hbVPJPEGEncode(hbUCPTaskHandle_t *taskHandle, hbVPArray **dstBuf,
                       hbVPImage const *srcImg, hbVPJPEGContext context);

/**
 * @brief release output buffer
 * 
 * @param[out] dstBuf: the buffer to store the encoded JPEG data
 * @return 0 if success
 */
int32_t hbVPReleaseJPEGEncOutputBuffer(hbVPArray *dstBuf);

/**
 * @brief generate JPEG decoding context
 *
 * @param[out] context: JPEG decoding context, dispatched on JPU
 * @param[in] imageFormat: the format of output image
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbVPCreateJPEGDecContext(hbVPJPEGContext *context, uint8_t imageFormat);

/**
 * @brief release JPEG decoding context
 *
 * @param[in] context: JPEG decoding context 
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbVPReleaseJPEGDecContext(hbVPJPEGContext context);

/**
 * @brief Decode JPEG to YUV or Y
 * 
 * @param[out] taskHandle: task handle
 * @param[out] dstImg: the decoded image
 *                     If buffer from codec, it's only valid after the waitdone 
 *                     interface is invoked
 * @param[in] srcBuf: the JPEG data to be decoded
 * @param[in] context: JPEG decoding context
 * @return 0 if success
 */
int32_t hbVPJPEGDecode(hbUCPTaskHandle_t *taskHandle, hbVPImage **dstImg,
                       hbVPArray const *srcBuf, hbVPJPEGContext context);

/**
 * @brief Get the width and height of the image.
 *
 * @param[out] imageWidth: the width of the image
 * @param[out] imageHeight: the height of the image
 * @param[in] srcBuf: the JPEG data to be decoded
 * @return 0 if success
 */
int32_t hbVPGetJPEGDecImageSize(int32_t *imageWidth, int32_t *imageHeight,
                                hbVPArray const *srcBuf);

/**
 * @brief release output buffer
 * 
 * @param[out] dstImg: the decoded image
 * @return 0 if success
 */
int32_t hbVPReleaseJPEGDecOutputBuffer(hbVPImage *dstImg);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // VP_HB_VP_JPEG_CODEC_H_
