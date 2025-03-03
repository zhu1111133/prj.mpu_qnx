

// /// ==============================================================================
// /// C O P Y R I G H T
// /// ------------------------------------------------------------------------------
// /// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
// ///
// /// The reproduction, distribution and utilization of this file as
// /// well as the communication of its contents to others without express
// /// authorization is prohibited. Offenders will be held liable for the
// /// payment of damages. All rights reserved in the event of the grant
// /// of a patent, utility model or design.
// /// ==============================================================================

// /// @file         tests/SWUP_IT/otaclient/Components/test_otaclient_function_manager_IT.cpp
// /// @brief
// /// @copyright    Robert Bosch GmbH 2022
// /// @author       XQU7SGH
// /// @version
// /// @remarks

// #pragma GCC diagnostic push
// #pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
// #pragma GCC diagnostic ignored "-Wsign-compare"
// #include <gtest/gtest.h>
// #pragma GCC diagnostic pop
// #include <memory>

// #define private public

// #include "typesdefine.hpp"
// #include "logger.hpp"
// #include "consolechannel.hpp"
// #include "logcontextcapturer.hpp"
// #include "functionmanager.hpp"
// #include "message_fun.hpp"
// #include "monkey.hpp"
// #include "commonconst.hpp"
// #include "pkginfo.hpp"
// #include "jsonpersistence.hpp"

// using namespace bosch::bsw::swupdate::per;
// using namespace bosch::bsw::flashadapter;
// using namespace bosch::bsw::swupdate::log;
// using namespace bosch::bsw::swupdate::com;


// class PkgInfoTar_Test : public ::testing::Test
// {
// public:
//     virtual void TearDown()
//     {
//         STUB;
//     }

//     virtual void SetUp()
//     {
//         STUB;
//         ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
//         logger = Logger::get();
//         logger->add(consoleChannel);
//         logger->setLevel(LogLevel::LTrace);

//         dataMgr = std::make_shared<DataMgr>(logger);
//         Persistence::Ptr araPersistence = std::make_shared<JsonPersistence>(String("./fla.db"));
//         DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger);
//         ComponentParameterRef parameterRef(logger, araPersistence, dataMgr);

//         pkgInfo = std::make_shared<PkgInfo>(parameterRef, pkgPath);
//     }

//     Logger::Ptr logger{nullptr};
//     DataMgr::Ptr dataMgr{nullptr};
//     const String pkgPath {"./update.zip"};
//     PkgInfo::Ptr pkgInfo;
// };

// TEST_F(PkgInfoTar_Test, getPackageFullPath)
// {
//     STUB;
//     EXPECT_EQ(pkgInfo->getPackageFullPath(), pkgPath);
// }

