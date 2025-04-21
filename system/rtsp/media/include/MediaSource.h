#pragma once
#include <queue>
#include <stdint.h>

#include "UsageEnvironment.h"
#include <mutex>

#define FRAME_MAX_SIZE (4096 * 1000)
#define DEFAULT_FRAME_NUM 4

class AVFrame
{
public:
    AVFrame()
        : mBuffer(new uint8_t[FRAME_MAX_SIZE])
        , mFrameSize(0)
    {
    }

    ~AVFrame()
    {
        delete mBuffer;
    }

    uint8_t* mBuffer;
    uint8_t* mFrame;
    int      mFrameSize;
};

class MediaSource
{
public:
    virtual ~MediaSource();

    AVFrame* getFrame();
    void     putFrame(AVFrame* frame);
    int      getFps() const
    {
        return mFps;
    }
protected:
    MediaSource(UsageEnvironment* env);
    virtual void readFrame() = 0;
    void         setFps(int fps)
    {
        mFps = fps;
    }

private:
    static void taskCallback(void*);

protected:
    UsageEnvironment*    mEnv;
    AVFrame              mAVFrames[DEFAULT_FRAME_NUM];
    std::queue<AVFrame*> mAVFrameInputQueue;
    std::queue<AVFrame*> mAVFrameOutputQueue;
    std::mutex           mMutex;
    ThreadPool::Task     mTask;
    int                  mFps;
};
