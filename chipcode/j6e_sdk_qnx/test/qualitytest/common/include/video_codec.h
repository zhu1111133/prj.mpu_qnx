#ifndef __VIDEO_CODEC_H__
#define __VIDEO_CODEC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include "hb_media_codec.h"
#include "hb_media_error.h"
#include "hb_vpm_data_info.h"

#include "vio_log.h"

typedef struct MediaCodecTestCmd {
	uint32_t codec_id;
	int32_t	 testCameraRotate;
	int32_t	 debugWriteEncoderFile;
	uint32_t fps;
	char	 outdir[100];
} MediaCodecTestCmd;

typedef struct MediaRecorderTestContext {
	media_codec_context_t encCtx;
	uint32_t	      terminate;
	uint32_t	      codec_id;
	int32_t		      testCameraRotate;
	int32_t		      debugWriteEncoderFile;
	int32_t		      error;
	int32_t		      pipeline;
	uint32_t	      fps;
	chn_img_info_t	      chn_info;
	address_info_t	     *buf_info;
	FILE		     *encoderfp;
	const char	     *outdir;
	uint32_t	      output_num;
	int32_t		      output_update;
} MediaRecorderTestContext;

int32_t test_config_codec_ctx(MediaCodecTestCmd		codec_cmd,
			      MediaRecorderTestContext *mr_ctx,
			      int32_t			pipeline);

int32_t test_init_codec(MediaRecorderTestContext *mr_ctx);

int32_t test_release_codec(MediaRecorderTestContext *mr_ctx);

int32_t read_video_frame(MediaRecorderTestContext *ctx);

int32_t read_video_stream(MediaRecorderTestContext *ctx);

int32_t test_update_codec_output_file(MediaRecorderTestContext *mr_ctx);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif