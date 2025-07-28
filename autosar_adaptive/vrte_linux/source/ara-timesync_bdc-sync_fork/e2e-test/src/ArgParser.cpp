// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "ArgParser.h"

#include <algorithm>
#include <iostream>

namespace ara {
namespace tsync {
namespace e2e {

static constexpr const char* const kOperationModeConsumer = "consumer";
static constexpr const char* const kOperationModeProvider = "provider";

ArgParser::ArgParser(int argCount, const char* const* argValues) noexcept : argc_(argCount), argv_(argValues) {
}

bool ArgParser::IsDebugEnabled() const noexcept {
    return (FindOption("-d") != ArgParser::npos_);
}

bool ArgParser::IsHelpRequested() const noexcept {
    return (FindOption("-h") != ArgParser::npos_);
}

ArgParser::OperationMode ArgParser::GetOperationMode() const noexcept {
    int opt_pos = FindOption("-o");
    if ((opt_pos != ArgParser::npos_) && opt_pos + 1 < argc_) {
        ara::core::StringView sv(argv_[opt_pos + 1]);
        if (sv == kOperationModeConsumer) {
            return OperationMode::Consumer;
        } else if (sv == kOperationModeProvider) {
            return OperationMode::Provider;
        }
    }

    return OperationMode::Invalid;
}

ara::core::StringView ArgParser::GetTimebaseName() const noexcept {
    int opt_pos = FindOption("-t");
    if ((opt_pos != ArgParser::npos_) && opt_pos + 1 < argc_) {
        return argv_[opt_pos + 1];
    }

    return ara::core::StringView();
}

std::chrono::milliseconds ArgParser::GetInterval() const noexcept {
    int opt_pos = FindOption("-i");
    if ((opt_pos != ArgParser::npos_) && opt_pos + 1 < argc_) {
        int i = std::atoi(argv_[opt_pos + 1]);
        if (i > 0) {
            return std::chrono::milliseconds(i);
        }
    }

    return std::chrono::milliseconds(1000);
}

int ArgParser::FindOption(ara::core::StringView option) const noexcept {
    for (int i = 1; i < argc_; ++i) {
        if (option == argv_[i]) {
            return i;
        }
    }

    return ArgParser::npos_;
}

void ArgParser::PrintHelp(void) noexcept {
    static const char* help =
        "\ne2e testing options:\n"
        "----------------------------------------------------------------------------------------------------\n\n"
        "-o                     : [mandatory] Operation mode. This is either consumer or provider.\n"
        "-t                     : [mandatory] Timebase name.\n"
        "-i                     : [optional] Intervall in ms in which either\n"
        "                          - the consumer reads timebase information or\n"
        "                          - the provider updates timebase information\n"
        "                          -> default is 1000ms\n"
        "-d                     : [optional] Print additional debug information.\n"
        "-h                     : print this help screen.\n\n"
        "----------------------------------------------------------------------------------------------------\n\n";

    std::cout << help;
}

}  // namespace e2e
}  // namespace tsync
}  // namespace ara
