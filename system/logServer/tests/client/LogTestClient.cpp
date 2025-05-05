#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>
#include <dirent.h>
#include <string>
#include <unistd.h>

#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/runtime.h>

#include "com/bosch/wave3/logserver/logserverinterface_proxy.h"
#include "com/bosch/wave3/logserver/logserverinterface_common.h"

#include "shadow/mode/log/shadowmodelogtransfer_proxy.h"
#include "shadow/mode/log/shadowmodelogtransfer_common.h"

using namespace ara::exec;/*PRQA S 2519 EOF*/
using namespace ara::core;/*PRQA S 2519 EOF*/
using namespace com::bosch::wave3::logserver;/*PRQA S 2519 EOF*/

/*0 ----ok
  -1 ----getshadowloginfo failed
  -2 ----clearlog failed
  -3 ---- getclearlogresult failed
  -4 ---- gatherlog failed
  -5 ---- getgatherlogresult failed*/
static int TestResultFlag = 0;

class logServerClient
{
private:
    std::unique_ptr<proxy::LogServerInterfaceProxy> m_Lgsv_Proxy;
    std::unique_ptr<shadow::mode::log::proxy::ShadowmodelogtransferProxy> m_Shadow_Proxy;
    bool gather_flag{false};
public:
    void Init();
    /*logserver*/
    void gatherlog();
    void getgatherlogresult();
    void clearlog();
    void getclearlogresult();
    /*shadow mode*/
    void getShadowLogInfo();
    void runalltest();
    void checkresult();
    bool islogexist(const std::string& dirpath);
};


void logServerClient::Init()
{
    // initialize m_Lgsv_Proxy, if it hasn't been done before
    if (m_Lgsv_Proxy == nullptr)
    {
        std::cout<< "[logServerClient Fld_tq] Init(): Create instance"<<std::endl;
        const ara::com::InstanceIdentifier l_instance("2");

        /* The required service might not  have been offered by the application
        running on another domain, the while loop is busy waiting for Find Service
        to return a handle.
        */
        const auto serviceHandlesResult = proxy::LogServerInterfaceProxy::FindService(l_instance);
        while (!serviceHandlesResult.HasValue())
        {
            std::cout<< "[logServerClient] Init():Busy waiting for find Service"<<std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size())
        {
            m_Lgsv_Proxy = std::unique_ptr<proxy::LogServerInterfaceProxy>(
                new proxy::LogServerInterfaceProxy(serviceHandles[0U]));
            std::cout<<"find logserver proxy"<<std::endl;
        }
        else
        {
            std::cout<< "[logServerClient Fld_tq] size:" << serviceHandles.size()<<std::endl;
        }
    }
    else
    {
        std::cout<< "[logServerClient] Init(): already instantiated"<<std::endl;
    }
    if (m_Shadow_Proxy == nullptr)
    {
        std::cout<< "[shadowClient Fld_tq] Init(): Create instance"<<std::endl;
        const ara::com::InstanceIdentifier l_instanc_2("1");

        /* The required service might not  have been offered by the application
        running on another domain, the while loop is busy waiting for Find Service
        to return a handle.
        */
        const auto ShadowserviceHandlesResult = shadow::mode::log::proxy::ShadowmodelogtransferProxy::FindService(l_instanc_2);
        while (!ShadowserviceHandlesResult.HasValue())
        {
            std::cout << "[shadowClient] Init():Busy waiting for find Service"<<std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
        auto ShadowserviceHandles = ShadowserviceHandlesResult.Value();
        if (0 != ShadowserviceHandles.size())
        {
            m_Shadow_Proxy = std::unique_ptr<shadow::mode::log::proxy::ShadowmodelogtransferProxy>(
                new shadow::mode::log::proxy::ShadowmodelogtransferProxy(ShadowserviceHandles[0U]));
            std::cout<<"find shadow proxy"<<std::endl;
        }
        else
        {
            std::cout<< "[shadowClient Fld_tq] size:" << ShadowserviceHandles.size()<<std::endl;
        }
    }
    else
    {
        std::cout<< "[ShadowClient] Init(): already instantiated"<<std::endl;
    }
}

void logServerClient::gatherlog()
{
    TestResultFlag = -4;
    if(nullptr != m_Lgsv_Proxy){
        if(false == gather_flag){
            constexpr orinInfo info = orinInfo::E_MASTER;
            auto result = m_Lgsv_Proxy->gatherLog(info);
            const auto res = result.get();
            std::cout << "gatherlog data is " << (int)res.result << std::endl;
            if(res.result != operationResult::E_SUCCESS)
            {
                std::cout << "error gatherLog" << std::endl;
                return;
            }
            gather_flag = true;
        }
        else{
            gather_flag = false;
            std::cout<<"is gathering log,neet get gather log result"<<std::endl;
        }
        TestResultFlag = 0;
    }
    else{
        gather_flag = false;
        std::cout<<"["<<__FUNCTION__<<"]:"<<"Lgsv_Proxy is null" <<std::endl;
    }
}

void logServerClient::getgatherlogresult()
{
    TestResultFlag = -5;
    if(nullptr != m_Lgsv_Proxy){
        std::cout<<"wait gather log result"<<std::endl;
        while(true == gather_flag){
            auto result = m_Lgsv_Proxy->getGatherLogResult();
            const auto res = result.get();
            if(res.res.result == operationResult::E_ONGOING)
            {
                std::cout << "pack log ongoing..." << std::endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(2000));
            }else
            {
                std::cout << "pack log finished" << std::endl;
                gather_flag = false;
                TestResultFlag = (res.res.result == operationResult::E_ERROR)?-5:0;
                return;
            }            
        }
    }
    else{
        std::cout<<"["<<__FUNCTION__<<"]:"<<"Lgsv_Proxy is null" <<std::endl;
    }
}

void logServerClient::clearlog()
{
    TestResultFlag = -2;
    if(nullptr != m_Lgsv_Proxy){
        auto result = m_Lgsv_Proxy->clearLog();
        const auto res = result.get();
        if (res.result == operationResult::E_SUCCESS){
            TestResultFlag = 0;
            std::cout<<"clear log ok"<<std::endl;
        }
        else{
            std::cout<<"clear log failed:"<<(int)res.result<<std::endl;
        }
    }
    else{
        std::cout<<"["<<__FUNCTION__<<"]:"<<"Lgsv_Proxy is null" <<std::endl;
    }
}

void logServerClient::getclearlogresult()
{
    TestResultFlag = -3;
    if(nullptr != m_Lgsv_Proxy){
        auto result = m_Lgsv_Proxy->getClearLogResult();
        const auto res = result.get();
        if(res.result == operationResult::E_SUCCESS){
            TestResultFlag = 0;
            std::cout<<"get clear log result ok"<<std::endl;            
        }
        else{
            std::cout<<"get clear log result failed:"<<(int)res.result<<std::endl;
        }
    }
    else{
        std::cout<<"["<<__FUNCTION__<<"]:"<<"Lgsv_Proxy is null" <<std::endl;
    }
}

void logServerClient::getShadowLogInfo()
{
    if(nullptr != m_Shadow_Proxy){
    #ifdef __LOG_SERVER_ORIN__
        auto result = m_Shadow_Proxy->getShadowLogInfo("140002");
    #else
        auto result = m_Shadow_Proxy->getShadowLogInfo("130001");
    #endif
        const auto res = result.get();
        std::cout << "get shadowlog data is " << res.data << std::endl;
    }
    else{
        std::cout<<"shadow_Proxy is null" <<std::endl;
        TestResultFlag = -1;
    }
}

void logServerClient::runalltest()
{

    getShadowLogInfo();
    if(0 != TestResultFlag){
        std::cout<<" test failed!:"<<TestResultFlag<<std::endl;
        return ;
    }
    gatherlog();
    if(0 != TestResultFlag){
        std::cout<<" test failed!:"<<TestResultFlag<<std::endl;
        return ;
    }
    getgatherlogresult();
    if(0 != TestResultFlag){
        std::cout<<" test failed!:"<<TestResultFlag<<std::endl;
        return ;
    }
    clearlog();
    if(0 != TestResultFlag){
        std::cout<<" test failed!:"<<TestResultFlag<<std::endl;
        return ;
    }
    getclearlogresult();
    if(0 != TestResultFlag){
        std::cout<<" test failed!:"<<TestResultFlag<<std::endl;
        return ;
    }

    return;
}

bool logServerClient::islogexist(const std::string& dirpath)
{
    DIR* const dir = opendir(dirpath.c_str());
    if(nullptr == dir){
        return false;
    }

    struct dirent* entry = readdir(dir);
    bool found = false;
    while (entry != nullptr) {
        std::string const fileName(&entry->d_name[0]);

        if (fileName == "." || fileName == "..") {
            entry = readdir(dir);
            continue;
        }
        if (fileName.size() >= 4 && fileName.substr(fileName.size() - 4) == ".dlt") {
            found = true;
            std::cout<<"log exist :"<<fileName.c_str()<<std::endl;
            break;
        }
        entry = readdir(dir);
    }

    closedir(dir);
    return found;
}

void logServerClient::checkresult()
{
    bool flag = false;
    if(0 == TestResultFlag){
        std::string const logAsw("/log/ASW");
        std::string const logBsw("/log/BSW");
        if((true == islogexist(logAsw)) || (true == islogexist(logBsw))){
            flag =true;
            std::cout<<"/log/BSW or /log/ASW has dlt file"<<std::endl; 
        }
        std::string const masterzip("/log/MASTER_LOG.zip");/*gatherlog orinInfo info = orinInfo::E_MASTER;*/
        if(access(masterzip.c_str(), F_OK) != 0){
            flag =true;
            std::cout<<"/log/MASTER_LOG.zip is not exist"<<std::endl;
        }
    }
    if(false == flag){
        std::cout<<"SUCESS!!"<<std::endl;
    }else{
        std::cout<<"check failed!!"<<std::endl;
    }

}
// PRQA S 1509 #need test client, there are more than two main functions,will be distinguished while compiling.
// PRQA S 1510 #need test client, there are more than two main functions,will be distinguished while compiling.
int32_t main()
{
    try{
        std::cout<<"1 init logserverClient core"<<std::endl;
        const ara::core::Result<void> rt { ara::core::Initialize() };
        if (rt.HasValue() == false)
        {
            const ara::core::ErrorCode ec { rt.Error() };
            std::cout<< "ara::core could not be initialized. Error: " << ec.Message() << "["
                                << ec.SupportData() << "]"<<std::endl;
            return EXIT_FAILURE;
        }

        
        const std::string APP_NAME { "/Exe_LogTestClient" };
        std::cout<<"set runtime spec:"<<APP_NAME.c_str()<<std::endl;
        static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

        std::cout<<"init logserverClient"<<std::endl;
        logServerClient t_client;
        t_client.Init();
        t_client.runalltest();
        t_client.checkresult();
        std::cout<<"wait 2s,exit"<<std::endl;
        sleep(2);
        ara::core::Deinitialize();
    }
    catch (...)
    {
        std::cout<<"catch excepection logservetclient"<<std::endl;
    }
    return EXIT_SUCCESS;
}
