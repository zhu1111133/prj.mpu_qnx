#include "diag_app_read_write_did.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"


#include <iostream>
#include <cstdint>

namespace diagapp {

void DiagCustomerDid::handle_VehicleManufacturerCalibPN_F031_Read(ara::core::String& data)
{
    const ara::core::String VehicleManufacturerCalibPN_0xF031_T18D{"S0000050531"};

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
    else
    {
        // do nothing
    }
}

void DiagCustomerDid::handle_VehicleManufacturerCalibVersion_F032_Read(ara::core::String& data)
{
    const ara::core::String VehicleManufacturerCalibVersionNumber_0xF032{"01.01.01"};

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
    else
    {
        // do nothing
    }
}

void DiagCustomerDid::handle_VehicleManufacturerECUSWVersion_F189_Read(ara::core::String& data)
{
    const ara::core::String VehicleManufacturerECUSWVersionNumber_0xF189{"00.01.01"};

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
    else
    {
        // do nothing
    }
}

void DiagCustomerDid::handle_VehicleManufacturerLogisticSWPN_F013_Read(ara::core::String& data)
{
    const ara::core::String VehicleManufacturerLogisticSWPN_0xF013_T18D{"S0000050530"};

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
    else
    {
        // do nothing
    }
}

void DiagCustomerDid::handle_SystemSupplierECUHWVersion_F193_Read(ara::core::String& data)
{
    const ara::core::String Chery_MPC4_HWVersion_0xF193{"HW01"};

    if (data.empty())
    {
        data = Chery_MPC4_HWVersion_0xF193;
    }
    
    // Ensure data is exactly 9 bytes to match ARXML DID-SIZE
    if (data.size() < DID_LENGTH_F193)
    {
        // Pad with spaces if too short
        data.resize(DID_LENGTH_F193, ' ');
    }
    else if (data.size() > DID_LENGTH_F193) 
    {
        // Truncate if too long
        data.resize(DID_LENGTH_F193);
    }
    else
    {
        // do nothing
    }
}

void DiagCustomerDid::handle_SystemSupplierECUSWVersion_F195_Read(ara::core::String& data)
{
    const ara::core::String Chery_MPC4_SWVersion_0xF195{"BL01V1"};

    if (data.empty())
    {
        data = Chery_MPC4_SWVersion_0xF195;
    }
    
    // Ensure data is exactly 9 bytes to match ARXML DID-SIZE
    if (data.size() < DID_LENGTH_F195)
    {
        // Pad with spaces if too short
        data.resize(DID_LENGTH_F195, ' ');
    }
    else if (data.size() > DID_LENGTH_F195) 
    {
        // Truncate if too long
        data.resize(DID_LENGTH_F195);
    }
    else
    {
        // do nothing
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
        case DID_4000:
        {
            std::cout << "[INFO] DID 4000 read" << std::endl;

            std::vector<std::uint8_t> Data{0xFB, 0xB8, 0x00, 0x00};
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4080:
        {
            std::cout << "[INFO] DID 4080 read" << std::endl;

            std::vector<std::uint8_t> Data{0x9E, 0x00, 0x00, 0x00};
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4001:
        {
            std::cout << "[INFO] DID 4001 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4001, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4002:
        {
            std::cout << "[INFO] DID 4002 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4002, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4003:
        {
            std::cout << "[INFO] DID 4003 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4003, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4004:
        {
            std::cout << "[INFO] DID 4004 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4004, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4005:
        {
            std::cout << "[INFO] DID 4005 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4005, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4008:
        {
            std::cout << "[INFO] DID 4008 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4008, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4009:
        {
            std::cout << "[INFO] DID 4009 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4009, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_400B:
        {
            std::cout << "[INFO] DID 400B read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_400B, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_400C:
        {
            std::cout << "[INFO] DID 400C read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_400C, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_400D:
        {
            std::cout << "[INFO] DID 400D read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_400D, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_F193:
        {
            std::cout << "[INFO] DID F193 read" << std::endl;

            ara::core::String strData{""};
            handle_SystemSupplierECUHWVersion_F193_Read(strData);

            std::vector<std::uint8_t> Data(strData.begin(), strData.end());

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F195:
        {
            std::cout << "[INFO] DID F195 read" << std::endl;

            ara::core::String strData{""};
            handle_SystemSupplierECUSWVersion_F195_Read(strData);

            std::vector<std::uint8_t> Data(strData.begin(), strData.end());

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F18C:
        {
            std::cout << "[INFO] DID F18C read" << std::endl;

            std::vector<std::uint8_t> Data{
                0x31, 0x30, 0x5F, 
                0x37, 0x30, 0x32, 0x30, 0x30, 0x31, 0x31, 0x33, 0x34, 0x41, 0x41,
                0x5F, 0x31, 0x31, 0x5F,
                0x31, 0x4D, 0x45, 
                0x5F, 0x31, 0x32, 0x5F,
                0x00, 0x00, 0x00, 0x01, 0x00, 0x01,
                0x20, 0x20, 0x20, 0x20, 0x20};

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_F197:
        {
            std::cout << "[INFO] DID F197 read" << std::endl;

            std::vector<std::uint8_t> Data{0x43, 0x48, 0x45, 0x52, 0x59, 0x20, 0x41, 0x44, 0x43, 0x43};

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_4007:
        {
            std::cout << "[INFO] DID 4007 read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4007, 0x00);

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_4C0F:
        {
            std::cout << "[INFO] DID 4C0F read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_4C0F, 0x00);

            operationOutput.responseData.assign(Data.begin(), Data.end());
            promise.set_value(operationOutput);

            break;
        }
        case DID_470B:
        {
            std::cout << "[INFO] DID 470B read" << std::endl;

            std::vector<std::uint8_t> Data(DID_LENGTH_470B, 0x00);

            operationOutput.responseData.assign(Data.begin(), Data.end());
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

            for (const auto byte : reqData)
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
        case DID_4005:
        {
            std::cout << "[INFO] DID 4005 write" << std::endl;

            const std::uint8_t byte = requestData[0];

            if ((byte != 0x00) && (byte != 0x01))
            {
                promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
                return promise.get_future();
            }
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
