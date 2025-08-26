/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef IOUTPUTSTREAM_HPP
#define IOUTPUTSTREAM_HPP
#include <fstream>

namespace svc
{
namespace crypto
{
namespace util
{
/// @brief Interface for Input Output stream
class IOutputStream
{
public:
    /// @brief Constructor
    IOutputStream() = default;

    /// @brief Destructor
    virtual ~IOutputStream() = default;

    /// @brief ostream overloading
    /// @param[in] s the stream to be write
    /// @param[in] n the stream size
    /// @returns the output stream
    virtual std::ostream& write(const char* __s, std::streamsize __n) = 0;

    /// @brief check the stream after the last element
    /// @returns @c true if the goodbit is set (the stream is ok)
    virtual bool good() = 0;

    /// @brief operator ! overloading
    virtual bool operator!() = 0;

    /// @brief operator bool overloading
    virtual operator bool() const = 0;

protected:
    /// @brief Copy-constructor
    IOutputStream(const IOutputStream&) = delete;

    /// @brief Assignment operator
    IOutputStream& operator=(const IOutputStream&) = delete;

    /// @brief Move-constructor
    IOutputStream(IOutputStream&&) = delete;

    /// @brief Move assignment operator
    IOutputStream& operator=(IOutputStream&&) = delete;
};

} // namespace util
} // namespace crypto
} // namespace svc

#endif // IOUTPUTSTREAM_HPP
