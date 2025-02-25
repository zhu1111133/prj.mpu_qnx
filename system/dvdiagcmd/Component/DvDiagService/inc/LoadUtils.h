#ifndef LOAD_UTILS
#define LOAD_UTILS

#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"
#include <iostream>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#ifdef QNX_SYS
#include <sys/neutrino.h>
#endif
//#include "matrixMul.cuh"

using namespace com::bosch::wave3::dvdiag;

struct CpuInfo {
    uint32_t cpuNo;
    uint32_t cpuLoad;
};

class LoadUtilsImpl;

class LoadUtils
{
private:

    std::shared_ptr<LoadUtilsImpl> mLoadUtilsImplPtr{nullptr};

public:
    LoadUtils();
    ~LoadUtils() = default;
    RESULT SetCpuLoad(const LoadVector load);
    RESULT SetGpuLoad(const LOAD_LEVEL level);
    RESULT SetBpuLoad(const uint8_t level);
    RESULT StopGpu();
    RESULT StopCpu();
    RESULT StopBpu();
};


#endif // LOAD_UTILS