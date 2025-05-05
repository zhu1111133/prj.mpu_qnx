#ifndef CAMERA_DEVICE
#define CAMERA_DEVICE

#include <iostream>
#include <unistd.h>
#include <string>
#include "hb_vio_interface.h"
#include <chrono>
#include <mutex>
#include <atomic>
#define DEBUG_DUMP_IMAGE 0

enum class ReturnVal : int32_t
{
    OK = 0,
    FAILED,
    TIMEOUT,
    NO_DEVICE,
    NO_MEMORY,
    COMMUNICATION_ERROR,
    INVALID_PARAM_VALUE,
    INVALID_ADDRESS,
    UNSUPPORTED,
    ALREADY_EXISTS,
    UNKNOWN_DEVICE,
    DEVICE_MISMATCH,
    INVALID_STATE,
    PROVISIONED_DEVICE,
    // May add more error codes here
};

union FrameBufferDescriptor {
	hb_vio_buffer_t vio_buf;
	pym_buffer_v3_t pym_v3_buf;
	embed_data_info_t embed_info;
};

class CameraDevice
{

public:
    CameraDevice(uint32_t pipeId);
    ReturnVal dequeueBuffer(FrameBufferDescriptor** bufDesc);
    ReturnVal enqueueBuffer();
    ReturnVal dumpBuffer(std::string& fileName);
    uint64_t getFrameCount();

private:
    unsigned long timespecToUs(struct timespec& ts);

    uint32_t mPipeId = 0;
    FrameBufferDescriptor mCamBuf;
    uint32_t mFormat = (uint32_t)HB_VIO_PYM_DATA_V3;;
    bool mLinkLost = false;

    uint32_t m_numDumpedFrames = 0;

    struct timespec lastTime, curTime;

    std::atomic<uint64_t> mFrameCount = 0;

    struct timespec lastTimeFps, curTimeFps;
    std::mutex mMutex;
};

#endif