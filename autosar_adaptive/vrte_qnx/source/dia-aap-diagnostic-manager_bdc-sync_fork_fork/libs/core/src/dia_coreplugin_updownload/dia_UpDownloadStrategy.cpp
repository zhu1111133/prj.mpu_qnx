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
#include "dia_UpDownloadStrategy.h"
#include "dia_UpDownloadManager.h"

namespace dia {

namespace updownload {

UpDownloadStrategy::UpDownloadStrategy( std::string const f_Name, uint16_t f_BlockByteNum, uint16_t f_MaxBytes )
   : ObjectWithUID{ std::move( f_Name ) },
     mDataBlockByteNum{ f_BlockByteNum },
     mDataBlockMaxBytes{ f_MaxBytes }
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

UpDownloadStrategy::~UpDownloadStrategy()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

uint32_t UpDownloadStrategy::getKey() const
{
   // fmtID:
   // dataFormatIdentifier This data-parameter is a one byte value with each nibble encoded separately.
   // The high nibble specifies the "compressionMethod", and the low nibble specifies the "encryptingMethod".
   // The value 0x00 specifies that neither compressionMethod nor encryptingMethod is used.
   // Values other than 0x00 are vehicle manufacturer specific.
   uint8_t const fmtID = ( static_cast<uint8_t>( mCompressionMode ) << 4 ) | ( static_cast<uint8_t>( mEncryptionMode ) );

   // addrFmtID:
   // addressAndLengthFormatIdentifier This parameter is a one byte value with each nibble encoded separately :
   // ⎯ bit 7 - 4: Length (number of bytes) of the memorySize parameter
   // ⎯ bit 3 - 0: Length (number of bytes) of the memoryAddress parameter

   uint8_t const addrFmtID = ( static_cast<uint8_t>( mDataBlockMaxBytes ) << 4 ) | ( static_cast<uint8_t>( mDataBlockByteNum ) );

   uint32_t const key = ( ( static_cast<uint32_t>( fmtID ) ) << 8 ) | ( static_cast<uint32_t>( addrFmtID ) );

   return key;
}

} // namespace updownload

} // namespace dia
