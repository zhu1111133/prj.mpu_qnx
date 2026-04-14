/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
/// ==============================================================================

/// @file         src/ppj_fvg4_app/test/secure_verification_test.cpp
/// @brief        直接调用SecRequester的SecureVerification函数进行验签和解密测试

#include <iostream>
#include <memory>
#include <chrono>
#include <thread>

#include "SecRequester.hpp"
#include "componentParameterRef.hpp"
#include "event.hpp"
#include "eventinfo.hpp"
#include "message_diag.hpp"
#include "logcontextcapturer.hpp"
#include "otapersistence.hpp"
#include "datamgr.hpp"
#include "jsonpersistence.hpp"
#include "message_stm.hpp"
#include "logcontextcapturer.hpp"
#include "asynclogwriter.hpp"
#include "consolechannel.hpp"
#include "filechannel.hpp"
#include "mpfilechannel.hpp"
#include "aralogchannel.hpp"
#include <algorithm>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <iostream>
#include <thread>
/* PRQA S 1034 EOF #RB_DEVIATION_PJ-W3_qacpp_1034 */
/* PRQA S 5187 EOF #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <csignal>
#include <unistd.h>

#include <ara/runtime.h> /*PRQA S 1012 ++*/
#include "version.h"

#include "consolechannel.hpp"
#include "filechannel.hpp"
#include "mpfilechannel.hpp"
#include "aralogchannel.hpp"
#include "lifecyclecounter.hpp"
#include "logcontextcapturer.hpp"
#include "asynclogwriter.hpp"
#include "functionmanager.hpp"
#include "componentParameterRef.hpp"
#include "jsonpersistence.hpp"
#include "commonpath.hpp"
#include "executable.hpp"

//#include "daprovider.hpp"
//#include "stmrequester.hpp"
#include "ucmmrequester.hpp"
//#include "variantrequester.hpp"
#include "vehicledatarequester.hpp"
#include "vdarequester.hpp"
#include "vsmrequester.hpp"
#include "SecRequester.hpp"
#include "diagprovider.hpp"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate;
using bosch::bsw::otaclient::DataMgr;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
//using bosch::bsw::swupdate::per::AraPersistence;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::log::AralogChannel;
using bosch::bsw::swupdate::log::AsyncLogWriter;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::FileChannel;
//using bosch::bsw::otaclient::DaProvider;
using bosch::bsw::otaclient::DataMgr;
using bosch::bsw::otaclient::DiagProvider;
//using bosch::bsw::otaclient::DiagRequester;
using bosch::bsw::otaclient::FunctionManager;
using bosch::bsw::otaclient::OtaPersistence;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::AralogChannel;
using bosch::bsw::swupdate::log::AsyncLogWriter;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::FileChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using bosch::bsw::swupdate::log::MPFileChannel;
//using bosch::bsw::swupdate::per::AraPersistence;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;

using bosch::bsw::Char;
using bosch::bsw::Int16;
using bosch::bsw::Int32;
using bosch::bsw::String;
using bosch::bsw::UInt16;
using bosch::bsw::UInt32;

int main(int argc, char* argv[])
{
    std::cout << "==============================================" << std::endl;
    std::cout << "  SecureVerification Test Program" << std::endl;
    std::cout << "==============================================" << std::endl;

    // 创建Logger
        const ConsoleChannel::Ptr consoleChannel = std::make_shared<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LTrace);
        Logger::Ptr logger = Logger::get();
        logger->add(consoleChannel);
        AsyncLogWriter::Ptr logWriter = std::make_shared<AsyncLogWriter>();
        logger->setWriter(logWriter);
        
        {
        Persistence::Ptr araPersistence = std::make_shared<JsonPersistence>("/ota/bsw/persist/ota.db");
        DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger, araPersistence);
        ComponentParameterRef parameterRef(logger, araPersistence, dataMgr);

    // 创建ComponentParameterRef
    ComponentParameterRef paraRef(logger, araPersistence, dataMgr);

    //SecRequester secRequester(paraRef, std::make_unique<Event>(EventId::EventSecRequester));
    auto secRequester = std::make_unique<SecRequester>(paraRef, std::make_unique<Event>(EventId::EventSecRequester));

    // 启动SecRequester
    secRequester->start();
    std::cout << "[INFO] SecRequester started" << std::endl;
    std::vector<uint8_t> securitySignatureValue(256, 0);
     auto msgPtr = std::make_unique<DiagVerifyReq>(securitySignatureValue);
    secRequester->SecureVerification(*msgPtr);

    // 停止SecRequester
    secRequester->stop();
    std::cout << "[INFO] SecRequester stopped" << std::endl;

    std::cout << "==============================================" << std::endl;
    std::cout << "  Test completed" << std::endl;
    std::cout << "==============================================" << std::endl;
}
    return 0;
}
