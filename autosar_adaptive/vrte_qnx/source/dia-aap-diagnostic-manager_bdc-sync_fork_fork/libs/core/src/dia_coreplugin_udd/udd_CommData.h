/*!
 * \file
 *
 * \brief      UDD Communication Data
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2011-2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_UDD_UDD_COMM_DATA_H_INCLUDED
#define DIA_COREPLUGIN_UDD_UDD_COMM_DATA_H_INCLUDED

namespace dia {

namespace udd {

/*
 *  Byte      0: physical channel type (CAN, USB, TCP/IP, RS232, ...) --> 1 Byte
 *  Byte      1: protocol (UDS, MCNET, ...) --> 1 Byte
 *  Byte   2..5: control flags (e.g. internal, ...) --> 2 Bytes
 *  Byte   6..7: reference count --> 2 Bytes
 *  Byte  8..11: async. continuation token -->
 *  Byte       : opcode (CONTROL (internal), REQUEST (from ext. tester), STATUS, ERROR, RESPONSE, CONFIRMATION
 *  Byte       : length of additional channel information (e.g. physical or functional addressed,...)
 *  Byte       : data
 *
 */

constexpr uint16_t UDD_C_U16_MAX_RAWDATA_LEN = 4096U; // 4KBytes

// Byte        : message code (2 byte
struct udd_CommDataRaw
{
   //! \todo FutureExtension: constructor
   //udd_CommDataRaw ( uint8_t rawData[], uint16_t len );

   //! reference counter
   uint16_t mRefCount;
   //! raw data length
   uint16_t mRawDataLen;
   //! raw data
   uint8_t  mDataRaw[UDD_C_U16_MAX_RAWDATA_LEN];
};

class udd_CommData
{
public:
   //! \todo FutureExtension: copy constructor
   //udd_CommData ( const udd_CommData& obj );
   //! \todo FutureExtension: constructor used to create an object from an existing CommDataRaw object
   //udd_CommData ( udd_CommDataRaw& rawData );
   //! constructor used to create an object from a raw binary data stream
   udd_CommData( uint8_t rawData[], uint16_t len );

   //! \todo FutureExtension: assigment operator
   //udd_CommData& operator = ( const udd_CommData& obj );

   virtual ~udd_CommData();

   //! deprecated default constructor
   udd_CommData( void ) = delete;

protected:
   //! link to the raw data
   udd_CommDataRaw* mpRawData;
};

} // namespace udd

} // namespace dia

#endif // DIA_COREPLUGIN_UDD_UDD_COMM_DATA_H_INCLUDED
