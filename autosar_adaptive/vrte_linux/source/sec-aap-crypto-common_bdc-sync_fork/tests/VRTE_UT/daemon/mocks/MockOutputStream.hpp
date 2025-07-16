#ifndef MOCKOUTPUTSTREAM_HPP
#define MOCKOUTPUTSTREAM_HPP

#include "util/IOutputStream.hpp"
#include <gmock/gmock.h>

namespace svc
{
namespace crypto
{
namespace util
{
namespace test
{
class MockOutputStream : public IOutputStream
{
public:
    MockOutputStream()
    {
    }

    MockOutputStream(std::string, unsigned int)
    {
    }

    ~MockOutputStream()
    {
    }

    MOCK_METHOD(bool, good, (), ());
    MOCK_METHOD(std::ofstream&, write, (const char* s, std::streamsize n), ());
    MOCK_METHOD(bool, NotOp, (), ());
    MOCK_METHOD(bool, boolOp, (), (const));

    bool operator!()
    {
        return NotOp();
    }

    operator bool() const
	{
    	return boolOp();
	}

};

extern MockOutputStream* p_MockOutputStream;

} // namespace test
} // namespace util
} // namespace crypto
} // namespace svc
#endif /*MOCKOUTPUTSTREAM_HPP*/
