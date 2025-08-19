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

#ifndef COM_E2E_TESTING_MOCK_E2EFACTORY_HPP
#define COM_E2E_TESTING_MOCK_E2EFACTORY_HPP

#include "config/implicit/Service.hpp"
#include "config/ipc/Service.hpp"
#include "config/someip/Service.hpp"
#include "e2e/E2EProfiles.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"

#include "gmock/gmock.h"

#include <functional>

namespace com
{
namespace e2e
{
namespace mock
{
class Mock_E2EFactory
{
public:
    MOCK_METHOD1(getE2EProtector, std::unique_ptr<IE2EProtector>(const ProfileConfig&));
    MOCK_METHOD1(getE2EChecker, std::unique_ptr<IE2EChecker>(const ProfileConfig&));
    MOCK_METHOD3(getE2E,
                 std::unique_ptr<IE2EChecker>(const void*,
                                              uint16_t,
                                              std::function<std::unique_ptr<IE2EChecker>(const ProfileConfig&)>));
    MOCK_METHOD3(getE2E,
                 std::unique_ptr<IE2EProtector>(const void*,
                                                uint16_t,
                                                std::function<std::unique_ptr<IE2EProtector>(const ProfileConfig&)>));
    MOCK_METHOD2(getEventE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::someip::ProvidedServiceInstance&,
                                                const com::config::someip::Event&));
    MOCK_METHOD2(getEventE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::ipc::ProvidedServiceInstance&,
                                                const com::config::ipc::Event&));
    MOCK_METHOD2(getEventE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::implicit::ProvidedServiceInstance&,
                                                const com::config::implicit::Event&));
    MOCK_METHOD2(getEventE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::someip::ProvidedServiceInstance&,
                                              const com::config::someip::Event&));
    MOCK_METHOD2(getEventE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::ipc::ProvidedServiceInstance&,
                                              const com::config::ipc::Event&));
    MOCK_METHOD2(getEventE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::implicit::ProvidedServiceInstance&,
                                              const com::config::implicit::Event&));
    MOCK_METHOD2(getMethodE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::someip::ProvidedServiceInstance&,
                                                const com::config::someip::Method&));
    MOCK_METHOD2(getMethodE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::ipc::ProvidedServiceInstance&,
                                                const com::config::ipc::Method&));
    MOCK_METHOD2(getMethodE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::implicit::ProvidedServiceInstance&,
                                                const com::config::implicit::Method&));
    MOCK_METHOD2(getMethodE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::someip::ProvidedServiceInstance&,
                                              const com::config::someip::Method&));
    MOCK_METHOD2(getMethodE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::ipc::ProvidedServiceInstance&,
                                              const com::config::ipc::Method&));
    MOCK_METHOD2(getMethodE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::implicit::ProvidedServiceInstance&,
                                              const com::config::implicit::Method&));
    MOCK_METHOD2(getEventE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::someip::RequiredServiceInstance&,
                                                const com::config::someip::Event&));
    MOCK_METHOD2(getEventE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::ipc::RequiredServiceInstance&,
                                                const com::config::ipc::Event&));
    MOCK_METHOD2(getEventE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::implicit::RequiredServiceInstance&,
                                                const com::config::implicit::Event&));
    MOCK_METHOD2(getEventE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::someip::RequiredServiceInstance&,
                                              const com::config::someip::Event&));
    MOCK_METHOD2(getEventE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::ipc::RequiredServiceInstance&,
                                              const com::config::ipc::Event&));
    MOCK_METHOD2(getEventE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::implicit::RequiredServiceInstance&,
                                              const com::config::implicit::Event&));
    MOCK_METHOD2(getMethodE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::someip::RequiredServiceInstance&,
                                                const com::config::someip::Method&));
    MOCK_METHOD2(getMethodE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::ipc::RequiredServiceInstance&,
                                                const com::config::ipc::Method&));
    MOCK_METHOD2(getMethodE2EProtector_,
                 std::unique_ptr<IE2EProtector>(const config::implicit::RequiredServiceInstance&,
                                                const com::config::implicit::Method&));
    MOCK_METHOD2(getMethodE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::someip::RequiredServiceInstance&,
                                              const com::config::someip::Method&));
    MOCK_METHOD2(getMethodE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::ipc::RequiredServiceInstance&,
                                              const com::config::ipc::Method&));
    MOCK_METHOD2(getMethodE2EChecker_,
                 std::unique_ptr<IE2EChecker>(const config::implicit::RequiredServiceInstance&,
                                              const com::config::implicit::Method&));
};

} // namespace mock
} // namespace e2e
} // namespace com

#endif // COM_E2E_TESTING_MOCK_PROFILE04_CHECKER_HPP
