//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH & DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef SOMEIP_SCATTERED_MESSAGE_H
#define SOMEIP_SCATTERED_MESSAGE_H

#include "ara/core/optional.h"
#include "ara/core/span.h"
#include "enumeration_types.h"
#include "primitive_types.h"

#include <array>
#include <sys/uio.h>

namespace ara
{
namespace com
{
namespace someip
{
/** \brief Number of ara::core::Span elements of a scattered message */
constexpr size_t SCATTER_MAX = 4;

/** \brief Type alias for array of spans iterator */
using span_it = std::array<ara::core::Span<const std::uint8_t>, SCATTER_MAX>::iterator;

/** \brief Common abstract base class for a scattered message (send and receive). */
class scattered_message_base
{
public:
    /**
     * \brief Sets the service ID
     * \param[in] svc_id Value of service ID in uint16_t format
     */
    void set_service_id(service_id_t svc_id);

    /**
     * \brief Sets the method ID
     * \param[in] method_id Value of method ID in uint16_t format
     */
    void set_method_id(method_id_t method_id);

    /**
     * \brief Sets the event ID
     * \param[in] event_id Value of event ID in uint16_t format
     */
    void set_event_id(event_id_t event_id);

    /**
     * \brief Sets the length
     * \param[in] len Value of length in uint32_t format
     */
    void set_length(length_t len);

    /**
     * \brief Sets the serializer
     * \param[in] serializer Value of serializer (enum) in e_serializer format
     */
    void set_serializer(e_serializer serializer);

    /**
     * \brief Sets the instance ID
     * \param[in] instance_id Value of instance ID in uint16_t format
     */
    void set_instance_id(instance_id_t instance_id);

    /**
     * \brief Sets the interface version
     * \param[in] if_version Value of interface version in uint8_t format
     */
    virtual void set_interface_version(interface_ver_t if_version);

    /**
     * \brief Retrieves the service ID
     * \return Value of service ID in uint16_t format
     */
    service_id_t get_service_id() const;

    /**
     * \brief Retrieves the method ID
     * \return Value of method ID in uint16_t format
     */
    method_id_t get_method_id() const;

    /**
     * \brief Retrieves the event ID
     * \return Value of event ID in uint16_t format
     */
    event_id_t get_event_id() const;

    /**
     * \brief Retrieves the message ID
     * \return Value of message ID in uint32_t format
     */
    message_id_t get_message_id() const
    {
        return ((get_service_id() << 16) | get_method_id());
    }

    /**
     * \brief Retrieves the length
     * \return Value of length in uint32_t format
     */
    length_t get_length() const;

    /**
     * \brief Retrieves the request ID
     * \return Value of request ID in uint32_t format
     */
    request_id_t get_request_id() const;

    /**
     * \brief Retrieves the client ID
     * \return Value of client ID in uint16_t format
     */
    client_id_t get_client_id() const;

    /**
     * \brief Retrieves the session ID
     * \return Value of session ID in uint16_t format
     */
    session_id_t get_session_id() const;

    /**
     * \brief Retrieves the protocol version
     * \return Value of protocol version in uint8_t format
     */
    protocol_ver_t get_protocol_version() const;

    /**
     * \brief Retrieves the interface version
     * \return Value of interface version in uint8_t format
     */
    interface_ver_t get_interface_version() const;

    /**
     * \brief Retrieves the message type
     * \return Value of message type (enum) in uint8_t format
     */
    e_message_type get_message_type() const;

    /**
     * \brief Retrieves the return code
     * \return Value of return code (enum) in uint8_t format
     */
    e_return_code get_return_code() const;

    /**
     * \brief Retrieves the instance ID
     * \return Value of instance ID in uint16_t format
     */
    instance_id_t get_instance_id() const;

    /**
     * \brief Retrieves the serializer enum.
     * \return Value of serializer (enum) in e_serializer format
     */
    e_serializer get_serializer() const;

    scattered_message_base& operator=(const scattered_message_base&) = delete;
    scattered_message_base& operator=(scattered_message_base&&)      = delete;

protected:
    scattered_message_base()                              = default;
    ~scattered_message_base()                             = default;
    scattered_message_base(const scattered_message_base&) = default;
    scattered_message_base(scattered_message_base&&)      = default;

    /**
     * \brief Pure virtual get_header2 implementation to implement by derived class
     * \return Span of const uint8_t pointing to the header2 information
     */
    virtual ara::core::Span<const std::uint8_t> get_header2() const = 0;

    /** \brief Header1 information in array of uint8_t format */
    std::array<uint8_t, 8U> m_header1;

    /** \brief Serializer setting */
    e_serializer m_serializer{e_serializer::E_SOMEIP};
    /** \brief Instance ID */
    instance_id_t m_instance_id{0U};
    /** \brief Version */
    interface_ver_t m_version{0U};
};
/** \brief Abstract class for sending messages. */
class scattered_message : public scattered_message_base
{
public:
    /**
     * \brief Virtual destructor of abstract class
     */
    virtual ~scattered_message() = default;

    /**
     * \brief Retrieves the message
     * \param[inout] begin Iterator to the beginning of the array of spans
     * \param[inout] end Iterator to the end of the array of spans
     * \return True if the message was successfully retrieved, false otherwise
     */
    bool get_message(span_it begin, span_it end) const;

    /**
     * \brief Get a pointer to the scattered message unified in a single vector of bytes
     * \return Unique pointer to a vector of bytes if the message has been retrieved successfully, 'nullptr' otherwise
     */
    std::unique_ptr<std::vector<uint8_t>> get_message_copy() const;

    /**
     * \brief Get the size in bytes of the message
     * \return Size of the scattered message content (including all spans). If there is a problem retrieving the message
     * size 0 is returned.
     */
    std::size_t get_message_size() const;

    /**
     * \brief Copy the content of the scattered message into the provided byte vector.
     * \param[inout] dest reference to a vector of bytes where the content of the scattered message will be copied into.
     * \return True if the message was successfully copied, false otherwise
     */
    bool copy_message(byte_vector_t& dest);

protected:
    /**
     * \brief Pure virtual get_message implementation to implement by derived class
     * \param[in] begin Iterator to the beginning of the array of spans
     * \param[out] end Iterator to the end of the array of spans
     * \return True if the message was successfully retrieved, false otherwise
     */
    virtual bool get_message_impl(span_it begin, span_it end) const = 0;
};

/** \brief Abstract class for receiving messages. */
class alloc_scattered_message : public scattered_message_base
{
public:
    /**
     * \brief Virtual destructor of abstract class
     */
    virtual ~alloc_scattered_message() = default;

    /**
     * \brief Retrieves the message payload
     * \return Pointer to the message payload in uint8_t format
     */
    virtual uint8_t* get_message_payload() = 0;

    /**
     * \brief Retrieves the maximum payload size
     * \return Maximum payload size in size_t format
     */
    virtual size_t get_max_payload_size() = 0;

    /**
     * \brief Sets the request ID
     * \param[in] request_id Value of request ID in uint32_t format
     */
    void set_request_id(request_id_t request_id);

    /**
     * \brief Sets the client ID
     * \param[in] client_id Value of client ID in uint16_t format
     */
    void set_client_id(client_id_t client_id);

    /**
     * \brief Sets the session ID
     * \param[in] session_id Value of session ID in uint16_t format
     */
    void set_session_id(session_id_t session_id);

    /**
     * \brief Sets the protocol version
     * \param[in] pro_version Value of protocol version in uint8_t format
     */
    void set_protocol_version(protocol_ver_t pro_version);

    /**
     * \brief Sets the interface version
     * \param[in] if_version Value of interface version in uint8_t format
     */
    void set_interface_version(interface_ver_t if_version) override;

    /**
     * \brief Sets the return code
     * \param[in] return_code Value of return code (enum) in uint8_t format
     */
    void set_return_code(e_return_code return_code);

    /**
     * \brief Sets the message type
     * \param[in] msg_type Value of message type (enum) in uint8_t format
     */
    void set_message_type(e_message_type msg_type);

    /**
     * \brief Pure virtual get_header2 implementation to implement by derived class
     * \return Span of uint8_t pointing to the header2 information for modification
     */
    virtual ara::core::Span<std::uint8_t> get_header2_writable() = 0;
};

/** \brief Type alias for allocater function type */
using allocator_func_t = std::function<std::unique_ptr<alloc_scattered_message>(request_id_t)>;

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_SCATTERED_MESSAGE_H
