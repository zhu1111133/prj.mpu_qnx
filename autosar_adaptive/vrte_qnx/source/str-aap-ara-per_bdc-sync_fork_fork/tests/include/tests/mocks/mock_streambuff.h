/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_STREAMBUFF_H
#define MOCK_STREAMBUFF_H

#include <gmock/gmock.h>

#include <streambuf>

using namespace std;

bool setg_use_mock = false;
bool setp_use_mock = false;
bool pbump_use_mock = false;
bool pbase_use_mock = false;
bool pptr_use_mock = false;
bool eback_use_mock = false;
bool gptr_use_mock = false;

namespace std
{
class MockStreambuf
{
public:
    typedef typename streambuf::char_type char_type;
    typedef typename streambuf::int_type int_type;
    typedef typename streambuf::pos_type pos_type;
    typedef typename streambuf::off_type off_type;

    MOCK_METHOD3(setg_mock_impl, void(char*, char*, char*));

    void
    setg(char* gbeg, char* gnext, char* gend)
    {
        if (setg_use_mock == true)
        {
            setg_use_mock = false;
            setg_mock_impl(gbeg, gnext, gend);
        }
    }

    MOCK_METHOD2(setp_mock_impl, void(char*, char*));

    void
    setp(char* pbeg, char* pend)
    {
        if (setp_use_mock == true)
        {
            setp_use_mock = false;
            setp_mock_impl(pbeg, pend);
        }
    }

    MOCK_METHOD1(pbump, void(int));
    MOCK_CONST_METHOD0(pbase, char*());
    MOCK_CONST_METHOD0(pptr, char*());
    MOCK_CONST_METHOD0(eback, char*());
    MOCK_CONST_METHOD0(gptr, char*());
    MOCK_CONST_METHOD0(egptr, char*());
    MOCK_METHOD2(mock_xsputn, std::streamsize(const char_type* putdata, std::streamsize count));

    MockStreambuf()
    { }

    virtual ~MockStreambuf()
    { }

    virtual int_type
    underflow()
    {
        return 0;
    }

    virtual int_type
    overflow(int_type c)
    {
        (void)c;
        return 0;
    }

    virtual int
    sync()
    {
        return 0;
    }

    virtual bool
    hasWriteDataInBuffer() const noexcept
    {
        return false;
    }

    virtual size_t
    getBufferLength() const noexcept
    {
        return 0;
    }

    virtual uint64_t
    getCurrentBlockId() const noexcept
    {
        return 0;
    }

    virtual pos_type
    seekoff(off_type off, std::ios_base::seekdir dir, std::ios_base::openmode which)
    {
        (void)off;
        (void)dir;
        (void)which;
        return 0;
    }

    virtual pos_type
    seekpos(pos_type pos, std::ios_base::openmode which)
    {
        (void)pos;
        (void)which;
        return 0;
    }

    virtual std::streamsize
    xsputn(const char_type* putdata, std::streamsize count)
    {
        return mock_xsputn(putdata, count);
    }
};
}  // namespace std

namespace traits_type
{
bool retGlobalMockToCharType = false;
std::MockStreambuf::char_type globalMockToCharTypeRet;

void
setup_mock_to_char_type(const std::MockStreambuf::int_type _c)
{
    globalMockToCharTypeRet = static_cast<std::MockStreambuf::char_type>(_c);
    retGlobalMockToCharType = true;
}

std::MockStreambuf::char_type
mock_to_char_type(const std::MockStreambuf::int_type& _c)
{
    if (retGlobalMockToCharType == false)
    {
        // default behaviour
        return static_cast<std::MockStreambuf::char_type>(_c);
    }
    else
    {
        retGlobalMockToCharType = false;
        return globalMockToCharTypeRet;
    }
}

bool retGlobalMockToIntType = false;
std::MockStreambuf::int_type globalMockToIntTypeRet;

void
setup_mock_to_int_type(const std::MockStreambuf::char_type _c)
{
    globalMockToIntTypeRet = _c;
    retGlobalMockToIntType = true;
}

std::MockStreambuf::int_type
mock_to_int_type(const std::MockStreambuf::char_type& _c)
{
    if (retGlobalMockToIntType == false)
    {
        // default behaviour
        return static_cast<std::MockStreambuf::int_type>(_c);
    }
    else
    {
        retGlobalMockToIntType = false;
        return globalMockToIntTypeRet;
    }
}

std::MockStreambuf::int_type
mock_eof()
{
    return static_cast<std::MockStreambuf::int_type>(-1);
}
}  // namespace traits_type

#endif
