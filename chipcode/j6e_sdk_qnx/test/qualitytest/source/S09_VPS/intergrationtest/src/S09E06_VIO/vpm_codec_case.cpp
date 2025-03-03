#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "dp_worker.h"
#include "gdc_json_parser.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_isp_internal.h"
#include "hb_comm_isp.h"
#include "hb_vpm_common.h"
#include "vapi_isp_case.h"
#include "vpm_gdc_case.h"
#include "vpm_pym_case.h"
#include "common_utils.h"
#include "vpm_test.h"
#include "iar_draw.h"
#include "multi_media_process.h"
#include "buf_info_convert.h"
#include "bpu_process.h"
#include "frame_info_state_check.h"
#include "hb_mem_mgr.h"

#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vpm_codec_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST CODEC TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

char G_OUTPUT_PREFIX[] = "/userdata/";

class VpmCodecTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmCodecTest case" << std::endl;
		dp_worker_init();
		vpm_frame_check_init();

		mOutputPrefix = G_OUTPUT_PREFIX;
		mVideoOutputSpecPrefix = G_OUTPUT_PREFIX;
		mGlobalPixFmt = MC_PIXEL_FORMAT_YUV420P;
		memset(&mEncCtx, 0x00, sizeof(media_codec_context_t));
		memset(&mMuxCtx, 0x00, sizeof(media_muxer_context_t));
		memset(&mDecCtx, 0x00, sizeof(media_codec_context_t));
		memset(&mRecorderCtx, 0x00, sizeof(media_recorder_context_t));
		memset(&mMRTestCtx, 0x00, sizeof(MediaRecorderTestContext));
		memset(&mCapEncCtx, 0x00, sizeof(media_codec_context_t));
		memset(&mCapDecCtx, 0x00, sizeof(media_codec_context_t));
		for (uint32_t i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
			memset(&mMRTestCtx_m[i], 0x00, sizeof(MediaRecorderTestContext));
			memset(&mRecorderCtx_m[i], 0x00, sizeof(media_recorder_context_t));
		}
		mTestCamera = 1;
		mTestCameraRotate = 0;

#ifdef ENABLE_HBPLAYER
		vpm_codec_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vpm_codec_event, NULL, NULL, NULL, NULL, NULL);
#endif
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmCodecTest case" << std::endl;
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vpm_codec_event);
#endif
		dp_worker_deinit();
	}

    public:
	uint32_t mCoreIdx;
	const char *mOutputPrefix;
	const char *mVideoOutputSpecPrefix;
	const char *mVideoInputSpecPrefix;
	mc_pixel_format_t mGlobalPixFmt;

	media_recorder_context_t mRecorderCtx;
	media_recorder_context_t mRecorderCtx_m[HB_VIO_PIPELINE_MAX];
	media_codec_context_t mEncCtx;
	media_codec_context_t mEncCtx_m[HB_VIO_PIPELINE_MAX];
	media_muxer_context_t mMuxCtx;
	media_muxer_context_t mMuxCtx_m[HB_VIO_PIPELINE_MAX];
	media_codec_context_t mDecCtx;
	media_codec_context_t mDecCtx_m[HB_VIO_PIPELINE_MAX];
	MediaRecorderTestContext mMRTestCtx;
	MediaRecorderTestContext mMRTestCtx_m[HB_VIO_PIPELINE_MAX];

	media_codec_context_t mCapEncCtx;
	media_codec_context_t mCapDecCtx;

	int32_t mTestCamera;
	int32_t mTestCameraRotate;
};

static int pym_bpu_post_process_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	pym_buffer_v3_t pym_buf;
	char file_name[64];

	info = &context->work_info;
	info->work_count++;
	uint32_t pym_id = context->pym_id;
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

	/*release the pym buf after post process */
	buf_trans_controler *buf_ctl = context->buf_ctl[HB_VIO_PYM_DATA_V3];
	if (buf_ctl == NULL) {
		vio_gtest_dbg("pym trans ctl was null, check.\n");
		return -1;
	}

	memset(&pym_buf, 0, sizeof(pym_buffer_v3_t));
	//if there done buf after codec, free it
	//free -> bpu process -> ready -> codec -> Done

	vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);
	memset(&pym_buf, 0, sizeof(pym_buffer_v3_t));

	ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
		return -1;
	} else {
		pym_buf_info_print(&pym_buf);
	}

	vpm_test_calculate_fps(0, 0, info->pipe_id);
	ret = vpm_frame_info_check(info->pipe_id, &pym_buf.pym_img_info, HB_VIO_PYM_DATA_V3, FRAME_MEASURE_ONLY_MODE);

	if (context->need_bpu_process == 1) {
		struct timeval start_time;
		memset(&start_time, 0, sizeof(struct timeval));
		gettimeofday(&start_time, NULL);
		ret = bpu_module_process(context, info->data_type, &pym_buf, pym_layer_type, NULL);
		if (ret < 0) {
			vio_gtest_dbg(" pipe(%u) bpu_module_process failed\n", info->pipe_id);
		}
		struct timeval after_time;
		memset(&after_time, 0, sizeof(struct timeval));
		gettimeofday(&after_time, NULL);
		vio_gtest_dbg("Bpu run total cost %lu ms \n", time_cost_ms(&start_time, &after_time));
	}

#if 0
	uint64_t vaddr = (uint64_t)pym_buf.src_out.addr[0];
	uint64_t size = pym_buf.pym_img_info.size[0];

	ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
	} else {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
	}
#endif
	if (1 == context->need_dump) {
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

#ifdef ENABLE_HBPLAYER
	if (context->pym_show_layer >= PYM_DS0_DATA && context->pym_show_layer < PYM_INVAILD_DATA &&
	    context->isp_show != HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
		pym_img_hbplayer_show((void *)vpm_codec_event, &pym_buf, pym_layer_type);
	}
#endif

#ifdef ENABLE_DISPLAY
	if (context->iar_display > 0 && context->pym_show_layer >= 0) {
		address_info_t img_info;
		memset(&img_info, 0, sizeof(address_info_t));
		int ret = pym_layer_img_info_attach(&pym_buf, pym_layer_type, &img_info);
		if (ret == 0) {
			display_frame_yuv((void *)img_info.addr[0], (void *)img_info.addr[1]);
			vio_gtest_dbg("pym layer %d info for iar set done\n", (int)pym_layer_type);
		} else {
			vio_gtest_dbg("pym layer %d info invaild for iar.\n", (int)pym_layer_type);
		}
	}
#endif

	if (context->need_gdc_process >= 0) {
		hb_vio_buffer_t temp_buf;
		hb_vio_buffer_t dst_buf;
		pym_buf_info_print(&pym_buf);
		memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
		ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
		if (ret < 0) {
			vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
			ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
			return -1;
		}

		ret = hb_vio_run_gdc(info->pipe_id, &temp_buf, &dst_buf, context->need_gdc_process);
		if (ret < 0) {
			vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", info->pipe_id, ret);
		}
		if (context->need_dump) {
			snprintf(file_name, sizeof(file_name), "./gdc_out_pipe_%d_%d_%d_%d.yuv", info->pipe_id,
				 dst_buf.img_addr.width, dst_buf.img_addr.height, info->work_count);
			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.width * dst_buf.img_addr.height,
					 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
		}

		memcpy(temp_buf.img_addr.addr[0], dst_buf.img_addr.addr[0],
		       (uint64_t)dst_buf.img_addr.width * (uint64_t)dst_buf.img_addr.height);
		memcpy(temp_buf.img_addr.addr[1], dst_buf.img_addr.addr[1],
		       (uint64_t)dst_buf.img_addr.width * (uint64_t)dst_buf.img_addr.height / 2);

		ret = hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id,
				      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
		}
	}

	buf_ctl_en_lock(buf_ctl);
	if (buf_ctl->queued_count[FREE] > 0 && context->codec_skip == 0) {
		queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, FREE);
		if (buf_node != NULL) {
			buf_node->pym_buf_v3 = pym_buf;
			push_queue(buf_ctl, &(buf_node->node), READY);
			vio_gtest_dbg(
				"PYM FREE trans to READY for CODEC "
				"pipe(%u)data type(%d)(%s)frame(%d) buf_idx(%d) done(FREE_Q %d READY_Q %d PROCESS %d DONE_Q %d).\n",
				info->pipe_id, info->data_type, buf_name[info->data_type],
				pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.buf_index,
				buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
				buf_ctl->queued_count[PROCESS], buf_ctl->queued_count[DONE]);
		} else {
			buf_ctl_un_lock(buf_ctl);
			vio_gtest_dbg("pym trans free node was null, release pym buf.\n");
			hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
			return -1;
		}
		buf_ctl_un_lock(buf_ctl);
	} else {
		vio_gtest_dbg(
			"Pipe(%u)pym FREE buf <= 0 or codec_skip %d, release the new buf.(FREE_Q %d READY_Q %d PROCESS %d DONE_Q %d)\n",
			info->pipe_id, context->codec_skip, buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
			buf_ctl->queued_count[PROCESS], buf_ctl->queued_count[DONE]);
		buf_ctl_un_lock(buf_ctl);
		hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
	}
	return 0;
}

void *pym_bpu_post_process_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)pym_bpu_post_process_worker_thread Ready !\n", info->pipe_id,
		      buf_name[info->data_type]);

	if (measure_fps_start[info->pipe_id] == 0) {
		vpm_test_calculate_fps(1, 0, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 1;
	}

	while (info->running) {
		ret = pym_bpu_post_process_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_bpu_post_process_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}

	vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker_thread quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

TEST_F(VpmCodecTest, vpm_jenc_emmc)
{
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 200;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.pym_id = 0;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.cap_pipeline = 0;
	mMRTestCtx.cap_channel_id = HB_VIO_PYM_DATA_V3;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.testCodec = TEST_CODEC_ID_MJPEG;
	mMRTestCtx.capEncCtx = &mCapEncCtx;
	mMRTestCtx.capDecCtx = &mCapDecCtx;
	mMRTestCtx.duration = TestContext.run_time; //seconds

	if (startCaptureEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start encoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startSaveCapture(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start save capture.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	while (mMRTestCtx.terminate != 1) {
		sleep(TestContext.run_time);
		mMRTestCtx.terminate = 1;
	}

	if (stopSaveCapture(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop save capture.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.capEncCtx && stopCaptureEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(VpmCodecTest, vpm_vpu_h265_enc_dec_display)
{
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.pym_id = 0;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.pipeline = 0;
	mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.encCtx = &mEncCtx;
	mMRTestCtx.decCtx = &mDecCtx;
	mMRTestCtx.testCodec = TEST_CODEC_ID_H265;
	mMRTestCtx.duration = TestContext.run_time * 1000; //ms
	mMRTestCtx.pym_layer_id = TestContext.pym_show_layer;
	mMRTestCtx.fps = 30;
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (startEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s ======= Failed to start encoder. ======\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startDecoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s ==== Failed to start decoder. ======\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (start_media_Display(&mMRTestCtx)) {
		vio_gtest_dbg("%s Failed to start_media_Display.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	vio_gtest_dbg("%s ===== start working terminate %d======\n", TAG, mMRTestCtx.terminate);

	while (mMRTestCtx.terminate != 1) {
		sleep(TestContext.run_time);
		mMRTestCtx.terminate = 1;
	}
	vio_gtest_dbg("%s ===== stop working======\n", TAG);

	if (mMRTestCtx.decCtx && stopDecoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.encCtx && stopEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.encCtx && stop_media_Display(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop_media_Display.\n", TAG);
		mMRTestCtx.error = 1;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(VpmCodecTest, vpm_bpu_vpu_h265_enc_dec_display)
{
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 200;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.pym_id = 0;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	TestContext.buf_ctl[HB_VIO_PYM_DATA_V3] = buf_trans_controler_init(pipe_id, HB_VIO_PYM_DATA_V3, 12);
	ASSERT_NE(TestContext.buf_ctl[HB_VIO_PYM_DATA_V3], (buf_trans_controler *)NULL);

	TestContext.need_bpu_process = 1; // do bpu process

	mMRTestCtx.vpm_context = &TestContext; //share image from vpm
	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.pipeline = 0;
	mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.encCtx = &mEncCtx;
	mMRTestCtx.decCtx = &mDecCtx;
	mMRTestCtx.testCodec = TEST_CODEC_ID_H265;
	mMRTestCtx.duration = TestContext.run_time * 1000; //ms
	mMRTestCtx.pym_layer_id = TestContext.pym_show_layer;
	mMRTestCtx.fps = 30;

	mMRTestCtx.use_post_buf = 1; // useing bpu process buf for codec

#if 0

	char bpu_model_file[80];
	int feature_num = -1;
	int total_size = -1;

	if (soc_version == J5_V_1_0) {
		snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
	} else if (soc_version == J5_V_2_0) {
		snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
	} else {
		int32_t ret = -1;
		vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
		ASSERT_EQ(ret, (int32_t)0);
	}
	char request_model[80] = "detection";


	int ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);

	g_bpu_region = bpu_mem_attach(g_bpu_total_size);
#endif

	int ret;

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (startEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start encoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startDecoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start decoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (start_media_Display(&mMRTestCtx)) {
		vio_gtest_dbg("%s Failed to start_media_Display.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(pym_bpu_post_process_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym pym_bpu_process work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, pym_bpu_post_process_worker_thread,
				     (void *)(&TestContext));
		vio_gtest_dbg("pipe(%d)Test pym_bpu_post_process_worker_thread%lu---running.\n", pipe_id,
			      TestContext.work_info.thid);
	}

	vio_gtest_dbg("%s start working terminate %d\n", TAG, mMRTestCtx.terminate);

	while (mMRTestCtx.terminate != 1 && TestContext.loop_cnt == 0) {
		sleep(TestContext.run_time);
		mMRTestCtx.terminate = 1;
	}
	vio_gtest_dbg("%s try stop working \n", TAG);

	if (mMRTestCtx.decCtx && stopDecoder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.encCtx && stopEncoder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.encCtx && stop_media_Display(&mMRTestCtx) < 0) {
		printf("%s Failed to stop_media_Display.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (TestContext.loop_cnt == 0) {
		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym_bpu_post_process_worker_thread %lu---try stop.\n", pipe_id,
			      TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	//bpu_mem_unattach(g_bpu_region);
	buf_trans_controler_deinit(TestContext.buf_ctl[HB_VIO_PYM_DATA_V3]);

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(VpmCodecTest, vpm_bpu_vpu_h265_mux)
{
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 200;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3; //skip the env setting, keep the pym type
	TestContext.buf_ctl[HB_VIO_PYM_DATA_V3] = buf_trans_controler_init(pipe_id, HB_VIO_PYM_DATA_V3, 12);
	ASSERT_NE(TestContext.buf_ctl[HB_VIO_PYM_DATA_V3], (buf_trans_controler *)NULL);

	TestContext.need_bpu_process = 1; // do bpu process

	// For isp check
	vpm_test_context TestContext_Plus;
	memset(&TestContext_Plus, 0x0, sizeof(vpm_test_context));
	TestContext_Plus.need_dump = 0;
	TestContext_Plus.need_gdc_process = -1;
	TestContext_Plus.work_info.pipe_id = pipe_id;
	TestContext_Plus.work_info.running = 1;
	context_info_check(&TestContext_Plus);

	mMRTestCtx.vpm_context = &TestContext; //share image from vpm
	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.pipeline = 0;
	mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.encCtx = &mEncCtx;
	mMRTestCtx.muxCtx = &mMuxCtx;
	mMRTestCtx.testCodec = TEST_CODEC_ID_H265;
	mMRTestCtx.duration = TestContext.run_time * 1000; //ms
	mMRTestCtx.pym_layer_id = TestContext.pym_show_layer;
	mMRTestCtx.fps = 30;

	mMRTestCtx.use_post_buf = 1; // useing bpu process buf for codec
#if 0

	char bpu_model_file[80];
	int feature_num = -1;
	int total_size = -1;

	if (soc_version == J5_V_1_0) {
		snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
	} else if (soc_version == J5_V_2_0) {
		snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
	} else {
		int32_t ret = -1;
		vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
		ASSERT_EQ(ret, (int32_t)0);
	}
	char request_model[80] = "detection";


	int ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);


	g_bpu_region = bpu_mem_attach(g_bpu_total_size);
#endif

	int ret;

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (startEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start encoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startMuxer(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start startMuxer.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	if (mMRTestCtx.error == 1 || mMRTestCtx.terminate == 1) {
		vio_gtest_dbg("%s Failed to start codec Skip vps.\n", TAG);
	} else {
		if (TestContext.loop_cnt != 0) {
			while (TestContext.work_info.work_count < TestContext.loop_cnt) {
				EXPECT_EQ(pym_bpu_post_process_func(&TestContext), (int32_t)0);
				vio_gtest_dbg("pipe(%d)Test pym pym_bpu_process work loop %d.\n", pipe_id,
					      TestContext.work_info.work_count);
			}
			mMRTestCtx.terminate = 1;
			sleep(5);
		} else {
			ret = pthread_create(&TestContext.work_info.thid, NULL, pym_bpu_post_process_worker_thread,
					     (void *)(&TestContext));
			vio_gtest_dbg("pipe(%d)Test pym_bpu_post_process_worker_thread%lu---running.\n", pipe_id,
				      TestContext.work_info.thid);
			if (TestContext_Plus.work_info.data_type == HB_VIO_ISP_YUV_DATA) {
				ret = pthread_create(&TestContext_Plus.work_info.thid, NULL, vapi_isp_data_worker_thread,
						     (void *)(&TestContext_Plus));
				vio_gtest_dbg("pipe(%d)Test pym_bpu_post_process_worker_thread%lu---running.\n",
					      pipe_id, TestContext_Plus.work_info.thid);
			}
		}
	}
	if (mMRTestCtx.terminate != 1 && TestContext.loop_cnt == 0) {
		vio_gtest_dbg("===== %s start working for %d seconds.======\n", TAG, TestContext.run_time);
		sleep(TestContext.run_time);
		mMRTestCtx.terminate = 1;
	}

	if (mMRTestCtx.muxCtx && stopMuxer(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.encCtx && stopEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (TestContext.loop_cnt == 0) {
		TestContext.work_info.running = 0;
		vio_gtest_dbg(
			"pipe(%d)Test pym_bpu_post_process_worker_thread %lu---try stop. Total process %d err %d\n",
			pipe_id, TestContext.work_info.thid, TestContext.work_info.work_count,
			TestContext.error[TestContext.work_info.data_type]);
		if (TestContext_Plus.work_info.data_type == HB_VIO_ISP_YUV_DATA) {
			TestContext_Plus.work_info.running = 0;
			vio_gtest_dbg("pipe(%d)Test vapi_isp_data_worker_thread %lu---try stop. Total process %d err %d\n",
				      pipe_id, TestContext_Plus.work_info.thid, TestContext_Plus.work_info.work_count,
				      TestContext_Plus.error[TestContext_Plus.work_info.data_type]);
			pthread_join(TestContext_Plus.work_info.thid, NULL);
		}
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	//bpu_mem_unattach(g_bpu_region);
	buf_trans_controler_deinit(TestContext.buf_ctl[HB_VIO_PYM_DATA_V3]);

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(VpmCodecTest, mul_vpm_bpu_vpu_h265_mux)
{
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 200;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].pym_id = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		context_info_check(&TestContext[id]);
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3] = buf_trans_controler_init(id, HB_VIO_PYM_DATA_V3, 12);
		ASSERT_NE(TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3], (buf_trans_controler *)NULL);
		if (((bpu_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].need_bpu_process = 1;
			vio_gtest_dbg("bpu_enable_mask = %d pipe %d bpu process enable.\n", bpu_enable_mask, id);
		} else {
			TestContext[id].need_bpu_process = 0;
		}
		memset(&mMRTestCtx_m[id], 0x0, sizeof(MediaRecorderTestContext));

		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].codec_skip = 0; //enable pym buf send to codec process
			vio_gtest_dbg("codec_enable_mask = %d pipe %d codec enable.\n", codec_enable_mask, id);

			mMRTestCtx_m[id].vpm_context = &TestContext[id]; //share image from vpm
			mMRTestCtx_m[id].recorderCtx = &mRecorderCtx_m[id];
			mMRTestCtx_m[id].terminate = 0;
			mMRTestCtx_m[id].error = 0;
			mMRTestCtx_m[id].video_output_prefix = mVideoOutputSpecPrefix;
			mMRTestCtx_m[id].pipeline = id;
			mMRTestCtx_m[id].channel_id = HB_VIO_PYM_DATA_V3;
			mMRTestCtx_m[id].testCamera = mTestCamera;
			mMRTestCtx_m[id].testCameraRotate = mTestCameraRotate;
			mMRTestCtx_m[id].encCtx = &mEncCtx_m[id];
			mMRTestCtx_m[id].muxCtx = &mMuxCtx_m[id];
			mMRTestCtx_m[id].testCodec = TEST_CODEC_ID_H265;
			mMRTestCtx_m[id].duration = TestContext[id].run_time * 1000; //ms
			mMRTestCtx_m[id].pym_layer_id = TestContext[id].pym_show_layer;
			mMRTestCtx_m[id].fps = 30;
			mMRTestCtx_m[id].use_post_buf = 1; //using bpu process buf for codec
		} else {
			TestContext[id].codec_skip = 1;
			vio_gtest_dbg("codec_enable_mask = %d pipe %d codec skip.\n", codec_enable_mask, id);
		}
	}

	int32_t ret = 0;

#if 0	
	int feature_num = -1;
	int total_size = -1;

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	if (TestContext[0].hbm_type == HBM_DETECT) {
		if (soc_version == J5_V_1_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
		} else if (soc_version == J5_V_2_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
		} else {
			ret = -1;
			vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
			ASSERT_EQ(ret, (int32_t)0);
		}
		snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
	} else if (TestContext[0].hbm_type == HBM_MODEL_OPT_3) {
		if (soc_version == J5_V_1_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/model_opt_3.hbm");
		} else if (soc_version == J5_V_2_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/model_opt_3.hbm");
		} else {
			ret = -1;
			vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
			ASSERT_EQ(ret, (int32_t)0);
		}
		snprintf(request_model, MAX_VIO_FILE_NAME, "pilot_legorcnn_multitask_resize_4_b25");
	} else {
		vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext[0].hbm_type);
	}

	ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);

	g_bpu_region = bpu_mem_attach(g_bpu_total_size);

#endif

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_bpu_post_process_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym_bpu_post_process_worker_thread%lu---running.\n", id,
			      TestContext[id].work_info.thid);

		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			if (startEncoder(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to start encoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
				mMRTestCtx_m[id].terminate = 1;
				return;
			} else if (startSender(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to start startSender %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
				mMRTestCtx_m[id].terminate = 1;
				return;
			}
		}

		ASSERT_EQ(hb_cam_start(id), 0);
	}

	vio_gtest_dbg("===== %s start working for %d seconds.======\n", TAG, TestContext[0].run_time);
	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			mMRTestCtx_m[id].terminate = 1;
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			if (stopSender(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to stop decoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
			}

			if (mMRTestCtx_m[id].encCtx && stopEncoder(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to stop encoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
			}
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		TestContext[id].work_info.running = 0;
		vio_gtest_dbg(
			"pipe(%d)Test pym_bpu_post_process_worker_thread %lu---try stop. Total process %d err %d\n", id,
			TestContext[id].work_info.thid, TestContext[id].work_info.work_count,
			TestContext[id].error[TestContext[id].work_info.data_type]);
		pthread_join(TestContext[id].work_info.thid, NULL);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		buf_trans_controler_deinit(TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3]);
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}

	//bpu_mem_unattach(g_bpu_region);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmCodecTest, evm_mul_vpm_vpu_h265_emmc)
{
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};	
	char file_name[100];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 200;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].pym_id = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		context_info_check(&TestContext[id]);
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3] = buf_trans_controler_init(id, HB_VIO_PYM_DATA_V3, 12);
		ASSERT_NE(TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3], (buf_trans_controler *)NULL);

		memset(&mMRTestCtx_m[id], 0x0, sizeof(MediaRecorderTestContext));

		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].codec_skip = 0; //enable pym buf send to codec process
			vio_gtest_dbg("codec_enable_mask = %d pipe %d codec enable.\n", codec_enable_mask, id);

			memset(file_name, 0, sizeof(file_name));
			snprintf(file_name, sizeof(file_name), "/app/testcase/S09_VPS/testsuite/res/debugCapture%d.h265", id);
			vio_gtest_info("encoder output file file_name =%s\n", file_name);
			mMRTestCtx_m[id].vpm_context = &TestContext[id]; //share image from vpm
			mMRTestCtx_m[id].recorderCtx = &mRecorderCtx_m[id];
			mMRTestCtx_m[id].terminate = 0;
			mMRTestCtx_m[id].error = 0;
			mMRTestCtx_m[id].video_output_prefix = mVideoOutputSpecPrefix;
			mMRTestCtx_m[id].pipeline = id;
			mMRTestCtx_m[id].channel_id = HB_VIO_PYM_DATA_V3;
			mMRTestCtx_m[id].testCamera = mTestCamera;
			mMRTestCtx_m[id].testCameraRotate = mTestCameraRotate;
			mMRTestCtx_m[id].encCtx = &mEncCtx_m[id];
			mMRTestCtx_m[id].muxCtx = &mMuxCtx_m[id];
			mMRTestCtx_m[id].testCodec = TEST_CODEC_ID_H265;
			mMRTestCtx_m[id].duration = TestContext[id].run_time * 1000; //ms
			mMRTestCtx_m[id].pym_layer_id = TestContext[id].pym_show_layer;
			mMRTestCtx_m[id].fps = 30;
			mMRTestCtx_m[id].use_post_buf = 1;
			if(TestContext[id].isp_show <= 0)
				mMRTestCtx_m[id].encoderfp = fopen(file_name, "wb");
			else
				mMRTestCtx_m[id].encoderfp = NULL;
			vio_gtest_info("encoder output file fp =%p\n", mMRTestCtx_m[id].encoderfp);

		} else {
			TestContext[id].codec_skip = 1;
			vio_gtest_dbg("codec_enable_mask = %d pipe %d codec skip.\n", codec_enable_mask, id);
		}
	}

	int32_t ret = 0;

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	vio_gtest_dbg("==== Test Stitch Prepare GDC cfg bin. start ====\n");

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0 || (TestContext[id].need_gdc_process < 0))
			continue;
		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;
		if (TestContext[id].gdc_cfg != NULL) {
			gdc_cfg = TestContext[id].gdc_cfg;
		}
		ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
		vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n", TestContext[id].work_info.pipe_id,
			      gdc_cfg);
	}
	vio_gtest_dbg("Test Stitch Prepare GDC cfg bin end\n");

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			if (startEncoder(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_err("%s Failed to start encoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
				mMRTestCtx_m[id].terminate = 1;
				return;
			} else if (startSender(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_err("%s Failed to start startSender %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
				mMRTestCtx_m[id].terminate = 1;
				return;
			}
		}
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_bpu_post_process_worker_thread,
					 (void *)(&TestContext[id]));
		vio_gtest_info("pipe(%d)Test pym_bpu_post_process_worker_thread%lu---running.\n", id,
				  TestContext[id].work_info.thid);
	}

	vio_gtest_dbg("===== %s start working for %d seconds.======\n", TAG, TestContext[0].run_time);
	sleep(TestContext[0].run_time);



	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			mMRTestCtx_m[id].terminate = 1;
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		TestContext[id].work_info.running = 0;
		vio_gtest_dbg(
			"pipe(%d)Test pym_bpu_post_process_worker_thread %lu---try stop. Total process %d err %d\n", id,
			TestContext[id].work_info.thid, TestContext[id].work_info.work_count,
			TestContext[id].error[TestContext[id].work_info.data_type]);
		pthread_join(TestContext[id].work_info.thid, NULL);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}



	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			if (stopSender(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to stop decoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
			}

			if (mMRTestCtx_m[id].encCtx && stopEncoder(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to stop encoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
			}
		}
	}


	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		buf_trans_controler_deinit(TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3]);
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}




	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmCodecTest, evm_mul_vpm_bpu_vpu_h265_mux)
{
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 200;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].pym_id = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		context_info_check(&TestContext[id]);
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3] = buf_trans_controler_init(id, HB_VIO_PYM_DATA_V3, 12);
		ASSERT_NE(TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3], (buf_trans_controler *)NULL);
		if (((bpu_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].need_bpu_process = 1;
			vio_gtest_dbg("bpu_enable_mask = %d pipe %d bpu process enable.\n", bpu_enable_mask, id);
		} else {
			TestContext[id].need_bpu_process = 0;
		}
		memset(&mMRTestCtx_m[id], 0x0, sizeof(MediaRecorderTestContext));

		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].codec_skip = 0; //enable pym buf send to codec process
			vio_gtest_dbg("codec_enable_mask = %d pipe %d codec enable.\n", codec_enable_mask, id);

			mMRTestCtx_m[id].vpm_context = &TestContext[id]; //share image from vpm
			mMRTestCtx_m[id].recorderCtx = &mRecorderCtx_m[id];
			mMRTestCtx_m[id].terminate = 0;
			mMRTestCtx_m[id].error = 0;
			mMRTestCtx_m[id].video_output_prefix = mVideoOutputSpecPrefix;
			mMRTestCtx_m[id].pipeline = id;
			mMRTestCtx_m[id].channel_id = HB_VIO_PYM_DATA_V3;
			mMRTestCtx_m[id].testCamera = mTestCamera;
			mMRTestCtx_m[id].testCameraRotate = mTestCameraRotate;
			mMRTestCtx_m[id].encCtx = &mEncCtx_m[id];
			mMRTestCtx_m[id].muxCtx = &mMuxCtx_m[id];
			mMRTestCtx_m[id].testCodec = TEST_CODEC_ID_H265;
			mMRTestCtx_m[id].duration = TestContext[id].run_time * 1000; //ms
			mMRTestCtx_m[id].pym_layer_id = 0;
			mMRTestCtx_m[id].fps = 30;
			mMRTestCtx_m[id].use_post_buf = 1; //using bpu process buf for codec
		} else {
			TestContext[id].codec_skip = 1;
			vio_gtest_dbg("codec_enable_mask = %d pipe %d codec skip.\n", codec_enable_mask, id);
		}
	}

	int32_t ret = 0;
#if 0	
	int feature_num = -1;
	int total_size = -1;

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	if (TestContext[0].hbm_type == HBM_DETECT) {
		if (soc_version == J5_V_1_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
		} else if (soc_version == J5_V_2_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
		} else {
			ret = -1;
			vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
			ASSERT_EQ(ret, (int32_t)0);
		}
		snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
	} else if (TestContext[0].hbm_type == HBM_MODEL_OPT_3) {
		if (soc_version == J5_V_1_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/model_opt_3.hbm");
		} else if (soc_version == J5_V_2_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/model_opt_3.hbm");
		} else {
			ret = -1;
			vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
			ASSERT_EQ(ret, (int32_t)0);
		}
		snprintf(request_model, MAX_VIO_FILE_NAME, "pilot_legorcnn_multitask_resize_4_b25");
	} else {
		vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext[0].hbm_type);
	}

	ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);

	g_bpu_region = bpu_mem_attach(g_bpu_total_size);
#endif
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_bpu_post_process_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym_bpu_post_process_worker_thread%lu---running.\n", id,
			      TestContext[id].work_info.thid);

		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			if (startEncoder(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to start encoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
				mMRTestCtx_m[id].terminate = 1;
				return;
			} else if (startSender(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to start startSender %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
				mMRTestCtx_m[id].terminate = 1;
				return;
			}
		}

		ASSERT_EQ(hb_cam_start(id), 0);
	}

	vio_gtest_dbg("===== %s start working for %d seconds.======\n", TAG, TestContext[0].run_time);
	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			mMRTestCtx_m[id].terminate = 1;
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((codec_enable_mask >> id) & 0x0001) == 1) {
			if (stopSender(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to stop decoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
			}

			if (mMRTestCtx_m[id].encCtx && stopEncoder(&mMRTestCtx_m[id]) < 0) {
				vio_gtest_dbg("%s Failed to stop encoder %d\n", TAG, id);
				mMRTestCtx_m[id].error = 1;
			}
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		TestContext[id].work_info.running = 0;
		vio_gtest_dbg(
			"pipe(%d)Test pym_bpu_post_process_worker_thread %lu---try stop. Total process %d err %d\n", id,
			TestContext[id].work_info.thid, TestContext[id].work_info.work_count,
			TestContext[id].error[TestContext[id].work_info.data_type]);
		pthread_join(TestContext[id].work_info.thid, NULL);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		buf_trans_controler_deinit(TestContext[id].buf_ctl[HB_VIO_PYM_DATA_V3]);
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}

	//bpu_mem_unattach(g_bpu_region);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmCodecTest, evm_emmc_vpu_h265_dec_display)
{
	memset(&mMRTestCtx, 0x00, sizeof(mMRTestCtx));
	mMRTestCtx.terminate = 0;
	mMRTestCtx.duration = 10; //10s
	mMRTestCtx.error = 0;
	mMRTestCtx.decCtx = &mDecCtx;
	mMRTestCtx.testCodec = TEST_CODEC_ID_H265;

	mMRTestCtx.dispCfgFileName = iar_cfg_file;
	mMRTestCtx.eMMCdecFileName = video_file;
	mMRTestCtx.fps = 30;

	if (startEMMCDecoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start decoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startDisplay(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start display.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	while (mMRTestCtx.terminate != 1) {
		sleep(mMRTestCtx.duration);
		mMRTestCtx.terminate = 1;
	}

	if (stopDisplay(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop display.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.decCtx && stopEMMCDecoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(VpmCodecTest, vpm_vpu_h265_sender)
{
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 30;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.need_bpu_process = 0;

	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.pipeline = 0;
	mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.encCtx = &mEncCtx;
	mMRTestCtx.muxCtx = &mMuxCtx;
	mMRTestCtx.testCodec = TEST_CODEC_ID_H265;
	mMRTestCtx.duration = TestContext.run_time * 1000; //ms
	mMRTestCtx.pym_layer_id = TestContext.pym_show_layer;
	mMRTestCtx.fps = 30;
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (startEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start encoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startSender(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start startSender.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	if (mMRTestCtx.terminate != 1) {
		vio_gtest_dbg("===== %s start working for %d seconds.======\n", TAG, TestContext.run_time);
		sleep(TestContext.run_time);
		mMRTestCtx.terminate = 1;
	}

	if (stopSender(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.encCtx && stopEncoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(VpmCodecTest, vpm_vpu_h265_sender_multi)
{
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
		TestContext[id].need_bpu_process = 0;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		mMRTestCtx_m[id].recorderCtx = &mRecorderCtx_m[0];
		mMRTestCtx_m[id].terminate = 0;
		mMRTestCtx_m[id].error = 0;
		mMRTestCtx_m[id].video_output_prefix = mVideoOutputSpecPrefix;
		mMRTestCtx_m[id].pipeline = id;
		mMRTestCtx_m[id].channel_id = HB_VIO_PYM_DATA_V3;
		mMRTestCtx_m[id].testCamera = mTestCamera;
		mMRTestCtx_m[id].testCameraRotate = mTestCameraRotate;
		mMRTestCtx_m[id].encCtx = &mEncCtx_m[id];
		mMRTestCtx_m[id].testCodec = TEST_CODEC_ID_H265;
		mMRTestCtx_m[id].duration = TestContext[0].run_time * 1000; //ms
		mMRTestCtx_m[id].pym_layer_id = TestContext[0].pym_show_layer;
		mMRTestCtx_m[id].fps = 30;
	}
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (startEncoder(&mMRTestCtx_m[id]) < 0) {
			vio_gtest_dbg("%s Failed to start encoder %u.\n", TAG, id);
			mMRTestCtx_m[id].error = 1;
			mMRTestCtx_m[id].terminate = 1;
		} else if (startSender(&mMRTestCtx_m[id]) < 0) {
			vio_gtest_dbg("%s Failed to start startSender %u.\n", TAG, id);
			mMRTestCtx_m[id].error = 1;
			mMRTestCtx_m[id].terminate = 1;
		}
	}

	int err_state = 0;
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (mMRTestCtx_m[id].terminate == 1 || mMRTestCtx_m[id].error == 1) {
			err_state++;
			vio_gtest_dbg("%s start codec %d failed======\n", TAG, id);
		}
	}

	if (err_state == 0) {
		vio_gtest_dbg("%s start working for %d seconds.======\n", TAG, TestContext[0].run_time);
		sleep(TestContext[0].run_time);

		for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
			if (((pipe_mask >> id) & 0x0001) == 0)
				continue;
			mMRTestCtx_m[id].terminate = 1;
		}
		vio_gtest_dbg("%s stop working after %d seconds======\n", TAG, TestContext[0].run_time);
	} else {
		vio_gtest_dbg("%s init failed skip working ======\n", TAG);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (stopSender(&mMRTestCtx_m[id]) < 0) {
			vio_gtest_dbg("%s Failed to stopSender id %u.\n", TAG, id);
			mMRTestCtx_m[id].error = 1;
		}

		if (mMRTestCtx_m[id].encCtx && stopEncoder(&mMRTestCtx_m[id]) < 0) {
			vio_gtest_dbg("%s Failed to stop encoder id %u.\n", TAG, id);
			mMRTestCtx_m[id].error = 1;
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(mMRTestCtx_m[id].error, 0);
	}
}

TEST_F(VpmCodecTest, vpm_venc_mx_multi)
{
	int ret = 0;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	printf("============ vpm_venc_mx_multi mask %d\n", pipe_mask);
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		printf("============ Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 200;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
		mMRTestCtx_m[id].recorderCtx = &mRecorderCtx_m[id];
		mMRTestCtx_m[id].terminate = 0;
		mMRTestCtx_m[id].error = 0;
		mMRTestCtx_m[id].video_output_prefix = mVideoOutputSpecPrefix;
		mMRTestCtx_m[id].pipeline = id;
		mMRTestCtx_m[id].channel_id = HB_VIO_PYM_DATA_V3;
		mMRTestCtx_m[id].testCamera = mTestCamera;
		mMRTestCtx_m[id].testCameraRotate = mTestCameraRotate;
		mMRTestCtx_m[id].testCodec = TEST_CODEC_ID_H265;
		mMRTestCtx_m[id].duration = TestContext[id].run_time * 1000; //ms
		mMRTestCtx_m[id].pym_layer_id = TestContext[id].pym_show_layer;
		mMRTestCtx_m[id].fps = 30;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);
	}
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		printf("============ Test prepare pipe TestContext(%d).\n", id);
		ret = startRecorder(&mMRTestCtx_m[id]);
		if (ret < 0) {
			printf("%s Failed to start recorder.\n", TAG);
			mMRTestCtx_m[id].terminate = 1;
			mMRTestCtx_m[id].error = 1;
		}
	}
	while (mMRTestCtx_m[0].terminate != 1) {
		sleep(TestContext[0].run_time);
		mMRTestCtx_m[0].terminate = 1;
	}
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("============ Test prepare pipe TestContext(%d).\n", id);
		ret = stopRecorder(&mMRTestCtx_m[id]);
		if (ret < 0) {
			printf("%s Failed to stop recorder.\n", TAG);
			mMRTestCtx_m[id].error = 1;
		}
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
		ASSERT_EQ(mMRTestCtx_m[id].error, 0);
	}
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmCodecTest, vpm_venc_mx)
{
	int ret = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 200;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.pym_id = 0;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.pipeline = 0;
	mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.testCodec = TEST_CODEC_ID_H265;
	mMRTestCtx.duration = TestContext.run_time * 1000; //ms
	mMRTestCtx.pym_layer_id = TestContext.pym_show_layer;
	mMRTestCtx.fps = 30;
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	ret = startRecorder(&mMRTestCtx);
	if (ret < 0) {
		printf("%s Failed to start recorder.\n", TAG);
		mMRTestCtx.terminate = 1;
		mMRTestCtx.error = 1;
	}

	while (mMRTestCtx.terminate != 1) {
		sleep(TestContext.run_time);
		mMRTestCtx.terminate = 1;
	}

	ret = stopRecorder(&mMRTestCtx);
	if (ret < 0) {
		printf("%s Failed to stop recorder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(VpmCodecTest, vpm_vpu_file_decodec_pym_bpu)
{
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.pym_id = 0;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	TestContext.need_bpu_process = 1; //vpm internel bpu test

	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.pipeline = 0;
	mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.decCtx = &mDecCtx;
	mMRTestCtx.testCodec = TEST_CODEC_ID_H265;
	mMRTestCtx.duration = TestContext.run_time * 1000; //ms
	mMRTestCtx.pym_layer_id = TestContext.pym_show_layer;
	mMRTestCtx.fps = 30;

	mMRTestCtx.vpm_context = &TestContext;

	int ret = 0;
#if 0	

	char bpu_model_file[80];
	int feature_num = -1;
	int total_size = -1;

	if (soc_version == J5_V_1_0) {
		snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
	} else if (soc_version == J5_V_2_0) {
		snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
	} else {
		ret = -1;
		vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
		ASSERT_EQ(ret, (int32_t)0);
	}

	char request_model[80] = "detection";

	ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);

	g_bpu_region = bpu_mem_attach(g_bpu_total_size);
#endif
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (startFileDecoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to startVIOFeedback.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startVIOFeedback(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to start decoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	vio_gtest_dbg("%s start working terminate %d \n", TAG, mMRTestCtx.terminate);

	while (mMRTestCtx.terminate != 1) {
		sleep(TestContext.run_time);
		mMRTestCtx.terminate = 1;
	}
	vio_gtest_dbg("%s stop working\n", TAG);

	if (mMRTestCtx.decCtx && stopVIOFeedback(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.decCtx && stopFileDecoder(&mMRTestCtx) < 0) {
		vio_gtest_dbg("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	//bpu_mem_unattach(g_bpu_region);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(VpmCodecTest, vpm_bpu_jenc_emmc)
{
	vio_gtest_dbg("------- Test case VpmBpuTest vpm_bpu_jenc_emmc -----\n");
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.loop_cnt = 5;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	TestContext.buf_ctl[HB_VIO_PYM_DATA_V3] = buf_trans_controler_init(pipe_id, HB_VIO_PYM_DATA_V3, 12);
	ASSERT_NE(TestContext.buf_ctl[HB_VIO_PYM_DATA_V3], (buf_trans_controler *)NULL);

	// codec test init
	mMRTestCtx.vpm_context = &TestContext; //share image from vpm
	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.cap_pipeline = 0;
	mMRTestCtx.cap_channel_id = HB_VIO_PYM_DATA_V3;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.testCodec = TEST_CODEC_ID_MJPEG;
	mMRTestCtx.capEncCtx = &mCapEncCtx;
	mMRTestCtx.capDecCtx = &mCapDecCtx;
	mMRTestCtx.duration = TestContext.run_time; //seconds
	mMRTestCtx.use_post_buf = 1; //use the pym -> bpu process buf for codec
#if 0
	char bpu_model_file[80];
	int feature_num = -1;
	int total_size = -1;

	if (soc_version == J5_V_1_0) {
		snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
	} else if (soc_version == J5_V_2_0) {
		snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
	} else {
		ret = -1;
		vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
		ASSERT_EQ(ret, (int32_t)0);
	}
	char request_model[80] = "detection";

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(start_iar_display(&TestContext), (int32_t)0);
	}
#endif

	ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);

	g_bpu_region = bpu_mem_attach(g_bpu_total_size);
#endif
	if (startCaptureEncoder(&mMRTestCtx) < 0) {
		printf("%s Failed to start encoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startSaveCapture(&mMRTestCtx) < 0) {
		printf("%s Failed to start save capture.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(pym_bpu_post_process_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym pym_bpu_process work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
		vio_gtest_dbg("pipe(%d)Notice::pym_bpu_process only work in loop %d.\n", pipe_id,
			      TestContext.work_info.work_count);
	}

	if (stopSaveCapture(&mMRTestCtx) < 0) {
		printf("%s Failed to stop save capture.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.capEncCtx && stopCaptureEncoder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	//bpu_mem_unattach(g_bpu_region);

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(stop_iar_display(&TestContext), (int32_t)0);
	}
#endif
	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(mMRTestCtx.error, 0);
}
