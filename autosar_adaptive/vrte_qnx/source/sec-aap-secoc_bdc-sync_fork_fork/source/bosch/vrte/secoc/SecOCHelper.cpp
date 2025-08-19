/// @file SecOCHelper.cpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <secoc/SecOCHelper.hpp>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
static const uint16_t kBitsPerByte {8U};

uint16_t getMinBytesToStoreBits(uint16_t numOfBits)
{
    // Divsion with Ceiling behaviour
    uint16_t requiredBytes {static_cast<uint16_t>(numOfBits / kBitsPerByte)};
    if ((numOfBits % kBitsPerByte) != 0U)
    {
        requiredBytes = static_cast<uint16_t>(requiredBytes + 1U);
    }
    return requiredBytes;
}

ara::core::Result<ara::com::secoc::FVContainer>
getCompleteFvAsPerLength(const ara::com::secoc::FVContainer& fvc, uint16_t targetFvLengthInBit)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto minBytesForTargetFv = getMinBytesToStoreBits(targetFvLengthInBit);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    // coverity[autosar_cpp14_a4_7_1_violation] getMinBytesToStoreBits never stores a value larger than uint16
    auto minBytesForSourceFv = getMinBytesToStoreBits(static_cast<uint16_t>(fvc.length));
    if ((fvc.length < targetFvLengthInBit) || (fvc.value.size() < minBytesForSourceFv) ||
        (fvc.value.size() < minBytesForTargetFv))
    {
        return ara::core::Result<ara::com::secoc::FVContainer>::FromError(
            ara::core::CoreErrc::kInvalidArgument);
    }

    // As per AR, FV can be at most 64 Bit, thus we can put it into an uint64_t
    uint64_t f {0U};
    for (unsigned int i {0U}; i < sizeof(f); ++i)
    {
        uint8_t val {0U};
        if (i < fvc.value.size())
        {
            val = fvc.value[static_cast<size_t>(i)];
        }
        f = (f << kBitsPerByte) + val;
    }

    std::uint64_t bitsToShift {fvc.length - targetFvLengthInBit};
    f = f << bitsToShift;

    ara::com::secoc::FVContainer targetFvc{};
    targetFvc.length = targetFvLengthInBit;
    for (unsigned int i {0U}; i < minBytesForTargetFv; ++i)
    {
        
        int shiftWidth {static_cast<uint8_t>(sizeof(f) - 1U - i) * kBitsPerByte};
        std::uint8_t val{static_cast<uint8_t>((f >> shiftWidth) & 0xFFU)};
        targetFvc.value.push_back(val);
    }

    return ara::core::Result<ara::com::secoc::FVContainer>::FromValue(targetFvc);
}

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
