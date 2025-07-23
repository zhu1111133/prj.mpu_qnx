//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================
#include "Profile04m_Checker.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile04m
{
using namespace ara::com::e2e;

// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a file-static variable, should be kept here for better readability and maintenance.
static constexpr uint16_t CHECKCOUNTER_INIT{0xFFFFU};
// clang-format on

Checker::Checker(const ProfileConfig_04m& profileConfig)
    : IE2EChecker(),
      ProfileCommon(profileConfig, CHECKCOUNTER_INIT),
      m_stateMachine(profileConfig.smConfig, profileConfig.dataId)
{
    utils::Logger::GetInstance().LogDebug()
        << "Checker 4m Ctor: dataId=" << profileConfig.dataId
        << " sourceId=" << static_cast<uint32_t>(profileConfig.sourceId)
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
// RULECHECKER_comment(2, 1, check_max_parameters, "Function check() of class Checker exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
IE2EChecker::e2eResult Checker::check(const uint8_t*, std::size_t, const uint8_t*, std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kError, ara::com::e2e::SMState::kInvalid};
}
// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Function check() of class Checker exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
IE2EChecker::e2eResult Checker::check(MessageType messageType,
                                      MessageResult messageResult,
                                      uint32_t counter,
                                      const uint8_t* buffer,
                                      std::size_t length)
{
    e2eResult result{InternalProfileCheckStatus::kError, m_smStatus};

    if ((buffer == nullptr) && (length == 0UL))
    {
        result.checkStatus = InternalProfileCheckStatus::kNoNewData;
    }
    else if ((buffer != nullptr) && (length >= mConfig.minDataLength) && (length <= mConfig.maxDataLength)
             && ((messageType == MessageType::kRequest) || (messageType == MessageType::kResponse))
             && ((messageResult == MessageResult::kOk) || (messageResult == MessageResult::kError))
             && (counter <= COUNTER_MAX))
    {
        m_receivedAny = true;

        uint16_t receivedCounter{0U};
        uint32_t receivedSourceId{0U};

        bool valid = checkData(messageType,
                               messageResult,
                               receivedSourceId,
                               receivedCounter,
                               buffer,
                               static_cast<uint16_t>(length));
        if (valid)
        {
            if (receivedSourceId == mConfig.sourceId)
            {
                result.checkStatus = getCheckStatus(receivedCounter, counter);
            }
        }
    }
    else
    {
        utils::Logger::GetInstance().LogError()
            << "Checker::check 4m input inconsistency:"
            << " dataId=" << mConfig.dataId << " Input buffer=" << ((buffer == nullptr) ? "Null" : "Ok")
            << " Input length=" << length << " Input messageType=" << static_cast<uint32_t>(messageType)
            << " Input messageResult=" << static_cast<uint32_t>(messageResult) << " Input counter=" << counter;
    }

    // In case the E2E counter is different,no further processing is done.[SWS_CM_EXT_10465_1]
    if ((result.checkStatus != InternalProfileCheckStatus::kRepeated)
        && (result.checkStatus != InternalProfileCheckStatus::kWrongSequence))
    {
        result.smStatus = m_stateMachine.check(result.checkStatus);
        m_smStatus      = result.smStatus;
    }
    else
    {
        result.smStatus = m_smStatus;
    }

    utils::Logger::GetInstance().LogVerbose()
        << "Checker::check 4m:"
        << " dataId=" << mConfig.dataId << " sourceId=" << mConfig.sourceId << " counter=" << counter
        << " messageType=" << static_cast<uint32_t>(messageType)
        << " messageResult=" << static_cast<uint32_t>(messageResult) << " length=" << length
        << " ProfileCheckStatus=" << static_cast<uint32_t>(result.checkStatus)
        << " SMState=" << static_cast<uint32_t>(result.smStatus);
    return result;
}
// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Function check() of class Checker exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
IE2EChecker::e2eResult Checker::check(MessageType messageType,
                                      MessageResult messageResult,
                                      uint32_t& dataId,
                                      uint32_t& sourceId,
                                      uint32_t& counter,
                                      const uint8_t* buffer,
                                      std::size_t length)
{
    e2eResult result{InternalProfileCheckStatus::kError, m_smStatus};
    uint32_t receivedSourceId{0U};
    uint16_t receivedCounter{0U};

    if ((buffer == nullptr) && (length == 0UL))
    {
        result.checkStatus = InternalProfileCheckStatus::kNoNewData;
    }
    else if ((buffer != nullptr) && (length >= mConfig.minDataLength) && (length <= mConfig.maxDataLength)
             && ((messageType == MessageType::kRequest) || (messageType == MessageType::kResponse))
             && ((messageResult == MessageResult::kOk) || (messageResult == MessageResult::kError)))
    {
        m_receivedAny = true;

        bool valid = checkData(messageType,
                               messageResult,
                               receivedSourceId,
                               receivedCounter,
                               buffer,
                               static_cast<uint16_t>(length));

        if (valid)
        {
            // counter related errors cannot be detected on server-side.[constr_6300]
            result.checkStatus = InternalProfileCheckStatus::kOk;
        }
    }
    else
    {
        utils::Logger::GetInstance().LogError()
            << "Checker::check 4m input inconsistency:"
            << " dataId=" << mConfig.dataId << " Input buffer=" << ((buffer == nullptr) ? "Null" : "Ok")
            << " Input length=" << length << " Input messageType=" << static_cast<uint32_t>(messageType)
            << " Input messageResult=" << static_cast<uint32_t>(messageResult);
    }

    dataId          = mConfig.dataId;
    sourceId        = receivedSourceId;
    counter         = receivedCounter;
    result.smStatus = m_stateMachine.check(result.checkStatus);

    utils::Logger::GetInstance().LogVerbose()
        << "Checker::check 4m:"
        << " dataId=" << mConfig.dataId << " sourceId=" << sourceId << " counter=" << counter
        << " messageType=" << static_cast<uint32_t>(messageType)
        << " messageResult=" << static_cast<uint32_t>(messageResult) << " length=" << length
        << " ProfileCheckStatus=" << static_cast<uint32_t>(result.checkStatus)
        << " SMState=" << static_cast<uint32_t>(result.smStatus);
    return result;
}

void Checker::setOffset(uint32_t offset)
{
    mConfig.offset = static_cast<uint16_t>(offset & 0xFFFFU);
}
// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Function checkData() of class Checker exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
bool Checker::checkData(MessageType messageType,
                        MessageResult messageResult,
                        uint32_t& sourceId,
                        uint16_t& counter,
                        const uint8_t buffer[],
                        uint16_t length) const
{
    bool result{false};

    uint16_t receivedLength{getTypeValue<uint16_t>(&buffer[mConfig.offset + LENGTH_POS_IN_DATA],
                                                     ByteOrder::E2E_BIG_ENDIAN)};
    uint16_t receivedCounter{getTypeValue<uint16_t>(&buffer[mConfig.offset + COUNTER_POS_IN_DATA],
                                                      ByteOrder::E2E_BIG_ENDIAN)};
    uint32_t receivedDataId{getTypeValue<uint32_t>(&buffer[mConfig.offset + DATAID_POS_IN_DATA],
                                                     ByteOrder::E2E_BIG_ENDIAN)};
    uint32_t receivedCRC{getTypeValue<uint32_t>(&buffer[mConfig.offset + CRC_POS_IN_DATA], ByteOrder::E2E_BIG_ENDIAN)};

    uint32_t receivedSourceId{getTypeValue<uint32_t>(&buffer[mConfig.offset + SOURCEID_POS_IN_DATA],
                                                       ByteOrder::E2E_BIG_ENDIAN)};
    receivedSourceId &= SOURCE_ID_MASK;

    uint8_t receivedMessageType{static_cast<uint8_t>(
        (buffer[mConfig.offset + SOURCEID_POS_IN_DATA] >> MESSAGE_TYPE_SHIFT) & MESSAGE_TYPE_MASK)};

    uint8_t receivedMessageResult{static_cast<uint8_t>(
        (buffer[mConfig.offset + SOURCEID_POS_IN_DATA] >> MESSAGE_RESULT_SHIFT) & MESSAGE_RESULT_MASK)};

    uint32_t crcResult{calculateCrc(buffer, static_cast<uint32_t>(length))};

    if ((receivedCRC == crcResult) && (receivedDataId == mConfig.dataId) && (receivedLength == length)
        && (receivedMessageType == static_cast<uint8_t>(messageType))
        && (receivedMessageResult == static_cast<uint8_t>(messageResult)))
    {
        result = true;
    }

    sourceId = receivedSourceId;
    counter  = receivedCounter;

    return result;
}

InternalProfileCheckStatus Checker::getCheckStatus(uint16_t receivedCounter, uint32_t counter)
{
    InternalProfileCheckStatus checkStatus{InternalProfileCheckStatus::kError};

    // request and response counter have to be equal on client-side.[constr_6300]
    if (receivedCounter == counter)
    {
        // same as when DealtaCounter equals MaxDeltaCounter(1)
        checkStatus = InternalProfileCheckStatus::kOk;
    }
    else if (receivedCounter == static_cast<uint16_t>((counter - 1U) & 0xFFFFU))
    {
        // same as when DealtaCounter equals 0
        checkStatus = InternalProfileCheckStatus::kRepeated;
    }
    else
    {
        // same as when DealtaCounter > MaxDeltaCounter(1)
        checkStatus = InternalProfileCheckStatus::kWrongSequence;
    }

    return checkStatus;
}

} // namespace profile04m
} // namespace e2e
} // namespace com
