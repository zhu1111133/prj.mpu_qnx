#ifndef SRC_DIAG_APP_READ_WRITE_DID_H_
#define SRC_DIAG_APP_READ_WRITE_DID_H_

#include <ara/core/future.h>                  /*PRQA S 1012 ++*/
#include <ara/core/promise.h>                 /*PRQA S 1012 ++*/
#include <ara/diag/generic_data_identifier.h> /*PRQA S 1012 ++*/
#include <ara/diag/conversation.h>            /*PRQA S 1012 ++*/

namespace diagapp {

// ReadDataByIdentifier
static constexpr std::uint16_t DID_F031 = 0xF031;
static constexpr std::uint16_t DID_LENGTH_F031 = 16;
static constexpr std::uint16_t DID_F032 = 0xF032;
static constexpr std::uint16_t DID_LENGTH_F032 = 24;
static constexpr std::uint16_t DID_F189 = 0xF189;
static constexpr std::uint16_t DID_LENGTH_F189 = 24;
static constexpr std::uint16_t DID_F013 = 0xF013;
static constexpr std::uint16_t DID_LENGTH_F013 = 16;
static constexpr std::uint16_t DID_F190 = 0xF190;
static constexpr std::uint16_t DID_LENGTH_F190 = 17;
static constexpr std::uint16_t DID_F011 = 0xF011;
static constexpr std::uint16_t DID_LENGTH_F011 = 900;
static constexpr std::uint16_t DID_F186 = 0xF186;
static constexpr std::uint16_t DID_LENGTH_F186 = 1;
static constexpr std::uint16_t DID_4000 = 0x4000;
static constexpr std::uint16_t DID_LENGTH_4000 = 4;
static constexpr std::uint16_t DID_4080 = 0x4080;
static constexpr std::uint16_t DID_LENGTH_4080 = 4;
static constexpr std::uint16_t DID_4001 = 0x4001;
static constexpr std::uint16_t DID_LENGTH_4001 = 1;
static constexpr std::uint16_t DID_4002 = 0x4002;
static constexpr std::uint16_t DID_LENGTH_4002 = 2;
static constexpr std::uint16_t DID_4003 = 0x4003;
static constexpr std::uint16_t DID_LENGTH_4003 = 3;
static constexpr std::uint16_t DID_4004 = 0x4004;
static constexpr std::uint16_t DID_LENGTH_4004 = 6;
static constexpr std::uint16_t DID_4005 = 0x4005;
static constexpr std::uint16_t DID_LENGTH_4005 = 1;
static constexpr std::uint16_t DID_4008 = 0x4008;
static constexpr std::uint16_t DID_LENGTH_4008 = 1;
static constexpr std::uint16_t DID_4009 = 0x4009;
static constexpr std::uint16_t DID_LENGTH_4009 = 6;
static constexpr std::uint16_t DID_400B = 0x400B;
static constexpr std::uint16_t DID_LENGTH_400B = 6;
static constexpr std::uint16_t DID_400C = 0x400C;
static constexpr std::uint16_t DID_LENGTH_400C = 1;
static constexpr std::uint16_t DID_400D = 0x400D;
static constexpr std::uint16_t DID_LENGTH_400D = 6;
static constexpr std::uint16_t DID_F193 = 0xF193;
static constexpr std::uint16_t DID_LENGTH_F193 = 9;
static constexpr std::uint16_t DID_F195 = 0xF195;
static constexpr std::uint16_t DID_LENGTH_F195 = 9;

class DiagCustomerDid : public ara::diag::GenericDataIdentifier
{
public:
    using Ptr = std::unique_ptr<DiagCustomerDid>;

    DiagCustomerDid() = delete;
    /// Explicit parameterized constructor
    DiagCustomerDid(ara::core::InstanceSpecifier insSpecifier);

    /// Copy Semantics
    DiagCustomerDid(const DiagCustomerDid&) = delete;
    /// Move Semantics
    DiagCustomerDid(DiagCustomerDid&& that) noexcept = delete;

    /// Copy Semantics
    DiagCustomerDid& operator=(const DiagCustomerDid& that) = delete;
    /// Move Semantics
    DiagCustomerDid& operator=(DiagCustomerDid&&) = delete;

    /// Virtual destructor
    ~DiagCustomerDid() override = default; /*PRQA S 0204 EOF*/

    ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
    Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

    ara::core::Future<void> Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    void handle_VehicleManufacturerCalibPN_F031_Read(ara::core::String& data);
    void handle_VehicleManufacturerCalibVersion_F032_Read(ara::core::String& data);
    void handle_VehicleManufacturerECUSWVersion_F189_Read(ara::core::String& data);
    void handle_VehicleManufacturerLogisticSWPN_F013_Read(ara::core::String& data);
    void handle_SystemSupplierECUHWVersion_F193_Read(ara::core::String& data);
    void handle_SystemSupplierECUSWVersion_F195_Read(ara::core::String& data);
};

} // namespace diagapp

#endif
