//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/log/writer.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBG 2024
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
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace log {

class Writer : virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_log_Writer, CTor);
    FRIEND_TEST(Test_ucm_lib_log_Writer, Output);
    FRIEND_TEST(Test_ucm_lib_log_Writer, Context);
    FRIEND_TEST(Test_ucm_lib_log_Writer, CTorMove);
    FRIEND_TEST(Test_ucm_lib_log_Writer, MessageLevelOK);
#endif

public:
    using level_type  = ara::ARATypes::LogLevelType;

    Writer() noexcept = default;

    explicit Writer(level_type) noexcept {}

    Writer(Writer&&) = default;

    Writer& operator=(Writer&&) = default;

    Writer(const Writer&)            = delete;
    Writer& operator=(const Writer&) = delete;

    virtual ~Writer()                = default;

    virtual void output(const Message&) noexcept {}

    auto loglevel() const noexcept {}
    void loglevel(level_type) noexcept {}

protected:
    void context(const Message&, char*, size_t) noexcept {}

    bool message_levelok(const Message&) const noexcept { return true; }
};

}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_LOG_WRITER_H_
