//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO Cooperation. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_STREAM_IMPL_MOCK_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_STREAM_IMPL_MOCK_H_

#include <gmock/gmock.h>

#include <string>

#include "ara/log/common.h"
#include "ara/log/log_stream.h"

#include "core/matcher_operators.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class LogStreamImplMock class
/// @brief Mock class implementation of the LogStreamImpl class, using the pImpl idiom
/// @details
///
/// The LogStreamImplMock class provides the mock interface definitions for the methods
/// defined in the LogStreamImpl class. To achieve this, it also inherits publically from
/// the ILogStreamImpl class - essentially sharing the same abstract base class with the
/// LogStreamImpl class for which it provides the mock APIs.
///
/// The GoogleTest MOCK_METHOD macro is used for the non-overloaded functions, while
/// individual overloaded stream operator and putValue methods are redirected via a
/// single mock_method called all_operators() of type void. This has been done due
/// to the GTest MOCK_METHOD being unable to support overloaded functions.
class LogStreamImplMock : public ILogStreamImpl {
   public:
    MOCK_METHOD0(Flush, void());
    MOCK_METHOD0(isActive, bool());
    MOCK_METHOD0(isMsgBufferEmpty, bool());
    MOCK_METHOD0(all_operators, void());
    MOCK_METHOD0(dispatchMsg, void());

    void operator<<(bool /*value*/) override {
        all_operators();
    }
    void operator<<(std::uint8_t /*value*/) override {
        all_operators();
    }
    void operator<<(std::uint16_t /*value*/) override {
        all_operators();
    }
    void operator<<(std::uint32_t /*value*/) override {
        all_operators();
    }
    void operator<<(std::uint64_t /*value*/) override {
        all_operators();
    }
    void operator<<(std::int8_t /*value*/) override {
        all_operators();
    }
    void operator<<(std::int16_t /*value*/) override {
        all_operators();
    }
    void operator<<(std::int32_t /*value*/) override {
        all_operators();
    }
    void operator<<(std::int64_t /*value*/) override {
        all_operators();
    }
    void operator<<(float /*value*/) override {
        all_operators();
    }
    void operator<<(double /*value*/) override {
        all_operators();
    }
    void operator<<(const char* const /*value*/) override {
        all_operators();
    }
    void operator<<(const ara::core::StringView /*value*/) override {
        all_operators();
    }
    void operator<<(const ara::core::String& /*value*/) override {
        all_operators();
    }
    void operator<<(ara::core::Span<const ara::core::Byte> /*data*/) override {
        all_operators();
    }
    void operator<<(ara::log::LogHex8 /*value*/) override {
        all_operators();
    }
    void operator<<(ara::log::LogHex16 /*value*/) override {
        all_operators();
    }
    void operator<<(ara::log::LogHex32 /*value*/) override {
        all_operators();
    }
    void operator<<(ara::log::LogHex64 /*value*/) override {
        all_operators();
    }
    void operator<<(ara::log::LogBin8 /*value*/) override {
        all_operators();
    }
    void operator<<(ara::log::LogBin16 /*value*/) override {
        all_operators();
    }
    void operator<<(ara::log::LogBin32 /*value*/) override {
        all_operators();
    }
    void operator<<(ara::log::LogBin64 /*value*/) override {
        all_operators();
    }
    void putValue(bool /*value*/, const char* /*name*/, const char* /*ignore*/) override {
        all_operators();
    }
    void putValue(std::uint8_t /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(std::uint16_t /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(std::uint32_t /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(std::uint64_t /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(std::int8_t /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(std::int16_t /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(std::int32_t /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(std::int64_t /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(float /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(double /*value*/, const char* /*name*/, const char* /*unit*/) override {
        all_operators();
    }
    void putValue(ara::core::StringView /*value*/, const char* /*name*/, const char* /*ignore*/) override {
        all_operators();
    }
    void putValue(const char* /*value*/, const char* /*name*/, const char* /*ignore*/) override {
        all_operators();
    }
    void putValue(ara::core::Span<const ara::core::Byte> /*value*/, const char* /*name*/,
                  const char* /*ignore*/) override {
        all_operators();
    }
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_STREAM_IMPL_MOCK_H_
