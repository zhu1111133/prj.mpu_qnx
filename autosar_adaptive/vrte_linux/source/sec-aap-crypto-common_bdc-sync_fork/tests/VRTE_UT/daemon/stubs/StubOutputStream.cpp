#include "MockOutputStream.hpp"
#include "util/OutputStream.hpp"

namespace svc
{
namespace crypto
{
namespace util
{
namespace test
{
MockOutputStream* p_MockOutputStream = nullptr;
}
OutputStream::OutputStream(const std::string& filename, std::ios_base::openmode mode)
{
}

bool OutputStream::good()
{
    return test::p_MockOutputStream->good();
}

std::ostream& OutputStream::write(const char* __s, std::streamsize __n)
{
    return test::p_MockOutputStream->write(__s, __n);
}

bool OutputStream::operator!()
{
    return test::p_MockOutputStream->operator!();
}

OutputStream::operator bool() const
{
    return test::p_MockOutputStream->operator bool();
}

} // namespace util
} // namespace crypto
} // namespace svc
