

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_IT/otaclient/Components/test_otaclient_function_manager_IT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

// #include "daprovider.hpp"
#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
// #include "variantrequester.hpp"
#include "message_da.hpp"
#include "message_stm.hpp"
// #include "mcuinforequester.hpp"
// #include "vehicledatarequester.hpp"
// #include "stmrequester.hpp"
// #include "diagrequester.hpp"
//#include "ucmmrequester.hpp"
#include "message_ucmm.hpp"
// #include "diagprovider.hpp"
#include "pkgInfoTar.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;

class FunctionManager_Test : public ::testing::Test
{
public:
    FunctionManager_Test()
    {
    }

    ~FunctionManager_Test()
    {
        WarnL << "~FunctionManager_Test";
    }

    virtual void TearDown()
    {
        STUB;
        functionManager->stop();
        functionManager.reset();
        // diagProvider->stop();
        // diagProvider.reset();

        // ara::core::Deinitialize();
    }

    virtual void SetUp()
    {
        STUB;

        // WarnL << "FunctionManager_Test";
        // const std::string APP_NAME{"/ota_client"};  // unique identifier

        // ara::core::Result<void> rt{ara::core::Initialize()};

        // if (rt.HasValue() == false) {
        //     ara::core::ErrorCode ec{rt.Error()};
        //     std::cout << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
        // }
        // static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

        logger = Logger::get();
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);

        std::cout << &logger << std::endl;
        std::cout << logger.use_count() << std::endl;
        std::cout << logger.get() << std::endl;

        std::cout << Logger::get().use_count() << std::endl;
        std::cout << Logger::get().get() << std::endl;
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        Persistence::Ptr persistence = std::make_shared<JsonPersistence>(String("./ota.db"));
        DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger, persistence);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};

        functionManager = std::make_unique<FunctionManager>(*parameterRef, std::make_unique<Event>(EventId::EventFunctionManager));
        functionManager->start();

        // diagProvider = std::make_shared<DiagProvider>(*parameterRef, std::make_unique<Event>(EventId::EventDiagProvider));
        // diagProvider->start();
    }

    FunctionManager::Ptr functionManager{nullptr};
    // VariantRequester::Ptr variantRequester{nullptr};
    // McuInfoRequester::Ptr mcuInfoRequester{nullptr};
    // VehicleDataRequester::Ptr vehicleDataRequester{nullptr};
    // StmRequester::Ptr stmRequester{nullptr};
    // DiagRequester::Ptr diagRequester{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
    // // DiagProvider::Ptr diagProvider{nullptr};
    Logger::Ptr logger{nullptr};
    // UCMMRequester::Ptr ucmmRequester{nullptr};
};

TEST_F(FunctionManager_Test, UDS_38_test_case)
{
    // UDS_38_RequestingtoTransferFile uds38RequestingtoTransferFile{};
    // uds38RequestingtoTransferFile.workmode = 0x03;
    // String filepath = "/cache/update/update.zip";
    // Vector<UInt8> path{filepath};

    // uds38RequestingtoTransferFile.filePathLen = path.size();
    // TraceL << "filePathLen" << int(uds38RequestingtoTransferFile.filePathLen);

    // uds38RequestingtoTransferFile.filePath = path;
    // uds38RequestingtoTransferFile.dataForamt = 0x00;

    // UInt8 len[] = {0x00, 0x00, 0x00, 0x01};
    // uds38RequestingtoTransferFile.fileSizeParameterLen = 0x04;

    // uds38RequestingtoTransferFile.uncompressedFileSize = Vector<UInt8>{len};
    // uds38RequestingtoTransferFile.compressedFileSize = Vector<UInt8>{len};

    // Vector<UInt8> vPayload = uds38RequestingtoTransferFile.serialzeMsg();

    // std::ofstream fs("38.hex", iostream::out | iostream::binary);
    // fs.write((char*)vPayload.data(), vPayload.size());
    // fs.flush();
    // fs.close();

    // auto uDS_38_RequestingtoTransferFileAck = diagProvider->handlerDiagRequestingtoTransferFile(vPayload.at(1));

    // DebugL << "serialzeMsg";
    // Vector<UInt8> data{uDS_38_RequestingtoTransferFileAck.serialzeMsg()};

    // for (auto& item : data) {
    //     DebugL << std::hex << int(item) << " ";
    // }

    // this_thread::sleep_for(chrono::seconds(4));
}

TEST_F(FunctionManager_Test, UDS_36_test_case)
{
    // UDS_36_TransmittingData uds36TransmittingData{};
    // uds36TransmittingData.blockSequenceCounter = 0x10;

    // UInt8 filedata[] = {0x33, 0x34, 0x35, 0x36};
    // Span<UInt8> requestData{filedata};
    // uds36TransmittingData.data = requestData;
    // Vector<UInt8> vPayload = uds36TransmittingData.serialzeMsg();

    // std::ofstream fs("36.hex", iostream::out | iostream::binary);
    // fs.write((char*)vPayload.data(), vPayload.size());

    // Span<UInt8> payload{vPayload.data(), vPayload.size()};
    // auto uDS_36_TransmittingDataAck = diagProvider->handlerDiagTransmittingData(payload);

    // Vector<UInt8> data{uDS_36_TransmittingDataAck.serialzeMsg()};

    // for (auto& item : data) {
    //     DebugL << std::hex << int(item) << " ";
    // }

    // this_thread::sleep_for(chrono::seconds(4));
}

TEST_F(FunctionManager_Test, UDS_37_test_case)
{
    // ara::core::Span<std::uint8_t> requestData{};
    // auto uDS_37_RequestingtoExitDownloadingModeAck = diagProvider->handlerDiagRequestingtoExitDownloadingMode();
    // Vector<UInt8> data{uDS_37_RequestingtoExitDownloadingModeAck.serialzeMsg()};

    // for (auto& item : data) {
    //     DebugL << std::hex << int(item) << " ";
    // }
}
}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
