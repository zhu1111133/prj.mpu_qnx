#ifndef LIBS_RB_DIAG_SRC_SECURITYACCESSAPPL_H_
#define LIBS_RB_DIAG_SRC_SECURITYACCESSAPPL_H_

//#include "CancellationHandlerTest.h"
#include <ara/diag/security_access.h>
#include <vector>
namespace ara {

namespace diag {

namespace swc1 {
// seed and key length
constexpr uint32_t SEEDKEY_LENGTH = 16U;

class SecurityAccessAppl
   : public ara::diag::SecurityAccess
{
public:
    SecurityAccessAppl( ara::core::String context );

    ~SecurityAccessAppl() override;

    ara::core::Future<ara::core::Span<std::uint8_t>> GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler ) override;

    ara::core::Future<KeyCompareResultType> CompareKey( ara::core::Span<const std::uint8_t> key, const ara::diag::MetaInfo& meta_info,
                                                                ara::diag::CancellationHandler cancellation_handler ) override;

private:
    std::vector<uint8_t> m_OEMSeed;
    std::vector<uint8_t> m_OEMKey;

    uint16_t m_getSeedCalled;
};

class SecurityAccessProg
   : public ara::diag::SecurityAccess
{
public:
    SecurityAccessProg( ara::core::String context );

    ~SecurityAccessProg() override;

    ara::core::Future<ara::core::Span<std::uint8_t>> GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler ) override;

    ara::core::Future<KeyCompareResultType> CompareKey( ara::core::Span<const std::uint8_t> key, const ara::diag::MetaInfo& meta_info,
                                                                ara::diag::CancellationHandler cancellation_handler ) override;
private:
    std::vector<uint8_t> m_OEMSeed_Lev3;
    std::vector<uint8_t> m_OEMKey_Lev3;

    uint16_t m_getSeedCalled_Lev3;
};

std::int32_t SendSecurityAccessRequestWithPolling(const uint8_t subfunc_to_request,
                                                  const std::vector<uint8_t>& request_data,
                                                  std::vector<uint8_t>& response_msg);

} // namespace swc1

} // namespace diag

} // namespace ara
#endif // include protection
