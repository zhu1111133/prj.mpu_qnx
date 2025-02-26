#ifndef SOMEIP_LIB_MSG_H
#define SOMEIP_LIB_MSG_H

#include "message.h"
#include "primitive_types.h"

#include <ara/core/vector.h>

namespace ara
{
namespace com
{
namespace someip
{
class message_impl : public message
{
public:
    /**
     * \brief Constructor
     */
    message_impl();
    /**
     * \brief Constructor
     * \param[in] size Size of message vector to be allocated
     * \param[in] serializer Message serializer type
     */
    message_impl(std::size_t size, e_serializer serializer = e_serializer::E_SOMEIP);
    /**
     * \brief Constructor
     * \param[in] byte_data Vector of message data
     * \param[in] serializer Message serializer type
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    message_impl(ara::core::Vector<uint8_t> byte_data, e_serializer serializer = e_serializer::E_SOMEIP);
    /**
     * \brief Destructor
     */
    virtual ~message_impl();
    // rule of five
    /**
     * \brief This function is deleted
     */
    message_impl& operator=(const message_impl&) = delete;
    /**
     * \brief This function is deleted
     */
    message_impl& operator=(message_impl&&) = delete;
    /**
     * \brief serializer setter
     * \param[in] serialize value to set to
     */
    void set_serializer(e_serializer serializer) override;
    /**
     * \brief Sets the service ID
     * \param[in] svc_id Value of service ID
     */
    void set_service_id(service_id_t svc_id) override;
    /**
     * \brief Sets the instance ID
     * \param[in] inst_id Value of instance ID
     */
    void set_instance_id(instance_id_t inst_id) override;
    /**
     * \brief Sets the method ID
     * \param[in] method_id Value of method ID
     */
    void set_method_id(method_id_t method_id) override;
    /**
     * \brief Sets the message length
     * \param[in] len Value of message length
     */
    void set_length(length_t len) override;
    /**
     * \brief Sets the client ID
     * \param[in] client_id Value of client ID
     */
    void set_client_id(client_id_t client_id) override;
    /**
     * \brief Sets the session ID
     * \param[in] session_id Value of session ID
     */
    void set_session_id(session_id_t session_id) override;
    /**
     * \brief Sets the protocol version
     * \param[in] pro_version Value of protocol version
     */
    void set_protocol_version(protocol_ver_t pro_version) override;
    /**
     * \brief Sets the interface version
     * \param[in] if_version Value of interface version
     */
    void set_interface_version(interface_ver_t if_version) override;
    /**
     * \brief Sets the message type
     * \param[in] msg_type Value of message type
     */
    void set_message_type(e_message_type msg_type) override;
    /**
     * \brief Sets the return code
     * \param[in] return_code Value of return code
     */
    void set_return_code(e_return_code return_code) override;
    /**
     * \brief Sets the message packet
     * \param[in] message Vector of message packet
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void set_message(ara::core::Vector<uint8_t>&& message) override;
    /**
     * \brief Sets the event ID
     * \param[in] event_id Value of event ID
     */
    void set_event_id(event_id_t event_id) override;
    /**
     * \brief Sets the request ID
     * \param[in] request_id Value of request ID
     */
    void set_request_id(request_id_t request_id) override;
    /**
     * \brief Retrieves the service ID
     * \return Value of service ID in uint16_t format
     */
    service_id_t get_service_id() override;
    /**
     * \brief Retrieves the instance ID
     * \return Value of instance ID in uint16_t format
     */
    instance_id_t get_instance_id() override;
    /**
     * \brief Retrieves the method ID
     * \return Value of method ID in uint16_t format
     */
    method_id_t get_method_id() override;
    /**
     * \brief Retrieves the message length
     * \return Value of length in uint32_t format
     */
    length_t get_length() override;
    /**
     * \brief Retrieves the client ID
     * \return Value of client ID in uint16_t format
     */
    client_id_t get_client_id() override;
    /**
     * \brief Retrieves the session ID
     * \return Value of session ID in uint16_t format
     */
    session_id_t get_session_id() override;
    /**
     * \brief Retrieves the protocol version
     * \return Value of protocol version in uint8_t format
     */
    protocol_ver_t get_protocol_version() override;
    /**
     * \brief Retrieves the interface version
     * \return Value of interface version in uint8_t format
     */
    interface_ver_t get_interface_version() override;
    /**
     * \brief Retrieves the message type
     * \return Value of message type (enum) in uint8_t format
     */
    e_message_type get_message_type() override;
    /**
     * \brief Retrieves the return code
     * \return Value of return code (enum) in uint8_t format
     */
    e_return_code get_return_code() override;
    /**
     * \brief Retrieves the message ID
     * \return Value of message ID in uint32_t format
     */
    message_id_t get_message_id() const;
    /**
     * \brief Retrieves the message
     * \return Vector of message data
     */
    ara::core::Vector<uint8_t> get_message() override;
    /**
     * \brief Retrieves the event ID
     * \return Value of event ID in uint16_t format
     */
    event_id_t get_event_id() override;
    /**
     * \brief Retrieves the request ID
     * \return Value of request ID in uint32_t format
     */
    request_id_t get_request_id() override;

protected:
    /* RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    message_impl(const message_impl&) = default;
    message_impl(message_impl&&)      = default;
    ara::core::Vector<uint8_t> m_message{};

private:
    e_serializer m_serializer         = e_serializer::E_SOMEIP;
    instance_id_t m_instance_id       = 0U;
    interface_ver_t m_version         = 0U;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
