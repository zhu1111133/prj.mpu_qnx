#include "diag_app_read_write_did.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"


#include <iostream>
#include <cstdint>

namespace diagapp {

void DiagCustomerDid::handle_VehicleManufacturerCalibPN_F031_Read(ara::core::String& data)
{
    ara::core::String VehicleManufacturerCalibPN_0xF031_T18D{"S0000050531"};
 
    if (data.empty())
    {
        data = VehicleManufacturerCalibPN_0xF031_T18D;
    }
    
    // Ensure data is exactly 16 bytes to match ARXML DID-SIZE
    if (data.size() < DID_LENGTH_F031)
    {
        // Pad with spaces if too short
        data.resize(DID_LENGTH_F031, ' ');
    }
    else if (data.size() > DID_LENGTH_F031) 
    {
        // Truncate if too long
        data.resize(DID_LENGTH_F031);
    }
}

void DiagCustomerDid::handle_VehicleManufacturerCalibVersion_F032_Read(ara::core::String& data)
{
    ara::core::String VehicleManufacturerCalibVersionNumber_0xF032{"01.01.01"};
 
    if (data.empty())
    {
        data = VehicleManufacturerCalibVersionNumber_0xF032;
    }
    
    // Ensure data is exactly 24 bytes to match ARXML DID-SIZE
    if (data.size() < DID_LENGTH_F032)
    {
        // Pad with spaces if too short
        data.resize(DID_LENGTH_F032, ' ');
    }
    else if (data.size() > DID_LENGTH_F032) 
    {
        // Truncate if too long
        data.resize(DID_LENGTH_F032);
    }
}

void DiagCustomerDid::handle_VehicleManufacturerECUSWVersion_F189_Read(ara::core::String& data)
{
    ara::core::String VehicleManufacturerECUSWVersionNumber_0xF189{"00.01.01"};
 
    if (data.empty())
    {
        data = VehicleManufacturerECUSWVersionNumber_0xF189;
    }
    
    // Ensure data is exactly 24 bytes to match ARXML DID-SIZE
    if (data.size() < DID_LENGTH_F189)
    {
        // Pad with spaces if too short
        data.resize(DID_LENGTH_F189, ' ');
    }
    else if (data.size() > DID_LENGTH_F189) 
    {
        // Truncate if too long
        data.resize(DID_LENGTH_F189);
    }
}

void DiagCustomerDid::handle_VehicleManufacturerLogisticSWPN_F013_Read(ara::core::String& data)
{
    ara::core::String VehicleManufacturerLogisticSWPN_0xF013_T18D{"S0000050530"};
 
    if (data.empty())
    {
        data = VehicleManufacturerLogisticSWPN_0xF013_T18D;
    }
    
    // Ensure data is exactly 16 bytes to match ARXML DID-SIZE
    if (data.size() < DID_LENGTH_F013)
    {
        // Pad with spaces if too short
        data.resize(DID_LENGTH_F013, ' ');
    }
    else if (data.size() > DID_LENGTH_F013) 
    {
        // Truncate if too long
        data.resize(DID_LENGTH_F013);
    }
}


DiagCustomerDid::DiagCustomerDid(ara::core::InstanceSpecifier insSpecifier)
    : ara::diag::GenericDataIdentifier{std::move(insSpecifier)}
{
    std::cout << "[INFO] DiagCustomerDid constructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
DiagCustomerDid::Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    // Response data of positive respone message
    switch (dataIdentifier)
    {
        case DID_F031:
        {
            std::cout << "[INFO] DID F031 read" << std::endl;

            ara::core::String strData{""};
            handle_VehicleManufacturerCalibPN_F031_Read(strData);

            std::vector<std::uint8_t> Data(strData.begin(), strData.end());

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F032:
        {
            std::cout << "[INFO] DID F032 read" << std::endl;

            ara::core::String strData{""};
            handle_VehicleManufacturerCalibVersion_F032_Read(strData);

            std::vector<std::uint8_t> Data(strData.begin(), strData.end());

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F189:
        {
            std::cout << "[INFO] DID F189 read" << std::endl;

            ara::core::String strData{""};
            handle_VehicleManufacturerECUSWVersion_F189_Read(strData);

            std::vector<std::uint8_t> Data(strData.begin(), strData.end());

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F013:
        {
            std::cout << "[INFO] DID F013 read" << std::endl;

            ara::core::String strData{""};
            handle_VehicleManufacturerLogisticSWPN_F013_Read(strData);

            std::vector<std::uint8_t> Data(strData.begin(), strData.end());

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F190:
        {
            std::cout << "[INFO] DID F190 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_F190, 0xFF);

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F011:
        {
            std::cout << "[INFO] DID F011 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_F011, 0x00);

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F186:
        {
            std::cout << "[INFO] DID F186 read" << std::endl;
            ara::core::Vector<ara::diag::Conversation::ConversationRef> rbdy_session;
            rbdy_session = ara::diag::Conversation::GetAllConversations();
            std::uint8_t session = 0U;
            if(!rbdy_session.empty())
            {
                for(ara::diag::Conversation& conversation : rbdy_session)
                {
                    session=(std::uint8_t)conversation.GetDiagnosticSession().Value();
                }
            }

            operationOutput.responseData = std::vector<std::uint8_t>{session};

            promise.set_value(operationOutput);

            break;
        }

        default:
        {
            std::cout << "[INFO] Unsupported DID:" << std::hex << dataIdentifier << std::endl;
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
            break;
        }
    }
    return promise.get_future();
}

ara::core::Future<void>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
DiagCustomerDid::Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<void> promise;

    switch (dataIdentifier)
    {
        case DID_F190:
        {
            std::cout << "[INFO] DID F190 write" << std::endl;

            const ara::core::Vector<std::uint8_t> reqData{requestData.begin(), requestData.end()};

            for (auto byte : reqData)
            {
                if (byte > 0x7F)
                {
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
                    return promise.get_future();
                }
            }

            /// TBD route to MCU to store value into NVM
            promise.set_value();

            break;
        }
        case DID_F011:
        {
            std::cout << "[INFO] DID F011 write" << std::endl;
            /// TBD route to MCU to store value into NVM
            promise.set_value();

            break;
        }
        default:
        {
            std::cout << "[INFO] Unsupported DID:" << std::hex << dataIdentifier << std::endl;
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
            break;
        }
    }

    return promise.get_future();
}



} // namespace diagapp
