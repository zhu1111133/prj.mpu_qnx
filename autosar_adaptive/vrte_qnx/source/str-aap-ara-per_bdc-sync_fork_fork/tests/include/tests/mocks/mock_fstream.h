/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FSTREAM_H
#define MOCK_FSTREAM_H

#include "utils/pmr.h"

#include <gmock/gmock.h>

#include <fstream>

namespace std
{
class MockFStream;
}  // namespace std

static std::MockFStream* mockFStreamPtr = nullptr;

namespace std
{

class MockFStream : public fstream
{
public:
    MockFStream(const std::string& __s)
    {
        (void)__s;
    }

    MockFStream()
    { }

    MockFStream(const char*)
    { }

    MockFStream(const char*, std::ios_base::openmode&)
    { }

    MockFStream(const char*, const std::ios_base::openmode)
    { }

    typedef size_t pos_type;

    void
    open(const char*)
    { }

    MOCK_METHOD(void, Close, ());

    void
    close()
    {
        mockFStreamPtr->Close();
    }

    MOCK_METHOD(void, Clear, ());

    void
    clear()
    {
        mockFStreamPtr->Clear();
    }

    MOCK_METHOD(void, Flush, ());

    void
    flush()
    {
        mockFStreamPtr->Flush();
    }

    void
    read(const char*, pos_type)
    { }

    void
    write(const char*, pos_type)
    { }

    void
    seekg(pos_type)
    { }

    void
    seekp(pos_type)
    { }

    MOCK_METHOD(bool, Is_open, ());

    bool
    is_open()
    {
        return mockFStreamPtr->Is_open();
    }

    MOCK_METHOD(bool, Bad, ());

    bool
    bad()
    {
        return mockFStreamPtr->Bad();
    }

    MOCK_METHOD(bool, Good, ());

    bool
    good()
    {
        return mockFStreamPtr->Good();
    }

    MOCK_METHOD(bool, Fail, ());

    bool
    fail()
    {
        return mockFStreamPtr->Fail();
    }

    MOCK_METHOD(bool, Eof, ());

    bool
    eof()
    {
        return mockFStreamPtr->Eof();
    }

    MOCK_METHOD(pos_type, Gcount, ());

    pos_type
    gcount()
    {
        return mockFStreamPtr->Gcount();
    }

    bool
    operator!()
    {
        return mockFStreamPtr->Bad();
    }

    operator bool() const
    {
        return mockFStreamPtr->Good();
    }

    void
    operator<<(const char*)
    { }

    MOCK_METHOD(void, mock_op_ltlt, (std::uint32_t));
    MOCK_METHOD(void, mock_op_ltlt_u64, (std::uint64_t));
    MOCK_METHOD(void, mock_op_ltlt_str, (ara::core::String&));
    MOCK_METHOD(void, mock_op_ltlt_pmr_str, (utils::pmr::String&));
    MOCK_METHOD(void, mock_op_ltlt_strv, (ara::core::StringView&));
    MOCK_METHOD(std::string, getline, ());
};

std::MockFStream&
operator<<(std::MockFStream& stream, uint32_t u32)
{
    mockFStreamPtr->mock_op_ltlt(u32);
    return stream;
}

std::MockFStream&
operator<<(std::MockFStream& stream, uint64_t u64)
{
    mockFStreamPtr->mock_op_ltlt_u64(u64);
    return stream;
}

std::MockFStream&
operator<<(std::MockFStream& stream, ara::core::String str)
{
    mockFStreamPtr->mock_op_ltlt_str(str);
    return stream;
}

std::MockFStream&
operator<<(std::MockFStream& stream, utils::pmr::String str)
{
    mockFStreamPtr->mock_op_ltlt_pmr_str(str);
    return stream;
}

std::MockFStream&
operator<<(std::MockFStream& stream, ara::core::StringView str)
{
    mockFStreamPtr->mock_op_ltlt_strv(str);
    return stream;
}

std::MockFStream&
operator<<(std::MockFStream& stream, std::ostream& (*manip)(std::ostream&))
{
    // this is to handle manipulators like std::endl, which is skipped
    (void)manip;
    return stream;
}


}  // namespace std

namespace ara
{
namespace core
{
bool
getline(std::MockFStream& stream, utils::pmr::String& str)
{
    (void)stream;
    str = mockFStreamPtr->getline();
    return true;
}
}  // namespace core
}  // namespace ara

#define fstream MockFStream
#define ofstream MockFStream

#endif  // MOCK_FSTREAM_H
