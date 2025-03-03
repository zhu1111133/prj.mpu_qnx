/*!
 * \file
 *
 * \brief      General purpose message class with the ability to store meta
 *             information for a shared byte buffer resource
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_MESSAGE_H_INCLUDED
#define DIA_UCORE_MESSAGE_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ByteBuffer.h>

// 3rd library headers

// C++ standard library headers
#include <map>
#include <memory>
#include <string>


namespace dia {

namespace ukernel {

class Message
{
public:
   Message();

   //! Constructor
   Message( Message const& f_message );

   //! Constructor
   Message( Message&& f_message );

   //! Constructor
   Message( std::shared_ptr<ByteBuffer> f_buffer_sp );

   //! Constructor
   Message( std::shared_ptr<Message> f_message_sp );

   //! Constructor
   Message( std::shared_ptr<Message> const f_message_sp, std::shared_ptr<std::vector<uint8_t>> f_data_sp );

   //! Assignment
   //!
   //! \param[in] f_message_sp will be used for assignment
   //!
   //! \return new Message
   Message& operator =( Message const& f_message );

   //! Assignment
   //! f_message_sp will be reset afterwards.
   //!
   //! \param[in/out] f_message_sp will be used for assignment
   //!
   //! \return new Message
   Message& operator =( Message&& f_message );

   //! Destructor
   //! Will clear m_data_sp and reset m_Cookie.
   virtual ~Message();

   //! Set protocol type, e.g. UDS
   //!
   //! \param[in] f_protocolName -- Name of protocol for this message
   void setProtocol( const std::string& f_protocolName );

   //! Set protocol uid
   //!
   //! \param[in] f_uid -- uid of protocol for this message
   void setProtocolUid( UID const f_uid );

   //! Get hash code of protocol string type, e.g. UDS
   //! --> getHashCodeFromString( "UDS" )
   //!
   //! \return Hashed value of Name of protocol for this message
   UID getProtocolUID() const;

   //! Set cookie for this message
   //!
   //! \param[in] f_Cookie
   void setCookie( tCookieType const f_cookie );

   //! Get cookie of this message
   //!
   //! \return cookie of this message
   tCookieType getCookie() const;

   //! Get size of the data vector of this message.
   //!
   //! \return size of the data vector added to this message.
   size_t size() const;

   //! return the specified byte in the message buffer
   //!
   //! \param[in] f_Pos -- get data at this position within data vector
   //!
   //! \return data value at given position, otherwise 0U
   //!
   //! \TODO: currently we assert if wrong size -- clarify if this is correct
   virtual uint8_t getDataU8( uint32_t const f_Pos ) const;

   //! Get data vector as shared_ptr.
   //!
   //! \return data vector of this message.
   virtual std::shared_ptr<const std::vector<uint8_t>> getData() const;

   //! Assign new data to this message
   //!
   //! \param[in] f_spData -- new data which shall be assigned to this message
   tDiaResult assignData( std::shared_ptr<std::vector<uint8_t>> f_data_sp );

   //! META-Info: get property of type bool
   //!
   //! \param[in] f_propertyName -- Name of the property / meta information element
   //! \param[out] f_propertyReturnValue -- Value for the requested element
   //!
   //! \return DIA_SUCCESS if we found the element identified by f_propertyName, otherwise DIA_FAILED.
   tDiaResult getPropertyBool( std::string const f_propertyName, bool& f_propertyReturnValue );

   //! META-Info: set property of type bool
   //!
   //! \param[in] f_propertyName -- Name of the property / meta information element
   //! \param[in] f_propertyValue -- Value we set for the requested element
   //!
   void setPropertyBool( std::string const f_propertyName, bool f_propertyValue );

   //! META-Info: get property of type uint64_t
   //!
   //! \param[in] f_propertyName -- Name of the property / meta information element
   //! \param[out] f_propertyReturnValue -- Value for the requested element
   //!
   //! \return DIA_SUCCESS if we found the element identified by f_propertyName, otherwise DIA_FAILED.
   tDiaResult getPropertyUInt64( const std::string f_propertyName, uint64_t& f_propertyReturnValue );

   //! META-Info: set property of type uint64_t
   //!
   //! \param[in] f_propertyName -- Name of the property / meta information element
   //! \param[in] f_propertyValue -- Value we set for the requested element
   //!
   void setPropertyUInt64( const std::string f_propertyName, uint64_t f_propertyValue );

   //! META-Info: get property of type std::string
   //!
   //! \param[in] f_propertyName -- Name of the property / meta information element
   //! \param[out] f_propertyReturnValue -- Value for the requested element
   //!
   //! \return DIA_SUCCESS if we found the element identified by f_propertyName, otherwise DIA_FAILED.
   tDiaResult getPropertyString( const std::string f_propertyName, std::string& f_propertyReturnValue );

   //! META-Info: set property of type std::string
   //!
   //! \param[in] f_propertyName -- Name of the property / meta information element
   //! \param[in] f_propertyValue -- Value we set for the requested element
   //!
   void setPropertyString( const std::string f_propertyName, const std::string f_propertyValue );

   //! META-Info: get property of type std::map<std::string, std::string>
   //!
   //! \param[in] f_propertyName -- Name of the property / meta information element
   //! \param[out] f_propertyReturnValue -- Value for the requested element
   //!
   //! \return DIA_SUCCESS if we found the element identified by f_propertyName, otherwise DIA_FAILED.
   tDiaResult getPropertyMapOfStringPair( const std::string f_propertyName, std::map<std::string, std::string>& f_propertyReturnValue );

   //! META-Info: set property of type std::map<std::string, std::string>
   //!
   //! \param[in] f_propertyName -- Name of the property / meta information element
   //! \param[in] f_propertyValue -- Value we set for the requested element
   //!
   void setPropertyMapOfStringPair( const std::string f_propertyName, const std::map<std::string, std::string> f_propertyValue );

   //! Set flag to track if message is an internal one or not.
   //!
   //! \param[in] f_Value -- Boolean value for if message is internal or not
   void setInternal( bool f_value = true );

   //! Check if message is tagged as internal
   //!
   //! \return true if message is an internal one, otherwise false.
   bool isInternal() const;

   //! Set flag to track if message shall be validated by validation chain or not.
   //! This can be used for internal processing and skipping of the validation chain.
   //!
   //! \param[in] f_Value -- Boolean value for if message shall be validated or not
   //! \todo: how to ensure that this will not be misused.
   void setSuppressValidation( bool f_value = true );

   //! Check if message shall be validated by an engine or not.
   //!
   //! \return true if message shall not be validated, false if validation is required.
   bool isValidationSuppressed() const;

   //! Debug functionality: trace out the MetaData of the message
   void dumpProperties() const;

protected:
   UID                                                       m_protocol { 0U };                   //!< Hash value of the Protocol as string of this message
   std::shared_ptr<ByteBuffer>                               m_data_sp { nullptr };               //!< Pointer to the ByteBuffer object of this message (data of this message)
   tCookieType                                               m_cookie { tCookieType( nullptr ) }; //!< Cookie
   std::map<std::string, bool>                               m_propsBool;                         //!< META-Info: bool values
   std::map<std::string, uint64_t>                           m_propsUInt64;                       //!< META-Info: uint64 values
   std::map<std::string, std::string>                        m_propsString;                       //!< META-Info: string values
   std::map<std::string, std::map<std::string, std::string>> m_propsMapOfStringPair;              //!< META-Info: map of string/string values

   bool            m_isInternal { false };                                                        //!< Identifies if we have an internal message
   bool            m_isValidationSuppressed { false };                                            //!< Identifies if we have to validate a message or not
   uint32_t        m_serialNum { 0U };                                                            //!< Unique identifier for the message
   static uint32_t s_serial;                                                                      //!< static counter used to generate unique object serial numbers
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_MESSAGE_H_INCLUDED
