#ifndef IINPUTSTREAM_HPP
#define IINPUTSTREAM_HPP
#include <fstream>

namespace svc
{
namespace crypto
{
namespace util
{
class IInputStream
{
public:
    IInputStream() = default;

    virtual ~IInputStream() = default;

    virtual bool good() = 0;
    virtual bool bad() = 0;
    virtual std::istream& read(char* s, std::streamsize n) = 0;
    virtual std::streampos tellg() = 0;
    virtual bool operator!() = 0;
    virtual void close() = 0;

protected:
    IInputStream(const IInputStream&) = delete;
    IInputStream& operator=(const IInputStream&) = delete;
    IInputStream(IInputStream&&) = delete;
    IInputStream& operator=(IInputStream&&) = delete;
};

} // namespace util
} // namespace crypto
} // namespace svc

#endif // IINPUTSTREAM_HPP
