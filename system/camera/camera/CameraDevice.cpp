#include "CameraDevice.hpp"
#include "logger.hpp"
#include "hb_mem_mgr.h"
#include "hb_camera_interface.h"
#include "file_utils.hpp"

CameraDevice::CameraDevice(uint32_t pipeId) :
    mPipeId(pipeId)
{
    memset(&curTimeFps, 0, sizeof(curTimeFps));
    memset(&lastTimeFps, 0, sizeof(lastTimeFps));
}
void dump_pym_buf(uint32_t pipe_id, pym_buffer_v3_t *pym_buf, int count)
{
	char file_name[128];
	int size;
	int32_t loop_count = count;

	if (pym_buf == NULL) {
		loge("dump_pym_buf buf null.\n");
		return;
	}

	for (int32_t i = 0; i < 6; i++) {
		snprintf(file_name, sizeof(file_name), "%dx%d_pipe%u_pym_ds%d_roi_%d.yuv",
			 pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height, pipe_id, i, loop_count);
		size = pym_buf->ds_out[i].height * pym_buf->ds_out[i].stride_size;
		if (pym_buf->ds_out[i].addr[0] != NULL) {
			if (pym_buf->ds_out[i].addr[1] != NULL) {
				dumpToFile2plane(file_name, pym_buf->ds_out[i].addr[0], pym_buf->ds_out[i].addr[1],
						 size, size / 2);
			} else {
				dumpToFile(file_name, pym_buf->ds_out[i].addr[0], size);
			}
			logd("ds%d w%dxh%d %s\n", i, pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height,
				      file_name);
		}
	}
}

ReturnVal CameraDevice::dequeueBuffer(FrameBufferDescriptor** bufDesc)
{
    int32_t ret = 0;
    if(!mLinkLost) {
        {
            std::lock_guard<std::mutex> lock(mMutex);
            ret = hb_vio_get_data(mPipeId, (VIO_DATA_TYPE_E)mFormat, &mCamBuf);
            if(ret < 0)
            {
                loge("Pipe %d dequeueBuffer failed, error %d", mPipeId, ret);
                mLinkLost = true;
                return ReturnVal::FAILED;
            }
        }


#if DEBUG_DUMP_IMAGE
    static uint32_t count = 0;
    count = count % 20;
    dump_pym_buf(mPipeId, &mCamBuf.pym_v3_buf, count);

    count++;
#endif
        

#if 0
        {
            clock_gettime(CLOCK_MONOTONIC, &curTime);
            unsigned long duration = labs(timespecToUs(curTime) - timespecToUs(lastTime));

            if (duration >= 34000 || duration <= 32000) {
                loge("Pipe %d dequeueBuffer duration abnormal : %ldus", mPipeId, duration);
            }
            lastTime = curTime;
        }
#endif

        mFrameCount++;

        *bufDesc = &mCamBuf;
        return ReturnVal::OK;
    } else {
        struct cam_statinfo s = {0};
        ret = hb_cam_get_status(mPipeId, &s);
        // logi("Pipe %d inited: %d, started: %d, diag_enable: %d, recv_enable:%d, link_status: %d, recoving: %d", mPipeId,
            // s.inited, s.started, s.diag_enable, s.recov_enable, s.link_status, s.recoving);
        if(ret == 0 && s.link_status != 0U) {
            loge("Pipe %d is recovering", mPipeId);
            mLinkLost = false;
        }
        return ReturnVal::FAILED;
    }
}

ReturnVal CameraDevice::enqueueBuffer()
{
    std::lock_guard<std::mutex> lock(mMutex);
    int32_t ret = hb_vio_free_pymbuf(mPipeId, (VIO_DATA_TYPE_E)mFormat, &mCamBuf);
    if(ret < 0)
    {
        loge("Pipe %d enqueueBuffer failed, error %d", mPipeId, ret);
        return ReturnVal::FAILED;
    }
    return ReturnVal::OK;
}

ReturnVal CameraDevice::dumpBuffer(std::string& fileName)
{
    std::lock_guard<std::mutex> lock(mMutex);
    m_numDumpedFrames++;
    fileName = std::string("/tmp/cam_") + std::to_string(mPipeId) + "_size_"
                        + std::to_string(mCamBuf.pym_v3_buf.ds_out[0].width) + "X" + std::to_string(mCamBuf.pym_v3_buf.ds_out[0].height)
                        + "_out_" + std::to_string((uint32_t)m_numDumpedFrames) + ".yuv";

    uint8_t** nv12_file_buf = (uint8_t**)mCamBuf.pym_v3_buf.ds_out[0].addr;
    uint64_t nv12_file_size[2] = {
        ((uint64_t)mCamBuf.pym_v3_buf.ds_out[0].width * (uint64_t)mCamBuf.pym_v3_buf.ds_out[0].height),
        ((uint64_t)mCamBuf.pym_v3_buf.ds_out[0].width * (uint64_t)mCamBuf.pym_v3_buf.ds_out[0].height / 2),
    };

    int32_t ret = disp_save_file(fileName.c_str(), nv12_file_buf, nv12_file_size, 2);
    if (ret) {
        return ReturnVal::FAILED;
    }
    return ReturnVal::OK;
}

unsigned long CameraDevice::timespecToUs(struct timespec& ts)
{
    return ((unsigned long)ts.tv_sec*1000000)+((unsigned long)ts.tv_nsec/1000);
}

uint64_t CameraDevice::getFrameCount(){
    return mFrameCount;
}