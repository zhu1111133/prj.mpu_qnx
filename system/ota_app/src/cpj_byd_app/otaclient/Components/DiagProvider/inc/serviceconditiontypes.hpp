/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/ppj_fvg4_app/otaclient/Components/DiagProvider/inc/serviceconditiontypes.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2026
/// @author       XBE3SZH
/// @version
/// @remarks

#ifndef SERVICECONDDITIONTYPE_HPP
#define SERVICECONDDITIONTYPE_HPP

#include <vector>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <ara/diag/diag_uds_nrc_error_domain.h>


// PRQA S 1040 EOF 
// 1040 # This pragma is necessary to suppress a known false positive (-Wmaybe-uninitialized) from the QNX/GCC compiler regarding std::unordered_map internal implementation.

#ifdef __GNUC__
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif

namespace bosch {

namespace bsw {

namespace otaclient {

namespace checker {

using UdsNrc = ara::diag::DiagUdsNrcErrc;
constexpr UdsNrc kNoError = static_cast<UdsNrc>(0x00);
constexpr uint8_t PROGRAMMING_SESSION = 0x02;
constexpr uint8_t EXTENDED_SESSION = 0x02;
constexpr uint8_t NO_SECURITY_LEVEL = 0x00;
constexpr uint8_t SECURITY_LEVEL2 = 0x02;
constexpr uint16_t REQ_DATA_36_MIN = 0x2; // exclude SID 36, index + MIN 1
constexpr uint32_t REQ_DATA_36_MAX = 4194305u; // exclude SID 36, index + MAX 4M

enum class TransferDirection : uint8_t {
    None = 0u,
    Download,
    Upload
};

struct CheckContext {
    uint8_t currentSession{0};
    uint8_t currentSecLevel{0};
    bool hasData{false};
    size_t reqDataLen{0};
    const uint8_t* reqDataPtr{nullptr};
    uint32_t progStateMask{0}; 
    bool isFunctionalRequest{false};
    bool isSuppressPosRespMsgBitSet{false};
    void* platformSpecificData{nullptr};
    TransferDirection transferDirection{TransferDirection::None};
    // Add for sub-service check
    uint16_t identifiedSubId{0}; 
};

using CheckFunction = std::function<UdsNrc(const CheckContext& ctx)>;


struct ServiceCheckStrategy {
    uint16_t serviceId; // SID (e.g., 0x31, 0x22, 0x2E)
    std::string serviceName;
    
    // 1. Service level check
    std::vector<CheckFunction> globalChecks;
    
    // 2. SubFunction / RID / DID / $38 Mode
    std::unordered_map<uint16_t, std::vector<CheckFunction>> subFunctionRules;
    
    // 3. default
    std::vector<CheckFunction> defaultSubFunctionRule;
};

extern const std::vector<ServiceCheckStrategy> g_serviceStrategies;

UdsNrc ExecuteChecks(const ServiceCheckStrategy& strategy, CheckContext& ctx);

CheckFunction MakeSessionCheck(const std::vector<uint8_t>& allowedSessions);
CheckFunction MakeSecurityCheck(uint8_t minLevel);
CheckFunction MakeSubFunctionCheck(const std::vector<uint8_t>& allowedSubFuncs);
CheckFunction MakeDataLengthCheck(size_t minLen, size_t maxLen);
CheckFunction MakeProgStateCheck(uint32_t allowedMask);


} // namespace checker
} // namespace otaclient
} // namespace bsw
} // namespace bosch

#endif  //SERVICECONDDITIONTYPE_HPP
