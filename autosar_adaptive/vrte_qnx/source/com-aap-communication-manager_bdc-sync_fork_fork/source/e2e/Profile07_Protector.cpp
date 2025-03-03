#include "Profile07_Protector.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile07
{
Protector::Protector(const ProfileConfig_07& profileConfig) : IE2EProtector(), ProfileCommon(profileConfig, 0)
{
    utils::Logger::GetInstance().LogDebug()
        << "Protector 7 Ctor: dataId=" << profileConfig.dataId << " offset=" << profileConfig.offset
        << " minDataLength=" << profileConfig.minDataLength << " maxDataLength=" << profileConfig.maxDataLength
        << " maxDeltaCounter=" << profileConfig.maxDeltaCounter;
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
        utils::Logger::GetInstance().LogError() << "Protector::protect 7 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input buffer=Null";
        return ProtectStatus::kNullBuffer;
    }

    if ((length < mConfig.minDataLength) || (length > mConfig.maxDataLength))
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 7 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input length=" << length;
        return ProtectStatus::kIncorrectLength;
    }

    putTypeValue<uint32_t>(&buffer[mConfig.offset + LENGTH_POS_IN_DATA],
                           static_cast<uint32_t>(length),
                           ByteOrder::E2E_BIG_ENDIAN);
    putTypeValue<uint32_t>(&buffer[mConfig.offset + COUNTER_POS_IN_DATA], mCounter, ByteOrder::E2E_BIG_ENDIAN);
    putTypeValue<uint32_t>(&buffer[mConfig.offset + DATAID_POS_IN_DATA], mConfig.dataId, ByteOrder::E2E_BIG_ENDIAN);

    uint64_t CrcResult{calculateCrc(buffer, static_cast<uint32_t>(length))};

    putTypeValue<uint64_t>(&buffer[mConfig.offset], CrcResult, ByteOrder::E2E_BIG_ENDIAN);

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
    mConfig.offset = offset;
}

} // namespace profile07
} // namespace e2e
} // namespace com
