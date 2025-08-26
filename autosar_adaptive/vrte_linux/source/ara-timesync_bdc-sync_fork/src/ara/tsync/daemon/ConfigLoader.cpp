// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "ConfigLoader.h"

#include <unistd.h>

#include <iostream>

#include "json/json_input_istream.h"

using namespace bosch::vrte::json;

namespace ara {
namespace tsync {

void ConfigLoader::Open(ara::core::StringView configPath) noexcept {
    _parsed = false;
    _strm.close();
    _strm.open(configPath.data());
    if (!_strm.is_open()) {
        std::cerr << "tsyncd: ConfigLoader::Open - Configuration file " << configPath << " could not be opened.\n";
        std::exit(EXIT_FAILURE);
    }
}

void ConfigLoader::Parse() noexcept {
    static constexpr std::size_t PARSER_MEM_SIZE = 2048;
    static constexpr uint32_t PARSER_MAX_INPUT_LEVELS = 4;
    char parserMem[PARSER_MEM_SIZE];

    if (!_strm.is_open()) {
        std::cerr << "tsyncd: ConfigLoader::Parse - stream is not open, call Open first.\n";
        std::exit(EXIT_FAILURE);
    }

    if (_parsed) {
        std::cerr << "tsyncd: ConfigLoader::Parse - file has already been parsed.\n";
        return;
    }

    JsonInputIStream jsonStream(_strm);
    auto jsonParser = JsonParserInterface::create_parser(PARSER_MEM_SIZE, parserMem, _jsonStore);
    auto err = jsonParser->parse(jsonStream, PARSER_MAX_INPUT_LEVELS);
    if (err != JSON_NO_ERROR) {
        std::cerr << "tsyncd: ConfigLoader::Open - Parser error " << err << " encountered\n";
        std::exit(EXIT_FAILURE);
    }
    _strm.close();
    _parsed = true;
}

void ConfigLoader::DumpConfig() noexcept {
    if (!_strm.is_open()) {
        std::cerr << "tsyncd: ConfigLoader::DumpConfig - stream is not open, call Open first.\n";
        std::exit(EXIT_FAILURE);
    }

    std::cout << "**************************** <timebase config file contents> ****************************\n\n";
    std::cout << _strm.rdbuf() << "\n\n";
    std::cout << "**************************** </timebase config file contents> ***************************\n";

    _strm.seekg(0, _strm.beg);
}

const TimeBaseConfiguration& ConfigLoader::GetConfig() const noexcept {
    std::cout
        << "**************************** ConfigLoader::GetConfig() - DO NOT USE, Method under Construction ****************************\n\n";
    return TimeBaseConfiguration::GetInstance();
}

}  // namespace tsync
}  // namespace ara
