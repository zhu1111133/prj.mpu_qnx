#include "MockInputStream.hpp"
#include "util/InputStream.hpp"

namespace svc
{
namespace crypto
{
namespace util
{
namespace test
{
MockInputStream* p_MockInputStream = nullptr;
}
InputStream::InputStream(const std::string& filename, std::ios_base::openmode mode)
{
    test::p_MockInputStream->ctor(filename, mode);
}

bool InputStream::good()
{
    return test::p_MockInputStream->good();
}

bool InputStream::bad()
{
    return test::p_MockInputStream->bad();
}

std::istream& InputStream::read(char* s, std::streamsize n)
{
    return test::p_MockInputStream->read(s, n);
}

std::streampos InputStream::tellg()
{
    return test::p_MockInputStream->tellg();
}

bool InputStream::operator!()
{
    return test::p_MockInputStream->operator!();
}

void InputStream::close()
{
    return test::p_MockInputStream->close();
}

} // namespace util
} // namespace crypto
} // namespace svc
