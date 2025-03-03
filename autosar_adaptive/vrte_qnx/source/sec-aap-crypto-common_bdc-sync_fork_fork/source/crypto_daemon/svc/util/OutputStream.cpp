/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "OutputStream.hpp"

namespace svc
{
namespace crypto
{
namespace util
{
OutputStream::OutputStream(const std::string& filename, std::ios_base::openmode mode):
    IOutputStream(),
    mOutputStream{filename, mode}
{
}

std::ostream& OutputStream::write(const char* s, std::streamsize n)
{
    return mOutputStream.write(s, n);
}

bool OutputStream::good()
{
    return mOutputStream.good();
}

bool OutputStream::operator!()
{
    return (mOutputStream.operator!());
}

OutputStream::operator bool() const
{
    return (mOutputStream.operator bool());
}

} // namespace util
} // namespace crypto
} // namespace svc
