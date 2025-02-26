//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef KSP_DEPLOYMENTUTIL_HPP
#define KSP_DEPLOYMENTUTIL_HPP

#include "ksp/IKeyStorageProvider.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{

inline constexpr bool operator==(const ksp::IKeyStorageProvider::CryptoObjectContainerProps& lhs,
                                const ksp::IKeyStorageProvider::CryptoObjectContainerProps& rhs) noexcept
{
    return (lhs.DeploymentType == rhs.DeploymentType) &&
        (lhs.Format == rhs.Format) && (lhs.TargetProvider == rhs.TargetProvider);
}

inline constexpr bool ComparePropsWithUnEqualFormat(const ksp::IKeyStorageProvider::CryptoObjectContainerProps &lhs,
                const ksp::IKeyStorageProvider::CryptoObjectContainerProps &rhs,
                ksp::CryptoMaterialEncodingFormat format = ksp::CryptoMaterialEncodingFormat::UNDEFINED) noexcept
{
    return (lhs.DeploymentType == rhs.DeploymentType) &&
        (lhs.Format != format) && (lhs.TargetProvider == rhs.TargetProvider);
}

inline constexpr bool ComparePropsWithSetFormat(const ksp::IKeyStorageProvider::CryptoObjectContainerProps &lhs,
                const ksp::IKeyStorageProvider::CryptoObjectContainerProps &rhs,
                ksp::CryptoMaterialEncodingFormat format = ksp::CryptoMaterialEncodingFormat::UNDEFINED) noexcept
{
    return (lhs.DeploymentType == rhs.DeploymentType) &&
        (lhs.Format == format) && (lhs.TargetProvider == rhs.TargetProvider);
}

inline constexpr bool ComparePropsWithAdditionalFormat(const ksp::IKeyStorageProvider::CryptoObjectContainerProps &lhs,
                const ksp::IKeyStorageProvider::CryptoObjectContainerProps &rhs,
                ksp::CryptoMaterialEncodingFormat format = ksp::CryptoMaterialEncodingFormat::UNDEFINED) noexcept
{
    return ((lhs == rhs) || (ComparePropsWithSetFormat(lhs, rhs, format)));
}

inline constexpr bool isPlainTextEncodingFormats(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& props) noexcept
{
    return ((props.Format == ksp::CryptoMaterialEncodingFormat::RAW) ||
            (props.Format == ksp::CryptoMaterialEncodingFormat::PEM) ||
            (props.Format == ksp::CryptoMaterialEncodingFormat::DER));
}

inline constexpr bool isFileSystemSupportedEncodingFormats(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& props) noexcept
{
    return (isPlainTextEncodingFormats(props) ||
            ((props.Format == ksp::CryptoMaterialEncodingFormat::CUSTOM) &&
             (props.DeploymentType == ksp::KeyDeploymentType::FILESYSTEM)));
}

inline constexpr bool isHardwareCustomEncodingFormat(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& props) noexcept
{
    return ((props.Format == ksp::CryptoMaterialEncodingFormat::CUSTOM) &&
            (props.DeploymentType == ksp::KeyDeploymentType::HARDWARE));
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
