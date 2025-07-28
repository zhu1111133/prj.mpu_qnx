//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO Cooperation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     log_stream_impl.h
/// @brief    LogStreamImpl class
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_STREAM_IMPL_H_
#define BOSCH_VRTE_LOG_CORE_LOG_STREAM_IMPL_H_

#include "ara/log/common.h"
#include "bosch/vrte/log/ILogStream.h"
#include "core/i_log_buffer.h"
#include "core/log_message.h"
#include "core/log_level_conversion.h"

// Forward declarations
namespace ara {
namespace log {

struct LogHex8;
struct LogHex16;
struct LogHex32;
struct LogHex64;
struct LogBin8;
struct LogBin16;
struct LogBin32;
struct LogBin64;

}  // namespace log
}  // namespace ara

namespace bosch {
namespace vrte {
namespace log {

// Forward declaration of the dependent ILogChannel class
class ILogChannel;

/// @class LogStreamImpl class
/// @brief Implementation definition of the public LogStream class, using the pImpl idiom
/// @details
///
/// The LogStreamImpl class provides the concrete implementation for the pure virtual
/// functions defined in the ILogStreamImpl class, from which it inherits publically.
/// By way of the opaque pointer design pattern, a unique_ptr to the ILogStreamImpl
/// class is used as a private data member of the public LogStream class.
/// The appropriate overloaded stream operator or putValue() method in this class is
/// invoked via the pImpl ptr, based on the payload datatype supplied to ara-log.
///
/// The LogStreamImpl class in-turn is composed of the LogMesssage type member_, which
/// frames the message according to the DLT protocol using the given payload data.
class LogStreamImpl final : public ILogStreamImpl {
   public:
    /// @brief Captures the framed message from the LogMessage class and enqueues it
    ///        into the ara-log library ring-buffer
    ~LogStreamImpl() override;
    /// @brief The logger_ and log_level_ members are initialized with the *logger and
    ///        logLevel parameters of the associated LogStream object.
    /// @param[in] logLevel   LogLevel type of underlying Logger
    /// @param[in] logger     ILogChannel ptr to underlying Logger
    LogStreamImpl(ara::log::LogLevel logLevel, ILogChannel* logger);

    /// @brief Captures the framed message from the LogMessage class and enqueues it
    ///        into the ara-log library ring-buffer
    void Flush() override;

    /// @brief Checks if the message is to be filtered, based on its loglevel relative
    ///        to the present loglevel of the associated Logger object
    bool isActive() override;

    /// @brief Checks if the message buffer is empty i.e no log message payload data
    ///        has already been logged beforehand
    bool isMsgBufferEmpty() override;

    /// @brief Overloaded Indirection Stream Operator for boolean data
    /// @param[in] value   boolean type payload data
    void operator<<(bool value) override;

    /// @brief Overloaded Indirection Stream Operator for std::uint8_t data
    /// @param[in] value   std::uint8_t type payload data
    void operator<<(std::uint8_t value) override;

    /// @brief Overloaded Indirection Stream Operator for std::uint16_t data
    /// @param[in] value   std::uint16_t type payload data
    void operator<<(std::uint16_t value) override;

    /// @brief Overloaded Indirection Stream Operator for std::uint32_t data
    /// @param[in] value   std::uint32_t type payload data
    void operator<<(std::uint32_t value) override;

    /// @brief Overloaded Indirection Stream Operator for std::uint64_t data
    /// @param[in] value   std::uint64_t type payload data
    void operator<<(std::uint64_t value) override;

    /// @brief Overloaded Indirection Stream Operator for std::int8_t data
    /// @param[in] value   std::int8_t type payload data
    void operator<<(std::int8_t value) override;

    /// @brief Overloaded Indirection Stream Operator for std::int16_t data
    /// @param[in] value   std::int16_t type payload data
    void operator<<(std::int16_t value) override;

    /// @brief Overloaded Indirection Stream Operator for std::int32_t data
    /// @param[in] value   std::int32_t type payload data
    void operator<<(std::int32_t value) override;

    /// @brief Overloaded Indirection Stream Operator for std::int64_t data
    /// @param[in] value   std::int64_t type payload data
    void operator<<(std::int64_t value) override;

    /// @brief Overloaded Indirection Stream Operator for float data
    /// @param[in] value   float type payload data
    void operator<<(float value) override;

    /// @brief Overloaded Indirection Stream Operator for double data
    /// @param[in] value   double type payload data
    void operator<<(double value) override;

    /// @brief Overloaded Indirection Stream Operator for const char data
    /// @param[in] value   const char type payload data
    void operator<<(const char* const value) override;

    /// @brief Overloaded Indirection Stream Operator for core::StringView data
    /// @param[in] value   core::StringView type payload data
    void operator<<(const ara::core::StringView value) override;

    /// @brief Overloaded Indirection Stream Operator for core::String data
    /// @param[in] value   core::String type payload data
    void operator<<(const ara::core::String& value) override;

    /// @brief Overloaded Indirection Stream Operator for core::Span<core::Byte> data
    /// @param[in] value   core::Span<core::Byte> type payload data
    void operator<<(ara::core::Span<const ara::core::Byte> data) override;

    /// @brief Overloaded Indirection Stream Operator for LogHex8 data
    /// @param[in] value   LogHex8 type payload data
    void operator<<(ara::log::LogHex8 value) override;

    /// @brief Overloaded Indirection Stream Operator for LogHex16 data
    /// @param[in] value   LogHex16 type payload data
    void operator<<(ara::log::LogHex16 value) override;

    /// @brief Overloaded Indirection Stream Operator for LogHex32 data
    /// @param[in] value   boolean type LogHex32 data
    void operator<<(ara::log::LogHex32 value) override;

    /// @brief Overloaded Indirection Stream Operator for LogHex64 data
    /// @param[in] value   LogHex64 type payload data
    void operator<<(ara::log::LogHex64 value) override;

    /// @brief Overloaded Indirection Stream Operator for LogBin8 data
    /// @param[in] value   LogBin8 type payload data
    void operator<<(ara::log::LogBin8 value) override;

    /// @brief Overloaded Indirection Stream Operator for LogBin16 data
    /// @param[in] value   LogBin16 type payload data
    void operator<<(ara::log::LogBin16 value) override;

    /// @brief Overloaded Indirection Stream Operator for LogBin32 data
    /// @param[in] value   LogBin32 type payload data
    void operator<<(ara::log::LogBin32 value) override;

    /// @brief Overloaded Indirection Stream Operator for LogBin64 data
    /// @param[in] value   LogBin64 type payload data
    void operator<<(ara::log::LogBin64 value) override;

    /// @brief Method for Argument wrapper object type containing a boolean data value
    /// @param[in] value   bool type payload
    /// @param[in] name    const char type data
    void putValue(bool value, const char* name, const char* /*ignore*/) override;

    /// @brief Method for Argument wrapper object type containing a std::uint8_t data value
    /// @param[in] value   std::uint8_t type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(std::uint8_t value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a std::uint16_t data value
    /// @param[in] value   std::uint16_t type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(std::uint16_t value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a std::uint32_t data value
    /// @param[in] value   std::uint32_t type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(std::uint32_t value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a std::uint64_t data value
    /// @param[in] value   std::uint64_t type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(std::uint64_t value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a std::int8_t data value
    /// @param[in] value   std::int8_t type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(std::int8_t value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a std::int16_t data value
    /// @param[in] value   std::int16_t type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(std::int16_t value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a std::int32_t data value
    /// @param[in] value   int32_t type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(std::int32_t value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a std::int64_t data value
    /// @param[in] value   int64_t type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(std::int64_t value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a float data value
    /// @param[in] value   float type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(float value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a double data value
    /// @param[in] value   double type payload
    /// @param[in] name    const char type data
    /// @param[in] unit    const char unit data
    void putValue(double value, const char* name, const char* unit) override;

    /// @brief Method for Argument wrapper object type containing a core::StringView data value
    /// @param[in] value   core::StringView type payload
    /// @param[in] name    const char type data
    void putValue(ara::core::StringView value, const char* name, const char* /*ignore*/) override;

    /// @brief Method for Argument wrapper object type containing a const char data value
    /// @param[in] value   const char type payload
    /// @param[in] name    const char type data
    void putValue(const char* value, const char* name, const char* /*ignore*/) override;

    /// @brief Method for Argument wrapper object type containing a core::Span<core::Byte> data value
    /// @param[in] value   core::Span<core::Byte> type payload
    /// @param[in] name    const char type data
    void putValue(ara::core::Span<const ara::core::Byte> value, const char* name,
                  const char* /*ignore*/) override;

   private:
    /// @brief Member pointer of ILogChannel abstract type, that refers to the associated Logger object
    ILogChannel* logger_;

    /// @brief LogMessage type data member, providing access to the DLT Adaptor component
    LogMessage message_;

    /// @brief LogLevel enum type data member, to capture the loglevel of the associated Logger object
    ara::log::LogLevel log_level_;

    /// @brief Contains the common logic to enqueue msg into the ringbuffer, used by dtor and Flush()
    void dispatchMsg();
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_STREAM_IMPL_H_
