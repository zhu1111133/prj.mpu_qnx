//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LOGSTREAM_BT_H_
#define LOGSTREAM_BT_H_

#include <ara/log/logger.h>

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

using namespace ara::log;

// custom type declarations
struct MyCustomStruct {
    int someInt;
    std::string someText;
    float someFloat;
};

struct MyCustomStruct2 {
    std::uint8_t someUint8;
    char someText[10];
    double someDouble;
};

// custom type handler implementations for logging custom types
inline LogStream& operator<<(LogStream& out, const MyCustomStruct& value) {
    // process custom type in one-go as a stringstream and calling native string operator
    std::ostringstream stream;
    stream << "MyCustomStruct{ someInt: " << value.someInt << " someText: " << value.someText
           << " someFloat: " << value.someFloat << " }";
    return (out << stream.str().c_str());
}

inline LogStream& operator<<(LogStream& out, const MyCustomStruct2& value) {
    // process custom type field-by-field by calling natively supported type operators
    return (out << "MyCustomStruct{ someInt:" << value.someUint8 << "someText:" << value.someText
                << "someDouble:" << value.someDouble << "}");
}

#endif  // LOGSTREAM_BT_H_INCLUDED
