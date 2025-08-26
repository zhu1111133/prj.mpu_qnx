#ifndef MOCKINPUTSTREAM_HPP
#define MOCKINPUTSTREAM_HPP

#include "util/IInputStream.hpp"
#include <fstream>
#include <gmock/gmock.h>

namespace svc
{
namespace crypto
{
namespace util
{
namespace test
{
class MockInputStream : public IInputStream
{
public:
    MockInputStream()
    {
    }

    MockInputStream(std::string, unsigned int)
    {
    }

    ~MockInputStream()
    {
    }

    MOCK_METHOD(void, ctor, (const std::string&, std::ios_base::openmode), ());
    MOCK_METHOD(bool, good, (), ());
    MOCK_METHOD(bool, bad, (), ());
    MOCK_METHOD(std::ifstream&, read, (char* s, std::streamsize n), ());
    MOCK_METHOD(std::streampos, tellg, (), ());
    MOCK_METHOD(bool, NotOp, (), ());
    MOCK_METHOD(void, close, (), ());

    bool operator!()
    {
        return NotOp();
    }
};

extern MockInputStream* p_MockInputStream;

} // namespace test
} // namespace util
} // namespace crypto
} // namespace svc
#endif /*MOCKINPUTSTREAM_HPP*/
