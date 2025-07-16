#include "Profile06_Protector.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile06
{
Protector::Protector(const ProfileConfig_06& cfg) : ProfileCommon(cfg, 0)
{
    utils::Logger::GetInstance().LogDebug() << "Protector 6 Ctor: dataId=" << static_cast<uint32_t>(cfg.dataId)
                                            << " offset=" << static_cast<uint32_t>(cfg.offset)
                                            << " minDataLength=" << static_cast<uint32_t>(cfg.minDataLength)
                                            << " maxDataLength=" << static_cast<uint32_t>(cfg.maxDataLength)
                                            << " maxDeltaCounter=" << static_cast<uint32_t>(cfg.maxDeltaCounter);
}

std::size_t Protector::getE2EHeaderLength()
{
    return HEADER_LENGTH;
}

ProtectStatus Protector::protect(uint8_t* buf,
                                 std::size_t len,
                                 const uint8_t* additionalHeader,
                                 std::size_t additionalHeaderLength)
{
    (void)additionalHeader;
    (void)additionalHeaderLength;

    if (buf == nullptr)
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 6 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input buffer=Null";
        return ProtectStatus::kNullBuffer;
    }

    if ((len < mConfig.minDataLength) || (len > mConfig.maxDataLength))
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 6 input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input length=" << len;
        return ProtectStatus::kIncorrectLength;
    }

    uint8_t* headerStart = buf + mConfig.offset;

    putTypeValue<uint16_t>(headerStart + LENGTH_POS, static_cast<uint16_t>(len), ByteOrder::E2E_BIG_ENDIAN);
    putTypeValue<uint8_t>(headerStart + COUNTER_POS, mCounter, ByteOrder::E2E_BIG_ENDIAN);

    uint16_t crc = calculateCrc(buf, len);

    putTypeValue<uint16_t>(headerStart, crc, ByteOrder::E2E_BIG_ENDIAN);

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

} // namespace profile06
} // namespace e2e
} // namespace com
