#ifndef _MOCK_STD_IFSTREAM_HPP
#define _MOCK_STD_IFSTREAM_HPP

#include "gmock/gmock.h"

#include <fstream>

namespace prd
{

namespace testing
{


class MockStdifstream
{
public:
    MOCK_METHOD(void, open, (const char*, std::ios_base::openmode));
    MOCK_METHOD(bool, is_open, ());
    MOCK_METHOD(bool, bad, ());
    MOCK_METHOD(void, close, ());
    MOCK_METHOD(std::streampos, tellg, ());
    MOCK_METHOD(int&, seekg, (std::streamoff, std::ios_base::seekdir));
    MOCK_METHOD(int&, read, (char*, std::streamsize));
};

}
}

#endif /* _MOCK_STD_IFSTREAM_HPP */
