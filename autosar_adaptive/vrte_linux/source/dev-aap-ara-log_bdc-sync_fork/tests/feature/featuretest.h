//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef ARA_LOG_TEST_FEATURE_H_INCLUDED
#define ARA_LOG_TEST_FEATURE_H_INCLUDED

#include <ara/log/logger.h>
#include <version.h>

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

struct BigTestStruct0 {
    std::int16_t int16Val;
    float floatVal;
    std::uint32_t uint32Val;
    std::int64_t int64Val;
    std::string strVal;
    char charVal[20];
    double doubleVal;
    bool boolVal;
    std::uint64_t uint64Val;
    MyCustomStruct anotherTypeVal;
};

struct BigTestStruct1 {
    std::int16_t int16Val;
    float floatVal;
    std::uint32_t uint32Val;
    std::int64_t int64Val;
    std::string strVal;
    char charVal[20];
    double doubleVal;
    bool boolVal;
    std::uint64_t uint64Val;
    MyCustomStruct anotherTypeVal;
};

// custom type handlers for the big types
inline LogStream& operator<<(LogStream& out, const BigTestStruct0& value) {
    // process in one-go as a stringstream and calling native char-string operator
    std::ostringstream stream;
    stream << "BigTestStruct0{ " << value.int16Val << " " << value.floatVal << " " << value.uint32Val << " "
           << value.int64Val << " " << value.strVal << " " << value.charVal << " " << value.doubleVal << " "
           << value.boolVal << " " << value.uint64Val << " " << value.anotherTypeVal.someInt << " "
           << value.anotherTypeVal.someText << " " << value.anotherTypeVal.someFloat << " }";
    return (out << stream.str().c_str());
}

inline LogStream& operator<<(LogStream& out, const BigTestStruct1& value) {
    // process field-by-field by calling natively supported type operators
    return (out << "BigTestStruct1{" << value.int16Val << value.floatVal << value.uint32Val << value.int64Val
                << value.strVal << value.charVal << value.doubleVal << value.boolVal << value.uint64Val
                << value.anotherTypeVal.someInt << value.anotherTypeVal.someText << value.anotherTypeVal.someFloat
                << "}");
}

// some utilities
inline bool cmdOptionExists(int argc, char* argv[], const std::string& option) {
    return (std::find(argv + 1u, argv + argc, option) != argv + argc);
}

inline void printTimeReport(std::string comment, std::uint64_t tDiffMicroSec) {
    std::cout << comment << ": "
              << "time: " << tDiffMicroSec / 1000 << "(ms) | " << tDiffMicroSec << "(µs)" << std::endl;
}

#endif  // ARA_LOG_TEST_FEATURE_H_INCLUDED
