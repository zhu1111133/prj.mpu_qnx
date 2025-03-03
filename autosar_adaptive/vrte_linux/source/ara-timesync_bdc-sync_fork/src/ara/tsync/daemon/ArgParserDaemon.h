// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_ARGPARSERDAEMON_H_
#define ARA_TSYNC_ARGPARSERDAEMON_H_

#include <ara/core/string.h>
#include <ara/core/string_view.h>

namespace ara {
namespace tsync {

class ArgParserDaemon final {
   public:
    ArgParserDaemon() = delete;
    ~ArgParserDaemon() = default;
    ArgParserDaemon(int argCount, const char* const* argValues) noexcept;

    bool IsDebugEnabled() const noexcept;
    bool IsHelpRequested() const noexcept;
    ara::core::StringView GetConfigPath() const noexcept;

    static void PrintHelp(void) noexcept;

   private:
    int FindOption(ara::core::StringView option) const noexcept;

   private:
    int _argc = 0;
    const char* const* _argv;

    static constexpr int npos = -1;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_ARGPARSERDAEMON_H_
