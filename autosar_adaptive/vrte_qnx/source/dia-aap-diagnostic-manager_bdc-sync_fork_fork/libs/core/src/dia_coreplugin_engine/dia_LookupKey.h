/*!
 * \file
 *
 * \brief      This file contains the definition of the LookupKey class that is
 *             used to check if a service handler for incoming diagnosis request is
 *             available
 *
 * \details    This file contains the definition of the LookupKey class that is
 *             used to check if a service handler for incoming diagnosis request is
 *             available
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2016 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_LOOKUPKEY__
#define __INCLUDED_DIA_LOOKUPKEY__

#include <dia_core.h>
#include "dia_defsUds.h"

/**
 * \class   LookupKey
 *
 * \brief   This class is used to check if a service handler for incoming diagnosis
 *          request is available
 *
 * \ingroup diaCoreEngine
 */
namespace dia {

namespace engine {

class MessageBuffer;
class MessageBufferUDS;

constexpr uint16_t UDS_U16_LENGTH_NOT_USED    = 0xFFFFU;
constexpr uint16_t UDS_U16_PARAMETER_NOT_USED = 0xFFFFU;
constexpr uint8_t  UDS_U8_PARAMETER_NOT_USED  = 0xFFU;

class LookupKey
{
public:
   enum eLengthType
   {
      eLengthUnknown = 0U,
      eLengthSpecified,
      eLengthCount
   };

   enum eParameterType
   {
      eParameterUnknown = 0U,
      eParameterByte,
      eParameterWord,
      eParameterDoubleword,
      eParameterCount
   };

   struct tsKeyFormat
   {
      //! default constructor
      tsKeyFormat( void );

      //! constructor used to create a customized object
      tsKeyFormat( const uint8_t sid, const eParameterType paraType, const eLengthType lengthType );

      //! reset content of the object to default values
      void vClear( void );

      //! assign values to the attributes
      void vSet( const uint8_t sid, const eParameterType paraType, const eLengthType lengthType );

      //! service identifier
      uint8_t        mSID;
      //! type of parameter typically used to specify the subfunction
      eParameterType mParaType;
      //! length of the service request
      eLengthType    mLengthType;
   };

public:
   //! class constructor
   LookupKey( const uint8_t sid, const uint16_t parameter, const uint16_t srvLen = UDS_U16_LENGTH_NOT_USED );

   //! class constructor
   LookupKey( const uint8_t sid, const uint8_t parameter, const uint16_t srvLen = UDS_U16_LENGTH_NOT_USED );

   //! class constructor that calculates a key from a received message
   LookupKey( const MessageBuffer& msgBuffer );

   //! copy constructor
   LookupKey( const LookupKey& key );

   //! assignment operator
   LookupKey& operator =( const LookupKey& key );

   //! class destructor
   virtual ~LookupKey();

   //! overloaded equal operator
   bool operator ==( const LookupKey& key ) const;

   //! overloaded not equal operator
   bool operator !=( const LookupKey& key ) const;

   //! overloaded less than operator
   bool operator <( const LookupKey& key ) const;

   //! overloaded greater than operator
   bool operator >( const LookupKey& key ) const;

   //! overloaded less equal operator
   bool operator <=( const LookupKey& key ) const;

   //! overloaded greater equal operator
   bool operator >=( const LookupKey& key ) const;

   virtual uint8_t getSID( void ) const
   {
      return mSID;
   }

   virtual uint32_t getSubFuncID( void ) const
   {
      return mParameter;
   }

   virtual uint32_t getSizeOfSubFuncID( void ) const
   {
      return mLength;
   }

   virtual eParameterType getParaType( void ) const
   {
      return mParaType;
   }

protected:
   //! protected default class constructor to avoid usage
   LookupKey( void );

   //! checks whether this key is equal to the specified key
   bool equal( const LookupKey& key ) const;

   //! checks whether this key is less than the specified key
   bool isLess( const LookupKey& key ) const;

   //! service identifier
   uint8_t mSID;
   //! parameter type
   eParameterType mParaType;
   //! service parameter
   uint32_t mParameter;
   //! length type
   eLengthType mLengthType;
   //! service length
   uint32_t mLength;

   //! repository for storing information about the key format
   static tsKeyFormat mKeyFormatRep[(uint16_t) defsUds::DIA_C_U8_UDS_MAX_SID_VALUE + 1];
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_LOOKUPKEY__ */
