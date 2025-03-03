#ifndef DIAG_SEC_LEVEL_31
#define DIAG_SEC_LEVEL_31

#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include <chrono>
#include <future>
#include <vector>

#include "ara/diag/security_access.h"
#include "PromiseNoException.h"
#include "DiagSecurityClient.h"

namespace Diag
{
namespace MDiag
{

class DiagSecLevel31 : public ara::diag::SecurityAccess
{
private:
    static constexpr uint8_t SEC_SEED61_LENGTH = 162u;

    PromiseNoException<ara::core::Span<std::uint8_t>> m_promise;

    std::vector<uint8_t> mResponseV;
    bool setResponseData(std::vector<uint8_t>& resp)
    {
        bool retVal{false};
        mResponseV.clear();
        if(0u != resp.size())
        {
            mResponseV.assign(resp.begin(), resp.end());
            retVal = true;
        }
        return retVal;
    }

    // int32_t vProcessMessage(std::tuple<uint8_t, uint8_t, uint16_t>& msgId, std::vector<uint8_t>& req, std::vector<uint8_t>& response);
public:
    explicit DiagSecLevel31(const ara::core::InstanceSpecifier& f_instance);
    DiagSecLevel31() = delete;

    ~DiagSecLevel31() noexcept override = default;

    // for SecurityAccess
    ara::core::Future<ara::core::Span<std::uint8_t>>
    GetSeed(ara::core::Span<const std::uint8_t> securityAccessDataRecord, const ara::diag::MetaInfo& metaInfo,
            ara::diag::CancellationHandler cancellationHandler ) override;

    ara::core::Future<ara::diag::KeyCompareResultType>
    CompareKey(ara::core::Span<const std::uint8_t> key,const ara::diag::MetaInfo& metaInfo,
               ara::diag::CancellationHandler cancellationHandler ) override;

    static bool ResponseSecInfo(void* refPtr, uint8_t sub_fun, std::vector<uint8_t> data);
};

}   // end of namespace MDiag
}   // end of namespace Diag

#endif
