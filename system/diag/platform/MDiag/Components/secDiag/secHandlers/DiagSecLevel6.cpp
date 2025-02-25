/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "DiagSecLevel6.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "DiagLog.h"
#include "DiagSecurityClient.h"

using Diag::MDiag::DiagSecLevel6;
using diag::rbcommon::proxy::DiagSecurityClient;

DiagSecLevel6::DiagSecLevel6(const ara::core::InstanceSpecifier& f_instance)
    : ara::diag::SecurityAccess(std::move(f_instance))
    , mResponseV()
{
    DIAG_LOG_I<< "AppDiag InitLogging SEC_DIAG Class SEC_DIAG_LVL6";
}

ara::core::Future<ara::core::Span<std::uint8_t>>
DiagSecLevel6::GetSeed(ara::core::Span<const std::uint8_t> securityAccessDataRecord, const ara::diag::MetaInfo& metaInfo,   /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                       ara::diag::CancellationHandler cancellationHandler)                                                  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    static_cast<void>(securityAccessDataRecord);
    static_cast<void>(metaInfo);
    static_cast<void>(cancellationHandler);

    DIAG_LOG_I<< "GetSeed(): Method begin";

    ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise;
    std::vector<uint8_t> resp = {};

    DiagSecurityClient::getInstance().GetSeed(SEC_LEV6_SEED_LENGTH, resp);

    if(resp.empty())
    {
        DIAG_LOG_E <<"GetSeed size is 0";
        promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
    }
    else
    {
        std::ignore = setResponseData(resp);
        promise.set_value(mResponseV);   
    }

    return promise.get_future();
}

ara::core::Future<ara::diag::KeyCompareResultType>
DiagSecLevel6::CompareKey(ara::core::Span<const std::uint8_t> key, const ara::diag::MetaInfo& metaInfo, /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                          ara::diag::CancellationHandler cancellationHandler)                           /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    static_cast<void>(metaInfo);
    static_cast<void>(cancellationHandler);

    DIAG_LOG_I << "CompareKey(): Method begin";

    ara::core::Promise<ara::diag::KeyCompareResultType, ara::core::ErrorCode> promise;

    std::vector<uint8_t> verify_key = {};
    verify_key.push_back(SEC_LEV);
    verify_key.insert(verify_key.end(), key.cbegin(), key.cend());
    uint8_t resp = 0xffu;

    DiagSecurityClient::getInstance().SecAccVerify(verify_key, resp);

    if (0 == resp)
    {
        DIAG_LOG_I<< "CompareKey(): Verified success";
        promise.set_value(ara::diag::KeyCompareResultType::kKeyValid);
    }
    else
    {
        DIAG_LOG_I << "CompareKey(): Verified failed invalid key";
        promise.SetError(ara::diag::DiagUdsNrcErrc::kInvalidKey);
    }

    return promise.get_future();
}
