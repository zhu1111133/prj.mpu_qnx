#ifndef SRC_DIAG_APP_READ_WRITE_DID_H_
#define SRC_DIAG_APP_READ_WRITE_DID_H_

#include <ara/core/future.h>                  /*PRQA S 1012 ++*/
#include <ara/core/promise.h>                 /*PRQA S 1012 ++*/
#include <ara/diag/generic_data_identifier.h> /*PRQA S 1012 ++*/
#include <ara/diag/conversation.h>            /*PRQA S 1012 ++*/

namespace diagapp {

// ReadDataByIdentifier
constexpr std::uint16_t DID_F031 = 0xF031;
constexpr std::uint16_t DID_LENGTH_F031 = 16;
constexpr std::uint16_t DID_F032 = 0xF032;
constexpr std::uint16_t DID_LENGTH_F032 = 24;
constexpr std::uint16_t DID_F189 = 0xF189;
constexpr std::uint16_t DID_LENGTH_F189 = 24;
constexpr std::uint16_t DID_F013 = 0xF013;
constexpr std::uint16_t DID_LENGTH_F013 = 16;
constexpr std::uint16_t DID_F190 = 0xF190;
constexpr std::uint16_t DID_LENGTH_F190 = 17;
constexpr std::uint16_t DID_F011 = 0xF011;
constexpr std::uint16_t DID_LENGTH_F011 = 900;
constexpr std::uint16_t DID_F186 = 0xF186;
constexpr std::uint16_t DID_LENGTH_F186 = 1;
constexpr std::uint16_t DID_4000 = 0x4000;
constexpr std::uint16_t DID_LENGTH_4000 = 4;
constexpr std::uint16_t DID_4080 = 0x4080;
constexpr std::uint16_t DID_LENGTH_4080 = 4;
constexpr std::uint16_t DID_4001 = 0x4001;
constexpr std::uint16_t DID_LENGTH_4001 = 1;
constexpr std::uint16_t DID_4002 = 0x4002;
constexpr std::uint16_t DID_LENGTH_4002 = 2;
constexpr std::uint16_t DID_4003 = 0x4003;
constexpr std::uint16_t DID_LENGTH_4003 = 3;
constexpr std::uint16_t DID_4004 = 0x4004;
constexpr std::uint16_t DID_LENGTH_4004 = 6;
constexpr std::uint16_t DID_4005 = 0x4005;
constexpr std::uint16_t DID_LENGTH_4005 = 1;
constexpr std::uint16_t DID_4008 = 0x4008;
constexpr std::uint16_t DID_LENGTH_4008 = 1;
constexpr std::uint16_t DID_4009 = 0x4009;
constexpr std::uint16_t DID_LENGTH_4009 = 6;
constexpr std::uint16_t DID_400B = 0x400B;
constexpr std::uint16_t DID_LENGTH_400B = 6;
constexpr std::uint16_t DID_400C = 0x400C;
constexpr std::uint16_t DID_LENGTH_400C = 1;
constexpr std::uint16_t DID_400D = 0x400D;
constexpr std::uint16_t DID_LENGTH_400D = 6;
constexpr std::uint16_t DID_F193 = 0xF193;
constexpr std::uint16_t DID_LENGTH_F193 = 9;
constexpr std::uint16_t DID_F195 = 0xF195;
constexpr std::uint16_t DID_LENGTH_F195 = 9;
constexpr std::uint16_t DID_F18C = 0xF18C;
constexpr std::uint16_t DID_LENGTH_F18C = 36;
constexpr std::uint16_t DID_F197 = 0xF197;
constexpr std::uint16_t DID_LENGTH_F197 = 10;
constexpr std::uint16_t DID_4007 = 0x4007;
constexpr std::uint16_t DID_LENGTH_4007 = 204;
constexpr std::uint16_t DID_4C0F = 0x4C0F ;
constexpr std::uint16_t DID_LENGTH_4C0F = 204;
constexpr std::uint16_t DID_470B = 0x470B;
constexpr std::uint16_t DID_LENGTH_470B = 14;
constexpr std::uint16_t DID_400F = 0x400F;
constexpr std::uint16_t DID_LENGTH_400F = 12;
constexpr std::uint16_t DID_4010 = 0x4010;
constexpr std::uint16_t DID_LENGTH_4010 = 12;
constexpr std::uint16_t DID_4011 = 0x4011;
constexpr std::uint16_t DID_LENGTH_4011 = 264;
constexpr std::uint16_t DID_0102 = 0x0102;
constexpr std::uint16_t DID_LENGTH_0102 = 19;
constexpr std::uint16_t DID_F091 = 0xF091;
constexpr std::uint16_t DID_LENGTH_F091 = 4096;

struct cust_DIDList
{
    std::uint16_t m_did_u16;
    std::uint16_t m_length_u16;
};

extern cust_DIDList g_didList[];
extern const size_t g_didListSize;

int findDIDIndex(std::uint16_t f_didValue_u16);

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

};

} // namespace diagapp

#endif
