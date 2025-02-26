/*!
 * \file
 *
 * \brief      Upload and download strategy used for service $38 (RequestFileTransfer)
 *
 * \details    Upload and download strategy used for service $38 (RequestFileTransfer)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_UPDOWNLOAD_DIA_UPDOWNLOAD_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_UPDOWNLOAD_DIA_UPDOWNLOAD_STRATEGY_H_INCLUDED

#include <dia_core.h>
#include <dia_defsUpDownload.h>
#include <vector>

namespace dia {

namespace updownload {

class UpDownloadStrategy
   : public ukernel::ObjectWithUID
{
public:
   //! deprecated default class constructor
   UpDownloadStrategy() = delete;

   //! class constructor
   UpDownloadStrategy( std::string const f_Name, uint16_t f_BlockByteNum = 0U, uint16_t f_MaxBytes = 0U );

   //! class destructor
   ~UpDownloadStrategy() override;

   virtual tDiaResult setup()
   {
      return DIA_SUCCESS;
   }

   virtual tDiaResult shutdown()
   {
      return DIA_SUCCESS;
   }

   //! return key of Download Strategy
   virtual uint32_t getKey() const;

   //! process a download request (service $34)
   virtual tDiaResult requestDownload( std::vector<uint8_t> const& /*requestData*/ )
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! process a file transfer request (service $38)
   virtual tDiaResult requestFileTransfer( std::vector<uint8_t>& /*requestData*/ )
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! process an upload request (service $35)
   virtual tDiaResult requestUpload( std::vector<uint8_t>& /*requestData*/ )
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! process a transfer data request (service $36)
   virtual tDiaResult transferData( std::vector<uint8_t>& f_RequestData, std::vector<uint8_t>& f_ResponseData ) = 0;

   //! process a transfer exit request (service $37)
   virtual tDiaResult transferExit( std::vector<uint8_t> const& f_RequestData ) = 0;

   //! return the response data for the processed request
   virtual const std::vector<uint8_t>* getResponseData() const
   {
      return &mResponseData;
   }

   //! data compression used for the data download
   //!
   //! \param[in] f_Mode -- new Data compression mode
   virtual void setCompressionMode( uint8_t const f_Mode )
   {
      mCompressionMode = f_Mode;
   }

   //! data compression used for the data download
   virtual uint8_t getCompressionMode() const
   {
      return mCompressionMode;
   }

   //! data encryption used for the data download
   //!
   //! \param[in] f_Mode -- new Data encryption mode
   virtual void setEncryptionMode( uint8_t const f_Mode )
   {
      mEncryptionMode = f_Mode;
   }

   //! data compression used for the data download
   virtual uint8_t getEncryptionMode() const
   {
      return mEncryptionMode;
   }

   uint16_t getDataBlockByteNum() const
   {
      return mDataBlockByteNum;
   }

   void setDataBlockByteNum( uint16_t f_ByteNum )
   {
      mDataBlockByteNum = f_ByteNum;
   }

   uint16_t getDataBlockMaxBytes() const
   {
      return mDataBlockMaxBytes;
   }

   void setDataBlockMaxBytes( uint16_t f_MaxBytes )
   {
      mDataBlockMaxBytes = f_MaxBytes;
   }

protected:
   std::vector<uint8_t> mResponseData;           //!< response data returned by the conrete strategy after the request was processed
   uint8_t              mCompressionMode { 0U }; //!< data compression used for the data download
   uint8_t              mEncryptionMode { 0U };  //!< data encryption used for the data download
   uint16_t             mDataBlockByteNum { 0U };
   uint16_t             mDataBlockMaxBytes { 0U };
};

} // namespace updownload

} // namespace dia

#endif // DIA_COREPLUGIN_UPDOWNLOAD_DIA_UPDOWNLOAD_STRATEGY_H_INCLUDED
