#include "MediaSource.h"
#include <stdio.h>
#include "logger.h"

MediaSource::MediaSource(UsageEnvironment* env)
    : mEnv(env)
{
    for (int i = 0; i < DEFAULT_FRAME_NUM; ++i){
        mAVFrameInputQueue.push(&mAVFrames[i]);
    }
    mTask.setTaskCallback(taskCallback, this);
}

MediaSource::~MediaSource()
{
}

AVFrame* MediaSource::getFrame()
{
    std::lock_guard<std::mutex> lock(mMutex);
    if (mAVFrameOutputQueue.empty())
    {
        LOG_ERROR("getFrame no frame");
        return nullptr;
    }
    AVFrame* frame = mAVFrameOutputQueue.front();
    mAVFrameOutputQueue.pop();
    return frame;
}

void MediaSource::putFrame(AVFrame* frame)
{
    std::lock_guard<std::mutex> lock(mMutex);
    mAVFrameInputQueue.push(frame);
    mEnv->threadPool()->addTask(mTask);
}

void MediaSource::taskCallback(void* arg)
{
    MediaSource* source = (MediaSource*)arg;
    source->readFrame();
}
