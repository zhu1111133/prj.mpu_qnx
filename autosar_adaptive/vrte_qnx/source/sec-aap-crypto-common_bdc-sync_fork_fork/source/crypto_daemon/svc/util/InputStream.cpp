/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "InputStream.hpp"

namespace svc
{
namespace crypto
{
namespace util
{

InputStream::InputStream(const std::string& filename, std::ios_base::openmode mode):
    IInputStream{},
    mInputStream{filename, mode}
{
}

bool InputStream::good()
{
    return mInputStream.good();
}

bool InputStream::bad()
{
    return mInputStream.bad();
}

std::istream& InputStream::read(char* s, std::streamsize n)
{
    return mInputStream.read(s, n);
}

std::streampos InputStream::tellg()
{
    return mInputStream.tellg();
}

bool InputStream::operator!()
{
    return (mInputStream.operator!());
}

void InputStream::close()
{
}

} // namespace util
} // namespace crypto
} // namespace svc
