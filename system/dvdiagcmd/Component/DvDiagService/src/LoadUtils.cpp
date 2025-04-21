#include "LoadUtils.h"
#include <ara/log/logger.h>
#include <iostream>
#include <cerrno>
#include <chrono>
#include <atomic>
#include <thread>
#ifndef QNX_SYS
#include <sched.h>
#endif

constexpr uint8_t CORE_NUM = 6;
#ifndef HR_NEW_DEPLOYMENT
constexpr char* BPU_PATH = "/app/utils/bpu_group_ratio";
constexpr char* BPU_LIB = "/app/utils/bpu_group_ratio/lib";
constexpr char* GPU_PATH = "/app/utils/gpu_test";
#else
constexpr char* BPU_PATH = "/app/utils/bpu_load_tool";
constexpr char* BPU_LIB = "/app/utils/bpu_load_tool/lib";
constexpr char* GPU_PATH = "/app/utils/gpu_load_tool";
#endif
class LoadUtilsImpl
{

public:
    LoadUtilsImpl();
    ~LoadUtilsImpl() = default;

    /*methods*/
    bool CpuLoad(const std::vector<uint32_t> load);
    bool GpuLoad(const uint32_t level);
    bool BpuLoad(const uint8_t level);
    bool StopCpu();
    bool StopGpu();
    bool StopBpu();
    static void *CpuLoadThread(void *arg);
    static void *GpuLoadThread(void *arg);
    static void *BpuLoadThread(void *arg);
    static void *CpuLoadTimerThread(void *arg);

    pthread_t gputhreadId = 0;
    pthread_t threadIds[6] = {0};
    pthread_t mTimerThreadId = 0;
    static std::atomic<uint32_t>  mTimeSyncNum;
    static std::atomic<bool>  mTimeStop;
    static bool cpuFlag;
    uint32_t NumIds = 0;

protected:
    ara::log::Logger &myLogger;
};

bool LoadUtilsImpl::cpuFlag = true;
std::atomic<uint32_t> LoadUtilsImpl::mTimeSyncNum{0};
std::atomic<bool> LoadUtilsImpl::mTimeStop{false};

LoadUtilsImpl::LoadUtilsImpl()
    :myLogger { ara::log::CreateLogger("DVDIAG", "LoadUtilsImpl",
                                       ara::log::LogLevel::kVerbose) }
{

}

bool LoadUtilsImpl::CpuLoad(const std::vector<uint32_t> load)
{
    int rs = 0;
    int policy;
    std::vector<CpuInfo> cpuInfo;
    struct sched_param sp;
    pthread_attr_t attr;
    //pthread_t threadIds[10] = {0};

    for(int i = 0; i < load.size(); i++)
    {
        if(load[i] > 0 && load[i] <= 5)
        {
            cpuInfo.push_back({i, load[i]});
        }
    }

    NumIds = cpuInfo.size();

    if(cpuInfo.empty() || NumIds > CORE_NUM)
    {
        myLogger.LogError() << "invalid cpu loading";
        return false;
    }
    else
    {
        cpuFlag = true;
        myLogger.LogInfo() << "NumIds:" << NumIds;
    }

    myLogger.LogError() << "pthread CpuLoad method begin";

    rs = pthread_attr_init(&attr);
    assert(rs == 0);

    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    policy = SCHED_RR;
    pthread_attr_setschedpolicy(&attr, policy);

    const int priority = 9;
    sp.sched_priority = priority;
    if(pthread_attr_setschedparam(&attr, &sp) != 0) {
        myLogger.LogError() << "pthread setschedparam failed";
        return false;
    }

    rs = pthread_create(&mTimerThreadId, &attr, CpuLoadTimerThread, NULL);
    if(rs != 0) {
        myLogger.LogError() << "pthread create CpuLoadTimerThread id failed";
        return false;
    }

    for (int i = 0; i < cpuInfo.size(); i++) {
        //cpuNos[i] = i;
        rs = pthread_create(&threadIds[i], &attr, CpuLoadThread, &cpuInfo[i]);
        if(rs != 0) {
            myLogger.LogError() << "pthread create id failed:" << threadIds[i];
            return false;
        }
#ifndef QNX_SYS
        cpu_set_t cpubind;
        auto cpuNo = cpuInfo[i].cpuNo;
        auto threadId = threadIds[i];
        CPU_ZERO(&cpubind);
        CPU_SET(cpuNo, &cpubind);
        pthread_setaffinity_np(threadId, sizeof(cpu_set_t), &cpubind);
        myLogger.LogInfo() << "pthread id :" << threadIds[cpuNo];
#endif
    }

    return true;
}

void *LoadUtilsImpl::CpuLoadTimerThread(void *arg)
{
    while(1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        mTimeSyncNum++;
        mTimeSyncNum = mTimeSyncNum%10;
    }
    std::cout << "CpuLoadTimerThread exit"  <<std::endl;
    return nullptr;
}


/*e
i =
100000 80%
90000  70%
80000  60%
10000  20%
*/
void *LoadUtilsImpl::CpuLoadThread(void *arg)
{
    uint32_t runmask = 0x01;
    uint32_t percent = 0;
    uint32_t times = 0;
    uint32_t idle_level = 0;
    uint32_t run_level = 0;
    CpuInfo *cpuInfo;
    if (arg != NULL) {
        cpuInfo = (CpuInfo*)arg;
        runmask = (runmask << (*cpuInfo).cpuNo);
        percent = (*cpuInfo).cpuLoad;
    }
    switch(percent)
    {
    case 1:
        times = 80000;
        idle_level = 6;
        run_level = 6;
        mTimeStop = false;
        break;
    case 2:
        times = 90000;
        idle_level = 4;
        run_level = 7;
        mTimeStop = false;
        break;
    case 3:
        times = 100000;
        idle_level = 2;
        run_level = 8;
        mTimeStop = false;
        break;
    case 4:
        times = 10000000;
        idle_level = 0;
        run_level = 10;
        mTimeStop = true;
        break;
    default:
        break;
    }

    std::cout << "runmask is:" << runmask << " idle_level is:" << idle_level <<std::endl;
#ifdef QNX_SYS
    if(ThreadCtl( _NTO_TCTL_RUNMASK, (void *)runmask) == -1) {
        perror ("ThreadCtl()");
        return NULL;
    }
#endif

    uint32_t cnt = 0;
    uint32_t SyncNum = 0;
    while(1)
    {
        if(SyncNum != mTimeSyncNum.load())
        {
            //cnt++;
            //std::cout << "run load cnt: " << cnt << std::endl;
            if(cnt < run_level)
            {
                cnt++;
                cnt = cnt%10;
                continue;
            }
            else
            {
                cnt = 0;
                std::this_thread::sleep_for(std::chrono::milliseconds(idle_level));
            }
        }
        SyncNum = mTimeSyncNum.load();
        if(!cpuFlag)
        {
            pthread_exit((void*)"cpuload");
        }
    }

    return nullptr;
}

bool LoadUtilsImpl::GpuLoad(const uint32_t level)
{
    int rs = 0;
    int policy;
    struct sched_param sp;
    pthread_attr_t attr;
    pthread_t threadIds = 0;

    myLogger.LogError() << "pthread GpuLoad method begin";

    if(access(GPU_PATH, R_OK) != 0)
    {
        myLogger.LogError() << "Not found GPU directory, error:" << std::strerror(errno);
        return false;
    }

    rs = pthread_attr_init(&attr);
    assert(rs == 0);

    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    policy = SCHED_RR;
    pthread_attr_setschedpolicy(&attr, policy);

    const int priority = 9;
    sp.sched_priority = priority;
    if(pthread_attr_setschedparam(&attr, &sp) != 0) {
        myLogger.LogError() << "pthread setschedparam failed";
        return false;
    }

    rs = pthread_create(&threadIds, &attr, GpuLoadThread, NULL);
    if(rs != 0) {
        myLogger.LogError() << "pthread create id failed:" << threadIds;
        return false;
    }

    gputhreadId = threadIds;
    return true;
}
#ifndef HR_NEW_DEPLOYMENT
void *LoadUtilsImpl::GpuLoadThread(void *arg)
{
    std::cout << "enter GpuLoadThread" << std::endl;

    //enter gpu_test path
    if (chdir(GPU_PATH) != 0)
    {
        std::cout << "Failed to enter Gpu directory, error:" << std::strerror(errno) << std::endl;
    }

    //std::string cmd = "bash run.sh \n";
    std::string cmd_head = GPU_PATH;
    std::string log_path = "/data/dv_gpu_log.txt";
    std::string cmd_para = "--run-forever --data-path /app/utils/gpu_test/glmark2/glmakr2/share --winsys-options drm-device=/dev/dri/card0 --off-screen";
    std::string cmd = "";

    cmd_head += "/glmark2/run_glmark2.sh ";

    cmd = cmd_head + cmd_para + " >> " + log_path;

    auto result = std::system(cmd.c_str());
    if(result != 0)
    {
        std::cout << "Gpu test running filed:" << std::strerror(errno) << std::endl;
    }
    return nullptr;
}
#else
void *LoadUtilsImpl::GpuLoadThread(void *arg)
{
    std::cout << "enter GpuLoadThread" << std::endl;

    //enter gpu_test path
    if (chdir(GPU_PATH) != 0)
    {
        std::cout << "Failed to enter Gpu directory, error:" << std::strerror(errno) << std::endl;
    }

    std::string log_path = "/data/dv_gpu_log.txt";
    std::string cmd = "gles2-gears -interval=0";
    std::string pre_cmd = "screen -c /system/usr/lib/graphics/j6e/graphics.conf";

    auto result1 = std::system(pre_cmd.c_str());
    if(result1 != 0)
    {
        std::cout << "Gpu pre cmd screen running filed:" << std::strerror(errno) << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(2));

    cmd = cmd + " >> " + log_path;

    auto result2 = std::system(cmd.c_str());
    if(result2 != 0)
    {
        std::cout << "Gpu test running filed:" << std::strerror(errno) << std::endl;
    }
    return nullptr;
}

#endif
bool LoadUtilsImpl::StopCpu()
{
    myLogger.LogError() << "Cancle StopCpu thread";

    cpuFlag = false;
    void* ret = NULL;

    for (uint32_t i = 0; i < NumIds; i++) {
        pthread_join(threadIds[i], &ret);
        myLogger.LogError() << "thread return val is" << (const char*)ret;
    }

    return true;
}

#ifndef HR_NEW_DEPLOYMENT
bool LoadUtilsImpl::StopGpu()
{
    myLogger.LogError() << "Cancle GpuLoad thread";
    const char* cmd = "killall glmark2-es2-drm";

    int result = system(cmd);
    if (result == -1) {
        myLogger.LogError() << "Error executing StopGpu";
        return false;
    }

    return true;
}
#else
bool LoadUtilsImpl::StopGpu()
{
    myLogger.LogError() << "Cancle GpuLoad thread";
    const char* cmd = "killall screen gles2-gears";

    int result = system(cmd);
    if (result == -1) {
        myLogger.LogError() << "Error executing StopGpu";
        return false;
    }

    return true;
}
#endif
bool LoadUtilsImpl::BpuLoad(const uint8_t level)
{
    int rs = 0;
    int policy;
    struct sched_param sp;
    pthread_attr_t attr;
    pthread_t threadIds = 0;
    uint8_t bpuLevel = 0;

    myLogger.LogInfo() << "pthread BpuLoad method begin";

    if(level < 5 || level > 100)
    {
        myLogger.LogError() << "BpuLoad invalid input parameter!";
        return false;
    }
    else
    {
        bpuLevel = level;
    }

    if(access(BPU_PATH, R_OK) != 0)
    {
        myLogger.LogError() << "Not found bpu directory, error:" << std::strerror(errno);
        return false;
    }

    myLogger.LogInfo() << "pthread BpuLoad not customized";
    std::thread t1(BpuLoadThread,&bpuLevel);
    t1.join();

    return true;
}

void *LoadUtilsImpl::BpuLoadThread(void *arg)
{
    std::cout << "enter BpuLoadThread" << std::endl;

    uint8_t *level_ptr = nullptr;
    uint8_t value_1,value_2,value_3,value_4,value_5,value_6,value_7,value_8;

    //setenv
    const char *script_dir = BPU_LIB;
    const char *old_ld_library_path = getenv("LD_LIBRARY_PATH");
    char new_ld_library_path[1024];
    snprintf(new_ld_library_path, sizeof(new_ld_library_path), "%s:%s", script_dir, old_ld_library_path);
    //std::string set_env = "export LD_LIBRARY_PATH=/app/utils/bpu_group_ratio/lib/:${LD_LIBRARY_PATH}";
    if (setenv("LD_LIBRARY_PATH", new_ld_library_path, 1) != 0) {
        perror("setenv");
    }

    if (arg != NULL) {
        level_ptr = (uint8_t*)arg;
    }
    //enter bpu_os_test dir
    if (chdir(BPU_PATH) != 0)
    {
        std::cout << "Failed to enter bpu directory, error:" << std::strerror(errno) << std::endl;
        return level_ptr;
    }

    //handle bpu control
    uint8_t level = *level_ptr;
    std::string cmd = "";
    std::string cmd_head = "";
    std::string cmd_append = "";
    cmd_append.resize(256);
    cmd_append.resize(256);

    if(level >= 5 && level < 50)
    {
        //generate part cmd str form "-l" to "-g"
        std::string cmd_n = "-n 2 ";
        std::string cmd_g = "-g \"1,2\" ";
        char buffer[10];
        value_1 = level/2;
        value_2 = level - value_1;
        std::string value_1_str = std::to_string(value_1);
        std::string value_2_str = std::to_string(value_2);
        cmd_append = "-n 2 -r \"" + value_1_str + "," + value_2_str + "\" -g \"1,2\" & \n";
        std::cout << "value_1_str:" << value_1_str << "  value_2_str:" << value_2_str << std::endl;

    }
    else if(level >= 50 && level < 70)
    {
        value_1 = level/4;
        value_2 = value_3 = value_1;
        value_4 = level - value_1 - value_2 - value_3;
        std::string value_1_str = std::to_string(value_1);
        std::string value_2_str = std::to_string(value_2);
        std::string value_3_str = std::to_string(value_3);
        std::string value_4_str = std::to_string(value_4);
        cmd_append = "-n 2 -r \"" + value_1_str + "," + value_2_str + "," + value_3_str + "," + value_4_str + "\" -g \"1,2,3,4\" & \n";
    }
    else if(level >= 70 && level < 90)
    {
        value_1 = level/6;
        value_2 = value_3 = value_4 = value_5 = value_1;
        value_6 = level - value_1 - value_2 - value_3 - value_4 - value_5;
        std::string value_1_str = std::to_string(value_1);
        std::string value_2_str = std::to_string(value_2);
        std::string value_3_str = std::to_string(value_3);
        std::string value_4_str = std::to_string(value_4);
        std::string value_5_str = std::to_string(value_5);
        std::string value_6_str = std::to_string(value_6);
        cmd_append = "-n 2 -r \"" + value_1_str + "," + value_2_str + "," + value_3_str + "," + value_4_str + "," + value_5_str + "," + value_6_str
                     + "\" -g \"1,2,3,4,5,6\" & \n";
    }
    else if(level >= 90 && level <= 100)
    {
        value_1 = level/8;
        value_2 = value_3 = value_4 = value_5 = value_6 = value_7 = value_1;
        value_8 = level - value_1 - value_2 - value_3 - value_4 - value_5 - value_6 - value_7;
        std::string value_1_str = std::to_string(value_1);
        std::string value_2_str = std::to_string(value_2);
        std::string value_3_str = std::to_string(value_3);
        std::string value_4_str = std::to_string(value_4);
        std::string value_5_str = std::to_string(value_5);
        std::string value_6_str = std::to_string(value_6);
        std::string value_7_str = std::to_string(value_7);
        std::string value_8_str = std::to_string(value_8);
        cmd_append = "-n 2 -r \"" + value_1_str + "," + value_2_str + "," + value_3_str + "," + value_4_str + ","
                     + value_5_str + "," + value_6_str + ","	+ value_7_str + "," + value_8_str + "\" -g \"1,2,3,4,5,6,7,8\" & \n";
    }

    cmd_head = "./bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l 0 ";
    cmd = cmd_head + cmd_append;
    auto result = std::system(cmd.c_str());
    if(result != 0)
    {
        std::cout << "bpu_os_test failed,error:" << std::strerror(errno) << std::endl;
    }
    return level_ptr;
}

bool LoadUtilsImpl::StopBpu()
{
    myLogger.LogError() << "Cancle BpuLoad thread";
    const char* cmd = "killall bpu_os_test";

    int result = system(cmd);
    if (result == -1) {
        myLogger.LogError() << "Error executing StopBpu";
        return false;
    }

    return true;
}
LoadUtils::LoadUtils()
{
    mLoadUtilsImplPtr = std::make_shared<LoadUtilsImpl>();
}

RESULT LoadUtils::SetCpuLoad(const LoadVector load)
{
    std::vector<uint32_t> level;
    for (auto iter = load.begin(); iter != load.end(); ++iter)
    {
        level.push_back(static_cast<uint32_t>(*iter));
    }

    if(mLoadUtilsImplPtr->CpuLoad(level)) {
        return RESULT::SUCCESS;
    }

    return RESULT::FAIL;
}

RESULT LoadUtils::SetGpuLoad(const LOAD_LEVEL level)
{
    if(mLoadUtilsImplPtr->GpuLoad(static_cast<uint32_t>(level))) {
        return RESULT::SUCCESS;
    }

    return RESULT::FAIL;
}

RESULT LoadUtils::SetBpuLoad(const uint8_t level)
{
    if(mLoadUtilsImplPtr->BpuLoad(level)) {
        return RESULT::SUCCESS;
    }

    return RESULT::FAIL;
}

RESULT LoadUtils::StopCpu()
{
    if(mLoadUtilsImplPtr->StopCpu()) {
        return RESULT::SUCCESS;
    }

    return RESULT::FAIL;
}
RESULT LoadUtils::StopGpu()
{
    if(mLoadUtilsImplPtr->StopGpu()) {
        return RESULT::SUCCESS;
    }

    return RESULT::FAIL;
}

RESULT LoadUtils::StopBpu()
{
    if(mLoadUtilsImplPtr->StopBpu()) {
        return RESULT::SUCCESS;
    }

    return RESULT::FAIL;
}
