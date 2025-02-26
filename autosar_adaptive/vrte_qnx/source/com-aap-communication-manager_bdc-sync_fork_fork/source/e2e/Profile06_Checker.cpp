#include "Profile06_Checker.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile06
{
using namespace ara::com::e2e;

Checker::Checker(const ProfileConfig_06& cfg)
    : IE2EChecker(), ProfileCommon(cfg, 0xFFU), m_stateMachine(cfg.smConfig, cfg.dataId)
{
    utils::Logger::GetInstance().LogDebug() << "Checker 6 Ctor: dataId=" << static_cast<uint32_t>(cfg.dataId)
                                            << " offset=" << static_cast<uint32_t>(cfg.offset)
                                            << " minDataLength=" << static_cast<uint32_t>(cfg.minDataLength)
                                            << " maxDataLength=" << static_cast<uint32_t>(cfg.maxDataLength)
                                            << " maxDeltaCounter=" << static_cast<uint32_t>(cfg.maxDeltaCounter);
}

std::size_t Checker::getE2EHeaderLength()
{
    return HEADER_LENGTH;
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

    if (buffer == nullptr)
    {
        if (length == 0UL)
        {
            result.checkStatus = InternalProfileCheckStatus::kNoNewData;
        }
        else
        {
            utils::Logger::GetInstance().LogError() << "Checker::check 6 input inconsistency:"
                                                    << " dataId=" << mConfig.dataId << " Input buffer=Null"
                                                    << " Input length=" << length;
        }
    }
    else
    {
        if ((length >= mConfig.minDataLength) && (length <= mConfig.maxDataLength))
        {
            result        = checkData(buffer, length);
            m_receivedAny = true;
        }
        else
        {
            utils::Logger::GetInstance().LogError() << "Checker::check 6 input inconsistency:"
                                                    << " dataId=" << mConfig.dataId << " Input buffer=Ok"
                                                    << " Input length=" << length;
        }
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

IE2EChecker::e2eResult Checker::checkData(const uint8_t buf[], std::size_t len)
{
    uint16_t receivedCrc{getTypeValue<uint16_t>(&buf[mConfig.offset + CRC_POS], ByteOrder::E2E_BIG_ENDIAN)};
    uint16_t receivedLength{getTypeValue<uint16_t>(&buf[mConfig.offset + LENGTH_POS], ByteOrder::E2E_BIG_ENDIAN)};
    uint8_t receivedCounter{getTypeValue<uint8_t>(&buf[mConfig.offset + COUNTER_POS], ByteOrder::E2E_BIG_ENDIAN)};

    uint16_t crc{calculateCrc(buf, len)};

    if (receivedCrc != crc)
    {
        return e2eResult{InternalProfileCheckStatus::kError, m_smStatus};
    }
    if (receivedLength != len)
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

} // namespace profile06
} // namespace e2e
} // namespace com
