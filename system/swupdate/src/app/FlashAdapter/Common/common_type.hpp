
/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/FlashAdapter/Common/common_type.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       HHI2SGH
/// @version
/// @remarks

#ifndef COMMON_TYPE_HPP__
#define COMMON_TYPE_HPP__

#include "commonconst.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using EfuseStatus = enum class EfuseStatusDef : std::uint8_t {
    NONE_EFUSE = 0,
    EFUSE = 1,
};

enum class UpdaterPkgType : UInt8
{
    Normal = 0x00,
    BackUp = 0x01,
    BackUpParam = 0x02,
    Unknown = 0xFF,
};

enum class ArtifactType : UInt8
{
    Ethnet = 0x00,
    MasterMcu = 0x01,
    SlaveMcu = 0x02,
    Unknown = 0xFF,
};

struct Artifact
{
    ArtifactType artifactType;
    String artifactPath;  // whole path including working path
};

enum class McuPackageType : UInt8
{
    BootLoader = 0x01,
    App = 0x02,
    Parameter = 0x03,
    Unknown = 0xFF,
};

inline std::ostringstream& operator<<(std::ostringstream& out, ArtifactType type)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<ArtifactType, String> artifactTypeToStrMap{
        {ArtifactType::Ethnet, "Ethernet"},
        {ArtifactType::MasterMcu, "MasterMcu"},
        {ArtifactType::SlaveMcu, "SlaveMcu"},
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
        {"Ethernet", ArtifactType::Ethnet},
        {"MasterMcu", ArtifactType::MasterMcu},
        {"SlaveMcu", ArtifactType::SlaveMcu},
    };
    const auto& it = strToArtifactTypeMap.find(str);
    if (it != strToArtifactTypeMap.end()) {
        return it->second;
    }
    return ArtifactType::Unknown;
}

inline McuPackageType str2McuPackageType(const String& str)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<String, McuPackageType> strToMcuPackageTypeMap{
        {"0x01", McuPackageType::BootLoader},
        {"0x02", McuPackageType::App},
        {"0x03", McuPackageType::Parameter},
    };
    const auto& it = strToMcuPackageTypeMap.find(str);
    if (it != strToMcuPackageTypeMap.end()) {
        return it->second;
    }
    return McuPackageType::Unknown;
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
#endif  // COMMON_TYPE_HPP__
