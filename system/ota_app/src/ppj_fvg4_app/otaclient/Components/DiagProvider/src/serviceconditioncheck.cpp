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

/// @file         src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2026
/// @author       XBE3SZH
/// @version
/// @remarks

#include "serviceconditiontypes.hpp"
#include <algorithm>
#include <vector>
#include <string>
#include <unordered_map>

// PRQA S 4117, 2642, 3722, 3010 EOF 
// 4117 # current unused variables will be updated later
// 2642 # Internal helper functions, not exposed via header. Order ensures definition before use within TU.
// 3722 # Pattern used for scoped initialization of const strategies. Avoids global namespace pollution. No runtime complexity impact.
// 3010 # Safe truncation. SID values (0x22, 0x2E, 0x31) are hardcoded and guaranteed to fit in target type per ISO 14229.
namespace bosch {

namespace bsw {

namespace otaclient {

namespace checker {

CheckFunction MakeSessionCheck(const std::vector<uint8_t>& allowedSessions) {
    return [allowedSessions](const CheckContext& ctx) -> UdsNrc {
        if (allowedSessions.empty()) {
            return kNoError;
        }
        // Fix 4117: Declare loop variable as const since it is not modified
        for (const uint8_t s : allowedSessions) {
            if (s == ctx.currentSession) {
                return kNoError;
            }
        }
        return UdsNrc::kServiceNotSupportedInActiveSession;
    };
}

CheckFunction MakeSecurityCheck(uint8_t minLevel) {
    return [minLevel](const CheckContext& ctx) -> UdsNrc {
        if (ctx.currentSecLevel >= minLevel) {
            return kNoError;
        }
        return UdsNrc::kSecurityAccessDenied;
    };
}

CheckFunction MakeDataLengthCheck(size_t minLen, size_t maxLen) {
    return [minLen, maxLen](const CheckContext& ctx) -> UdsNrc {
        if (ctx.reqDataLen >= minLen && ctx.reqDataLen <= maxLen) {
            return kNoError;
        }
        return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
    };
}

CheckFunction MakeProgStateCheck(uint32_t allowedMask) {
    return [allowedMask](const CheckContext& ctx) -> UdsNrc {
        if (allowedMask == 0xFFFFFFFFu) {
            return kNoError;
        }
        // Fix 3008 ensured by allowedMask being uint32_t and literal having 'u'
        if ((ctx.progStateMask & allowedMask) != 0u) {
            return kNoError;
        }
        return UdsNrc::kConditionsNotCorrect;
    };
}

uint16_t ParseSubId(uint16_t sid, const CheckContext& ctx) {
    // Suppress unused variable warning if sid is truly not used in this simplified logic
    std::ignore = sid; 
    
    if (!ctx.hasData || ctx.reqDataLen == 0u) {
        return 0u;
    }
    
    const uint8_t subByte = ctx.reqDataPtr[0];
    
    // Fix 3133: Avoid casting a complex expression. 
    // Cast the operand first, then perform bitwise operation with a typed literal.
    return static_cast<uint16_t>(subByte) & 0x007Fu;
}

UdsNrc ExecuteChecks(const ServiceCheckStrategy& strategy, CheckContext& ctx) {
    // service level check
    for (const auto& checkFn : strategy.globalChecks) {
        UdsNrc result = checkFn(ctx);
        if (result != kNoError) {
            return result;
        }
    }

    // Check sub service
    if (ctx.identifiedSubId == 0u) {
        ctx.identifiedSubId = ParseSubId(strategy.serviceId, ctx);
    }
    
    const std::vector<CheckFunction>* pSpecificRules = nullptr;

    auto it = strategy.subFunctionRules.find(ctx.identifiedSubId);
    if (it != strategy.subFunctionRules.end()) {
        pSpecificRules = &it->second;
    } else {

        pSpecificRules = &strategy.defaultSubFunctionRule;
    }

    for (const auto& checkFn : *pSpecificRules) {
        UdsNrc result = checkFn(ctx);
        if (result != kNoError) {
            return result;
        }
    }

    return kNoError;
}

ServiceCheckStrategy CreateStrategy(uint16_t id, const std::string& name) {
    ServiceCheckStrategy s{}; 
    s.serviceId = id;
    s.serviceName = name;
    return s;
}

const std::vector<ServiceCheckStrategy> g_serviceStrategies = {
    
    // RoutineControl (SID 0x31)
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x31u, "RoutineControl_Service");
        
        // Extract nested lambdas to local variables
        auto functionalCheck = [](const CheckContext& ctx) -> UdsNrc {
            return ctx.isFunctionalRequest ? UdsNrc::kRequestOutOfRange : kNoError; 
        };
        
        auto unknownRidCheck = [](const CheckContext&) -> UdsNrc { 
            return UdsNrc::kSubfunctionNotSupported; 
        };

        strategy.globalChecks = {
            MakeDataLengthCheck(0u, 4096u),
            functionalCheck // Use variable instead of inline lambda
        };

        strategy.subFunctionRules[0xFF01u] = {
            MakeSessionCheck({0x01u, 0x02u, 0x03u}),
            MakeSecurityCheck(0x00u)
        };

        strategy.subFunctionRules[0xDD02u] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.subFunctionRules[0xDD03u] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.defaultSubFunctionRule = { unknownRidCheck };

        return strategy;
    }(),

    // ReadDataByIdentifier (SID 0x22)
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x22u, "ReadDataByIdentifier_Service");
        
        // Extract nested lambda
        auto unknownDidCheck = [](const CheckContext&) -> UdsNrc { 
            return UdsNrc::kRequestOutOfRange; 
        };

        strategy.globalChecks = {
            MakeDataLengthCheck(2u, 2u) 
        };

        strategy.subFunctionRules[0xF0F0u] = {
            MakeSessionCheck({0x01u, 0x02u, 0x03u}),
            MakeSecurityCheck(0x00u)
        };

        strategy.subFunctionRules[0xF0F2u] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.defaultSubFunctionRule = { unknownDidCheck };

        return strategy;
    }(),

    // WriteDataByIdentifier (SID 0x2E)
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x2Eu, "WriteDataByIdentifier_Service");
        
        // Extract nested lambda
        auto unknownDidCheck = [](const CheckContext&) -> UdsNrc { 
            return UdsNrc::kRequestOutOfRange; 
        };

        strategy.globalChecks = {
            MakeDataLengthCheck(3u, 255u) 
        };

        strategy.subFunctionRules[0xF184u] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.defaultSubFunctionRule = { unknownDidCheck };

        return strategy;
    }()
};

} // namespace checker
} // namespace otaclient
} // namespace bsw
} // namespace bosch
