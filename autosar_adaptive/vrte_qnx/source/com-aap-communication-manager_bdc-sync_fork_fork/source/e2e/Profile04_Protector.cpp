#include "Profile04_Protector.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile04
{
Protector::Protector(const ProfileConfig_04& profileConfig) : IE2EProtector(), ProfileCommon(profileConfig, 0)
{
    utils::Logger::GetInstance().LogDebug()
        << "Protector 4 Ctor: dataId=" << profileConfig.dataId
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
        << " minDataLength=" << static_cast<uint32_t>(profileConfig.minDataLength)
        << " maxDataLength=" << static_cast<uint32_t>(profileConfig.maxDataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);
}

std::size_t Protector::getE2EHeaderLength()
{
    return ProfileCommon::HEADER_LENGTH;
}
// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Function protect() of class Protector exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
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
        utils::Logger::GetInstance().LogError() << "Protector::protect 4 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input buffer=Null";
        return ProtectStatus::kNullBuffer;
    }

    if ((length < mConfig.minDataLength) || (length > mConfig.maxDataLength))
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 4 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input length=" << length;
        return ProtectStatus::kIncorrectLength;
    }

    putTypeValue<uint16_t>(&buffer[mConfig.offset + LENGTH_POS_IN_DATA],
                           static_cast<uint16_t>(length),
                           ByteOrder::E2E_BIG_ENDIAN);
    putTypeValue<uint16_t>(&buffer[mConfig.offset + COUNTER_POS_IN_DATA], mCounter, ByteOrder::E2E_BIG_ENDIAN);
    putTypeValue<uint32_t>(&buffer[mConfig.offset + DATAID_POS_IN_DATA], mConfig.dataId, ByteOrder::E2E_BIG_ENDIAN);

    uint32_t CrcResult{calculateCrc(buffer, static_cast<uint32_t>(length))};

    putTypeValue<uint32_t>(&buffer[mConfig.offset + CRC_POS_IN_DATA], CrcResult, ByteOrder::E2E_BIG_ENDIAN);

    mCounter++;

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

} // namespace profile04
} // namespace e2e
} // namespace com
