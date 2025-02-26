//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Config.hpp"

// Unit Under Test
#include "ClientFlatConfig.cpp"

// Other includes
#include "gtest/gtest.h"

flatcfg::testing::Mock_Flatcfg* flatcfg::FlatCfg::global_mockFlatcfg = &mockFlatCfg;

namespace com
{
namespace config
{
namespace testing
{
/// @defgroup ClientFlatConfig_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ClientFlatConfig_UT
///     :id: TS_UT_CLIENTFLATCONFIG
///     :status: accepted
///     :tests: SWS_CM_EXT_00118_1, SWS_CM_EXT_00211
///     :tags: test_req_based, test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          ClientFlatConfig class.
///
///      **Test Design**
///
///          Call various member functions.
///
///     .. doxygengroup:: ClientFlatConfig_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class ClientFlatConfig_UT : public ::testing::Test
{
    using InstanceSpecifierOffset = flatbuffers::Offset<COMCLIENTFlatBuffer::InstanceSpecifier>;

protected:
    const flatbuffers::String instanceSpecifier0{"exe1/RootSwComp/pport1"};
    const flatbuffers::String instanceSpecifier1{"exe1/RootSwComp/pport2"};

    flatbuffers::Vector<InstanceSpecifierOffset> instanceSpecifiers;

    void SetUp() override
    {
        ON_CALL(*clientFlatConfig->comFb, instanceSpecifiers()).WillByDefault(Return(&instanceSpecifiers));
    }

    InstanceSpecifierOffset createInstanceSpecifier(const flatbuffers::String* name,
                                                    COMCLIENTFlatBuffer::DeploymentType deploymentType,
                                                    InstanceId instanceId,
                                                    uint16_t serviceId)
    {
        InstanceSpecifierOffset offset;
        ON_CALL(*offset, name()).WillByDefault(Return(name));
        ON_CALL(*offset, deploymentType()).WillByDefault(Return(deploymentType));
        ON_CALL(*offset, instanceId()).WillByDefault(Return(instanceId));
        ON_CALL(*offset, serviceId()).WillByDefault(Return(serviceId));
        return offset;
    }

public:
    ClientFlatConfig_UT()
        : instanceSpecifiers{
            createInstanceSpecifier(&instanceSpecifier0, COMCLIENTFlatBuffer::DeploymentType::IPC, 1, 1),
            createInstanceSpecifier(&instanceSpecifier0, COMCLIENTFlatBuffer::DeploymentType::SOMEIP, 2, 2),
            createInstanceSpecifier(&instanceSpecifier1, COMCLIENTFlatBuffer::DeploymentType::SOMEIP, 11, 3),
            createInstanceSpecifier(&instanceSpecifier1, COMCLIENTFlatBuffer::DeploymentType::IPC, 22, 4)}
    {
        commonExpects();
    }
};

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check config load in case of invalid FlatCfg**
///
/// **Test Steps**
///
///  Call loadCfg().
///
/// **Expected Result**
///
///  No calls to flatcfg::load() occur.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, LoadConfigError)
{
    // Error getting SW Cluster List
    {
        EXPECT_CALL(mockFlatCfg, getSwClusterList)
            .WillOnce(Return(Result<Vector<String>>::FromError(flatcfg::FlatCfgErrorCode::kUnknown)));
        EXPECT_CALL(mockFlatCfg, load).Times(0);
        clientFlatConfig->loadCfg();
    }

    // Empty SW Cluster List
    {
        Vector<String> fileList;
        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(fileList)));
        EXPECT_CALL(mockFlatCfg, load).Times(0);
        clientFlatConfig->loadCfg();
    }
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check config load in case of missing configuration*
///
/// **Test Steps**
///
///  Call loadCfg().
///
/// **Expected Result**
///
///  No call to pipc::sd::Runtime occur.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, LoadConfigError_nullbuffer)
{
    Vector<String> fileList = {"swCluster1"};
    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(fileList)));
    EXPECT_CALL(mockFlatCfg, load).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(nullptr)));
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(0);
    ClientFlatConfig config;
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that existing instance identifiers can be resolved**
///
/// **Test Steps**
///
///  1. Call ResolveInstanceIDs() with an existing instance specifier.
///  2. Verify that at least one instance identifier was returned with the
///     previously stored value.
///
/// **Expected Result**
///
///  1. Previously stored instance identifiers could be resolved.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, ResolveInstanceIDs_validSpecifier)
{
    {
        EXPECT_CALL(*clientFlatConfig->comFb, instanceSpecifiers()).Times(2);
        EXPECT_CALL(*instanceSpecifiers[0], name());
        EXPECT_CALL(*instanceSpecifiers[0], deploymentType());
        EXPECT_CALL(*instanceSpecifiers[0], instanceId());
        EXPECT_CALL(*instanceSpecifiers[0], serviceId());
        EXPECT_CALL(*instanceSpecifiers[1], name());
        EXPECT_CALL(*instanceSpecifiers[1], deploymentType());
        EXPECT_CALL(*instanceSpecifiers[1], instanceId());
        EXPECT_CALL(*instanceSpecifiers[1], serviceId());
        EXPECT_CALL(*instanceSpecifiers[2], name());
        EXPECT_CALL(*instanceSpecifiers[3], name());

        auto result = clientFlatConfig->ResolveInstanceIDs(ara::core::InstanceSpecifier("exe1/RootSwComp/pport1"));
        ASSERT_TRUE(result.HasValue());
        auto& container = result.Value();
        EXPECT_EQ(container.size(), 2);
        for (auto identifier : container)
        {
            bool expectedIdentifier = (identifier == ara::com::InstanceIdentifier("IPC:1:1"))
                                      || (identifier == ara::com::InstanceIdentifier("SOMEIP:2:2"));
            EXPECT_TRUE(expectedIdentifier);
        }
    }

    {
        EXPECT_CALL(*clientFlatConfig->comFb, instanceSpecifiers()).Times(2);
        EXPECT_CALL(*instanceSpecifiers[0], name());
        EXPECT_CALL(*instanceSpecifiers[1], name());
        EXPECT_CALL(*instanceSpecifiers[2], name());
        EXPECT_CALL(*instanceSpecifiers[2], deploymentType());
        EXPECT_CALL(*instanceSpecifiers[2], instanceId());
        EXPECT_CALL(*instanceSpecifiers[2], serviceId());
        EXPECT_CALL(*instanceSpecifiers[3], name());
        EXPECT_CALL(*instanceSpecifiers[3], deploymentType());
        EXPECT_CALL(*instanceSpecifiers[3], instanceId());
        EXPECT_CALL(*instanceSpecifiers[3], serviceId());

        auto result = clientFlatConfig->ResolveInstanceIDs(ara::core::InstanceSpecifier("exe1/RootSwComp/pport2"));
        ASSERT_TRUE(result.HasValue());
        auto& container = result.Value();
        EXPECT_EQ(container.size(), 2);
        for (auto identifier : container)
        {
            bool expectedIdentifier = (identifier == ara::com::InstanceIdentifier("SOMEIP:11:3"))
                                      || (identifier == ara::com::InstanceIdentifier("IPC:22:4"));
            EXPECT_TRUE(expectedIdentifier);
        }
    }
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: ResolveInstanceIDs with uninitialized comFb**
///
/// **Test Steps**
///
///  Call ResolveInstanceIDs() when instanceSpecifiers is null.
///
/// **Expected Result**
///
///  Instance specifier resolution fails.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, ResolveInstanceIDs_NullFlatBuffer)
{
    EXPECT_CALL(*clientFlatConfig->comFb, instanceSpecifiers()).WillOnce(Return(nullptr));
    auto result = ara::com::runtime::ResolveInstanceIDs(ara::core::InstanceSpecifier("exe1/RootSwComp/pport1"));
    EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kInstanceIDCouldNotBeResolved));
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nonexistent instance identifiers cannot be
/// resolved**
///
/// **Test Steps**
///
///  1. Call ResolveInstanceIDs() with a nonexistent instance specifier.
///  2. Verify that no instance identifier was found.
///
/// **Expected Result**
///
///  1. Resolution fails if nonexistent instance specifier is passed.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, ResolveInstanceIDs_invalidSpecifier)
{
    EXPECT_CALL(*clientFlatConfig->comFb, instanceSpecifiers()).Times(2);
    EXPECT_CALL(*instanceSpecifiers[0], name());
    EXPECT_CALL(*instanceSpecifiers[1], name());
    EXPECT_CALL(*instanceSpecifiers[2], name());
    EXPECT_CALL(*instanceSpecifiers[3], name());

    auto result = ara::com::runtime::ResolveInstanceIDs(ara::core::InstanceSpecifier("exe2/RootSwComp/pport1"));
    EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kInstanceIDCouldNotBeResolved));
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check printInstances() method**
///
/// **Test Steps**
///
///  Call printInstances() with different instances configured.
///
/// **Expected Result**
///
///  Calls pass.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, PrintInstances)
{
    // Ok config is checked on UT creation.

    flatbuffers::Vector<flatbuffers::Offset<ipc::ProvidedServiceInstance>>* nullInstances = nullptr;
    clientFlatConfig->printInstances(nullInstances);
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check get requiredInstance with interface name which is nullptr**
///
/// **Test Steps**
///
///  1. Call getIpcRequiredInstance() with interface name which is nullptr.
///  2. Call getSomeipRequiredInstance() with interface name which is nullptr.
///
/// **Expected Result**
///
///  1. The called returned nullptr.
///  2. The called returned nullptr.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, getRequiredInstanceInterfaceNameWhichIsNullptr)
{
    auto ipcInstance = ClientFlatConfig::GetInstance().getIpcRequiredInstance(ara::com::InstanceIdentifier("IPC:1:1"), nullptr);
    EXPECT_EQ(ipcInstance, nullptr);

    auto someIpInstance = ClientFlatConfig::GetInstance().getSomeipRequiredInstance(ara::com::InstanceIdentifier("SOMEIP:11:3"), nullptr);
    EXPECT_EQ(someIpInstance, nullptr);
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check getSomeipProvidedInstance() can handle missing
/// configuration**
///
/// **Test Steps**
///
///  1. Create a ClientFlatConfig with the comFb member set to nullptr to
///     simulate a missing configuration.
///  2. Call getSomeipProvidedInstance().
///
/// **Expected Result**
///
///  1. The called returned nullptr.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, getSomeipProvidedInstanceWithoutConfig)
{
    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{})));

    ClientFlatConfig config;
    config.comFb  = nullptr;
    auto instance = config.getSomeipProvidedInstance(ara::com::InstanceIdentifier("SOMEIP:11:3"), "myInterface");
    EXPECT_EQ(instance, nullptr);
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check getSomeipRequiredInstance() can handle missing
/// configuration**
///
/// **Test Steps**
///
///  1. Create a ClientFlatConfig with the comFb member set to nullptr to
///     simulate a missing configuration.
///  2. Call getSomeipRequiredInstance().
///
/// **Expected Result**
///
///  1. The called returned nullptr.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, getSomeipRequiredInstanceWithoutConfig)
{
    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{})));

    ClientFlatConfig config;
    config.comFb  = nullptr;
    auto instance = config.getSomeipRequiredInstance(ara::com::InstanceIdentifier("SOMEIP:11:3"), "myInterface");
    EXPECT_EQ(instance, nullptr);
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check getIpcProvidedInstance() can handle missing
/// configuration**
///
/// **Test Steps**
///
///  1. Create a ClientFlatConfig with the comFb member set to nullptr to
///     simulate a missing configuration.
///  2. Call getIpcProvidedInstance().
///
/// **Expected Result**
///
///  1. The called returned nullptr.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, getIpcProvidedInstanceWithoutConfig)
{
    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{})));

    ClientFlatConfig config;
    config.comFb  = nullptr;
    auto instance = config.getIpcProvidedInstance(ara::com::InstanceIdentifier("IPC:1:1"), "myInterface");
    EXPECT_EQ(instance, nullptr);
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check getIpcRequiredInstance() can handle missing
/// configuration**
///
/// **Test Steps**
///
///  1. Create a ClientFlatConfig with the comFb member set to nullptr to
///     simulate a missing configuration.
///  2. Call getIpcRequiredInstance().
///
/// **Expected Result**
///
///  1. The called returned nullptr.
///
/// @endverbatim
TEST_F(ClientFlatConfig_UT, getIpcRequiredInstanceWithoutConfig)
{
    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{})));

    ClientFlatConfig config;
    config.comFb  = nullptr;
    auto instance = config.getIpcRequiredInstance(ara::com::InstanceIdentifier("IPC:1:1"), "myInterface");
    EXPECT_EQ(instance, nullptr);
}

/// @addtogroup ClientFlatConfig_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check getThreadPoolSize() in different scenarios.
///
/// **Test Steps**
///
///  1. Call getThreadPoolSize() when comFb contains a valid configuration.
///  2. Create a ClientFlatConfig with the comFb member set to nullptr to
///     simulate a missing configuration.
///  3. Call getThreadPoolSize().
///
/// **Expected Result**
///
///  1. When comFb is valid, the expected value (64) is returned.
///  2. When comFb is null, 0 is returned.
///
TEST_F(ClientFlatConfig_UT, getThreadPoolSize)
{
    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{})));

    EXPECT_EQ(ClientFlatConfig::GetInstance().getThreadPoolSize(), 64U);

    ClientFlatConfig config;
    config.comFb = nullptr;
    EXPECT_EQ(config.getThreadPoolSize(), 0U);
}

} // namespace testing
} // namespace config
} // namespace com
