//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "test_support.hpp"

#include <fstream>
#include <streambuf>
#include <iostream>

#include "TestLogger.hpp"
#include "Mock_ILogStaticDataAccessor.hpp"
#include "Mock_IFuncGroupUniqueIdTranslator.hpp"

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgPointee;

int main(int argc, char* argv[])
{
    // Setup mock logger
    TestLogger logger;
    exm::testing::Mock_IFuncGroupUniqueIdTranslator mockFuncGroupUniqueIdTranslator;
    exm::testing::Mock_ILogStaticDataAccessor mockLogStaticDataAccessor;
    exm::log::ILog::SetLogger(logger, mockLogStaticDataAccessor, mockFuncGroupUniqueIdTranslator);
    exm::log::ILog::SetLogLevel(exm::Severity::CT_DEBUG);
    char appInstName[] = "'dummyApp'";

    // Mock expect calls for mock logger
    EXPECT_CALL(mockLogStaticDataAccessor, GetProcessName(_, _))
            .WillRepeatedly(DoAll(SetArgPointee<1>(appInstName), Return(exm::StdReturnType::OK)));
    EXPECT_CALL(mockFuncGroupUniqueIdTranslator, GetFuncGroupState(_, _, _)).WillRepeatedly(Return(exm::StdReturnType::OK));

    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");
    return 0;
}