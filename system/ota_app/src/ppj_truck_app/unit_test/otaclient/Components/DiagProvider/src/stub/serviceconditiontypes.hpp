#ifndef SERVICECONDDITIONTYPE_HPP
#define SERVICECONDDITIONTYPE_HPP

#include "ota_ut_types.hpp"

namespace bosch {
namespace bsw {
namespace otaclient {
namespace checker {

using UdsNrc = ara::diag::DiagUdsNrcErrc;
constexpr UdsNrc kNoError = static_cast<UdsNrc>(0x00);

enum class TransferDirection : std::uint8_t {
    None = 0u,
    Download,
    Upload
};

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
    TransferDirection transferDirection{TransferDirection::None};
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
