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
#include "Profile04m_Protector.hpp"

#include "Profile_Utils.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile04m
{
Protector::Protector(const ProfileConfig_04m& profileConfig) : IE2EProtector(), ProfileCommon(profileConfig, 0)
{
    utils::Logger::GetInstance().LogDebug()
        << "Protector 4m Ctor: dataId=" << profileConfig.dataId
        << " sourceId=" << static_cast<uint32_t>(profileConfig.sourceId)
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
        << " minDataLength=" << static_cast<uint32_t>(profileConfig.minDataLength)
        << " maxDataLength=" << static_cast<uint32_t>(profileConfig.maxDataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);
}

std::size_t Protector::getE2EHeaderLength()
{
    return ProfileCommon::HEADER_LENGTH;
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function protect() of class Protector exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
ProtectStatus Protector::protect(uint8_t*, std::size_t, const uint8_t*, std::size_t)
{
    return ProtectStatus::kError;
}
// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Function protect() of class Protector exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
ProtectStatus Protector::protect(MessageType messageType,
                                 MessageResult messageResult,
                                 uint32_t& counter,
                                 uint8_t* buffer,
                                 std::size_t length)
{
    std::unique_lock<std::mutex> lk(mCounterMutex);
    counter = mCounter;

    ProtectStatus status
        = protect(messageType, messageResult, mConfig.sourceId, static_cast<uint32_t>(mCounter), buffer, length);
    if (status == ProtectStatus::kOk)
    {
        if (mCounter == 0xFFFFU)
        {
            mCounter = 0U;
        }
        else
        {
            mCounter++;
        }
    }

    return status;
}
// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Function protect() of class Protector exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on 
ProtectStatus Protector::protect(MessageType messageType,
                                 MessageResult messageResult,
                                 uint32_t sourceId,
                                 uint32_t counter,
                                 uint8_t buffer[],
                                 std::size_t length)
{
    if (buffer == nullptr)
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 4m input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input buffer=Null";
        return ProtectStatus::kNullBuffer;
    }

    if ((length < mConfig.minDataLength) || (length > mConfig.maxDataLength))
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 4m input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input length=" << length;
        return ProtectStatus::kIncorrectLength;
    }

    if (sourceId > SOURCE_ID_MAX)
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 4m input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input sourceId=" << sourceId;
        return ProtectStatus::kIncorrectSourceId;
    }

    if (counter > COUNTER_MAX)
    {
        utils::Logger::GetInstance().LogError() << "Protector::protect 4m input inconsistency:"
                                                << " dataId=" << mConfig.dataId << " Input counter=" << counter;
        return ProtectStatus::kIncorrectCounter;
    }

    if (!((messageType == MessageType::kRequest) || (messageType == MessageType::kResponse)))
    {
        utils::Logger::GetInstance().LogError()
            << "Protector::protect 4m input inconsistency:"
            << " dataId=" << mConfig.dataId << " Input messageType=" << static_cast<uint32_t>(messageType);
        return ProtectStatus::kIncorrectMessageType;
    }

    if (!((messageResult == MessageResult::kOk) || (messageResult == MessageResult::kError)))
    {
        utils::Logger::GetInstance().LogError()
            << "Protector::protect 4m input inconsistency:"
            << " dataId=" << mConfig.dataId << " Input messageResult=" << static_cast<uint32_t>(messageResult);
        return ProtectStatus::kIncorrectMessageResult;
    }

    putTypeValue<uint16_t>(&buffer[mConfig.offset + LENGTH_POS_IN_DATA],
                           static_cast<uint16_t>(length),
                           ByteOrder::E2E_BIG_ENDIAN);
    putTypeValue<uint16_t>(&buffer[mConfig.offset + COUNTER_POS_IN_DATA],
                           static_cast<uint16_t>(counter),
                           ByteOrder::E2E_BIG_ENDIAN);
    putTypeValue<uint32_t>(&buffer[mConfig.offset + DATAID_POS_IN_DATA], mConfig.dataId, ByteOrder::E2E_BIG_ENDIAN);

    putTypeValue<uint32_t>(&buffer[mConfig.offset + SOURCEID_POS_IN_DATA], sourceId, ByteOrder::E2E_BIG_ENDIAN);
    buffer[mConfig.offset + SOURCEID_POS_IN_DATA] |= static_cast<uint8_t>(static_cast<uint8_t>(messageType)
                                                                          << MESSAGE_TYPE_SHIFT);
    buffer[mConfig.offset + SOURCEID_POS_IN_DATA] |= static_cast<uint8_t>(static_cast<uint8_t>(messageResult)
                                                                          << MESSAGE_RESULT_SHIFT);

    uint32_t CrcResult{calculateCrc(buffer, static_cast<uint32_t>(length))};

    putTypeValue<uint32_t>(&buffer[mConfig.offset + CRC_POS_IN_DATA], CrcResult, ByteOrder::E2E_BIG_ENDIAN);

    utils::Logger::GetInstance().LogVerbose()
        << "Protector::protect 4m:"
        << " dataId=" << mConfig.dataId << " sourceId=" << sourceId << " counter=" << counter
        << " messageType=" << static_cast<uint32_t>(messageType)
        << " messageResult=" << static_cast<uint32_t>(messageResult) << " length=" << length;

    return ProtectStatus::kOk;
}

void Protector::setOffset(uint32_t offset)
{
    mConfig.offset = static_cast<uint16_t>(offset & 0xFFFFU);
}

} // namespace profile04m
} // namespace e2e
} // namespace com
