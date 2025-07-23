//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "logging/SecOCLogger.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <ara/core/initialization.h>
#include <filesystem>

using ::testing::_;
using namespace bosch::vrte::sec;

int main(int argc, char** argv)
{
    if (!getenv("ECUCFG_ENV_VAR_ROOTFOLDER"))
    {
        GTEST_LOG_(WARNING) << "ECUCFG_ENV_VAR_ROOTFOLDER not set, local run? setting it to tmp\n"
                  << std::endl;
        setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "/tmp/sec-aap-secoc/etc/ecu-cfg", 1);
    }
    GTEST_LOG_(INFO) << "Getting log ecucfg from " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER") << "\n";

    ara::core::Result<void> rtAraCore;
    rtAraCore = ara::core::Initialize();
     GTEST_LOG_(INFO) << "logger started";

    if (rtAraCore.HasValue() == false)
    {
        ara::core::ErrorCode ec = rtAraCore.Error();
        GTEST_LOG_(ERROR) << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    rtAraCore = ara::core::Deinitialize();
    if (rtAraCore.HasValue() == false)
    {
        ara::core::ErrorCode ec = rtAraCore.Error();
         GTEST_LOG_(ERROR) << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return result;
}
