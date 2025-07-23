//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "LogTransferApp.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <cstdint>

namespace etas {

namespace vrte {

namespace dia {

namespace example {

namespace logtransferapp {

static constexpr std::uint8_t TRANSFER_APP_BYTE_SHIFT { 8U };

static constexpr std::uint8_t REQ_FILE_TRANSFER_OPERATION_ADD_FILE { 1U };
static constexpr std::uint8_t REQ_FILE_TRANSFER_OPERATION_DELETE_FILE { 2U };
static constexpr std::uint8_t REQ_FILE_TRANSFER_OPERATION_REPLACE_FILE { 3U };
static constexpr std::uint8_t REQ_FILE_TRANSFER_OPERATION_READ_FILE { 4U };
static constexpr std::uint8_t REQ_FILE_TRANSFER_OPERATION_READ_DIR { 5U };
static constexpr std::uint8_t REQ_FILE_TRANSFER_OPERATION_RESUME_FILE { 6U };

static constexpr std::uint16_t MAX_PAYLOAD { 10248U };


LogTransferApp::LogTransferApp( const ara::core::StringView& f_context )
   : GenericUDSService( ara::core::InstanceSpecifier( ara::core::String( f_context ) + "/pLogTransfer" ) )
{
}

void LogTransferApp::addU32ToVector( const std::uint32_t f_value, ara::core::Vector<uint8_t>& f_vector )
{
   f_vector.push_back( static_cast<std::uint8_t>( ( f_value & 0xFF000000 ) >> 24U ) );
   f_vector.push_back( static_cast<std::uint8_t>( ( f_value & 0xFF0000 ) >> 16U ) );
   f_vector.push_back( static_cast<std::uint8_t>( ( f_value & 0xFF00 ) >> 8U ) );
   f_vector.push_back( static_cast<std::uint8_t>( f_value & 0xFF ) );
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> LogTransferApp::HandleMessage( std::uint8_t                        sid,
                                                                                                ara::core::Span<const std::uint8_t> request_data,
                                                                                                const ara::diag::MetaInfo&,
                                                                                                ara::diag::CancellationHandler )
{
   ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;
   ara::diag::GenericUDSService::OperationOutput                                           operationOutput;

   switch( sid )
   {
      case 0x38:
      {
         // According to ISO-14229 the request message for RequestFileTransfer 0x38 has the following mandatory elements:
         //    -SID:0x38
         //    -ModeOfOperation: type of operation which should be applied to the file, namely read/write/delete
         //    -FilePathAndNameLength: number of bytes used by the client to transmit FilePathAndName
         //    -FilePathAndName: the path and file name encoded in ASCII
         std::cout << "----GenericUDSService: Request File Transfer 0x38 received----" << std::endl;

         static constexpr std::size_t REQ_FILE_TRANSFER_MINIMUM_LENGTH { 4U }; // SID is not part of request_data

         if( request_data.size() < REQ_FILE_TRANSFER_MINIMUM_LENGTH )
         {
            promise.SetError( ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat );

            return promise.get_future();
         }

         static constexpr std::size_t REQ_FILE_TRANSFER_MODE_OF_OPERATION_OFFSET { 0U };

         // Get ModeOfOperation
         uint8_t modeOfOperation = request_data[REQ_FILE_TRANSFER_MODE_OF_OPERATION_OFFSET];
         std::cout << "Mode of Operation: " << modeOfOperation << std::endl;

         static constexpr std::size_t REQ_FILE_FILE_PATH_AND_NAME_LENGTH_OFFSET_BYTE_1 { 1U };
         static constexpr std::size_t REQ_FILE_FILE_PATH_AND_NAME_LENGTH_OFFSET_BYTE_2 { 2U };
         static constexpr std::size_t REQ_FILE_FILE_PATH_AND_NAME_OFFSET { 3U };

         // Get FilePathAndNameLength
         uint16_t lengthFilePath = static_cast<uint16_t>( static_cast<uint16_t>( static_cast<uint16_t>( request_data[REQ_FILE_FILE_PATH_AND_NAME_LENGTH_OFFSET_BYTE_1] ) << TRANSFER_APP_BYTE_SHIFT ) |
                                                          static_cast<uint16_t>( request_data[REQ_FILE_FILE_PATH_AND_NAME_LENGTH_OFFSET_BYTE_2] ) );

         std::cout << "Length of m_filePathAndName: " << lengthFilePath << std::endl;

         m_requestFileTransferReceived = true;

         // Check if enough bytes are available to read the file path and name
         if( ( request_data.size() - REQ_FILE_FILE_PATH_AND_NAME_LENGTH_OFFSET_BYTE_2 ) < lengthFilePath )
         {
            promise.SetError( ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat );

            return promise.get_future();
         }

         // The name will be lost after the function returns!
         auto filePathAndNameSpan { request_data.subspan( REQ_FILE_FILE_PATH_AND_NAME_OFFSET, lengthFilePath ) };

         m_filePathAndName = std::string( filePathAndNameSpan.begin(), filePathAndNameSpan.end() );

         std::cout << "m_filePathAndName: " << m_filePathAndName << std::endl;

         // Depending on the ModeOfOperation the file is manipulated. In this example just DELETE and READ operations are implemented

         // Delete File
         if( modeOfOperation == REQ_FILE_TRANSFER_OPERATION_DELETE_FILE )
         {
            std::cout << "The user requested to delete the file " << m_filePathAndName << std::endl;

            if( 0 == std::remove( m_filePathAndName.c_str() ) )
            {
               // As requested by ISO14229 the ModeOfOperation is added to the response message
               operationOutput.responseData.push_back( request_data[0] );
               promise.set_value( operationOutput );
            }
            else
            {
               promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestOutOfRange );
            }
         }
         else if( modeOfOperation == REQ_FILE_TRANSFER_OPERATION_ADD_FILE )
         {
            std::cout << "The user requested to write the file " << m_filePathAndName << std::endl;
            // Remove the old file - do not care if file is not existed
            remove( m_filePathAndName.c_str() );

            // Create a new file
            m_fileHandleWrite.open( m_filePathAndName.c_str(), std::ifstream::out );

            if( m_fileHandleWrite.fail() )
            {
               std::cout << "Can't create file:" << m_filePathAndName.c_str();
               promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure );
               break;
            }

            m_writeFile = true;
            operationOutput.responseData.push_back( modeOfOperation );
            operationOutput.responseData.push_back( 0x02u );           // maximum value for each transfer is 2byte length
            operationOutput.responseData.push_back( MAX_PAYLOAD >> 8u );
            operationOutput.responseData.push_back( MAX_PAYLOAD & 0xFF );
            operationOutput.responseData.push_back( 0x00u );           // no encoding in this example
            promise.set_value( operationOutput );
         }
         // ReadFile
         else if( modeOfOperation == REQ_FILE_TRANSFER_OPERATION_READ_FILE )
         {
            std::cout << "The user requested to read the file " << m_filePathAndName << std::endl;
            m_readFile = true;
            // As requested by ISO14229 the ModeOfOperation is added to the response message
            operationOutput.responseData.push_back( REQ_FILE_TRANSFER_OPERATION_READ_FILE );

            // Computing the number of byte requested to store the file size and the file size as well
            m_fileHandleRead.open( m_filePathAndName.c_str(), std::ifstream::in );

            if( m_fileHandleRead.good() )
            {
               m_fileHandleRead.seekg( 0, m_fileHandleRead.end );
               m_fileLength = m_fileHandleRead.tellg();
               m_fileHandleRead.seekg( 0, m_fileHandleRead.beg );

               std::cout << "FileLength: " << m_fileLength << std::endl;
            }
            else
            {
               // Return NRC 0x31
               std::cout << "Can't open" << m_filePathAndName.c_str();
            }

            // Length format identifier. Use 4 bytes for sake of simplicity
            static constexpr std::uint8_t REQ_FILE_TRANSFER_LENGTH_FORMAT_IDENTIFIER { 4U };

            // Adding the LengthFormatIdentifier to the response message (namely the number of bytes needed to store the file size)
            operationOutput.responseData.push_back( REQ_FILE_TRANSFER_LENGTH_FORMAT_IDENTIFIER );

            // Add length of the file in Big endian format
            addU32ToVector( static_cast<uint32_t>( m_fileLength ), operationOutput.responseData );

            promise.set_value( operationOutput );
         }
         // If the modeOfOperation is not supported NRC 0x31 (RequestOutOfRange) is returned
         else
         {
            promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestOutOfRange );
         }
         break;
      }

      case 0x36:
      {
         // After the RequestFileTransfer, the client request the TransferData 0x36 as described in the ISO14229.
         // In this case the transfer of the file is done in m_filelength/1000 times due to the COM limitation in the buffer size.

         std::cout << "----GenericUDSService: TransferData 0x36 received----" << std::endl;

         // Check if the RequestFileTransfer has been received first. If not an error is reported
         if( m_requestFileTransferReceived == false )
         {
            std::cout << "----Error: TransferData 0x36 received before RequestFileTransfer!----" << std::endl;
            promise.SetError( ara::diag::DiagUdsNrcErrc::kUploadDownloadNotAccepted );
         }
         else
         {
            if( request_data[0] >= 1 )                 //Check the value of BlockSequence Counter
            {
               std::cout << "BlockSequenceCounter is valid" << std::endl;
            }

            // Due to the DIA Limitation it is possible to transmit only 10248 bytes during each TransferData
            if( m_fileLength >= MAX_PAYLOAD )
            {
               std::cout << "ERROR! The file is greater than 10248 bytes which is the maximum amount of data which can be transferred by TransferData. Application will terminate now.";
               promise.SetError( ara::diag::DiagUdsNrcErrc::kUploadDownloadNotAccepted );
            }
            else
            {
               if( m_readFile == true )
               {
                  char ch {};

                  for(uint16_t i = 0; i < m_fileLength; i++)
                  {
                     if( m_fileHandleRead.get( ch ) )
                     {
                        // Adding each byte of the file to the output response of TransferData
                        operationOutput.responseData.push_back( static_cast<uint8_t>( ch ) );
                     }
                  }
                  promise.set_value( operationOutput );
               }
               else if( m_writeFile == true )
               {
                  // for simplicity, we use a file which its size is less than MAX_PAYLOAD
                  m_fileHandleWrite.open( m_filePathAndName.c_str(), std::ifstream::out );

                  for(std::size_t i = 1; i < request_data.size(); i++)
                  {
                     m_fileHandleWrite << request_data[i];
                  }

                  operationOutput.responseData.push_back( request_data[0] );
                  promise.set_value( operationOutput );
               }
            }
         }

         break;
      }

      case 0x37:
      {
         // Finally TransferExit is sent by the client to end the transmit of data
         std::cout << "----GenericUDSService: TransferExit 0x37 received----" << std::endl;

         // Check if the TransferData has been received first. If not an error is reported
         if( m_requestFileTransferReceived == false )
         {
            std::cout << "----Error: TransferData 0x36 received before RequestFileTransfer!----" << std::endl;
            promise.SetError( ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect );
         }
         else
         {
            if( m_writeFile == true )
            {
               m_fileHandleWrite.close();
               m_writeFile = false;
            }

            if( m_readFile == true )
            {
               m_fileHandleRead.close();
               m_readFile = false;
            }
            promise.set_value( operationOutput );
         }
         break;
      }

      default:
      {
         std::cout << "----GenericUDSService not implemented----" << std::endl;

         promise.SetError( ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect );
         break;
      }
   }

   return promise.get_future();
}

} // namespace logtransferapp

} // namespace example

} // namespace dia

} // namespace vrte

} // namespace etas
