/// @file FVMImpl.cpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <fvm/FVMImpl.hpp>
#include <iomanip>

namespace ara
{
namespace com
{
namespace secoc
{

ara::core::Result<void> FVMImpl::Initialize() noexcept
{
  mAttempts = 0U;
  return ara::core::Result<void>::FromValue();
}

ara::core::Result<FVContainer, SecOcFvmErrc> FVMImpl::GetTxFreshness(std::uint16_t SecOCFreshnessValueID) noexcept
{
  FVContainer fvc{64U, {0x18U, 0x2DU, 0xD0U, 0x66U, 0xB4U, 0xFBU, 0x04U, 0xBDU}};

  mLogger.LogInfo() << "GetTxFreshness\n"; 

  for (const auto& e : fvc.value )
  {
    mLogger.LogInfo() << "0x" << ara::log::HexFormat(static_cast<uint32_t>(e)) << "\n";
  }

  mLogger.LogInfo() << "\n";

  // special cases for testing recoverable errors
  if (0x0011U == SecOCFreshnessValueID)
  {
    // non recoverable error
    mAttempts = 0U;
    return ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVInitializeFailed);
  }
  else if (0x0012U == SecOCFreshnessValueID)

  {
    // recoverable error only twice, then OK
    mAttempts++;
    if (mAttempts <= 2U)
    {
      return ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);
    }
    else
    {
      mAttempts = 0U;
      return ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    }
  }
  else if (0x0013U == SecOCFreshnessValueID)
  {
    // recoverable error indefinitely
    mAttempts++;
    return ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);
  }
  else {
    // this condition should not hit
  }

  mAttempts = 0U;
  return ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
}

ara::core::Result<FVContainer, SecOcFvmErrc> FVMImpl::GetRxFreshness(std::uint16_t       SecOCFreshnessValueID,
                                                                      const FVContainer& SecOCTruncatedFreshnessValue,
                                                                      std::uint16_t      SecOCAuthVerifyAttempts) noexcept

{
  static_cast<void>(SecOCAuthVerifyAttempts);
  
  FVContainer fvc{64U, {0x18U, 0x2DU, 0xD0U, 0x66U, 0xB4U, 0xFBU, 0x04U, 0xBDU}};

  mLogger.LogInfo() << "GetRxFreshness\n";
  mLogger.LogInfo() << "expected full FV\n";
  for (const auto& e : fvc.value )
  {
    mLogger.LogInfo() << "0x" << ara::log::HexFormat(static_cast<uint32_t>(e)) << "\n";
  }

  mLogger.LogInfo() << "\n";

  mLogger.LogInfo() << "received (potentially truncated) FV\n";
  for (const auto& e : SecOCTruncatedFreshnessValue.value )
  {
    mLogger.LogInfo() << "0x" << ara::log::HexFormat(static_cast<uint32_t>(e)) << "\n";
  }

  mLogger.LogInfo() << "\n";
  
  // special cases for testing recoverable errors
  if (0x0011U == SecOCFreshnessValueID)
  {
    // non recoverable error
    mAttempts = 0U;
    return ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVInitializeFailed);
  }
  else if (0x0012U == SecOCFreshnessValueID)

  {
    // recoverable error only twice, then OK
    mAttempts++;
    if (mAttempts <= 2U)
    {
      return ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);
    }
    else
    {
      mAttempts = 0U;
      return ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
    }
  }
  else if (0x0013U == SecOCFreshnessValueID)
  {
    // recoverable error indefinitely
    mAttempts++;
    return ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVNotAvailable);
  }
  else {
    // this should not hit 
  }
  
  // Bitwise comparison betwen unaligned values (local FV and received one)
  for(unsigned int i = 0U; i < SecOCTruncatedFreshnessValue.length; ++i)
  {
    auto bitIdxInExpected = fvc.length - i - 1U;
    auto bitIdxInActual = SecOCTruncatedFreshnessValue.length - i - 1U;

    auto bitOffestInExpected = bitIdxInExpected % 8U;
    auto bitOffestInActual = bitIdxInActual % 8U;
    uint8_t bitMaskExpected = static_cast<uint8_t>(1U << (7U - bitOffestInExpected));
    uint8_t bitMaskActual = static_cast<uint8_t>(1U << (7U - bitOffestInActual));

    auto byteIdxInExpected = bitIdxInExpected / 8U;
    auto byteIdxInActual = bitIdxInActual / 8U;
    bool bitValExpected = (fvc.value[byteIdxInExpected] & bitMaskExpected) != 0U;
    bool bitValActual = (SecOCTruncatedFreshnessValue.value[byteIdxInActual] & bitMaskActual) != 0U;
    if(bitValExpected != bitValActual)
    {
      mLogger.LogError() << "FVM: Unequal\n";
      return ara::core::Result<FVContainer, SecOcFvmErrc>::FromError(SecOcFvmErrc::kFVInitializeFailed);
    }
  }

  mLogger.LogInfo() << "FVM All Ok\n";
  return ara::core::Result<FVContainer, SecOcFvmErrc>::FromValue(fvc);
}

ara::core::Result<void> FVMImpl::SetVerificationStatus(std::uint16_t             SecOCFreshnessValueID,
                                                        VerificationStatusResult SecOCVerificationStatusResult) noexcept
{
  static_cast<void>(SecOCFreshnessValueID);
  static_cast<void>(SecOCVerificationStatusResult);

  // Accessing instance member, to prevent SCA warning
  static_cast<void>(mAttempts);

  return ara::core::Result<void>::FromValue();
}

} // namespace secoc
} // namespace com
} // namespace ara
