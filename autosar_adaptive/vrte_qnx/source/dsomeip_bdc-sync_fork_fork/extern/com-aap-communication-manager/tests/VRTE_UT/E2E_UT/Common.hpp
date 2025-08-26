//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
// stub client flatcfg
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"

//
#include "Crc.hpp"
#include "e2e/E2EFactory.hpp"

namespace com
{
namespace e2e
{
using namespace ::testing;
using namespace com::config;

// inline namespace used to put the variables into a testing namespace but make it available for all tests
inline namespace testing
{
static StateMachineConfig smConfigValid{10, 9, 8, false, 4, 4, 4, 3, 3, 3};
static StateMachineConfig smConfigInvalid{0, 9, 8, false, 4, 4, 4, 3, 3, 3};
} // namespace testing

static someip::ProvidedServiceInstance instance;
static ipc::Event ipcEvent;
static ipc::Method ipcMethod;
static someip::Event someipEvent;
static someip::Method someipMethod;
static flatbuffers::Offset<COMCLIENTFlatBuffer::E2EProtectionProps> protectionProps;
static COMCLIENTFlatBuffer::E2EProfileConfig profileConfig;
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::E2EProtectionProps>> eventProtectionProps(1);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::E2EProtectionProps>> methodProtectionProps(1);

__attribute__((unused)) static void commonExpects()
{
    EXPECT_CALL(instance, eventProtectionProps).Times(AnyNumber()).WillRepeatedly(Return(&eventProtectionProps));
    EXPECT_CALL(instance, methodProtectionProps).Times(AnyNumber()).WillRepeatedly(Return(&methodProtectionProps));

    EXPECT_CALL(someipEvent, id).Times(AnyNumber()).WillRepeatedly(Return(1337));
    EXPECT_CALL(someipMethod, id).Times(AnyNumber()).WillRepeatedly(Return(1337));

    eventProtectionProps[0]  = protectionProps;
    methodProtectionProps[0] = protectionProps;

    EXPECT_CALL(*protectionProps, dataId).Times(AnyNumber()).WillRepeatedly(Return(0));
    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(0));
    EXPECT_CALL(*protectionProps, maxDataLength).Times(AnyNumber()).WillRepeatedly(Return(0));
    EXPECT_CALL(*protectionProps, dataLength).Times(AnyNumber()).WillRepeatedly(Return(0));
    EXPECT_CALL(*protectionProps, sourceId).Times(AnyNumber()).WillRepeatedly(Return(0));
    EXPECT_CALL(*protectionProps, profileConfig).Times(AnyNumber()).WillRepeatedly(Return(&profileConfig));
    EXPECT_CALL(*protectionProps, componentId).Times(AnyNumber()).WillRepeatedly(Return(1337));

    static flatbuffers::String name = "noProfile";
    EXPECT_CALL(profileConfig, profileName).Times(AnyNumber()).WillRepeatedly(Return(&name));
    EXPECT_CALL(profileConfig, clearFromValidToInvalid)
        .Times(AnyNumber())
        .WillRepeatedly(Return(smConfigValid.clearFromValidToInvalid));
    EXPECT_CALL(profileConfig, maxDeltaCounter).Times(AnyNumber()).WillRepeatedly(Return(0));
    EXPECT_CALL(profileConfig, dataIdMode)
        .Times(AnyNumber())
        .WillRepeatedly(Return(COMCLIENTFlatBuffer::DataIdModeEnum::Alternating8Bit));
    EXPECT_CALL(profileConfig, maxErrorStateInit)
        .Times(AnyNumber())
        .WillRepeatedly(Return(smConfigValid.maxErrorStateInit));
    EXPECT_CALL(profileConfig, maxErrorStateInvalid)
        .Times(AnyNumber())
        .WillRepeatedly(Return(smConfigValid.maxErrorStateInvalid));
    EXPECT_CALL(profileConfig, maxErrorStateValid)
        .Times(AnyNumber())
        .WillRepeatedly(Return(smConfigValid.maxErrorStateValid));
    EXPECT_CALL(profileConfig, minOkStateInit).Times(AnyNumber()).WillRepeatedly(Return(smConfigValid.minOkStateInit));
    EXPECT_CALL(profileConfig, minOkStateInvalid)
        .Times(AnyNumber())
        .WillRepeatedly(Return(smConfigValid.minOkStateInvalid));
    EXPECT_CALL(profileConfig, minOkStateValid).Times(AnyNumber()).WillRepeatedly(Return(smConfigValid.minOkStateValid));
    EXPECT_CALL(profileConfig, windowSizeInit).Times(AnyNumber()).WillRepeatedly(Return(smConfigValid.windowSizeInit));
    EXPECT_CALL(profileConfig, windowSizeInvalid)
        .Times(AnyNumber())
        .WillRepeatedly(Return(smConfigValid.windowSizeInvalid));
    EXPECT_CALL(profileConfig, windowSizeValid).Times(AnyNumber()).WillRepeatedly(Return(smConfigValid.windowSizeValid));
}

namespace profile04
{
namespace testing
{
static constexpr uint32_t DATA_ID{0x12345678};
static constexpr uint32_t HEADER_BIT_LEN{96U};
static constexpr uint32_t DATALEN_BIT_MAX{32768U};
static constexpr uint32_t ACCEPTED_DATA_LOST{2U};
static constexpr uint16_t OFFSET{0U};

static ProfileConfig_04 cfgValid{DATA_ID, HEADER_BIT_LEN, DATALEN_BIT_MAX, ACCEPTED_DATA_LOST, OFFSET, smConfigValid};

__attribute__((unused)) static void cfgExpects()
{
    static flatbuffers::String name = "PROFILE_04";
    EXPECT_CALL(profileConfig, profileName).Times(AnyNumber()).WillRepeatedly(Return(&name));
    EXPECT_CALL(*protectionProps, dataId).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataId));
    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.minDataLength));
    EXPECT_CALL(*protectionProps, maxDataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDataLength));
    EXPECT_CALL(profileConfig, maxDeltaCounter).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDeltaCounter));
}

} // namespace testing
} // namespace profile04

namespace profile04m
{
namespace testing
{
static constexpr uint32_t DATA_ID{0x12345678};
static constexpr uint32_t DATALEN_BIT_MIN{128U};
static constexpr uint32_t DATALEN_BIT_MAX{32768U};
static constexpr uint32_t SOURCE_ID{0x09876543};
static constexpr uint32_t ACCEPTED_DATA_LOST{1U};
static constexpr uint16_t OFFSET{0U};

static ProfileConfig_04m
    cfgValid{DATA_ID, DATALEN_BIT_MIN, DATALEN_BIT_MAX, SOURCE_ID, ACCEPTED_DATA_LOST, OFFSET, smConfigValid};
static ProfileConfig_04m
    cfgValidServer{DATA_ID, DATALEN_BIT_MIN, DATALEN_BIT_MAX, 0, ACCEPTED_DATA_LOST, OFFSET, smConfigValid};

__attribute__((unused)) static void cfgExpects()
{
    static flatbuffers::String name = "PROFILE_04m";
    EXPECT_CALL(profileConfig, profileName).Times(AnyNumber()).WillRepeatedly(Return(&name));
    EXPECT_CALL(*protectionProps, dataId).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataId));
    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.minDataLength));
    EXPECT_CALL(*protectionProps, maxDataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDataLength));
    EXPECT_CALL(*protectionProps, sourceId).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.sourceId));
    EXPECT_CALL(profileConfig, maxDeltaCounter).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDeltaCounter));
}

} // namespace testing
} // namespace profile04m

namespace profile05
{
namespace testing
{
static constexpr uint16_t DATA_ID{0x1234};
static constexpr uint16_t HEADER_BIT_LEN{24U};
static constexpr uint16_t DATALEN_BIT_MAX{32768U};
static constexpr uint16_t DATALEN_BIT{64U};
static constexpr uint8_t ACCEPTED_DATA_LOST{2U};
static constexpr uint16_t OFFSET{0U};

static ProfileConfig_05 cfgValid{DATA_ID, DATALEN_BIT, ACCEPTED_DATA_LOST, OFFSET, smConfigValid};

__attribute__((unused)) static void cfgExpects()
{
    static flatbuffers::String name = "PROFILE_05";
    EXPECT_CALL(profileConfig, profileName).Times(AnyNumber()).WillRepeatedly(Return(&name));
    EXPECT_CALL(*protectionProps, dataId).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataId));
    EXPECT_CALL(*protectionProps, dataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataLength));
    EXPECT_CALL(profileConfig, maxDeltaCounter).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDeltaCounter));
}

} // namespace testing
} // namespace profile05

namespace profile06
{
namespace testing
{
static constexpr uint16_t DATA_ID{0x1234};
static constexpr uint16_t HEADER_BIT_LEN{40U};
static constexpr uint16_t DATALEN_BIT_MAX{32768U};
static constexpr uint16_t ACCEPTED_DATA_LOST{2U};
static constexpr uint16_t OFFSET{0U};

static ProfileConfig_06 cfgValid{DATA_ID, HEADER_BIT_LEN, DATALEN_BIT_MAX, ACCEPTED_DATA_LOST, OFFSET, smConfigValid};

__attribute__((unused)) static void cfgExpects()
{
    static flatbuffers::String name = "PROFILE_06";
    EXPECT_CALL(profileConfig, profileName).Times(AnyNumber()).WillRepeatedly(Return(&name));
    EXPECT_CALL(*protectionProps, dataId).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataId));
    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.minDataLength));
    EXPECT_CALL(*protectionProps, maxDataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDataLength));
    EXPECT_CALL(profileConfig, maxDeltaCounter).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDeltaCounter));
}

} // namespace testing
} // namespace profile06

namespace profile07
{
namespace testing
{
static constexpr uint32_t DATA_ID{0x1A1B1C1D};
static constexpr uint32_t HEADER_BIT_LEN{160U};
static constexpr uint32_t DATALEN_BIT_MAX{0x2000000U};
static constexpr uint32_t ACCEPTED_DATA_LOST{2U};
static constexpr uint32_t OFFSET{0U};

static ProfileConfig_07 cfgValid{DATA_ID, HEADER_BIT_LEN, DATALEN_BIT_MAX, ACCEPTED_DATA_LOST, OFFSET, smConfigValid};

__attribute__((unused)) static void cfgExpects()
{
    static flatbuffers::String name = "PROFILE_07";
    EXPECT_CALL(profileConfig, profileName).Times(AnyNumber()).WillRepeatedly(Return(&name));
    EXPECT_CALL(*protectionProps, dataId).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataId));
    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.minDataLength));
    EXPECT_CALL(*protectionProps, maxDataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDataLength));
    EXPECT_CALL(profileConfig, maxDeltaCounter).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDeltaCounter));
}

} // namespace testing
} // namespace profile07

namespace profile11
{
namespace testing
{
static constexpr uint16_t DATA_ID{0x123};
static constexpr uint16_t HEADER_BIT_LEN{16U};
static constexpr uint16_t DATALEN_BIT_MAX{32768U};
static constexpr uint16_t DATALEN{0x40U};
static constexpr uint8_t COUNTER_MAX{0x0EU};
static constexpr uint8_t ACCEPTED_DATA_LOST{2U};
static constexpr uint16_t OFFSET{0U};

static constexpr DataIdMode DATAID_NIBBLE{DataIdMode::Lower12Bit};
static constexpr DataIdMode DATAID_BOTH{DataIdMode::All16Bit};

static ProfileConfig_11 cfgValid{DATA_ID, DATAID_BOTH, DATALEN, ACCEPTED_DATA_LOST, OFFSET, smConfigValid};
static ProfileConfig_11 cfgValidNibble{DATA_ID, DATAID_NIBBLE, DATALEN, ACCEPTED_DATA_LOST, OFFSET, smConfigValid};

__attribute__((unused)) static void cfgExpects()
{
    static flatbuffers::String name = "PROFILE_11";
    EXPECT_CALL(profileConfig, profileName).Times(AnyNumber()).WillRepeatedly(Return(&name));
    EXPECT_CALL(*protectionProps, dataId).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataId));
    EXPECT_CALL(profileConfig, dataIdMode).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataIdMode));
    EXPECT_CALL(*protectionProps, dataLength).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.dataLength));
    EXPECT_CALL(profileConfig, maxDeltaCounter).Times(AnyNumber()).WillRepeatedly(Return(cfgValid.maxDeltaCounter));
}

} // namespace testing
} // namespace profile11

namespace profile_disabled
{
namespace testing
{
static ProfileConfig_Disabled profileDisabledConfig;
} // namespace testing
} // namespace profile_disabled

} // namespace e2e
} // namespace com
