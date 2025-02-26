#include "x509/CertificateHandler.hpp"

#include <cstdint>

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace x509
{
CertificateHandler::CertificateHandler(ipc::Connection& comClient): mComClient(comClient)
{
}

const core::Result<void> CertificateHandler::ReleaseCertInterface(const uint32_t handle) const
{
    LOG_INFO << "ReleaseCertInterface HandleId:" << handle;
#if 0
    //SEM: mComClient is a reference and can therefore never be NULL. Compiler complains that it knows this and goes into a sulk..
    if (&mComClient == nullptr)
    {
        LOG_ERROR << "Com client not initialized";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
#endif
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);

    if (!send({ipc::ReqID::X509CloseCertInterface}))
    {
        LOG_ERROR << "Send and Recv Req failed!";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    return {};
}

bool CertificateHandler::send(const ipc::IPCRequest req) const
{
    if (!mComClient.Send(&req, sizeof(req)))
    {
        LOG_ERROR << "Send failed";
        return false;
    }

    ipc::IPCResponse rsp{};
    size_t rspSize{sizeof(rsp)};
    if (!mComClient.Recv(&rsp, rspSize))
    {
        LOG_ERROR << "recv failed";
        return false;
    }

    if (rsp.returnCode != ipc::IPCReturnCode::NO_ERROR)
    {
        // RULECHECKER_comment(2, 3, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        LOG_ERROR << "Return code nok: reqId=%s returnCode= " << 
                   ipc::ReqID_toString(req.reqId) << 
                   static_cast<unsigned short>(rsp.returnCode);
        return false;
    }

    return true;
}

// clang-format off
// RULECHECKER_comment(3, 4, check_max_parameters, "Cannot reduce the number of parameters", true)
// clang-format on
ara::core::Result<core::Vector<core::Byte>>
CertificateHandler::ExportPublicly(const uint32_t handle,
                                    Serializable::FormatId formatId,
                                    ReadOnlyMemRegion serialNumber,
                                    const X509DN& issuerDn) const noexcept
{
    ipc::CryptoDataType* obj {mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "object not initialized";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kRuntimeFault);
    }

    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);;
    obj->Id_3 = formatId;
    
    obj->certAttr.serialNumberSize = serialNumber.size();
    static_cast<void>(memcpy(obj->certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size()));
 
    auto issuerDnStringResult = issuerDn.GetDnString();
    obj->certAttr.issuerDnSize = issuerDnStringResult.Value().length();
    static_cast<void>(memcpy(obj->certAttr.issuerDn.data(),
                             issuerDnStringResult.Value().data(),
                             issuerDnStringResult.Value().size()));
                             
    ipc::IPCRequest req{ipc::ReqID::ExportPublicly};
    if (!send(req))
    {
        LOG_ERROR << "Send failed!";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kRuntimeFault);
    }
    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(obj->ErrorCode);
    }

    core::Vector<core::Byte> result{};
    result.resize(obj->buffType.inOutSz_1);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    util::safemem::Copy(result,
                        core::Span<uint8_t>{obj->buffType.inOut_1},
                        obj->buffType.inOutSz_1);

    return {result};

}


} // namespace x509
} // namespace crypto
} // namespace ara
