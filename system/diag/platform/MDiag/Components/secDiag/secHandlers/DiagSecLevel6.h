#ifndef DIAG_SEC_LEVEL_6
#define DIAG_SEC_LEVEL_6

#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include <chrono>
#include <future>
#include <vector>

#include "ara/diag/security_access.h"

namespace Diag
{
namespace MDiag
{

class DiagSecLevel6: public ara::diag::SecurityAccess
{
private:

    static constexpr uint32_t SEC_LEV6_SEED_LENGTH = 16u;
    static constexpr uint32_t SEC_LEV = 6u;
public:
    explicit DiagSecLevel6(const ara::core::InstanceSpecifier& f_instance);
    DiagSecLevel6() = delete;

    ~DiagSecLevel6() noexcept override = default;

    DiagSecLevel6(const DiagSecLevel6&) = delete;
    DiagSecLevel6& operator=(const DiagSecLevel6&) = delete;

    // for SecurityAccess
    ara::core::Future<ara::core::Span<std::uint8_t>>
    GetSeed(ara::core::Span<const std::uint8_t> securityAccessDataRecord, const ara::diag::MetaInfo& metaInfo,
            ara::diag::CancellationHandler cancellationHandler ) override;

    ara::core::Future<ara::diag::KeyCompareResultType>
    CompareKey(ara::core::Span<const std::uint8_t> key,const ara::diag::MetaInfo& metaInfo,
               ara::diag::CancellationHandler cancellationHandler ) override;
private:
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
};

}   // end of namespace MDiag
}   // end of namespace Diag

#endif
