//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//******************************************************************************
//* @brief       json factory mock - not a mock for the JsonFactory, but creatior of "MockJsonParserBaseItem"
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef MOCK_JSON_FACTORY_H_23849784978432
#define MOCK_JSON_FACTORY_H_23849784978432

#include "mock_json_parser_base.h"

namespace bosch {
namespace vrte {
namespace json {

    static MockJsonParserBaseItem *mockJsonParserBaseItem = nullptr;

    JsonParserBaseItem *JsonParserItemFactory::create(const char, JsonParserInterface &) noexcept
    {
        void *memory;
        memory = m_json_memory.allocate<MockJsonParserBaseItem>();
        if (memory)
        {
            // set back memory
            m_json_memory.set_old_memory(memory);
            return mockJsonParserBaseItem;
        }
        else
        {
            return nullptr;
        }
    }
}
}
}



#endif




