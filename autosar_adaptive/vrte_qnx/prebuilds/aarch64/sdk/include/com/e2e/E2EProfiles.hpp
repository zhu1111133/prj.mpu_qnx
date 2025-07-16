//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2020-2025 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef E2E_PROFILES_HPP
#define E2E_PROFILES_HPP

#include "config/someip/Service.hpp"

#include <array>
#include <cstdint>

namespace com
{
namespace e2e
{
/// @brief Enumeration used for crc calculation in some profiles
using DataIdMode = COMCLIENTFlatBuffer::DataIdModeEnum;

/// @brief Enumeration used to differentiate between profiles
enum struct ProfileType : uint8_t
{
    PROFILE_04,       ///< Enum value used for Profile 4
    PROFILE_05,       ///< Enum value used for Profile 5
    PROFILE_06,       ///< Enum value used for Profile 6
    PROFILE_07,       ///< Enum value used for Profile 7
    PROFILE_11,       ///< Enum value used for Profile 11
    PROFILE_22,       ///< Enum value used for Profile 22
    PROFILE_04M,      ///< Enum value used for Profile 4m
    PROFILE_DISABLED, ///< Enum value used for Disabled profile
};

/// @brief Structure used to configure the E2E State Machine
struct StateMachineConfig
{
    StateMachineConfig()
    {
    }
    // RULECHECKER_comment(1, 10, check_max_parameters, "Constructor for data-struct initializing all members.", true)
    StateMachineConfig(uint8_t windowSizeValid,
                       uint8_t windowSizeInvalid,
                       uint8_t windowSizeInit,
                       bool clearFromValidToInvalid,
                       uint8_t maxErrorStateInit,
                       uint8_t maxErrorStateInvalid,
                       uint8_t maxErrorStateValid,
                       uint8_t minOkStateInit,
                       uint8_t minOkStateInvalid,
                       uint8_t minOkStateValid)
        : windowSizeValid(windowSizeValid),
          windowSizeInvalid(windowSizeInvalid),
          windowSizeInit(windowSizeInit),
          clearFromValidToInvalid(clearFromValidToInvalid),
          maxErrorStateInit(maxErrorStateInit),
          maxErrorStateInvalid(maxErrorStateInvalid),
          maxErrorStateValid(maxErrorStateValid),
          minOkStateInit(minOkStateInit),
          minOkStateInvalid(minOkStateInvalid),
          minOkStateValid(minOkStateValid)
    {
    }

    uint8_t windowSizeValid{};      ///< Size of the valid window
    uint8_t windowSizeInvalid{};    ///< Size of the invalid window
    uint8_t windowSizeInit{};       ///< Size of the init window
    bool clearFromValidToInvalid{}; ///< Flag used to clear the counters when transitioning to invalid
    uint8_t maxErrorStateInit{};    ///< Max number of errors allowed in the init state
    uint8_t maxErrorStateInvalid{}; ///< Amount of samples that are required to remain in this state
    uint8_t maxErrorStateValid{};   ///< Max number of errors allowed in the valid state
    uint8_t minOkStateInit{};       ///< Min ok samples that are required to switch to next state
    uint8_t minOkStateInvalid{};    ///< Min ok samples that are required to switch to next state
    uint8_t minOkStateValid{};      ///< Min ok samples that are required to remain in this state
};

/// @brief Base structure used by other Profile configurations
struct ProfileConfig
{
    const ProfileType type;        ///< Current profile configuration type
    StateMachineConfig smConfig{}; ///< State Machine configuration associated to this profile

protected:
    ProfileConfig(ProfileType Type) : type(Type)
    {
    }
    ProfileConfig(ProfileType Type, StateMachineConfig SMConfig) : type(Type), smConfig(SMConfig)
    {
    }
};

/// @brief Structure used to configure profile 4
struct ProfileConfig_04 : public ProfileConfig
{
    // RULECHECKER_comment(1, 6, check_max_parameters, "ProfileConfig_04 struct exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    ProfileConfig_04(uint32_t DataId,
                     uint16_t MinDataLength,
                     uint16_t MaxDataLength,
                     uint16_t MaxDeltaCounter,
                     uint16_t Offset,
                     StateMachineConfig SMConfig)
        : ProfileConfig(ProfileType::PROFILE_04, SMConfig),
          dataId(DataId),
          minDataLength(MinDataLength),
          maxDataLength(MaxDataLength),
          maxDeltaCounter(MaxDeltaCounter),
          offset(Offset)
    {
    }

    uint32_t dataId;          ///< Profile 4 dataId
    uint16_t minDataLength;   ///< Profile 4 minDataLength
    uint16_t maxDataLength;   ///< Profile 4 maxDataLength
    uint16_t maxDeltaCounter; ///< Profile 4 maxDeltaCounter
    uint16_t offset;          ///< Profile 4 offset
};

/// @brief Structure used to configure profile 5
struct ProfileConfig_05 : public ProfileConfig
{
    // RULECHECKER_comment(1, 5, check_max_parameters, "Constructor for data-struct initializing all members.", true)
    ProfileConfig_05(uint16_t DataId,
                     uint16_t Length,
                     uint8_t MaxDeltaCounter,
                     uint16_t Offset,
                     StateMachineConfig SMConfig)
        : ProfileConfig(ProfileType::PROFILE_05, SMConfig),
          dataId(DataId),
          dataLength(Length),
          maxDeltaCounter(MaxDeltaCounter),
          offset(Offset)
    {
    }

    uint16_t dataId;         ///< Profile 5 dataId
    uint16_t dataLength;     ///< Profile 5 dataLength
    uint8_t maxDeltaCounter; ///< Profile 5 maxDeltaCounter
    uint16_t offset;         ///< Profile 5 offset
};

/// @brief Structure used to configure profile 6
struct ProfileConfig_06 : public ProfileConfig
{
    // RULECHECKER_comment(1, 6, check_max_parameters, "Constructor for data-struct initializing all members.", true)
    ProfileConfig_06(uint16_t DataId,
                     uint16_t MinDataLength,
                     uint16_t MaxDataLength,
                     uint16_t MaxDeltaCounter,
                     uint16_t Offset,
                     StateMachineConfig SMConfig)
        : ProfileConfig(ProfileType::PROFILE_06, SMConfig),
          dataId(DataId),
          minDataLength(MinDataLength),
          maxDataLength(MaxDataLength),
          maxDeltaCounter(MaxDeltaCounter),
          offset(Offset)
    {
    }

    uint16_t dataId;          ///< Profile 6 dataId
    uint16_t minDataLength;   ///< Profile 6 minDataLength
    uint16_t maxDataLength;   ///< Profile 6 maxDataLength
    uint16_t maxDeltaCounter; ///< Profile 6 maxDeltaCounter
    uint16_t offset;          ///< Profile 6 offset
};

/// @brief Structure used to configure profile 7
struct ProfileConfig_07 : public ProfileConfig
{
    // RULECHECKER_comment(1, 6, check_max_parameters, "Constructor for data-struct initializing all members.", true)
    ProfileConfig_07(uint32_t DataId,
                     uint32_t MinDataLength,
                     uint32_t MaxDataLength,
                     uint32_t MaxDeltaCounter,
                     uint32_t Offset,
                     StateMachineConfig SMConfig)
        : ProfileConfig(ProfileType::PROFILE_07, SMConfig),
          dataId(DataId),
          minDataLength(MinDataLength),
          maxDataLength(MaxDataLength),
          maxDeltaCounter(MaxDeltaCounter),
          offset(Offset)
    {
    }

    uint32_t dataId;          ///< Profile 7 dataId
    uint32_t minDataLength;   ///< Profile 7 minDataLength
    uint32_t maxDataLength;   ///< Profile 7 maxDataLength
    uint32_t maxDeltaCounter; ///< Profile 7 maxDeltaCounter
    uint32_t offset;          ///< Profile 7 offset
};

/// @brief Structure used to configure profile 11
struct ProfileConfig_11 : public ProfileConfig
{
    // RULECHECKER_comment(1, 6, check_max_parameters, "Constructor for data-struct initializing all members.", true)
    ProfileConfig_11(uint16_t DataId,
                     DataIdMode DataIdMode,
                     uint16_t DataLength,
                     uint8_t MaxDeltaCounter,
                     uint16_t CrcOffset,
                     StateMachineConfig SMConfig)
        : ProfileConfig(ProfileType::PROFILE_11, SMConfig),
          dataId(DataId),
          dataIdMode(DataIdMode),
          dataLength(DataLength), // [bit]
          maxDeltaCounter(MaxDeltaCounter),
          crcOffset(CrcOffset)
    {
    }

    uint16_t dataId;         ///< Profile 11 dataId
    DataIdMode dataIdMode;   ///< Profile 11 dataIdMode
    uint16_t dataLength;     ///< Profile 11 dataLength
    uint8_t maxDeltaCounter; ///< Profile 11 maxDeltaCounter
    uint16_t crcOffset;      ///< Profile 11 crcOffset
};

/// @brief Structure used to configure profile 22
struct ProfileConfig_22 : public ProfileConfig
{
    // RULECHECKER_comment(1, 7, check_max_parameters, "Constructor for data-struct initializing all members.", true)
    ProfileConfig_22(const std::array<uint8_t, 16U> DataIdList,
                     uint16_t Length, // Length in bits.
                     uint8_t MaxDeltaCounter,
                     uint8_t Offset, // Length in bits.
                     StateMachineConfig SMConfig)
        : ProfileConfig(ProfileType::PROFILE_22, SMConfig),
          dataIdList(DataIdList),
          dataLength(Length),
          maxDeltaCounter(MaxDeltaCounter),
          offset(Offset)
    {
    }

    std::array<uint8_t, 16U> dataIdList; ///< Profile 22 An array of Data IDs for protection against masquerading.
    uint16_t dataLength;                 ///< Profile 22 Length of Data, in Bytes (/8 in ProfileCommon ctor).
    uint8_t maxDeltaCounter; ///< Profile 22 Initial maximum allowed gap between two counter values of two consecutively
                             ///< received valid Data.
    uint8_t offset;          ///< Profile 22 Offset of the E2E header in Bytes (/8 in ProfileCommon ctor).
};

/// @brief Structure used to configure profile 4m
struct ProfileConfig_04m : public ProfileConfig
{
    // RULECHECKER_comment(1, 7, check_max_parameters, "Constructor for data-struct initializing all members.", true)
    ProfileConfig_04m(uint32_t DataId,
                      uint16_t MinDataLength,
                      uint16_t MaxDataLength,
                      uint32_t SourceId,
                      uint16_t MaxDeltaCounter,
                      uint16_t Offset,
                      StateMachineConfig SMConfig)
        : ProfileConfig(ProfileType::PROFILE_04M, SMConfig),
          dataId(DataId),
          minDataLength(MinDataLength),
          maxDataLength(MaxDataLength),
          sourceId(SourceId),
          maxDeltaCounter(MaxDeltaCounter),
          offset(Offset)
    {
    }

    uint32_t dataId;          ///< Profile 4m dataId
    uint16_t minDataLength;   ///< Profile 4m minDataLength
    uint16_t maxDataLength;   ///< Profile 4m maxDataLength
    uint32_t sourceId;        ///< Profile 4m sourceId
    uint16_t maxDeltaCounter; ///< Profile 4m maxDeltaCounter
    uint16_t offset;          ///< Profile 4m offset
};

/// @brief Structure used to configure disabled profile
struct ProfileConfig_Disabled : public ProfileConfig
{
    ProfileConfig_Disabled() : ProfileConfig(ProfileType::PROFILE_DISABLED)
    {
    }
};

} // namespace e2e
} // namespace com

#endif
