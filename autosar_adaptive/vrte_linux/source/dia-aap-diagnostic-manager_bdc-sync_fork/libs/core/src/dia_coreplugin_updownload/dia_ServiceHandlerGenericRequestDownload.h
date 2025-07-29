/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2014 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_DOWNLOAD_H_INCLUDED
#define DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_DOWNLOAD_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>

namespace dia {

namespace updownload {

class ServiceHandlerGenericRequestDownload
   : public engine::ServiceHandlerUDS
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericRequestDownload );

//   //! class constructor
//   ServiceHandlerGenericRequestDownload ( void /*uint8_t addrSizeInBytes, uint8_t uncomprMemSizeInBytes*/ );
   //! class constructor
   ServiceHandlerGenericRequestDownload();

   //! class destructor
   ~ServiceHandlerGenericRequestDownload() override;

   //! process the received request
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;

//   //! data compression used for the data download
//   virtual void setCompressionMode ( dia_enDataCompression mode ) { mCompressionMode = mode; }
//   //! data compression used for the data download
//   virtual dia_enDataCompression getCompressionMode ( void ) const { return mCompressionMode; }
//   //! data encryption used for the data download
//   virtual void setEncryptionnMode ( dia_enDataEncryption mode ) { mEncryptionMode = mode; }
//   //! data compression used for the data download
//   virtual dia_enDataEncryption getEncryptionMode ( void ) const { return mEncryptionMode; }

protected:
   //! validation of input data
   virtual tDiaResult validateDataLen( const std::vector<uint8_t>& data );

//   //! validation of input data
//   virtual tDiaResult validateData ( std::vector<uint8_t>& data );
   //! check if length is inside of the given range
   virtual tDiaResult checkLength( uint32_t length, uint32_t minValue, uint32_t maxValue );

protected:
//   //! data compression used for the data download
//   dia_enDataCompression mCompressionMode;
//   //! data encryption used for the data download
//   dia_enDataEncryption mEncryptionMode;
   //! length of memory addresses in bytes
   uint8_t mLengthOfMemoryAddress = 0;
   //! length of uncompressed memory size in bytes
   uint8_t mLengthOfUncrompressedMemorySize = 0;
};

} // namespace updownload

} // namespace dia
#endif // DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_DOWNLOAD_H_INCLUDED
