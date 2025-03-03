//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility model or design.
//
//*********************************************************************************************************************
/// @file      FVMImplStub.cpp
/// @brief	   Stub file for FVMImpl class
/// @author    VRTE security team
/// @copyright 2021
///

#include <FVMImplMock.hpp>

namespace ara
{
namespace com
{
namespace secoc
{

FVMImplMock* FVMImplMock::s_pFvmImplMock = nullptr;

ara::core::Result<void> FVMImpl::Initialize() noexcept
{
    if (FVMImplMock::s_pFvmImplMock != nullptr)
        return FVMImplMock::s_pFvmImplMock->Initialize();
    return ara::core::Result<void>();
}

ara::core::Result<FVContainer, SecOcFvmErrc>
FVMImpl::GetTxFreshness(std::uint16_t freshnessValueId) noexcept
{
    return FVMImplMock::s_pFvmImplMock->GetTxFreshness(freshnessValueId);
}

ara::core::Result<FVContainer, SecOcFvmErrc>
FVMImpl::GetRxFreshness(std::uint16_t freshnessValueId,
                        const FVContainer& txFreshnessValue,
                        std::uint16_t authVerifyAttempts) noexcept

{
    return FVMImplMock::s_pFvmImplMock->GetRxFreshness(freshnessValueId,
                                                       txFreshnessValue,
                                                       authVerifyAttempts);
}

ara::core::Result<void> FVMImpl::SetVerificationStatus(
    std::uint16_t freshnessValueId,
    bosch::vrte::sec::secoc::SecOcStatusResult SecOCVerificationStatusResult) noexcept
{
    return FVMImplMock::s_pFvmImplMock->SetVerificationStatus(freshnessValueId,
                                                              SecOCVerificationStatusResult);
}

} // namespace secoc
} // namespace com
} // namespace ara
