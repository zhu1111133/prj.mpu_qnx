/// @file SecOCHelper.hpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef SECOCHELPER_HPP_
#define SECOCHELPER_HPP_

#include <ara/com/secoc/fvm.h>
#include <ara/core/core_error_domain.h>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{

/// @brief  Calculates the minimum number of bytes to store the given number of bits 
/// @param numOfBits 
/// @return numberOfBytes
uint16_t getMinBytesToStoreBits(uint16_t numOfBits);

/// @brief Takes a FVContainer and extracts a FV container with a FV of given lenght in bits. 
/// Hereby the n least significant bits are used as FV and shifted to the left, to align with a byte boundary. The remaining trailing bits are zeroed.
/// @param fv FVContainer 
/// @param targetFvLengthInBit Expected FV length in bit
/// @return FVContainer, with extraced FV
ara::core::Result<ara::com::secoc::FVContainer> getCompleteFvAsPerLength(const ara::com::secoc::FVContainer& fvc, uint16_t targetFvLengthInBit);

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /*SECOCHELPER_HPP_*/
