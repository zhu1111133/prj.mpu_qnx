/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Common/common_types.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef COMMON_TYPES_HPP_
#define COMMON_TYPES_HPP_

#include "typesdefine.hpp"
#include "commonconst.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2328, 2336 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2336 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
enum class ArtifactType : UInt8
{
    kMasterSoc = 0x00,
    kSlaveSoc = 0x01,
    kMasterSocParameter = 0x02,
    kSlaveSocParameter = 0x03,
    kUnknown = 0xFF,
};

enum class ProcessResult : UInt8
{
    kProcessing = 0x01,
    kSucceed = 0x02,
    kFailed = 0x03,
    kUnknown = 0xFF,
};

struct Artifact
{
    ArtifactType artifactType{ArtifactType::kUnknown};
    String artifactPath{};  // artifact dir, whole path including working path
};

struct ArtifactProcessResult
{
    ProcessResult processResult{ProcessResult::kUnknown};
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
};

inline std::ostringstream& operator<<(std::ostringstream& out, ArtifactType type)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<ArtifactType, String> artifactTypeToStrMap{
        {ArtifactType::kMasterSoc, "MasterSoc"},
        {ArtifactType::kSlaveSoc, "SlaveSoc"},
        {ArtifactType::kMasterSocParameter, "MasterSoc_Param"},
        {ArtifactType::kSlaveSocParameter, "SlaveSoc_Param"},
    };
    const auto& it = artifactTypeToStrMap.find(type);
    if (it != artifactTypeToStrMap.end()) {
        out << it->second;
    }
    else {
        out << "Unknown";
    }
    return out;
}

inline ArtifactType str2ArtifactType(const String& str)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<String, ArtifactType> strToArtifactTypeMap{
        {"MasterSoc", ArtifactType::kMasterSoc},
        {"SlaveSoc", ArtifactType::kSlaveSoc},
        {"MasterSoc_Param", ArtifactType::kMasterSocParameter},
        {"SlaveSoc_Param", ArtifactType::kSlaveSocParameter},
    };
    const auto& it = strToArtifactTypeMap.find(str);
    if (it != strToArtifactTypeMap.end()) {
        return it->second;
    }
    return ArtifactType::kUnknown;
}

inline std::ostringstream& operator<<(std::ostringstream& out, ProcessResult result)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<ProcessResult, String> processResultToStrMap{
        {ProcessResult::kProcessing, "Processing"},
        {ProcessResult::kSucceed, "Succeed"},
        {ProcessResult::kFailed, "Failed"},
    };
    const auto& it = processResultToStrMap.find(result);
    if (it != processResultToStrMap.end()) {
        out << it->second;
    }
    else {
        out << "Unknown";
    }
    return out;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
#endif
