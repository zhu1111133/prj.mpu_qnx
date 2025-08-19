// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_ARGPARSERDEMO_H_
#define ARA_TSYNC_INTERNAL_ARGPARSERDEMO_H_

#include <ara/core/string.h>
#include <ara/core/string_view.h>

namespace ara {
namespace tsync {

class ArgParserDemo final {
   public:
    enum class DemoMode { Invalid, TimeBaseProvider, Fuzzer, StressTest };

    static constexpr std::size_t MAX_CONSUMER_THREADS = 255;

   public:
    ArgParserDemo() = delete;
    ~ArgParserDemo() = default;
    ArgParserDemo(int argCount, const char* const* argValues) noexcept;

    bool IsDebugEnabled() const noexcept;
    bool IsHelpRequested() const noexcept;
    bool IsSlowSimRequested() const noexcept;
    DemoMode GetDemoMode() const noexcept;
    ara::core::StringView GetInstanceSpecifier() const noexcept;
    std::size_t GetNumberOfConsumers() const noexcept;
    ara::core::StringView GetReportFileName() const noexcept;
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

#endif  // ARA_TSYNC_INTERNAL_ARGPARSERDEMO_H_
