// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "ArgParserDaemon.h"

#include <algorithm>
#include <iostream>

namespace ara {
namespace tsync {

ArgParserDaemon::ArgParserDaemon(int argCount, const char* const* argValues) noexcept
    : _argc(argCount), _argv(argValues) {
}

bool ArgParserDaemon::IsDebugEnabled() const noexcept {
    return (FindOption("-d") != ArgParserDaemon::npos);
}

bool ArgParserDaemon::IsHelpRequested() const noexcept {
    return (FindOption("-h") != ArgParserDaemon::npos);
}

ara::core::StringView ArgParserDaemon::GetConfigPath() const noexcept {
    static const char* defaultCfgPath = "";

    int optPos = FindOption("-c");

    if ((optPos != ArgParserDaemon::npos) && optPos + 1 < _argc) {
        return _argv[optPos + 1];
    }

    return defaultCfgPath;
}

int ArgParserDaemon::FindOption(ara::core::StringView option) const noexcept {
    for (int i = 1; i < _argc; ++i) {
        if (option == _argv[i]) {
            return i;
        }
    }

    return -1;
}

void ArgParserDaemon::PrintHelp(void) noexcept {
    static const char* help =
        "RB timesync daemon options:\n"
        "----------------------------------------------------------------------------------------------------\n\n"
        "-c [pathToCfgFile]     : [mandatory] the json config file to be used by the daemon.\n"
        "-d                     : [optional] debug mode, will yield more output from the daemon.\n"
        "-h                     : print this help screen.\n\n"
        "----------------------------------------------------------------------------------------------------\n";

    std::cout << help;
}

}  // namespace tsync
}  // namespace ara
