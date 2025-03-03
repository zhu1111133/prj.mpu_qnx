#include "Profile11_Checker.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile11
{
using namespace ara::com::e2e;

Checker::Checker(const ProfileConfig_11& profileConfig)
    : IE2EChecker(), ProfileCommon(profileConfig, 0x0EU), m_stateMachine(profileConfig.smConfig, profileConfig.dataId)
{
    utils::Logger::GetInstance().LogDebug()
        << "Checker 11 Ctor: dataId=" << static_cast<uint32_t>(profileConfig.dataId)
        << " crcOffset=" << static_cast<uint32_t>(profileConfig.crcOffset)
        << " dataIdMode=" << static_cast<uint32_t>(profileConfig.dataIdMode)
        << " dataLength=" << static_cast<uint32_t>(profileConfig.dataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);
}

std::size_t Checker::getE2EHeaderLength()
{
    return ProfileCommon::HEADER_LENGTH;
}
// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Function check() of class Checker exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
IE2EChecker::e2eResult Checker::check(const uint8_t* buffer,
                                      std::size_t length,
                                      const uint8_t* additionalHeader,
                                      std::size_t additionalHeaderLength)
{
    (void)additionalHeader;
    (void)additionalHeaderLength;

    e2eResult result{InternalProfileCheckStatus::kError, m_smStatus};

    if ((buffer == nullptr) && (length == 0UL))
    {
        result.checkStatus = InternalProfileCheckStatus::kNoNewData;
    }
    else if (((buffer != nullptr) && (length != 0UL)) && (length == mConfig.dataLength))
    {
        result        = checkData(buffer);
        m_receivedAny = true;
    }
    else
    {
        utils::Logger::GetInstance().LogError()
            << "Checker::check 11 input inconsistency:"
            << " dataId=" << mConfig.dataId << " Input buffer=" << ((buffer == nullptr) ? "Null" : "Ok")
            << " Input length=" << length;
    }

    result.smStatus = m_stateMachine.check(result.checkStatus);

    return result;
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function check() of class Checker exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
IE2EChecker::e2eResult Checker::check(MessageType, MessageResult, uint32_t, const uint8_t*, std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kError, ara::com::e2e::SMState::kInvalid};
}
// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Function check() of class Checker exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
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
    mConfig.crcOffset = static_cast<uint16_t>(offset & 0xFFFFU);
}

IE2EChecker::e2eResult Checker::checkData(const uint8_t buffer[])

{
    uint8_t receivedCounter{0U};
    uint8_t receivedCrc{getTypeValue<uint8_t>(&buffer[mConfig.crcOffset], ByteOrder::E2E_LITTLE_ENDIAN)};

    receivedCounter = (getTypeValue<uint8_t>(&buffer[mConfig.crcOffset + COUNTER_OFFSET], ByteOrder::E2E_LITTLE_ENDIAN)
                       & 0x0FU);
    if (receivedCounter > 0x0EU)
    {
        return e2eResult{InternalProfileCheckStatus::kError, m_smStatus};
    }

    uint8_t calculatedCrc{calculateCrc(buffer)};
    if (receivedCrc != calculatedCrc)
    {
        return e2eResult{InternalProfileCheckStatus::kError, m_smStatus};
    }

    if (mConfig.dataIdMode == DATAID_NIBBLE)
    {
        uint8_t receivedNibble{static_cast<uint8_t>(
            getTypeValue<uint8_t>(&buffer[mConfig.crcOffset + DATAID_NIBBLE_OFFSET], ByteOrder::E2E_LITTLE_ENDIAN)
            >> 4U)};

        if (receivedNibble != ((mConfig.dataId >> 8U) & 0x0FU))
        {
            return e2eResult{InternalProfileCheckStatus::kError, m_smStatus};
        }
    }

    uint8_t deltaCounter;
    if (receivedCounter >= mCounter)
    {
        deltaCounter = static_cast<uint8_t>(receivedCounter - mCounter);
    }
    else
    {
        deltaCounter = static_cast<uint8_t>((static_cast<uint8_t>(0x0EU) - (mCounter - receivedCounter))
                                            + static_cast<uint8_t>(1U));
    }

    mCounter = receivedCounter;

    if (m_receivedAny == false)
    {
        return e2eResult{InternalProfileCheckStatus::kOk, m_smStatus};
    }
    if (deltaCounter > mConfig.maxDeltaCounter)
    {
        return e2eResult{InternalProfileCheckStatus::kWrongSequence, m_smStatus};
    }
    if (deltaCounter == 0U)
    {
        return e2eResult{InternalProfileCheckStatus::kRepeated, m_smStatus};
    }

    return e2eResult{InternalProfileCheckStatus::kOk, m_smStatus};
}

} // namespace profile11
} // namespace e2e
} // namespace com
