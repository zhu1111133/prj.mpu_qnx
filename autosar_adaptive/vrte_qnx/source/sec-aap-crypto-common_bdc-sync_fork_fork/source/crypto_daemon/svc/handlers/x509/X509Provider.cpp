//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#include "X509Provider.hpp"

#include "CryptoLog.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/optional.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "certificates/CertificateContainerFactory.hpp"

using namespace ara::crypto::ipc;

namespace svc
{
namespace crypto
{
namespace handlers
{

static ara::core::Result<ara::core::InstanceSpecifier>
ConvertToInstanceSpecifier(std::uint8_t* instSpecPtr, size_t instSpecSize)
{
    // RULECHECKER_comment(1, 1, check_reinterpret_cast, "This is necessary because instSpecPtr is located in the IPC memory. This is safe, because the structure used in IPC to share data between daemon and library side, CryptoDataType, contains POD.", true)
    ara::core::StringView sv{reinterpret_cast<const char*>(instSpecPtr), instSpecSize};

    if ((instSpecPtr == nullptr) || (instSpecSize == 0U))
    {
        LOG_ERROR << "wrong buffer, no instance specifier data";
        return ara::core::Result<ara::core::InstanceSpecifier>::FromError(
            ara::crypto::CryptoErrc::kAccessViolation);
    }
    // buffer might not be null-terminated, use c_str from string copy
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - cannot avoid pointer arithmetic
    LOG_INFO << "instanceSpecifier.data():" << std::string{instSpecPtr, instSpecPtr + instSpecSize};
    LOG_INFO << "instanceSpecifier.size():" << instSpecSize;

    return ara::core::Result<ara::core::InstanceSpecifier>::FromValue(
        ara::core::InstanceSpecifier{sv});
}

X509Provider::X509Provider(certstore::ICertificateContainer& container, CryptoDataType* shmObj):
    Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj},
    mCertContainerRef(container)
{
}

/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, \
"IPCRequest is a struct which might change in future development", true) */
IPCReturnCode X509Provider::handleClientRequest(const IPCRequest req)
{
    IPCReturnCode returnCode{};

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    switch (req.reqId)
    {
    case ReqID::X509ParseCertificate:
    {
        returnCode = handleX509ParseCertificate();
        break;
    }

    case ReqID::X509ProviderImport:
    {
        returnCode = handleX509ProviderImport();
        break;
    }

    case ReqID::X509ProviderImportVolatile:
    {
        returnCode = handleX509ProviderImportVolatile();
        break;
    }

    case ReqID::X509ProviderLoadCertificate:
    {
        returnCode = handleX509ProviderLoadCertificate();
        break;
    }

    case ReqID::X509ProviderCleanupVolatileStorage:
    {
        returnCode = handleX509ProviderCleanupVolatileStorage();
        break;
    }

    case ReqID::X509ProviderRemove:
    {
        returnCode = handleX509ProviderRemove();
        break;
    }

    case ReqID::X509FindCertBySN:
    {
        returnCode = handleX509FindCertBySN();
        break;
    }
    case ReqID::X509VerifyCert:
    {
        returnCode = handleX509VerifyCert();
        break;
    }
    case ReqID::X509FindCertByDn:
    case ReqID::X509FindCertByKeyId:
    {
        mShmObj->ErrorCode = ara::crypto::CryptoErrc::kUnsupported;
        returnCode = IPCReturnCode::NO_ERROR;
        break;
    }
    case ReqID::X509ParseCertificateExtension:
    {
        returnCode = handleX509ParseCustomCertExtensions();
        break;
    }
    default:
    {
        LOG_ERROR << "Unknown request operation:" << ReqID_toString(req.reqId);
        mShmObj->ErrorCode = ara::crypto::CryptoErrc::kRuntimeFault;
        returnCode = IPCReturnCode::DAEMON_UNKNOWN_REQ;
        break;
    }
    }
    return returnCode;
}

IPCReturnCode X509Provider::handleX509ParseCertificate()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto requestRes = mCertContainerRef.ParseCertificate(
        ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                       mShmObj->buffType.inOutSz_1},
        mShmObj->certAttr,
        mShmObj->KeyHandleId);
    if (!requestRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
    }
    return IPCReturnCode::NO_ERROR;
}

IPCReturnCode X509Provider::handleX509ProviderImport()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto instSpecRes =
        ConvertToInstanceSpecifier(mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOutSz_2);
    if (!instSpecRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(instSpecRes.Error().Value());
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto requestRes =
            mCertContainerRef.ImportPersistent(instSpecRes.Value(), mShmObj->KeyHandleId);
        if (!requestRes.HasValue())
        {
            mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
        }
    }
    return IPCReturnCode::NO_ERROR;
}

IPCReturnCode X509Provider::handleX509ProviderImportVolatile()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto requestRes = mCertContainerRef.ImportVolatile(mShmObj->KeyHandleId);

    if (!requestRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
    }
    return IPCReturnCode::NO_ERROR;
}

IPCReturnCode X509Provider::handleX509ProviderLoadCertificate()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto instSpecRes =
        ConvertToInstanceSpecifier(mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1);
    if (!instSpecRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(instSpecRes.Error().Value());
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto requestRes = mCertContainerRef.LoadCertificate(instSpecRes.Value(),
                                                            mShmObj->certAttr,
                                                            mShmObj->KeyHandleId);
        if (!requestRes.HasValue())
        {
            mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
        }
    }
    // ToDo: Is root status has to be set for load/(parse?)cert, and then used as root for
    // validation.
    return IPCReturnCode::NO_ERROR;
}

IPCReturnCode X509Provider::handleX509ProviderCleanupVolatileStorage()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto requestRes = mCertContainerRef.CleanupVolatileStorage();

    if (!requestRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
    }
    return IPCReturnCode::NO_ERROR;
}

IPCReturnCode X509Provider::handleX509ProviderRemove()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto requestRes = mCertContainerRef.Remove(mShmObj->KeyHandleId, mShmObj->flag_1);

    if (!requestRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
    }
    else
    {
        mShmObj->flag_1 = requestRes.Value();
    }
    return IPCReturnCode::NO_ERROR;
}

IPCReturnCode X509Provider::handleX509FindCertBySN()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto requestRes = mCertContainerRef.FindCertBySn(mShmObj->certAttr, mShmObj->KeyHandleId);

    if (!requestRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
    }
    return IPCReturnCode::NO_ERROR;
}

IPCReturnCode X509Provider::handleX509VerifyCert()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto requestRes = mCertContainerRef.VerifyCert(mShmObj->KeyHandleId, mShmObj->RefKeyHandleId, mShmObj->flag_1, mShmObj->time_1, mShmObj->time_2);
    if (!requestRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
    }
    else
    {
        switch (requestRes.Value())
        {
        case ara::crypto::x509::Certificate::Status::kValid:
        case ara::crypto::x509::Certificate::Status::kInvalid:
        case ara::crypto::x509::Certificate::Status::kNoTrust:
        case ara::crypto::x509::Certificate::Status::kExpired:
        case ara::crypto::x509::Certificate::Status::kFuture:
        {
            // not really an error, but the verification status. store it.
            mShmObj->certAttr.certStatus = static_cast<uint8_t>(requestRes.Value());
            break;
        }
        case ara::crypto::x509::Certificate::Status::kUnknown:
        default:
            // something went wrong during verification process
            mShmObj->certAttr.certStatus = static_cast<uint8_t>(requestRes.Value());
            mShmObj->ErrorCode = ara::crypto::CryptoErrc::kRuntimeFault;
            break;
        }
    }
    mShmObj->flag_1 = 0;
    mShmObj->time_1 = 0;
    return IPCReturnCode::NO_ERROR;
}

IPCReturnCode X509Provider::handleX509ParseCustomCertExtensions()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto requestRes = mCertContainerRef.ParseCustomCertExtensions(mShmObj->KeyHandleId, mShmObj->buffType);
    if (!requestRes.HasValue())
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(requestRes.Error().Value());
    }
    return IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
