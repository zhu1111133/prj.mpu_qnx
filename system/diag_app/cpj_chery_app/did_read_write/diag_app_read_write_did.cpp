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
