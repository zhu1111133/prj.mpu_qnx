#ifndef IOUTPUTSTREAM_HPP
#define IOUTPUTSTREAM_HPP
#include <fstream>

namespace svc
{
namespace crypto
{
namespace util
{
class IOutputStream
{
public:
    IOutputStream() = default;

    virtual ~IOutputStream() = default;

    virtual std::ostream& write(const char* __s, std::streamsize __n) = 0;
    virtual bool good() = 0;
    virtual bool operator!() = 0;
    virtual operator bool() const = 0;

protected:
    IOutputStream(const IOutputStream&) = delete;
    IOutputStream& operator=(const IOutputStream&) = delete;
    IOutputStream(IOutputStream&&) = delete;
    IOutputStream& operator=(IOutputStream&&) = delete;
};

} // namespace util
} // namespace crypto
} // namespace svc

#endif // IOUTPUTSTREAM_HPP
