//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>

#include "ara/log/logger.h"
//#include "ara/log/logging.h"

using ::testing::_;

// This is an example of stuff mocklogger, where we only need to link to mock_librb-aralog.
// To actually mock logger, headers such as LoggerMock.h, LoggingMock.h and LogStreamStub.h should 
// be included. In this case, link to mock_librb-aralog is not needed.
class MockAraLogEx : public ::testing::Test{};

TEST_F(MockAraLogEx, LogFatal)
{
    ara::log::LogLevel logLevel = ara::log::LogLevel::kFatal;
    ara::log::Logger  ctxt("ctxId", "ctxDescription", logLevel);
    ara::log::Logger & ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    const char * testConstCar = "const char *";
    ara::core::StringView testStringView = "ara::core::StringView";

    ctx.LogFatal()
        << (bool) true
        << (uint8_t) 8
        << (uint16_t) 16 /*uint8_t, uint_32 and uint_64 defined as well*/
        << (uint32_t) 32
        << (uint64_t) 64
        << (int8_t) -8
        << (int16_t) -16
        << (int64_t) -64
        << (float) -3.14
        << (double) -3.14
        << ara::log::HexFormat((uint8_t)0xAB)
        << ara::log::BinFormat((uint8_t)0xCD)
        << ara::log::HexFormat((uint16_t)0xAB)
        << ara::log::BinFormat((uint16_t)0xCD)
        << ara::log::HexFormat((uint32_t)0xAB)
        << ara::log::BinFormat((uint32_t)0xCD)
        << ara::log::HexFormat((uint64_t)0xAB)
        << ara::log::BinFormat((uint64_t)0xCD)
        << testConstCar
        << testStringView;
}
