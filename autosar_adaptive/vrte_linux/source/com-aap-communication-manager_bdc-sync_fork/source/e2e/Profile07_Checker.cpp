#include "Profile07_Checker.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile07
{
using namespace ara::com::e2e;

static constexpr uint32_t CHECKCOUNTER_INIT{0xFFFFFFFFU};

Checker::Checker(const ProfileConfig_07& profileConfig)
    : ProfileCommon(profileConfig, CHECKCOUNTER_INIT), m_stateMachine(profileConfig.smConfig, profileConfig.dataId)
{
    utils::Logger::GetInstance().LogDebug()
        << "Checker 7 Ctor: dataId=" << profileConfig.dataId << " offset=" << profileConfig.offset
        << " minDataLength=" << profileConfig.minDataLength << " maxDataLength=" << profileConfig.maxDataLength
        << " maxDeltaCounter=" << profileConfig.maxDeltaCounter;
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

    uint32_t Length = static_cast<uint32_t>(length);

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
            << "Checker::check 7 input inconsistency:"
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
    mConfig.offset = offset;
}

void Checker::checkData(const uint8_t* buffer, uint32_t length, e2eResult& result)
{
    uint32_t ReceivedLength  = getTypeValue<uint32_t>(&buffer[mConfig.offset + LENGTH_POS_IN_DATA],
                                                     ByteOrder::E2E_BIG_ENDIAN);
    uint32_t ReceivedCounter = getTypeValue<uint32_t>(&buffer[mConfig.offset + COUNTER_POS_IN_DATA],
                                                      ByteOrder::E2E_BIG_ENDIAN);
    uint32_t ReceivedDataID  = getTypeValue<uint32_t>(&buffer[mConfig.offset + DATAID_POS_IN_DATA],
                                                     ByteOrder::E2E_BIG_ENDIAN);
    uint64_t ReceivedCRC     = getTypeValue<uint64_t>(&buffer[mConfig.offset], ByteOrder::E2E_BIG_ENDIAN);

    uint64_t CrcResult = calculateCrc(buffer, length);

    if ((ReceivedCRC == CrcResult) && (ReceivedDataID == mConfig.dataId) && (ReceivedLength == length))
    {
        uint32_t DeltaCounter = static_cast<uint32_t>(ReceivedCounter - mCounter);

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

} // namespace profile07
} // namespace e2e
} // namespace com
