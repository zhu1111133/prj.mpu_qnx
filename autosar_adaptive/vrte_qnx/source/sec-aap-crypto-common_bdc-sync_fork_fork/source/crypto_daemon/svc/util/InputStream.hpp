/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef INPUTSTREAM_HPP
#define INPUTSTREAM_HPP
#include "IInputStream.hpp"

namespace svc
{
namespace crypto
{
namespace util
{
class InputStream : public IInputStream
{
    std::ifstream mInputStream;

public:
    /// @brief Constructor
    /// @param[in] filename
    /// @param[in] mode
    InputStream(const std::string& filename, std::ios_base::openmode mode);

    bool good() override;
    bool bad() override;

    std::istream& read(char* s, std::streamsize n) override;

    std::streampos tellg() override;

    bool operator!() override;

    void close() override;

    // clang-format off
    // RULECHECKER_comment(7, 1, check_reinterpret_cast, "Fine because the file content does not depend on compiler or processor architecture. It is a well defined system agnostic array of bytes. No pointers or complex data are part of the file.", true)
    // clang-format on
    template<typename T, typename std::enable_if<!std::is_same<T, char>::value>::type* = nullptr>
    std::istream& read(T* s, std::streamsize n)
    {
        static_assert(std::is_trivially_copyable<T>::value,
                      "Cannot be used on non-trivially copyable types");
        return read(reinterpret_cast<char*>(s), n);
    }

    /// @brief choose binary mode as open mode for input file stream
    static const std::ios_base::openmode binary{std::ifstream::binary};

    /// @brief choose concatenate mode as open mode for input file stream
    static const std::ios_base::openmode ate = std::ifstream::ate;

    // clang-format off
    // "svc::crypto::util::InputStream::trunc" is not used outside of an assignment to itself
    /// @brief choose truncate mode as open mode for input file stream
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] this is being used in EcuCfgCertManagerConfig.cpp - PWI #49860
    static const std::ios_base::openmode trunc{std::ifstream::trunc};
    // clang-format on
};

} // namespace util
} // namespace crypto
} // namespace svc

#endif // INPUTSTREAM_HPP
