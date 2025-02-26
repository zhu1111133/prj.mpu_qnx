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
//* @brief       json input mock
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef MOCK_JSON_INPUT_H_23849784978432
#define MOCK_JSON_INPUT_H_23849784978432

#include <json/json_input_interface.h>

#include <cstdint>

namespace bosch {
namespace vrte {
namespace json {

class MockJsonInput : public JsonInputInterface {
public:
    // make is easier to get a illegal character for testing
    static constexpr const char GETC_FAILED = 1;
    MOCK_METHOD0(GetcImplementation, char());
    virtual bool getc_implementation(char &c) noexcept override {
        c = GetcImplementation();
        return c != GETC_FAILED;
    }
};

}
}
}


#endif
