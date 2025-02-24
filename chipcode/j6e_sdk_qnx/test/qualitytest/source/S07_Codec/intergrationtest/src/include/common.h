/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __TEST_COMMON_H__
#define __TEST_COMMON_H__

#include <stdio.h>
#include "hb_mem_mgr.h"

#define MAX_MEDIA_MUXER_TASK  32
#define MAX_VPU_INSTANCE  32
#define MAX_JPU_INSTANCE  64
#define MAX_FEEDING_SIZE  0x400000        /* 4MBytes */
#define MAX_CODEC_NUM     20

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#define MAX_FILE_PATH 256
#define MAX_FILE_PATH_X2 (MAX_FILE_PATH + 32)
#define MAX_FILE_PATH_X4 1400
#define MD5_SIZE      16
extern char G_CFG_FILE[MAX_FILE_PATH];
extern char G_OUTPUT_PREFIX[MAX_FILE_PATH];
extern char G_VIDEO_INPUT_PREFIX[MAX_FILE_PATH];
extern char G_VIDEO_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
extern char G_VIDEO_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
extern char G_DEFAULT_VIDEO_OUTPUT_SUFFIX[];
extern char G_DEFAULT_VIDEO_INPUT_SUFFIX[];

extern char G_JPEG_INPUT_PREFIX[MAX_FILE_PATH];
extern char G_JPEG_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
extern char G_JPEG_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];

extern char G_AUDIO_INPUT_PREFIX[MAX_FILE_PATH];
extern char G_AUDIO_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];
extern char G_AUDIO_OUTPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];

extern char G_MD5_INPUT_PREFIX[MAX_FILE_PATH];
extern char G_MD5_INPUT_SPEC_PREFIX[MAX_FILE_PATH_X2];

extern char G_DEFAULT_RECORDER_INPUT_SUFFIX[];

extern char G_CONFIG_INPUT_PREFIX[MAX_FILE_PATH];

extern int32_t mGlobalUserWidth;
extern int32_t mGlobalUserHeight;

extern char mGlobalCodecName[MAX_CODEC_NUM][MAX_FILE_PATH];

extern int32_t mGlobalTestTime;
extern int32_t mGlobalTestInitTime;
extern int32_t mGlobalCameraOn;
extern int32_t mGlobalRotate;
extern int32_t mGlobalCodecId;
extern int32_t mGlobalLog;
extern int32_t mGlobalThreadNum;
extern int32_t mGlobalMd5;
extern int32_t mGlobalStoreMd5;
extern char mGlobalPixFmtName[][MAX_FILE_PATH];
extern char mGlobal10MSBPixFmtName[][MAX_FILE_PATH];
extern char mGlobal10LSBPixFmtName[][MAX_FILE_PATH];
extern char mGlobal12BPixFmtName[][MAX_FILE_PATH];
extern int32_t mGlobalUserPixFmt;
extern float mGlobalBitrate;
extern int32_t mGlobal12Bit;
extern int32_t mGlobalPF;
extern int32_t mGlobalWorkMode;
extern int32_t mGlobalBufMode;
extern int32_t mGlobalFeedMode;
extern int32_t mGlobalRCMode;
extern int32_t mGlobalDelay;
extern int32_t mGlobalDelayTime;
extern int32_t mGlobalFrameRate;
extern int32_t mGlobalReadOnce;
extern int32_t mGlobalLoopCount;
extern int32_t mGlobalCompressionLevel;
extern int32_t mGlobalGopPresetIdx;

#define THREAD_WORK_MODE_POLL 0
#define THREAD_WORK_MODE_ASYNC 1
#define THREAD_WORK_MODE_SYNC 2

#define THREAD_BUF_MODE_INTERNAL 0
#define THREAD_BUF_MODE_EXTERNAL 1

#ifndef TRUE
#define TRUE            1
#endif /* TRUE */
#ifndef FALSE
#define FALSE           0
#endif /* FALSE */
typedef uint8_t 		Uint8;
typedef uint32_t		Uint32;
typedef uint16_t		Uint16;
typedef int8_t			Int8;
typedef int32_t 		Int32;
typedef int16_t 		Int16;
#if defined(_MSC_VER)
typedef unsigned __int64 Uint64;
typedef __int64 		 Int64;
#else
typedef uint64_t		Uint64;
typedef int64_t 		Int64;
#endif

typedef enum codec_id {
	TEST_CODEC_ID_H265,
	TEST_CODEC_ID_H264,
	TEST_CODEC_ID_FLAC,
	TEST_CODEC_ID_AAC,
	TEST_CODEC_ID_ADPCM,
	TEST_CODEC_ID_ADPCM_G726,
	TEST_CODEC_ID_PCM_ALAW,
	TEST_CODEC_ID_PCM_MULAW,
	TEST_CODEC_ID_MJPEG,
	TEST_CODEC_ID_JPEG,
	TEST_CODEC_ID_TOTAL,
} codec_id;

typedef struct ion_buffer_t {
	int32_t size;
	uint64_t phys_addr;
	uint64_t virt_addr;
	int fd;
	int64_t handle;
} ion_buffer_t;

typedef struct ExternalFrameBuffer {
	ion_buffer_t buf;
	int32_t valid;
	int32_t src_idx;
} ExternalFrameBuffer;

typedef struct ExternalStreamBuffer {
	ion_buffer_t buf;
	int32_t valid;
	int32_t src_idx;
	int32_t onceflags;
	int32_t readsize;
} ExternalStreamBuffer;

int allocate_ion_mem(int fd, ion_buffer_t *vb);

int release_ion_mem(int fd, ion_buffer_t *vb);

uint64_t osal_gettime(void);

uint64_t osal_gettimeus(void);

int compare_md5_value(int md5Size, FILE* md5TargetFile,
			uint8_t *srcDataVir, int srcLen);

void store_md5_value(uint8_t* md5ValBuffer, uint8_t *srcDataVir,
                     int32_t srcLen);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* __TEST_COMMON_H__ */
