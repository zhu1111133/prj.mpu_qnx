#include "Profile05_Protector.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile05
{
Protector::Protector(const ProfileConfig_05& profileConfig) : ProfileCommon(profileConfig, 0)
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

ProtectStatus Protector::protect(uint8_t* buffer,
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

    uint16_t Length = static_cast<uint16_t>(length);

    if (Length != mConfig.dataLength)
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 5 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input length=" << Length;
        return ProtectStatus::kIncorrectLength;
    }

    uint8_t* headerStart = buffer + mConfig.offset;

    // Write Counter
    putTypeValue<uint8_t>(headerStart + COUNTER_POS, mCounter, ByteOrder::E2E_LITTLE_ENDIAN);

    uint16_t crc = calculateCrc(buffer, Length);

    // Write crc
    putTypeValue<uint16_t>(headerStart, crc, ByteOrder::E2E_LITTLE_ENDIAN);

    ++mCounter;

    return ProtectStatus::kOk;
}

ProtectStatus Protector::protect(MessageType, MessageResult, uint32_t&, uint8_t*, std::size_t)
{
    return ProtectStatus::kError;
}

ProtectStatus Protector::protect(MessageType, MessageResult, uint32_t, uint32_t, uint8_t*, std::size_t)
{
    return ProtectStatus::kError;
}

void Protector::setOffset(uint32_t offset)
{
    mConfig.offset = static_cast<uint16_t>(offset);
}

} // namespace profile05
} // namespace e2e
} // namespace com
