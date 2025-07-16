#include "Profile05_Protector.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile05
{
Protector::Protector(const ProfileConfig_05& profileConfig) : IE2EProtector(), ProfileCommon(profileConfig, 0)
{
    utils::Logger::GetInstance().LogDebug()
        << "Protector 5 Ctor: dataId=" << static_cast<uint32_t>(profileConfig.dataId)
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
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
        utils::Logger::GetInstance().LogError() << "Protector::protect 5 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input buffer=Null";
        return ProtectStatus::kNullBuffer;
    }

    if (length != mConfig.dataLength)
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 5 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input length=" << length;
        return ProtectStatus::kIncorrectLength;
    }

    // Write Counter
    putTypeValue<uint8_t>(&buffer[mConfig.offset + COUNTER_POS], mCounter, ByteOrder::E2E_LITTLE_ENDIAN);

    uint16_t crc{calculateCrc(buffer, static_cast<uint16_t>(length))};

    // Write crc
    putTypeValue<uint16_t>(&buffer[mConfig.offset], crc, ByteOrder::E2E_LITTLE_ENDIAN);

    ++mCounter;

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
    mConfig.offset = static_cast<uint16_t>(offset & 0xFFFFU);
}

} // namespace profile05
} // namespace e2e
} // namespace com
