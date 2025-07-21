//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/log/writer.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_LOG_WRITER_H_
#define UCM_AAP_LIBRARY_LIB_LOG_WRITER_H_

#include <mutex>
#include <atomic>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/log/message.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace log {

class Writer
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_log_Writer, CTor);
    FRIEND_TEST(Test_ucm_lib_log_Writer, Output);
    FRIEND_TEST(Test_ucm_lib_log_Writer, Context);
    FRIEND_TEST(Test_ucm_lib_log_Writer, CTorMove);
    FRIEND_TEST(Test_ucm_lib_log_Writer, MessageLevelOK);
#endif

public:
    using level_type = ara::ARATypes::LogLevelType;

    Writer() noexcept = default;

    explicit Writer(level_type level);

    Writer(Writer&& other) noexcept;
    Writer& operator=(Writer&& other);

    Writer(const Writer&)            = delete;
    Writer& operator=(const Writer&) = delete;

    virtual ~Writer() = default;

    virtual void output(const Message& message) noexcept;

    ara::ARATypes::LogLevelType loglevel() const noexcept;
    void loglevel(level_type value) noexcept;

protected:
    mutable std::mutex mutex_{};

    void context(const Message& message, char* buff, size_t size) noexcept;

    bool message_levelok(const Message& message) const noexcept;

private:
    level_type level_{level_type::kVerbose};
};

inline bool Writer::message_levelok(const Message& message) const noexcept
{
    return static_cast<unsigned>(message.level()) <=
           static_cast<unsigned>(level_);
}

inline ara::ARATypes::LogLevelType Writer::loglevel() const noexcept
{
    return level_;
}

inline void Writer::loglevel(level_type value) noexcept
{
    level_ = value;
}

}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_LOG_WRITER_H_
