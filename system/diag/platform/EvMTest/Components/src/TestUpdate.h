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

/* PRQA S 1-9999 EOF # test process, do not include any feature */

#ifndef TESTUPDATE_H_
#define TESTUPDATE_H_   /*PRQA S 5003 ++*/
#include <array>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>

/* Include ara-libs */
#include "DiagType.h"
#include "sw/update/interfaces/swdl_interface_skeleton.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

using sw::update::interfaces::OutputReadDataById;
using sw::update::interfaces::OutputWriteDataById;
using sw::update::interfaces::OutputRoutineControl;
using sw::update::interfaces::OutputTransferDataRequest;
using sw::update::interfaces::OutputTransferData;
using sw::update::interfaces::OutputTransferExit;
using sw::update::interfaces::OutputFileTransferUpload;
using sw::update::interfaces::OutputFileTransferDelete;

class TestUpdate : public sw::update::interfaces::skeleton::Swdl_InterfaceSkeleton
{
private:
    TestUpdate(const ara::com::InstanceIdentifier& f_instance);
    TestUpdate(const TestUpdate&) = delete;
    TestUpdate& operator=(const TestUpdate&) = delete;

public:
    ~TestUpdate();
    static TestUpdate& getInstance();
    ara::core::Future<OutputReadDataById> ReadDataById(const uint16_t did) override;
    ara::core::Future<OutputWriteDataById> WriteDataById(const uint16_t did,  const sw::update::interfaces::VectorUint8Type data) override;
    ara::core::Future<OutputRoutineControl> RoutineControl(const uint16_t routineId,  const uint8_t ssid,  const sw::update::interfaces::VectorUint8Type indata) override;
    ara::core::Future<OutputTransferDataRequest> TransferDataRequest(const uint8_t data_format,  const uint8_t address_and_length_format,  const sw::update::interfaces::VectorUint8Type data) override;
    ara::core::Future<OutputTransferData> TransferData(const sw::update::interfaces::VectorUint8Type transfer_data) override;
    ara::core::Future<OutputTransferExit> TransferExit() override;
    ara::core::Future<OutputFileTransferUpload> FileTransferUpload(const string filePath) override;
    ara::core::Future<OutputFileTransferDelete> FileTransferDelete(const string filePath) override;
};

#endif
