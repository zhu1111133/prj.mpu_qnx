/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef OUTPUTSTREAM_HPP
#define OUTPUTSTREAM_HPP
#include "IOutputStream.hpp"

namespace svc
{
namespace crypto
{
namespace util
{
// clang-format off
// Symbol "OutputStream" should be defined at block scope
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] -> This is a utility class meant to be used in several places.
class OutputStream : public IOutputStream
// clang-format on
{
    std::ofstream mOutputStream;

public:
    /// @brief Constructor
    /// @param[in] filename
    /// @param[in] mode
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

    // clang-format off
    // "svc::crypto::util::OutputStream::binary" is not used outside of an assignment to itself.
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] this is being used in EcuCfgCertManagerConfig.cpp - PWI #49860
    static const std::ios_base::openmode binary{std::ofstream::binary};
    // clang-format on
};

} // namespace util
} // namespace crypto
} // namespace svc

#endif // OUTPUTSTREAM_HPP
