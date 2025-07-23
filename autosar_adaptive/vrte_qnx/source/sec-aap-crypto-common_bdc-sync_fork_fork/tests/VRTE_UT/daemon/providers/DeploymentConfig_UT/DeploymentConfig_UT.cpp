#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "AraCoreResultHelper.hpp"
#include "providers/DeploymentConfig.hpp"

#include <tuple>

using namespace testing;
using namespace svc::crypto::ksp;
using namespace svc::crypto::providers;

namespace svc
{
namespace crypto
{
namespace ksp
{
void PrintTo(const IKeyStorageProvider::CryptoObjectContainerProps& props, std::ostream* os)
{
    *os << "(" << static_cast<uint32_t>(props.Format) << ","
        << static_cast<uint16_t>(props.DeploymentType) << "," << props.TargetProvider << ")";
}
} // namespace ksp
namespace config
{
bool isEcuCfgConfig{false};

bool IsEcuCfgConfigSelected()
{
    return isEcuCfgConfig;
}
} // namespace config
} // namespace crypto
} // namespace svc

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto::ksp;

class DeploymentConfigTest : public ::testing::Test
{
public:
    DeploymentConfigTest() = default;

    std::shared_ptr<DeploymentConfig> m_deploymentConfig;
};

TEST_F(DeploymentConfigTest, GetPersistantKeyDeploymentManager)
{
    svc::crypto::config::isEcuCfgConfig = false;
    auto result = m_deploymentConfig->GetPersistantKeyStorageHandler(KeyDeploymentType::FILESYSTEM);
    ASSERT_NE(result, nullptr);

    svc::crypto::config::isEcuCfgConfig = true;
    result = m_deploymentConfig->GetPersistantKeyStorageHandler(KeyDeploymentType::FILESYSTEM);
    ASSERT_NE(result, nullptr);

    result = m_deploymentConfig->GetPersistantKeyStorageHandler(KeyDeploymentType::HARDWARE);
    ASSERT_NE(result, nullptr);

    result = m_deploymentConfig->GetPersistantKeyStorageHandler(KeyDeploymentType::CUSTOM1);
    ASSERT_FALSE(result);
}

TEST_F(DeploymentConfigTest, GetRuntimeKeyStorageHandler)
{
    auto result = m_deploymentConfig->GetRuntimeKeyStorageHandler(KeyDeploymentType::DEFAULT);

    result = m_deploymentConfig->GetRuntimeKeyStorageHandler(KeyDeploymentType::FILESYSTEM);
    ASSERT_NE(result, nullptr);

    result = m_deploymentConfig->GetRuntimeKeyStorageHandler(KeyDeploymentType::HARDWARE);
    ASSERT_NE(result, nullptr);

    result = m_deploymentConfig->GetRuntimeKeyStorageHandler(KeyDeploymentType::RT_HARDWARE);
    ASSERT_NE(result, nullptr);

    result = m_deploymentConfig->GetRuntimeKeyStorageHandler(KeyDeploymentType::CUSTOM1);
    ASSERT_FALSE(result);
}

class DeploymentConfigCompatibilityTest_P :
    public DeploymentConfigTest,
    public ::testing::WithParamInterface<std::tuple<IKeyStorageProvider::CryptoObjectContainerProps,
                                                    IKeyStorageProvider::CryptoObjectContainerProps,
                                                    bool>>
{
};

TEST_P(DeploymentConfigCompatibilityTest_P, GetDeploymentCompatibility)
{
    auto paramDeployment = GetParam();
    auto fromItem = std::get<0>(paramDeployment);
    auto toItem = std::get<1>(paramDeployment);
    bool expected = std::get<2>(paramDeployment);
    {
        auto result = m_deploymentConfig->GetDeploymentCompatibility(fromItem, toItem);
        ASSERT_EQ(result, expected) << "fromItem : " << ::testing::PrintToString(fromItem)
                                    << ", toItem:" << ::testing::PrintToString(toItem);
    }
}

INSTANTIATE_TEST_SUITE_P(
    DeploymentConfigCompatibility,
    DeploymentConfigCompatibilityTest_P,
    testing::Values(

        // Allow all from RAW
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            true),
        // Allow all From Raw - Variation of To Format
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            true),
        // Allow all From Raw - Variation of To DeploymentType
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            true),
        // Allow all From Raw - Variation of To TargetProvider
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            2U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            2U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            true),
        // Allow all from CUSTOM - Variation on To Format
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            true),
        // From and To TargetProvider are different - Variation on From Format - DeploymentType
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            2U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            2U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            2U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::RAW,
                                                            2U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            2U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            2U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            2U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            2U},
            false),
        // From Deployment is DEFAULT
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            true),
        // From Deployment is FILESYSTEM 
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            false),
        // From Deployment is HARDWARE, - variation in Format
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            false),
        // From Deployment is RT_HARDWARE, - variation in Format
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            true),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::DEFAULT,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            false),
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::RT_HARDWARE,
                                                            CryptoMaterialEncodingFormat::CUSTOM,
                                                            1U},
            false),
        // Special case - Not supported toItem DeploymentType
        std::make_tuple(
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::FILESYSTEM,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            IKeyStorageProvider::CryptoObjectContainerProps{KeyDeploymentType::CUSTOM2,
                                                            CryptoMaterialEncodingFormat::UNDEFINED,
                                                            1U},
            false)));

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
