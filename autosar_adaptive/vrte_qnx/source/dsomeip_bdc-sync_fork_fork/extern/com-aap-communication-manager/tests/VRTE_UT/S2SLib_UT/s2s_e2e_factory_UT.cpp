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
// flatcfg stub
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"

// e2e factory mockin
#include "mockins/com/e2e/E2EFactory.hpp"

// Unit under test
#include "s2s/s2s_e2e_factory.hpp"

#include "gtest/gtest.h"
#include <functional>

namespace com
{
namespace s2s
{
namespace testing
{
using namespace ::testing;
using namespace COMCLIENTFlatBuffer;

/// @defgroup UT_S2SE2EFactory_Tests S2S E2E unit tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2SE2EFactory_UT
///     :id: TS_UT_S2SE2EFactory
///     :status: accepted
///     :tests: SC_COM_S2S
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing that the getProtectors and getCheckers are working correctly.
///
///     **Test Design**
///
///         Check the getProtectors and getCheckers functions of the s2s_e2e_factory header.
///
///         .. doxygengroup:: S2SE2EFactory_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class S2SE2EFactory_UT : public ::testing::Test
{
    // Helper structs for readability
    struct ISignalConfig
    {
        flatbuffers::String name;
        uint32_t length;
        ISignalTypeEnum type;
    };

    struct ISignalIPduMappingConfig
    {
        ByteOrderEnum packingByteOrder;
        uint32_t startPosition;
    };

public:
    S2SE2EFactory_UT()
    {
        // Create 2 mappings with sig1-sig3 and sig4-sig7
        createTriggerToEventMapping(defaultEventName,
                                    std::vector<ISignalConfig>(iSignalConfigs.begin(), iSignalConfigs.begin() + 3),
                                    std::vector<ISignalIPduMappingConfig>(iSignalIPduMappingConfigs.begin(),
                                                                          iSignalIPduMappingConfigs.begin() + 3));
        createTriggerToEventMapping(defaultEventName,
                                    std::vector<ISignalConfig>(iSignalConfigs.begin() + 3, iSignalConfigs.end()),
                                    std::vector<ISignalIPduMappingConfig>(iSignalIPduMappingConfigs.begin() + 3,
                                                                          iSignalIPduMappingConfigs.end()));

        com::e2e::mock::MockE2EFactory = &e2eFactory;
    }

    void createTriggerToEventMapping(flatbuffers::String& eventName,
                                     std::vector<ISignalConfig> iSignalConfigs,
                                     std::vector<ISignalIPduMappingConfig> iSignalIPduMappingConfigs)
    {
        ASSERT_EQ(iSignalConfigs.size(), iSignalIPduMappingConfigs.size());

        iSignalRefsVector.push_back({});
        auto& iSignalRefs = *iSignalRefsVector.back();

        for (auto i = 0U; i < iSignalConfigs.size(); ++i)
        {
            auto iSignalConfig            = iSignalConfigs[i];
            auto iSignalIPduMappingConfig = iSignalIPduMappingConfigs[i];

            // Create iSignalIPduMapping
            iSignalIPduMappings.push_back({});
            auto& iSignalIPduMapping = *iSignalIPduMappings.back();
            EXPECT_CALL(iSignalIPduMapping, packingByteOrder)
                .Times(AnyNumber())
                .WillRepeatedly(Return(iSignalIPduMappingConfig.packingByteOrder));
            EXPECT_CALL(iSignalIPduMapping, startPosition)
                .Times(AnyNumber())
                .WillRepeatedly(Return(iSignalIPduMappingConfig.startPosition));

            // Map iSignal to iSignalIPduMapping
            iSignals.push_back({});
            auto& iSignal = *iSignals.back();
            EXPECT_CALL(iSignal, name).Times(AnyNumber()).WillRepeatedly(Return(&iSignalConfig.name));
            EXPECT_CALL(iSignal, type).Times(AnyNumber()).WillRepeatedly(Return(iSignalConfig.type));
            EXPECT_CALL(iSignal, length).Times(AnyNumber()).WillRepeatedly(Return(iSignalConfig.length));
            EXPECT_CALL(iSignal, iSignalIPduMapping).Times(AnyNumber()).WillRepeatedly(Return(&iSignalIPduMapping));

            // Map iSignalRef to iSignal
            iSignalRefs.push_back({});
            auto& iSignalRef = *iSignalRefs.back();
            EXPECT_CALL(iSignalRef, iSignal).Times(AnyNumber()).WillRepeatedly(Return(&iSignal));
        }

        // Map iSignalGroup to iSignalRef
        iSignalGroups.push_back({});
        auto& iSignalGroup = *iSignalGroups.back();
        EXPECT_CALL(iSignalGroup, iSignals).Times(AnyNumber()).WillRepeatedly(Return(&iSignalRefs));
        EXPECT_CALL(iSignalGroup, s2sProtectionProps).Times(AnyNumber()).WillRepeatedly(Return(&s2sProtectionProps));
        EXPECT_CALL(iSignalGroup, length).Times(AnyNumber()).WillRepeatedly(Return(0));

        // Map iSignalTriggering to iSignalGroup
        iSignalTriggerings.push_back({});
        auto& iSignalTriggering = *iSignalTriggerings.back();
        EXPECT_CALL(iSignalTriggering, iSignalGroup).Times(AnyNumber()).WillRepeatedly(Return(&iSignalGroup));

        // Map signalTriggeringToEventMap to iSignalTriggering
        triggerToEventMappings.push_back({});
        auto& triggerToEventMapping = *triggerToEventMappings.back();
        EXPECT_CALL(triggerToEventMapping, iSignalTrigerring)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&iSignalTriggering));
        EXPECT_CALL(triggerToEventMapping, eventName).Times(AnyNumber()).WillRepeatedly(Return(&eventName));
    }

    /** @brief A mocked(-in) E2EFactory. */
    com::e2e::mock::Mock_E2EFactory e2eFactory;

    flatbuffers::String defaultEventName = "originalName";
    flatbuffers::Vector<flatbuffers::Offset<SignalTriggeringToEventMap>> triggerToEventMappings;
    flatbuffers::Vector<flatbuffers::Offset<ISignalTriggering>> iSignalTriggerings;
    flatbuffers::Vector<flatbuffers::Offset<ISignalGroup>> iSignalGroups;
    flatbuffers::Vector<flatbuffers::Offset<E2EProtectionProps>> s2sProtectionProps;
    std::vector<flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<ISignalRefs>>>> iSignalRefsVector;
    flatbuffers::Vector<flatbuffers::Offset<ISignal>> iSignals;
    flatbuffers::Vector<flatbuffers::Offset<ISignalIPduMapping>> iSignalIPduMappings;

    // Config values
    std::vector<ISignalIPduMappingConfig> iSignalIPduMappingConfigs{{ByteOrderEnum::MostSignificantByteFirst, 27},
                                                                    {ByteOrderEnum::MostSignificantByteFirst, 20},
                                                                    {ByteOrderEnum::MostSignificantByteLast, 32},
                                                                    {ByteOrderEnum::MostSignificantByteFirst, 48},
                                                                    {ByteOrderEnum::MostSignificantByteLast, 56},
                                                                    {ByteOrderEnum::MostSignificantByteFirst, 40},
                                                                    {ByteOrderEnum::Opaque, 32}};
    std::vector<ISignalConfig> iSignalConfigs{{"SIG1", 7, ISignalTypeEnum::Primitive},
                                              {"SIG2", 3, ISignalTypeEnum::Primitive},
                                              {"SIG3", 4, ISignalTypeEnum::Primitive},
                                              {"SIG4", 2, ISignalTypeEnum::Primitive},
                                              {"SIG5", 8, ISignalTypeEnum::Primitive},
                                              {"SIG6", 8, ISignalTypeEnum::Primitive},
                                              {"SIG7", 8, ISignalTypeEnum::Primitive}};
};

/// @addtogroup S2SE2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getCheckers and getProtectors with valid configuration**
///
/// **Test Steps**
///  1. Call getCheckers.
///  2. Call getProtectors.
///
/// **Expected Result**
///  2 configs are returned based on the 2 mappings. The start positions are (min(27, 20, 32) >> 3) = 2 and
///  (min(48, 56, 40, 32) >> 3) = 4
///
/// @endverbatim
TEST_F(S2SE2EFactory_UT, ValidConfig)
{
    // getCheckers
    {
        EXPECT_CALL(e2eFactory,
                    getE2E(&s2sProtectionProps,
                           _,
                           A<std::function<std::unique_ptr<com::e2e::IE2EChecker>(const com::e2e::ProfileConfig&)>>()))
            .Times(2);
        auto res = getCheckers(triggerToEventMappings, defaultEventName);
        ASSERT_EQ(res.size(), 2);
        EXPECT_EQ(res[0].startPosition, 2);
        EXPECT_EQ(res[1].startPosition, 4);
    }

    // getProtectors
    {
        EXPECT_CALL(e2eFactory,
                    getE2E(&s2sProtectionProps,
                           _,
                           A<std::function<std::unique_ptr<com::e2e::IE2EProtector>(const com::e2e::ProfileConfig&)>>()))
            .Times(2);
        auto res = getProtectors(triggerToEventMappings, defaultEventName);
        ASSERT_EQ(res.size(), 2);
        EXPECT_EQ(res[0].startPosition, 2);
        EXPECT_EQ(res[1].startPosition, 4);
    }
}

/// @addtogroup S2SE2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getCheckers and getProtectors with an unknown event name**
///
/// **Test Steps**
///  1. Call getCheckers.
///  2. Call getProtectors.
///
/// **Expected Result**
///  No configs are returned.
///
/// @endverbatim
TEST_F(S2SE2EFactory_UT, UnknownEventName)
{
    flatbuffers::String eventName = "notSoOriginalName";

    // getCheckers
    {
        EXPECT_CALL(e2eFactory,
                    getE2E(&s2sProtectionProps,
                           _,
                           A<std::function<std::unique_ptr<com::e2e::IE2EChecker>(const com::e2e::ProfileConfig&)>>()))
            .Times(0);
        auto res = getCheckers(triggerToEventMappings, eventName);
        EXPECT_TRUE(res.empty());
    }

    // getProtectors
    {
        EXPECT_CALL(e2eFactory,
                    getE2E(&s2sProtectionProps,
                           _,
                           A<std::function<std::unique_ptr<com::e2e::IE2EProtector>(const com::e2e::ProfileConfig&)>>()))
            .Times(0);
        auto res = getProtectors(triggerToEventMappings, eventName);
        EXPECT_TRUE(res.empty());
    }
}

/// @addtogroup S2SE2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getStartPosition with missing iSignal**
///
/// **Test Steps**
///  1. Call getStartPosition with missing iSignal.
///
/// **Expected Result**
///  0xFFFFFFFFU returned.
///
/// @endverbatim
TEST_F(S2SE2EFactory_UT, GetStartPositionWithMissingISignal)
{
    flatbuffers::Vector<flatbuffers::Offset<ISignal>> iNullMappingSignals;
    iNullMappingSignals.push_back({});

    auto& iNullMappingSignal = *iNullMappingSignals.back();
    EXPECT_CALL(iNullMappingSignal, iSignalIPduMapping).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iNullMappingSignal, iSignal).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    uint32_t res = getStartPosition(&iNullMappingSignals);

    EXPECT_EQ(0xFFFFFFFFU, res);
}

/// @addtogroup S2SE2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getLength with missing iSignal**
///
/// **Test Steps**
///  1. Call getLength with missing iSignal.
///
/// **Expected Result**
///  0 returned.
///
/// @endverbatim
TEST_F(S2SE2EFactory_UT, GetLengthPositionWithMissingISignal)
{
    uint32_t startPos = 0U;
    flatbuffers::Vector<flatbuffers::Offset<ISignal>> iNullMappingSignals;
    iNullMappingSignals.push_back({});

    auto& iNullMappingSignal = *iNullMappingSignals.back();
    EXPECT_CALL(iNullMappingSignal, iSignalIPduMapping).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iNullMappingSignal, iSignal).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    uint32_t res = getLength(&iNullMappingSignals, startPos);

    EXPECT_EQ(0U, res);
}

/// @addtogroup S2SE2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getCheckers and getProtectors with missing signal group**
///
/// **Test Steps**
///  1. Call getCheckers.
///  2. Call getProtectors.
///
/// **Expected Result**
///  Only the config with signals 4-7 is returned.
///
/// @endverbatim
TEST_F(S2SE2EFactory_UT, MissingSignalGroup)
{
    EXPECT_CALL(*iSignalTriggerings[0], iSignalGroup).Times(AnyNumber()).WillRepeatedly(Return(nullptr));

    // getCheckers
    {
        EXPECT_CALL(e2eFactory,
                    getE2E(&s2sProtectionProps,
                           _,
                           A<std::function<std::unique_ptr<com::e2e::IE2EChecker>(const com::e2e::ProfileConfig&)>>()))
            .Times(1);
        auto res = getCheckers(triggerToEventMappings, defaultEventName);
        ASSERT_EQ(res.size(), 1);
        EXPECT_EQ(res[0].startPosition, 4);
    }

    // getProtectors
    {
        EXPECT_CALL(e2eFactory,
                    getE2E(&s2sProtectionProps,
                           _,
                           A<std::function<std::unique_ptr<com::e2e::IE2EProtector>(const com::e2e::ProfileConfig&)>>()))
            .Times(1);
        auto res = getProtectors(triggerToEventMappings, defaultEventName);
        ASSERT_EQ(res.size(), 1);
        EXPECT_EQ(res[0].startPosition, 4);
    }
}

/// @addtogroup S2SE2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getCheckers and getProtectors missing signal group configuration**
///
/// **Test Steps**
///  1. Call getCheckers.
///  2. Call getProtectors.
///
/// **Expected Result**
///  No config returned for 1st mapping due to missing signals and for 2nd due to missing s2sProtectionProps.
///
/// @endverbatim
TEST_F(S2SE2EFactory_UT, MissingSignalGroupConfiguration)
{
    EXPECT_CALL(*iSignalGroups[0], iSignals).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*iSignalGroups[1], s2sProtectionProps).Times(AnyNumber()).WillRepeatedly(Return(nullptr));

    // getCheckers
    {
        EXPECT_CALL(e2eFactory,
                    getE2E(&s2sProtectionProps,
                           _,
                           A<std::function<std::unique_ptr<com::e2e::IE2EChecker>(const com::e2e::ProfileConfig&)>>()))
            .Times(0);
        auto res = getCheckers(triggerToEventMappings, defaultEventName);
        EXPECT_EQ(res.size(), 0);
    }

    // getProtectors
    {
        EXPECT_CALL(e2eFactory,
                    getE2E(&s2sProtectionProps,
                           _,
                           A<std::function<std::unique_ptr<com::e2e::IE2EProtector>(const com::e2e::ProfileConfig&)>>()))
            .Times(0);
        auto res = getProtectors(triggerToEventMappings, defaultEventName);
        EXPECT_EQ(res.size(), 0);
    }
}

} // namespace testing
} // namespace s2s
} // namespace com
