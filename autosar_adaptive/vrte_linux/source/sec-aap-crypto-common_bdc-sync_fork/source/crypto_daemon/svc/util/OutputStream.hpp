#ifndef OUTPUTSTREAM_HPP
#define OUTPUTSTREAM_HPP
#include "IOutputStream.hpp"

namespace svc
{
namespace crypto
{
namespace util
{

class OutputStream : public IOutputStream
{
    std::ofstream mOutputStream;

public:
    OutputStream(const std::string& filename, std::ios_base::openmode mode);

    std::ostream& write(const char* s, std::streamsize n) override;

    // clang-format off
    // RULECHECKER_comment(7, 1, check_reinterpret_cast, "Fine because the file content does not depend on compiler or processor architecture. It is a well defined system agnostic array of bytes. No pointers or complex data are part of the file.", true)
    // clang-format on
    template<typename T, typename std::enable_if<!std::is_same<T, char>::value>::type* = nullptr>
    std::ostream& write(const T* s, std::streamsize n)
    {
        static_assert(std::is_trivially_copyable<T>::value,
                      "Cannot be used on non-trivially copyable types");
        return write(reinterpret_cast<const char*>(s), n);
    }

    bool good() override;
    bool operator!() override;
    operator bool() const override;

    static const std::ios_base::openmode binary = std::ofstream::binary;
};

} // namespace util
} // namespace crypto
} // namespace svc

#endif // OUTPUTSTREAM_HPP
