//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCK_IDEPLOYMENTCONFIGFILEMANAGER_HPP_
#define MOCK_IDEPLOYMENTCONFIGFILEMANAGER_HPP_

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "AraCoreResultHelper.hpp"
#include "config/flatcfg/DeploymentConfigFileManager.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
class MockIDeploymentConfigFileManager
{
public:
    static MockIDeploymentConfigFileManager* mPtr;

    MockIDeploymentConfigFileManager()
    {
        mPtr = this;

        ON_CALL(*this, UpdateDeploymentFileConfig)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

        ON_CALL(*this, IsPayloadEmpty)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

        ON_CALL(*this, Clear)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

        ON_CALL(*this, GetContentProps)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

        ON_CALL(*this, GetPayloadData)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

        ON_CALL(*this, GetUpdateCounter)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));
    }
    ~MockIDeploymentConfigFileManager()
    {
        mPtr = nullptr;
    }

    MOCK_METHOD(ara::core::Result<void>,
                UpdateDeploymentFileConfig,
                (ksp::KeySlotId,
                 const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType&,
                 const std::uint8_t*,
                 std::size_t,
                 std::uint32_t));

    MOCK_METHOD(ara::core::Result<bool>, IsPayloadEmpty, (ksp::KeySlotId), (const));

    MOCK_METHOD(ara::core::Result<void>, Clear, (ksp::KeySlotId));

    MOCK_METHOD(
        ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
        GetContentProps,
        (ksp::KeySlotId),
        (const));

    MOCK_METHOD(ara::core::Result<void>,
                GetPayloadData,
                (ksp::KeySlotId, std::uint8_t*, std::size_t),
                (const));

    MOCK_METHOD(ara::core::Result<const std::uint32_t>,
                GetUpdateCounter,
                (const ksp::KeySlotId),
                (const));
};
} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc

#endif
