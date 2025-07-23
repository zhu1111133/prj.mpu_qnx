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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_DATA_DOWNLOAD_STRATEGY_DEFAULT__
#define __INCLUDED_DIA_DATA_DOWNLOAD_STRATEGY_DEFAULT__

#include <dia_core.h>
#include <dia_UpDownloadStrategyDatasets.h>
#include <dia_defsUpDownload.h>
#include <dia_ISessionListener.h>

namespace dia {

namespace updownload {

constexpr uint8_t DIA_C_U8_DATADOWNLOAD_DEFAULT_FORMAT_IDENTIFIER             = 0x00U;
constexpr uint8_t DIA_C_U8_DATADOWNLOAD_DEFAULT_ADDRESS_AND_FORMAT_IDENTIFIER = 0x33U;
constexpr uint8_t DIA_C_U8_DATADOWNLOAD_DEFAULT_FMT_NUM_MEMORY_SIZE_BYTES     = 0x3;
constexpr uint8_t DIA_C_U8_DATADOWNLOAD_DEFAULT_FMT_NUM_MEMORY_ADDRESS_BYTES  = 0x3;

class DataDownloadStrategyDefault
   : public UpDownloadStrategyDatasets,
     public engine::ISessionListenerImpl,
     public engine::GetterDefaultSession
{
public:
   //! class constructor
   DataDownloadStrategyDefault( const std::string& name );

   //! class destructor
   ~DataDownloadStrategyDefault() override;

   //! we use a two level construction process
   tDiaResult setup( void ) override;
   tDiaResult shutdown( void ) override;

   tDiaResult requestDownload( const std::vector<uint8_t>& requestData ) override;
   tDiaResult requestUpload( std::vector<uint8_t>& requestData ) override;
   tDiaResult transferData( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData ) override;
   tDiaResult transferExit( const std::vector<uint8_t>& requestData ) override;

   //! called by the session control object to notify about a session change
   void vOnSessionChanged( uint8_t f_newSessionId, uint8_t f_oldSessionId ) override;

protected:
   //! class constructor - not used it
   DataDownloadStrategyDefault( void ) = delete;

   //! register for session changes
   virtual tDiaResult registerSessionChange( void );

   //! unregister for session changes
   virtual tDiaResult unregisterSessionChange( void );

   //! validate the data of an incoming RequestDownload request
   virtual tDiaResult validateDataRequestUpDownload( const std::vector<uint8_t>& data );

   //! validate the data of an incoming transfer data request
   virtual tDiaResult validateDataTransferData( const std::vector<uint8_t>& data ) const;

   //! validate the data of an incoming transfer data request
   virtual tDiaResult validateDataTransferExit( const std::vector<uint8_t>& data ) const;

   //! check if length is inside of the given range
   virtual tDiaResult checkLength( const size_t length, const size_t minValue, const size_t maxValue ) const;

   virtual tDiaResult acceptEvent( dia_DataDownloadFSM::FsmEvent event, void* pArg );

protected:
   //! length of memory addresses in bytes
   uint8_t mLengthOfMemoryAddress;
   //! length of uncompressed memory size in bytes
   uint8_t mLengthOfUncrompressedMemorySize;
};

} // namespace updownload

} // namespace dia
#endif /* DIA_DATADOWNLOADSTRATEGYDEFAULT_H_ */
