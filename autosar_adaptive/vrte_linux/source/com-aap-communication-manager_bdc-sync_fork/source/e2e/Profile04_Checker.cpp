#include "Profile04_Checker.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile04
{
using namespace ara::com::e2e;

static constexpr uint16_t CHECKCOUNTER_INIT{0xFFFFU};

Checker::Checker(const ProfileConfig_04& profileConfig)
    : ProfileCommon(profileConfig, CHECKCOUNTER_INIT), m_stateMachine(profileConfig.smConfig, profileConfig.dataId)
{
    utils::Logger::GetInstance().LogDebug()
        << "Checker 4 Ctor: dataId=" << profileConfig.dataId
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
        << " minDataLength=" << static_cast<uint32_t>(profileConfig.minDataLength)
        << " maxDataLength=" << static_cast<uint32_t>(profileConfig.maxDataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);
}

std::size_t Checker::getE2EHeaderLength()
{
    return ProfileCommon::HEADER_LENGTH;
}

IE2EChecker::e2eResult Checker::check(const uint8_t* buffer,
                                      std::size_t length,
                                      const uint8_t* additionalHeader,
                                      std::size_t additionalHeaderLength)
{
    (void)additionalHeader;
    (void)additionalHeaderLength;

    e2eResult result{InternalProfileCheckStatus::kError, m_smStatus};

    uint16_t Length = static_cast<uint16_t>(length);

    if ((buffer == nullptr) && (Length == 0U))
    {
        result.checkStatus = InternalProfileCheckStatus::kNoNewData;
    }
    else if ((buffer != nullptr) && (Length >= mConfig.minDataLength) && (Length <= mConfig.maxDataLength))
    {
        checkData(buffer, Length, result);
        m_receivedAny = true;
    }
    else
    {
        utils::Logger::GetInstance().LogError()
            << "Checker::check 4 input inconsistency:"
            << " dataId=" << mConfig.dataId << " Input buffer=" << ((buffer == nullptr) ? "Null" : "Ok")
            << " Input length=" << length;
    }

    result.smStatus = m_stateMachine.check(result.checkStatus);

    return result;
}

IE2EChecker::e2eResult Checker::check(MessageType, MessageResult, uint32_t, const uint8_t*, std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kError, ara::com::e2e::SMState::kInvalid};
}

IE2EChecker::e2eResult Checker::check(MessageType,
                                      MessageResult,
                                      uint32_t&,
                                      uint32_t&,
                                      uint32_t&,
                                      const uint8_t*,
                                      std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kError, ara::com::e2e::SMState::kInvalid};
}

void Checker::setOffset(uint32_t offset)
{
    mConfig.offset = static_cast<uint16_t>(offset);
}

void Checker::checkData(const uint8_t* buffer, uint16_t length, e2eResult& result)
{
    uint16_t ReceivedLength  = getTypeValue<uint16_t>(&buffer[mConfig.offset + LENGTH_POS_IN_DATA],
                                                     ByteOrder::E2E_BIG_ENDIAN);
    uint16_t ReceivedCounter = getTypeValue<uint16_t>(&buffer[mConfig.offset + COUNTER_POS_IN_DATA],
                                                      ByteOrder::E2E_BIG_ENDIAN);
    uint32_t ReceivedDataID  = getTypeValue<uint32_t>(&buffer[mConfig.offset + DATAID_POS_IN_DATA],
                                                     ByteOrder::E2E_BIG_ENDIAN);
    uint32_t ReceivedCRC = getTypeValue<uint32_t>(&buffer[mConfig.offset + CRC_POS_IN_DATA], ByteOrder::E2E_BIG_ENDIAN);

    uint32_t CrcResult = calculateCrc(buffer, length);

    if ((ReceivedCRC == CrcResult) && (ReceivedDataID == mConfig.dataId) && (ReceivedLength == length))
    {
        uint16_t DeltaCounter = static_cast<uint16_t>(ReceivedCounter - mCounter);

        if (m_receivedAny == false)
        {
            result.checkStatus = InternalProfileCheckStatus::kOk;
        }
        else if (DeltaCounter > mConfig.maxDeltaCounter)
        {
            result.checkStatus = InternalProfileCheckStatus::kWrongSequence;
        }
        else if (DeltaCounter == 0U)
        {
            result.checkStatus = InternalProfileCheckStatus::kRepeated;
        }
        else
        {
            result.checkStatus = InternalProfileCheckStatus::kOk;
        }

        mCounter = ReceivedCounter;
    }
}

} // namespace profile04
} // namespace e2e
} // namespace com
