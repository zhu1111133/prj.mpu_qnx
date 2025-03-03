#include "Profile05_Checker.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile05
{
using namespace ara::com::e2e;

Checker::Checker(const ProfileConfig_05& profileConfig)
    : IE2EChecker(), ProfileCommon(profileConfig, 0xFFU), m_stateMachine(profileConfig.smConfig, profileConfig.dataId)
{
    utils::Logger::GetInstance().LogDebug()
        << "Checker 5 Ctor: dataId=" << static_cast<uint32_t>(profileConfig.dataId)
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
        << " dataLength=" << static_cast<uint32_t>(profileConfig.dataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);
}

std::size_t Checker::getE2EHeaderLength()
{
    return ProfileCommon::HEADER_LENGTH;
}
// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Function check() of class Checker exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
IE2EChecker::e2eResult Checker::check(const uint8_t* buffer,
                                      std::size_t length,
                                      const uint8_t* additionalHeader,
                                      std::size_t additionalHeaderLength)
{
    (void)additionalHeader;
    (void)additionalHeaderLength;

    e2eResult result{InternalProfileCheckStatus::kError, m_smStatus};

    if ((buffer == nullptr) && (length == 0U))
    {
        result.checkStatus = InternalProfileCheckStatus::kNoNewData;
    }
    else if ((buffer != nullptr) && (length == static_cast<std::size_t>(mConfig.dataLength)))
    {
        result        = checkData(buffer, static_cast<uint16_t>(length));
        m_receivedAny = true;
    }
    else
    {
        utils::Logger::GetInstance().LogError()
            << "Checker::check 5 input inconsistency:"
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
    mConfig.offset = static_cast<uint16_t>(offset & 0xFFFFU);
}

IE2EChecker::e2eResult Checker::checkData(const uint8_t buffer[], uint16_t length)
{
    // Read CRC
    uint16_t receivedCrc{getTypeValue<uint16_t>(&buffer[mConfig.offset + CRC_POS], ByteOrder::E2E_LITTLE_ENDIAN)};

    // Read Counter
    uint8_t receivedCounter{getTypeValue<uint8_t>(&buffer[mConfig.offset + COUNTER_POS], ByteOrder::E2E_LITTLE_ENDIAN)};

    uint16_t crc{calculateCrc(buffer, length)};

    if (receivedCrc != crc)
    {
        return e2eResult{InternalProfileCheckStatus::kError, m_smStatus};
    }

    uint8_t deltaCounter;
    // taking into wrap around 0xFF
    if (receivedCounter >= mCounter)
    {
        deltaCounter = static_cast<uint8_t>(receivedCounter - mCounter);
    }
    else
    {
        deltaCounter = static_cast<uint8_t>((static_cast<uint8_t>(0xFFu) - (mCounter - receivedCounter))
                                            + static_cast<uint8_t>(1u));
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

} // namespace profile05
} // namespace e2e
} // namespace com
