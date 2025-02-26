/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_IFSTREAM_H
#define MOCK_IFSTREAM_H

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <fstream>
#include "ara/core/string.h"
namespace std
{
class MockIFStream;
}

static std::MockIFStream* mockIFStreamPtr = nullptr;

namespace std
{

class MockIFStream : public ifstream
{
public:
    MockIFStream(const std::string& __s) { (void)__s; }
    MockIFStream() {}
    MockIFStream(const char*) {}
    MockIFStream(const char*, std::ios_base::openmode&) {}
    typedef size_t pos_type;
    void open(const char*, ios_base::openmode mode = ios_base::in) { (void)mode; }
    MOCK_METHOD(void, Close, ());
    void close() { mockIFStreamPtr->Close(); }
    MOCK_METHOD(void, Clear, ());
    void clear() { mockIFStreamPtr->Clear(); }
    MOCK_METHOD(void, Flush, ());
    void flush() { mockIFStreamPtr->Flush(); }
    MOCK_METHOD(void, Read, (char*, pos_type));
    void read(char* s, pos_type p) { mockIFStreamPtr->Read(s, p); }
    void write(const char*, pos_type) {}
    void seekg(::std::streamoff, pos_type) {}
    void seekp(pos_type) {}
    MOCK_METHOD(::std::streampos, Tellg, ());
    ::std::streampos tellg() { return mockIFStreamPtr->Tellg(); }
    MOCK_METHOD(bool, Is_open, ());
    bool is_open() { return mockIFStreamPtr->Is_open(); }
    MOCK_METHOD(bool, Bad, ());
    bool bad() { return mockIFStreamPtr->Bad(); }
    MOCK_METHOD(bool, Good, ());
    bool good() { return mockIFStreamPtr->Good(); }
    MOCK_METHOD(bool, Fail, ());
    bool fail() { return mockIFStreamPtr->Fail(); }
    MOCK_METHOD(bool, Eof, ());
    bool eof() { return mockIFStreamPtr->Eof(); }
    MOCK_METHOD(pos_type, Gcount, ());
    pos_type gcount() { return mockIFStreamPtr->Gcount(); }
    bool operator!() { return mockIFStreamPtr->Bad(); }
    operator bool() const { return mockIFStreamPtr->Good(); }
    void operator<<(const char*) {}
    MOCK_METHOD(void, mock_op_ltlt, (uint32_t));
    MOCK_METHOD(void, mock_op_ltlt_str, (ara::core::String&));
    MOCK_METHOD(std::string, getline, ());
};

std::MockIFStream& operator<<(std::MockIFStream& stream, uint32_t u32)
{
    mockIFStreamPtr->mock_op_ltlt(u32);
    return stream;
}

std::MockIFStream& operator<<(std::MockIFStream& stream, ara::core::String str)
{
    mockIFStreamPtr->mock_op_ltlt_str(str);
    return stream;
}

std::MockIFStream& operator<<(std::MockIFStream& stream, std::ostream& (*manip)(std::ostream&))
{
    // this is to handle manipulators like std::endl, which is skipped
    (void)manip;
    return stream;
}

bool getline(std::MockIFStream& stream, std::string& str)
{
    (void)stream;
    str = mockIFStreamPtr->getline();
    return true;
}
}

#define ifstream MockIFStream

#endif /* MOCK_IFSTREAM_H */
