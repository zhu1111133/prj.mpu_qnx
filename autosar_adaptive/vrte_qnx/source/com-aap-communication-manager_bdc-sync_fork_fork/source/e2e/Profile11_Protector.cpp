#include "Profile11_Protector.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile11
{
Protector::Protector(const ProfileConfig_11& profileConfig) : IE2EProtector(), ProfileCommon(profileConfig, 0)
{
    utils::Logger::GetInstance().LogDebug()
        << "Protector 11 Ctor: dataId=" << static_cast<uint32_t>(profileConfig.dataId)
        << " crcOffset=" << static_cast<uint32_t>(profileConfig.crcOffset)
        << " dataIdMode=" << static_cast<uint32_t>(profileConfig.dataIdMode)
        << " dataLength=" << static_cast<uint32_t>(profileConfig.dataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);
}

std::size_t Protector::getE2EHeaderLength()
{
    return ProfileCommon::HEADER_LENGTH;
}
// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Function protect() of class Protector exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
ProtectStatus Protector::protect(uint8_t buffer[],
                                 std::size_t length,
                                 const uint8_t* additionalHeader,
                                 std::size_t additionalHeaderLength)
{
    (void)additionalHeader;
    (void)additionalHeaderLength;

    if (buffer == nullptr)
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 11 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input buffer=Null";
        return ProtectStatus::kNullBuffer;
    }

    if (length != mConfig.dataLength)
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 11 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input length=" << length;
        return ProtectStatus::kIncorrectLength;
    }

    if (mConfig.dataIdMode == DATAID_NIBBLE)
    {
        uint16_t dataNibbleIndex{static_cast<uint16_t>(mConfig.crcOffset + DATAID_NIBBLE_OFFSET)};
        uint8_t nibbleValue      = (buffer[dataNibbleIndex] & 0x0FU)
                              | static_cast<uint8_t>((mConfig.dataId & 0x0F00U) >> 4U);
        putTypeValue<uint8_t>(&buffer[dataNibbleIndex], nibbleValue, ByteOrder::E2E_LITTLE_ENDIAN);
    }

    uint16_t counterIndex{static_cast<uint16_t>(mConfig.crcOffset + COUNTER_OFFSET)};
    uint8_t counterValue = (buffer[counterIndex] & 0xF0U) | (mCounter);
    putTypeValue<uint8_t>(&buffer[mConfig.crcOffset + 1U], counterValue, ByteOrder::E2E_LITTLE_ENDIAN);

    uint8_t calculatedCrc{calculateCrc(buffer)};
    putTypeValue<uint8_t>(&buffer[mConfig.crcOffset], calculatedCrc, ByteOrder::E2E_LITTLE_ENDIAN);

    ++mCounter;
    if (mCounter > 0x0EU)
    {
        mCounter = 0U;
    }

    return ProtectStatus::kOk;
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function protect() of class Protector exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
ProtectStatus Protector::protect(MessageType, MessageResult, uint32_t&, uint8_t*, std::size_t)
{
    return ProtectStatus::kError;
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function protect() of class Protector exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
ProtectStatus Protector::protect(MessageType, MessageResult, uint32_t, uint32_t, uint8_t*, std::size_t)
{
    return ProtectStatus::kError;
}

void Protector::setOffset(uint32_t offset)
{
    mConfig.crcOffset = static_cast<uint16_t>(offset & 0xFFFFU);
}

} // namespace profile11
} // namespace e2e
} // namespace com
