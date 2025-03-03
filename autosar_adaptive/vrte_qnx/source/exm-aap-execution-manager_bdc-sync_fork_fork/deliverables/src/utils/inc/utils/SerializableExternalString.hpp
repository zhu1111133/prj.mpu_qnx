//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      SerializableExternalString.hpp
/// @brief     Utility to read and write string arguments from and to a byte stream
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#ifndef QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_SERIALIZABLEEXTERNALSTRING_HPP_
#define QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_SERIALIZABLEEXTERNALSTRING_HPP_

#include "ISerialize.hpp"
#include "SerializeAdapter.hpp"

#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{

namespace utils
{

/// @brief  Utility to read and write string arguments from and to a byte stream.
/// @details The string is encoded with a preceding length field (field width set
///  by template argument) and a trailing null field.
///  The string itself is not copied into the class.
///  Instead, it is copied directly from an external buffer into the stream (on write),
///  or the pointer is set to a position in the stream (on read).
///  Thus, the buffer or stream must still exist when the string is read.
template <typename count_t>
class SerializableExternalString : public ISerialize
{
public:
    /// @brief Ensure at compile-time that the type count_t is a signed type
    static_assert((static_cast<count_t>(-1) > static_cast<count_t>(0)), "SerializableExternalString: count_t is signed");

    /// @brief Determine the length of a string in the given buffer
    /// @details Calculates the length of the string in the specified buffer, taking into account
    /// the maximum capacity to prevent buffer overflows
    /// @param buffer       The C-style string buffer to calculate the length from
    /// @param max_capacity The maximum capacity of the buffer to avoid overflows
    /// @return             The length of the string in the buffer up to the specified maximum capacity
    /// @return             If the buffer is nullptr, returns 0 indicating an empty string
    static count_t StringLength(const char* buffer, const count_t max_capacity)
    {
        if (nullptr == buffer)
        {
            return 0U;
        }

        return static_cast<count_t>(
                strnlen(buffer, max_capacity)); // PRQA S 3010 # max_capacity has the same type as the return value of this function.
    }                                           //              Therefore, this implicit conversion cannot lead to data loss.

    /// @brief  Default constructor.
    /// @details Initializes to zero. Used for reading a string from a stream.
    SerializableExternalString() : ISerialize(), length(0U), content(nullptr) {}

    /// @brief  Initializing constructor.
    /// @details Buffer must persist as long as this element is used.
    /// @param buffer    Buffer to the string to be serialized
    /// @param length_   Length of the string, excluding trailing null.
    SerializableExternalString(const char* buffer, count_t length_) : ISerialize(), length(length_), content(buffer) {}

    /// @brief Defaut destructor
    ~SerializableExternalString() override = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    /// @brief Default copy constructor
    SerializableExternalString(const SerializableExternalString& other) : ISerialize(), length(other.length), content(other.content) {}

    /// @brief Default copy assignment operator
    SerializableExternalString& operator=(const SerializableExternalString& other)
    {
        if (this != &other)
        {
            length = other.length;
            content = other.content;
        }

        return *this;
    }

    /// @brief  Serializes the string to buffer.
    /// @details First, the length field is serialized, then the string is copied.
    /// The actual content is copied using memcpy.
    /// buffer must be large enough to hold length field + buffer + null.
    /// @param[in] buffer     Buffer to serialize to.
    /// @param[inout] offset     Offset within the buffer to serialize to.
    /// @param[in] maxSize    Maximum available size for serialization.
    /// @return StdReturnType
    /// @retval  OK on success
    /// @retval  GENERAL_ERROR on error, eg. buffer too short or nullptr input.
    StdReturnType Serialize(uint8_t buffer[], uint32_t* offset, uint32_t maxSize) const override
    {
        if ((nullptr == buffer) || (nullptr == offset))
        {
            return StdReturnType::GENERAL_ERROR;
        }

        if (nullptr == content)
        {
            // Can't serialize nullptr.
            return StdReturnType::GENERAL_ERROR;
        }

        StdReturnType result = SerializeAdapter::Serialize(length, buffer, offset, maxSize);
        if (result != StdReturnType::OK)
        {
            // Serialization failure.
            return result;
        }

        if ((*offset + length + 1U) > maxSize)
        {
            // Can't fit the string data.
            return StdReturnType::GENERAL_ERROR;
        }

        // Finally copy content to stream
        (void)memcpy(&buffer[*offset], content, length);
        *offset += length;
        // Add trailing null.
        buffer[*offset] = static_cast<uint8_t>('\0');
        *offset += 1U;

        return StdReturnType::OK;
    }

    /// @brief  Read a string from a stream.
    /// @details The string must be encoded using this class, as it expects a preceding
    /// length fields.
    /// @param[in] buffer    The stream buffer to read from.
    /// @param[inout] offset Offset within the stream to read.
    /// @param[in] maxSize   Maximum size of readable content.
    /// @return StdReturnType
    /// @retval  OK on success
    /// @retval  GENERAL_ERROR on error, eg. buffer too short or nullptr input.
    StdReturnType DeSerialize(const uint8_t buffer[], uint32_t* offset, uint32_t maxSize) override
    {

        if ((nullptr == buffer) || (nullptr == offset))
        {
            return StdReturnType::GENERAL_ERROR;
        }

        StdReturnType result = SerializeAdapter::DeSerialize(&length, buffer, offset, maxSize);
        if (result != StdReturnType::OK)
        {
            // DeSerialize issue.
            return result;
        }

        if ((*offset + length + 1U) > maxSize)
        {
            // Not enough data in buffer
            return StdReturnType::GENERAL_ERROR;
        }

        /* RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "The use of reinterpret_cast does not lead to a foreseeable safety risk.", true) */
        content = reinterpret_cast<const char*>(&buffer[*offset]);

        if (buffer[*offset + length] != static_cast<uint8_t>('\0'))
        {
            // The string is not properly null terminated.
            return StdReturnType::GENERAL_ERROR;
        }

        *offset += (length + 1U);

        return StdReturnType::OK;
    }

    /// @brief  Serialized size is the size of the length field, content of the length field and the trailing null.
    /// @return
    uint32_t GetSerializedSize() const override
    {
        return SerializeAdapter::GetSerializedSize(length) + length + 1U;
    }

    /// @brief  Getter for string length.
    /// @return Length of the string without trailing null.
    count_t getLength() const
    {
        return length;
    }

    /// @brief  Getter for the String itself.
    /// @return  Pointer to the stored string.
    const char* getString() const
    {
        return content;
    }

private:
    count_t length;      ///< Field identifying the length of the string.
    const char* content; ///< Pointer to string content.
};

} // namespace utils

} // namespace exm

#endif // QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_SERIALIZABLEEXTERNALSTRING_HPP_
