// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_E2E_ARGPARSER_HPP_INCLUDED
#define ARA_TSYNC_E2E_ARGPARSER_HPP_INCLUDED

#include <chrono>

#include "ara/core/string.h"
#include "ara/core/string_view.h"

namespace ara {
namespace tsync {
namespace e2e {

class ArgParser final {
   public:
    enum class OperationMode : uint32_t { Invalid, Consumer, Provider };

    ArgParser() = delete;
    ~ArgParser() = default;
    ArgParser(int argCount, const char* const* argValues) noexcept;

    bool IsDebugEnabled() const noexcept;
    bool IsHelpRequested() const noexcept;
    OperationMode GetOperationMode() const noexcept;
    ara::core::StringView GetTimebaseName() const noexcept;
    std::chrono::milliseconds GetInterval() const noexcept;
    static void PrintHelp(void) noexcept;

   private:
    int FindOption(ara::core::StringView option) const noexcept;

   private:
    int argc_ = 0;
    const char* const* argv_;
    static constexpr int npos_ = -1;
};

}  // namespace e2e
}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_E2E_ARGPARSER_HPP_INCLUDED
