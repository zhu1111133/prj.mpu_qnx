/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

/******************************************************************************
 * @file        main.cpp
 * @brief       test program for parser for emmc access output
 *
 * @swcomponent emmc access parser
********************************************************************************/

#include <stdio.h>
#include <memory>
#include <sstream>
#include <iostream>
#include <fstream>
#include "json_parser_interface.h"
#include "json_storer_printonly.h"
#include "json_input_istream.h"

int main(int argc, char **argv)
{
    std::ifstream stream;
    if (argc < 2)
    {
        stream.open("/root/example.json");
    }
    else
    {
        stream.open(argv[1]);
    }
    uint8_t memory[4096];
    bosch::vrte::json::JsonStorerPrintOnly storer;
    bosch::vrte::json::JsonParserInterface *jsonParser
        = bosch::vrte::json::JsonParserInterface::create_parser(sizeof(memory), memory, storer);
    bosch::vrte::json::JsonInputIStream input(stream);
    bosch::vrte::json::JsonError error_code = jsonParser->parse(input, 32);
    if (error_code == bosch::vrte::json::JSON_NO_ERROR)
    {
        fprintf(stderr, "->no error\n");
        return 0;
    }
    else
    {
        uint32_t pos, line, linepos;
        jsonParser->get_error_position(pos, line, linepos);
        fprintf(stderr, "!!!!!! error \"%s\" at line %d, column %d, byte # %d\n",
            bosch::vrte::json::JsonParserInterface::get_error_text(error_code),
            line, linepos, pos);
        return -1;
    }
    delete jsonParser;
}
