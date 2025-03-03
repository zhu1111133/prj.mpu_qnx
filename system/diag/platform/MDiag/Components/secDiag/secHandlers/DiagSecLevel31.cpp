/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "DiagSecLevel31.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "DiagType.h"
#include "Dispatcher.h"
#include "DiagLog.h"
#include "DiagUtilities.h"
#include "DiagSecurityClient.h"

using Diag::MDiag::DiagSecLevel31;
using diag::rbcommon::proxy::DiagSecurityClient;

DiagSecLevel31::DiagSecLevel31(const ara::core::InstanceSpecifier& f_instance)
    : ara::diag::SecurityAccess{std::move(f_instance)}
    , m_promise{}
    , mResponseV()
{
    // First Initialize logging
    DIAG_LOG_I << "AppDiag InitLogging SEC_DIAG Class SEC_DIAG_LVL31";
}

ara::core::Future<ara::core::Span<std::uint8_t>>
DiagSecLevel31::GetSeed(ara::core::Span<const std::uint8_t> securityAccessDataRecord, const ara::diag::MetaInfo& metaInfo,  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                        ara::diag::CancellationHandler cancellationHandler)                                                 /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    std::ignore = securityAccessDataRecord;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    DIAG_LOG_I << "GetSeed(): Method begin";

    ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise;
    std::vector<uint8_t> resp = {};

    DiagSecurityClient::getInstance().GetRBChallenge(resp);

    if(resp.empty())
    {
        DIAG_LOG_E <<"GetSeed size is 0";
        promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
    }
    else
    {
        DIAG_LOG_I << "GetSeed(): seed size"<< resp.size();
        if (resp.size() < SEC_SEED61_LENGTH)
        {
            // fill default value
            std::ignore = resp.insert(resp.cend(), SEC_SEED61_LENGTH - resp.size(), 0x00u);
        }
        std::ignore = setResponseData(resp);
        promise.set_value(mResponseV);
    }

    return promise.get_future();
}

ara::core::Future<ara::diag::KeyCompareResultType>
DiagSecLevel31::CompareKey(ara::core::Span<const std::uint8_t> key, const ara::diag::MetaInfo& metaInfo,    /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                           ara::diag::CancellationHandler cancellationHandler)                              /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    DIAG_LOG_I << "CompareKey(): Method begin";

    ara::core::Promise<ara::diag::KeyCompareResultType, ara::core::ErrorCode> promise;
    const std::vector<uint8_t> verify_key(key.begin(), key.end());
    uint8_t resp = 0xff;

    DiagSecurityClient::getInstance().VerifyRBResponse(verify_key, resp);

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
