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

// PRQA S 4117, 2642, 3722, 3010, 3003 EOF 
// 4117 # current unused variables will be updated later
// 2642 # Internal helper functions, not exposed via header. Order ensures definition before use within TU.
// 3722 # Pattern used for scoped initialization of const strategies. Avoids global namespace pollution. No runtime complexity impact.
// 3010 # Safe truncation. SID values (0x22, 0x2E, 0x31) are hardcoded and guaranteed to fit in target type per ISO 14229.
// 3003 # Will fix in the future release
namespace bosch {

namespace bsw {

namespace otaclient {

namespace checker {

CheckFunction MakeSessionCheck(const std::vector<uint8_t>& allowedSessions) {
    /* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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

// Not used now, can be used for program sequence check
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

namespace {

uint16_t ParseSubId(uint16_t sid, const CheckContext& ctx) {
    // Suppress unused variable warning if sid is truly not used in this simplified logic
    std::ignore = sid; 
    
    if (!ctx.hasData || ctx.reqDataLen == 0u) {
        return 0u;
    }

    uint8_t subByte = 0u;
    // add sub id for $38 service since other service will set subid in handler
    if (sid == 0x38u)
    {  
        subByte = ctx.reqDataPtr[0];
    }

    // Fix 3133: Avoid casting a complex expression. 
    // Cast the operand first, then perform bitwise operation with a typed literal.
    return static_cast<uint16_t>(subByte) & 0x007Fu;
}

ServiceCheckStrategy CreateStrategy(uint16_t id, const std::string& name) {
    ServiceCheckStrategy s{};
    s.serviceId = id;
    s.serviceName = name;
    return s;
}

} // namespace

UdsNrc ExecuteChecks(const ServiceCheckStrategy& strategy, CheckContext& ctx) {
    // service level check
    for (const auto& checkFn : strategy.globalChecks) {
        const UdsNrc result = checkFn(ctx);
        if (result != kNoError) {
            return result;
        }
    }

    // Check sub service
    if (ctx.identifiedSubId == 0u) {
        ctx.identifiedSubId = ParseSubId(strategy.serviceId, ctx);
    }
    
    const std::vector<CheckFunction>* pSpecificRules = nullptr;

    const auto it = strategy.subFunctionRules.find(ctx.identifiedSubId);
    if (it != strategy.subFunctionRules.end()) {
        pSpecificRules = &it->second;
    } else {

        pSpecificRules = &strategy.defaultSubFunctionRule;
    }

    for (const auto& checkFn : *pSpecificRules) {
        const UdsNrc result = checkFn(ctx);
        if (result != kNoError) {
            return result;
        }
    }

    return kNoError;
}

const std::vector<ServiceCheckStrategy> g_serviceStrategies = {
    
    // RoutineControl (SID 0x31)
    /* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x31u, "RoutineControl_Service");
        
        // Extract nested lambdas to local variables
        const auto functionalCheck = [](const CheckContext& ctx) -> UdsNrc {
            return ctx.isFunctionalRequest ? UdsNrc::kRequestOutOfRange : kNoError; 
        };
        
        const auto unknownRidCheck = [](const CheckContext&) -> UdsNrc {
            return UdsNrc::kRequestOutOfRange; 
        };

        strategy.globalChecks = {
            // can be updated by customer project
            MakeDataLengthCheck(0u, 4096u),
            // functional addressing check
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

        strategy.subFunctionRules[0xDD04u] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.subFunctionRules[0xDD0Fu] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.defaultSubFunctionRule = { unknownRidCheck };

        return strategy;
    }(),

    // ReadDataByIdentifier (SID 0x22)
    /* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x22u, "ReadDataByIdentifier_Service");
        
        // Extract nested lambda
        const auto unknownDidCheck = [](const CheckContext&) -> UdsNrc {
            return UdsNrc::kRequestOutOfRange; 
        };

        strategy.globalChecks = {
            // no reqdata, length is 0
            MakeDataLengthCheck(0, 0) 
        };

        strategy.subFunctionRules[0x198Du] = {
            MakeSessionCheck({0x01u, 0x02u, 0x03u}),
            MakeSecurityCheck(0x00u)
        };

        strategy.subFunctionRules[0xF0F0u] = {
            MakeSessionCheck({0x01u, 0x02u, 0x03u}),
            MakeSecurityCheck(0x00u)
        };

        strategy.subFunctionRules[0xF0F1u] = {
            MakeSessionCheck({0x01u, 0x02u, 0x03u}),
            MakeSecurityCheck(0x00u)
        };

        strategy.subFunctionRules[0xF0F3u] = {
            MakeSessionCheck({0x01u, 0x02u, 0x03u}),
            MakeSecurityCheck(0x00u)
        };

        strategy.subFunctionRules[0xF184u] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.subFunctionRules[0xF0F2u] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.defaultSubFunctionRule = { unknownDidCheck };

        return strategy;
    }(),

    // WriteDataByIdentifier (SID 0x2E)
    /* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x2Eu, "WriteDataByIdentifier_Service");
        
        // Extract nested lambda
        const auto unknownDidCheck = [](const CheckContext&) -> UdsNrc {
            return UdsNrc::kRequestOutOfRange; 
        };

        strategy.globalChecks = {
            // Length check not needed, will be handled by VRTE
        };

        strategy.subFunctionRules[0xF184u] = {
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.defaultSubFunctionRule = { unknownDidCheck };
        return strategy;
    }(),

    // RequestDownload (SID 0x34)
    /* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x34u, "RequestDownload_Service");

        const auto nosubfunctioncheck = [](const CheckContext&) -> UdsNrc {
            return kNoError; 
        };

        const auto businessLogicCheck = [](const CheckContext& ctx) -> UdsNrc {
            if (!ctx.hasData || ctx.reqDataLen < 2u) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }

            // ctx.reqDataPtr layout (ISO 14229-1):
            // [0] DataFormatIdentifier (compression/encryption)
            // DataFormatIdentifier can be checked here

            // [1] AddressAndLengthFormatIdentifier (high nibble = address bytes, low nibble = length bytes)
            const uint8_t fmtId = ctx.reqDataPtr[1];
            const uint8_t addrBytes = static_cast<uint8_t>((fmtId >> 4) & 0x0Fu);
            const uint8_t lenBytes = static_cast<uint8_t>(fmtId & 0x0Fu);
            // 44 means 4 bytes len + 4 bytes addr, can be updated by customer project
            if (lenBytes == 0 || addrBytes == 0 || lenBytes > 4 || addrBytes > 4) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }
            // check total length
            const size_t expectedMinLen = 2u + static_cast<size_t>(addrBytes) + static_cast<size_t>(lenBytes);
            if (ctx.reqDataLen < expectedMinLen) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }
            // get addr and length
            uint32_t startAddress = 0u;
            size_t offset = 2u;
            for (uint8_t i = 0u; i < addrBytes; ++i) {
                startAddress = (startAddress << 8) | ctx.reqDataPtr[offset + i];
            }

            uint32_t memorySize = 0;
            offset += addrBytes;
            for (uint8_t i = 0; i < lenBytes; ++i) {
                memorySize = (memorySize << 8) | ctx.reqDataPtr[offset + i];
            }
            // length should not be 0
            if (memorySize == 0) {
                return UdsNrc::kRequestOutOfRange;
            }
            // length Max Size check
            constexpr uint32_t kMaxDownloadSize = 0x20000000ULL; // 512 MB
            if (memorySize > kMaxDownloadSize) {
                return UdsNrc::kRequestOutOfRange;
            }
            // fixed Address check
            constexpr uint32_t kFixedStartAddress = 0x00140000u; 
            if (startAddress != kFixedStartAddress) {
                return UdsNrc::kRequestOutOfRange;
            }

            return kNoError;
        };

        strategy.globalChecks = {
            MakeDataLengthCheck(4u, 4096u),
            MakeSessionCheck({0x02u}),      
            MakeSecurityCheck(0x02u),
            businessLogicCheck
        };
        strategy.defaultSubFunctionRule = { nosubfunctioncheck };
        return strategy;
    }(),

    // TransferData (SID 0x36)
    /* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x36u, "TransferData_Service");

        const auto nosubfunctioncheck = [](const CheckContext&) -> UdsNrc {
            return kNoError; 
        };

        const auto transferDataLengthCheck = [](const CheckContext& ctx) -> UdsNrc {
            if (!ctx.hasData || ctx.reqDataLen < 1u || ctx.reqDataLen > 4194305u) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }

            // Download path (34 / 38 write modes) requires: blockSequenceCounter + payload.
            // Upload path (38 04) allows tester request with only blockSequenceCounter.
            if (ctx.transferDirection == TransferDirection::Download && ctx.reqDataLen < 2u) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }

            return kNoError;
        };

        strategy.globalChecks = {
            transferDataLengthCheck,
            MakeSessionCheck({0x02u}),      
            MakeSecurityCheck(0x02u)       
        };

        strategy.defaultSubFunctionRule = { nosubfunctioncheck };
        return strategy;
    }(),

    // ExitDownload (SID 0x37)
    /* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x37u, "ExitDownload_Service");

        const auto nosubfunctioncheck = [](const CheckContext&) -> UdsNrc {
            return kNoError; 
        };

        strategy.globalChecks = {
            MakeDataLengthCheck(0u, 0u),
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u)
        };

        strategy.defaultSubFunctionRule = { nosubfunctioncheck };
        return strategy;
    }(),

    // RequestTransferFile (SID 0x38)
    /* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    []() -> ServiceCheckStrategy {
        auto strategy = CreateStrategy(0x38u, "RequestTransferFile_Service");

        const auto nosubfunctioncheck = [](const CheckContext&) -> UdsNrc {
            return UdsNrc::kSubfunctionNotSupported; 
        };

        // Global Checks: Session & Security only.
        // Length checks are moved to SubFunction level because MoOP 01/03/06 vs 04 have different structures.
        strategy.globalChecks = {
            MakeDataLengthCheck(1u, 4096u),
        };

        // ==============================================================================
        // Payload Structure (requestData excludes SID):
        // [0]   MoOP (Mode of Operation)
        // [1-2] FPL (File Path Length) - Big Endian
        // [3..] FilePath (length = FPL)
        // [...] DFI (Data Format Identifier)
        // [...] FSL (File Size Length)
        // [...] FSUC (File Size Uncompressed)
        // [...] FSC (File Size Compressed)
        // ==============================================================================

        // --- Checkers for Write Operations (Mode 01: Add, 03: Replace, 06: Resume) ---
        
        // 1. NRC 0x13: Basic Message Length Check
        // Ensures we can safely read up to FSL byte without overflow.
        // Min Structure: MoOP(1) + FPL(2) + Path(0) + DFI(1) + FSL(1) = 5 bytes to read FSL value.
        // We add 1 more byte as a sanity check for at least 1 byte of file size data.
        const auto writeOpLengthCheck = [](const CheckContext& ctx) -> UdsNrc {
            constexpr size_t kAbsoluteMinLen = 6u; 
            if (!ctx.hasData || ctx.reqDataLen < kAbsoluteMinLen) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }
            return kNoError;
        };

        // 2. NRC 0x31: Internal Parameter Logic Check
        // Validates FPL, FSL consistency and FileSize ranges.
        const auto writeOpLogicCheck = [](const CheckContext& ctx) -> UdsNrc {
            // ctx.reqDataPtr[0] is MoOP (already matched by rule map)
            
            // Read FPL (Big Endian) from index 1 and 2
            if (ctx.reqDataLen < 3u) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }
            const uint16_t fpl = (static_cast<uint16_t>(ctx.reqDataPtr[1]) << 8u) | ctx.reqDataPtr[2];
            
            // Validate FPL range
            if (fpl == 0u || fpl > 255u) {
                return UdsNrc::kRequestOutOfRange;
            }

            // Calculate offset after FilePath
            // Offset = MoOP(1) + FPL(2) + Path(fpl)
            const size_t offsetAfterPath = 3u + fpl;
            
            // Check if DFI exists
            if (ctx.reqDataLen <= offsetAfterPath) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }

            // Offset of FSL
            const size_t offsetFSL = offsetAfterPath + 1u;
            if (ctx.reqDataLen <= offsetFSL) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }
            
            const uint8_t fsl = ctx.reqDataPtr[offsetFSL];

            // Validate FSL (Must be >0 and reasonable, e.g., <= 8 for uint64_t)
            if (fsl == 0u || fsl > 8u) {
                return UdsNrc::kRequestOutOfRange;
            }

            // Validate Total Length consistency
            // Required: CurrentOffset + FSL(byte) + FSUC(fsl bytes) + FSC(fsl bytes)
            const size_t expectedTotalLen = offsetFSL + 1u + (2u * static_cast<size_t>(fsl));
            
            if (ctx.reqDataLen < expectedTotalLen) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }

            // Parse File Size Uncompressed (FSUC) for range check
            uint64_t fileSizeUncompressed = 0;
            const size_t offsetFSUC = offsetFSL + 1u;
            
            for (uint8_t i = 0; i < fsl; ++i) {
                fileSizeUncompressed = (fileSizeUncompressed << 8) | ctx.reqDataPtr[offsetFSUC + i];
            }

            // Business Rule: File Size must not be 0
            if (fileSizeUncompressed == 0u) {
                return UdsNrc::kRequestOutOfRange;
            }

            // Business Rule: Max File Size Limit (Configurable)
            constexpr uint64_t kMaxAllowedFileSize = 0x20000000ULL; // 512 MB
            if (fileSizeUncompressed > kMaxAllowedFileSize) {
                return UdsNrc::kRequestOutOfRange;
            }

            return kNoError;
        };

        // --- Checkers for Read Operation (Mode 04: Read) ---
        // Structure: MoOP(1) + FPL(2) + Path(FPL) + DFI(1)
        
        const auto readOpLengthCheck = [](const CheckContext& ctx) -> UdsNrc {
            // Min: MoOP(1) + FPL(2) = 3 bytes to read FPL
            if (!ctx.hasData || ctx.reqDataLen < 3u) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }
            return kNoError;
        };

        const auto readOpLogicCheck = [](const CheckContext& ctx) -> UdsNrc {
            if (ctx.reqDataLen < 3u) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }

            const uint16_t fpl = (static_cast<uint16_t>(ctx.reqDataPtr[1]) << 8) | ctx.reqDataPtr[2];
            
            if (fpl == 0u || fpl > 255u) {
                return UdsNrc::kRequestOutOfRange;
            }

            // Expected: MoOP(1) + FPL(2) + Path(fpl) + DFI(1)
            const size_t expectedLen = 4u + fpl;

            // Read operation length must be exact
            if (ctx.reqDataLen != expectedLen) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }

            return kNoError;
        };

        // --- Checkers for Delete Operation (Mode 02: Delete) ---
        // Structure: MoOP(1) + FPL(2) + Path(FPL)
        const auto deleteOpLengthCheck = [](const CheckContext& ctx) -> UdsNrc {
            // Min: MoOP(1) + FPL(2) = 3 bytes to read FPL
            if (!ctx.hasData || ctx.reqDataLen < 3u) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }
            return kNoError;
        };

        const auto deleteOpLogicCheck = [](const CheckContext& ctx) -> UdsNrc {
            const uint16_t fpl = (static_cast<uint16_t>(ctx.reqDataPtr[1]) << 8u) | ctx.reqDataPtr[2];

            if (fpl == 0u || fpl > 255u) {
                return UdsNrc::kRequestOutOfRange;
            }

            // Expected exact length for delete mode (no DFI / file-size fields)
            const size_t expectedLen = 3u + static_cast<size_t>(fpl);
            if (ctx.reqDataLen != expectedLen) {
                return UdsNrc::kIncorrectMessageLengthOrInvalidFormat;
            }

            return kNoError;
        };

        // --- Mode 01: Add File ---
        strategy.subFunctionRules[0x01u] = {
            writeOpLengthCheck,  // NRC 0x13 
            MakeSessionCheck({0x02u}), // NRC 0x7F
            MakeSecurityCheck(0x02u), // NRC 0x33
            writeOpLogicCheck,   // NRC 0x31 
        };

        // --- Mode 02: Delete File ---
        strategy.subFunctionRules[0x02u] = {
            deleteOpLengthCheck,
            MakeSessionCheck({0x02u}), // NRC 0x7F
            MakeSecurityCheck(0x02u), // NRC 0x33
            deleteOpLogicCheck
        };

        // --- Mode 03: Replace File ---
        strategy.subFunctionRules[0x03u] = {
            writeOpLengthCheck,
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u),
            writeOpLogicCheck            
        };

        // --- Mode 06: Resume File ---
        strategy.subFunctionRules[0x06u] = {
            writeOpLengthCheck,
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u),
            writeOpLogicCheck
        };

        // --- Mode 04: Read File ---
        strategy.subFunctionRules[0x04u] = {
            readOpLengthCheck,   // NRC 0x13 if fail
            MakeSessionCheck({0x02u}),
            MakeSecurityCheck(0x02u),
            readOpLogicCheck,    // NRC 0x31 if fail
        };

        strategy.defaultSubFunctionRule = { nosubfunctioncheck };

        return strategy;
    }()
};

} // namespace checker
} // namespace otaclient
} // namespace bsw
} // namespace bosch
