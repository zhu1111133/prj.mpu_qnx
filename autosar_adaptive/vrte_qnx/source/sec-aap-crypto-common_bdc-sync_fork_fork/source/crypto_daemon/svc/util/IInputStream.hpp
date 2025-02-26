/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef IINPUTSTREAM_HPP
#define IINPUTSTREAM_HPP
#include <fstream>

namespace svc
{
namespace crypto
{
namespace util
{
/// @brief Interface for input stream
class IInputStream
{
public:
    /// @brief Constructor
    IInputStream() = default;

    /// @brief Destructor
    virtual ~IInputStream() = default;

    /// @brief check the stream after the last element
    /// @returns @c true if the goodbit is set (the stream is ok)
    virtual bool good() = 0;

    /// @brief check the stream after the last element
    /// @returns @c true if the badbit is set (a fatal error occurred)
    virtual bool bad() = 0;

    /// @brief istream overloading
    /// @param[in] s the stream to pe read
    /// @param[in] s the stream size
    /// @returns the input stream
    virtual std::istream& read(char* s, std::streamsize n) = 0;

    /// @brief function used with input streams
    /// @returns the current “get” position of the pointer in the stream
    virtual std::streampos tellg() = 0;

    /// @brief operator ! overloading
    virtual bool operator!() = 0;

    /// @brief close the stream
    virtual void close() = 0;

protected:
    /// @brief Copy-constructor
    IInputStream(const IInputStream&) = delete;

    /// @brief Assignment operator
    IInputStream& operator=(const IInputStream&) = delete;

    /// @brief Move-constructor
    IInputStream(IInputStream&&) = delete;

    /// @brief Move assignment operator
    IInputStream& operator=(IInputStream&&) = delete;
};

} // namespace util
} // namespace crypto
} // namespace svc

#endif // IINPUTSTREAM_HPP
