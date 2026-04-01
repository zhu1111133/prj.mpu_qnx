#ifndef SERVICECONDDITIONTYPE_HPP
#define SERVICECONDDITIONTYPE_HPP

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace ara
{
namespace diag
{
enum class DiagUdsNrcErrc : std::uint8_t
{
    kServiceNotSupportedInActiveSession = 0x7F,
    kSecurityAccessDenied = 0x33,
    kIncorrectMessageLengthOrInvalidFormat = 0x13,
    kConditionsNotCorrect = 0x22,
    kSubfunctionNotSupported = 0x12,
    kRequestOutOfRange = 0x31,
};
}  // namespace diag
}  // namespace ara

namespace bosch {
namespace bsw {
namespace otaclient {
namespace checker {

using UdsNrc = ara::diag::DiagUdsNrcErrc;
constexpr UdsNrc kNoError = static_cast<UdsNrc>(0x00);

struct CheckContext {
    std::uint8_t currentSession{0};
    std::uint8_t currentSecLevel{0};
    bool hasData{false};
    std::size_t reqDataLen{0};
    const std::uint8_t* reqDataPtr{nullptr};
    std::uint32_t progStateMask{0};
    bool isFunctionalRequest{false};
    bool isSuppressPosRespMsgBitSet{false};
    void* platformSpecificData{nullptr};
    std::uint16_t identifiedSubId{0};
};

using CheckFunction = std::function<UdsNrc(const CheckContext& ctx)>;

struct ServiceCheckStrategy {
    std::uint16_t serviceId;
    std::string serviceName;
    std::vector<CheckFunction> globalChecks;
    std::unordered_map<std::uint16_t, std::vector<CheckFunction>> subFunctionRules;
    std::vector<CheckFunction> defaultSubFunctionRule;
};

extern const std::vector<ServiceCheckStrategy> g_serviceStrategies;

UdsNrc ExecuteChecks(const ServiceCheckStrategy& strategy, CheckContext& ctx);

CheckFunction MakeSessionCheck(const std::vector<std::uint8_t>& allowedSessions);
CheckFunction MakeSecurityCheck(std::uint8_t minLevel);
CheckFunction MakeSubFunctionCheck(const std::vector<std::uint8_t>& allowedSubFuncs);
CheckFunction MakeDataLengthCheck(std::size_t minLen, std::size_t maxLen);
CheckFunction MakeProgStateCheck(std::uint32_t allowedMask);

}  // namespace checker
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif