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

// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a file-static variable, should be kept here for better readability and maintenance.
static constexpr uint16_t CHECKCOUNTER_INIT{0xFFFFU};
// clang-format on

Checker::Checker(const ProfileConfig_04& profileConfig)
    : IE2EChecker(),
      ProfileCommon(profileConfig, CHECKCOUNTER_INIT),
      m_stateMachine(profileConfig.smConfig, profileConfig.dataId)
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
    else if ((buffer != nullptr) && (length >= static_cast<std::size_t>(mConfig.minDataLength))
             && (length <= static_cast<std::size_t>(mConfig.maxDataLength)))
    {
        checkData(buffer, static_cast<uint16_t>(length), result);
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

void Checker::checkData(const uint8_t buffer[], uint16_t length, e2eResult& result)
{
    uint16_t ReceivedLength  = getTypeValue<uint16_t>(&buffer[mConfig.offset + LENGTH_POS_IN_DATA],
                                                     ByteOrder::E2E_BIG_ENDIAN);
    uint16_t ReceivedCounter = getTypeValue<uint16_t>(&buffer[mConfig.offset + COUNTER_POS_IN_DATA],
                                                      ByteOrder::E2E_BIG_ENDIAN);
    uint32_t ReceivedDataID  = getTypeValue<uint32_t>(&buffer[mConfig.offset + DATAID_POS_IN_DATA],
                                                     ByteOrder::E2E_BIG_ENDIAN);
    uint32_t ReceivedCRC{getTypeValue<uint32_t>(&buffer[mConfig.offset + CRC_POS_IN_DATA], ByteOrder::E2E_BIG_ENDIAN)};

    uint32_t CrcResult{calculateCrc(buffer, static_cast<uint32_t>(length))};

    if ((ReceivedCRC == CrcResult) && (ReceivedDataID == mConfig.dataId) && (ReceivedLength == length))
    {
        uint16_t DeltaCounter;
        if (ReceivedCounter >= mCounter)
        {
            DeltaCounter = static_cast<uint16_t>(ReceivedCounter - mCounter);
        }
        else
        {
            DeltaCounter = static_cast<uint16_t>(static_cast<uint16_t>(0xFFFFU) - (mCounter - ReceivedCounter)
                                                 + static_cast<uint16_t>(1U));
        }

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
