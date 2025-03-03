/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
#include "TestUpdate.h"
#include "DiagLog.h"
#include "DiagUtilities.h"
TestUpdate::TestUpdate(const ara::com::InstanceIdentifier &f_instance)
    : sw::update::interfaces::skeleton::Swdl_InterfaceSkeleton::Swdl_InterfaceSkeleton(f_instance)
{
    DIAG_LOG_I << "TestUpdate Construct called.";
    try
    {
        this->OfferService();
    }
    catch(...)
    {
        DIAG_LOG_E << "TestUpdate: offerService got an excepetion";
    }
}

TestUpdate::~TestUpdate()
{
    DIAG_LOG_I << "TestUpdate Desconstruct called.";
    this->StopOfferService();
}

TestUpdate& TestUpdate::getInstance()
{
    ara::com::InstanceIdentifier update("1");
    static TestUpdate s_Instance(update);
    return s_Instance;
}

ara::core::Future<OutputReadDataById> TestUpdate::ReadDataById(const uint16_t did)
{
    ara::core::Promise<OutputReadDataById> promise;
    OutputReadDataById ret {};
    ret.data.assign(10,0x10);
    ret.result = 0;
    DIAG_LOG_D << "ReadDataById() req.type" << did;
    promise.set_value(ret);

    return promise.get_future();
}
ara::core::Future<OutputWriteDataById> TestUpdate::WriteDataById(const uint16_t did,  const sw::update::interfaces::VectorUint8Type data)
{
    ara::core::Promise<OutputWriteDataById> promise;
    OutputWriteDataById ret{};
    ret.result = 0;
    DIAG_LOG_D << "WriteDataById() req" << did;
    DIAG_LOG_D << "WriteDataById of req data: " << Diag::bin2hexstr(data, true);
    promise.set_value(ret);

    return promise.get_future();
}
ara::core::Future<OutputRoutineControl> TestUpdate::RoutineControl(const uint16_t routineId,  const uint8_t ssid,  const sw::update::interfaces::VectorUint8Type indata)
{
    ara::core::Promise<OutputRoutineControl> promise;
    OutputRoutineControl ret{};
    
    DIAG_LOG_D << "RoutineControl() req" << routineId;
    DIAG_LOG_D << "RoutineControl() req" << ssid;
    DIAG_LOG_D << "RoutineControl of req data: " << Diag::bin2hexstr(indata, true);
    ret.result = 0;
    ret.data.assign(10,0x10);
    promise.set_value(ret);

    return promise.get_future();
}
ara::core::Future<OutputTransferDataRequest> TestUpdate::TransferDataRequest(const uint8_t data_format,  const uint8_t address_and_length_format,  const sw::update::interfaces::VectorUint8Type data)
{
    ara::core::Promise<OutputTransferDataRequest> promise;
    OutputTransferDataRequest ret{};
    DIAG_LOG_D << "TransferDataRequest() req" << data_format;
    DIAG_LOG_D << "TransferDataRequest() req" << address_and_length_format;
    DIAG_LOG_D << "TransferDataRequest of req data: " << Diag::bin2hexstr(data, true);
    ret.result = 0;    
    promise.set_value(ret);

    return promise.get_future();
}
ara::core::Future<OutputTransferData> TestUpdate::TransferData(const sw::update::interfaces::VectorUint8Type transfer_data)
{
    ara::core::Promise<OutputTransferData> promise;
    OutputTransferData ret{};
    DIAG_LOG_D << "TransferData of req data: " << Diag::bin2hexstr(transfer_data, true);
    ret.result = 0;    
    promise.set_value(ret);

    return promise.get_future();
}
ara::core::Future<OutputTransferExit> TestUpdate::TransferExit()
{
    ara::core::Promise<OutputTransferExit> promise;
    OutputTransferExit ret{};
    ret.result = 0; 
    promise.set_value(ret);

    return promise.get_future();
}
ara::core::Future<OutputFileTransferUpload> TestUpdate::FileTransferUpload(const string filePath)
{
    ara::core::Promise<OutputFileTransferUpload> promise;
    OutputFileTransferUpload ret{};
    ret.result = 0; 
    ret.fileSize = 0;
    promise.set_value(ret);

    return promise.get_future();
}
ara::core::Future<OutputFileTransferDelete> TestUpdate::FileTransferDelete(const string filePath) 
{
    ara::core::Promise<OutputFileTransferDelete> promise;
    OutputFileTransferDelete ret{};
    ret.result = 0; 
    promise.set_value(ret);

    return promise.get_future();
}