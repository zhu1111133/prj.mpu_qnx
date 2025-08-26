//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef EXAMPLE_LOGTRANSFERAPP_SRC_LOGTRANSFERAPP_H_INCLUDED
#define EXAMPLE_LOGTRANSFERAPP_SRC_LOGTRANSFERAPP_H_INCLUDED

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/diag/generic_uds_service.h>
#include <cstdint>
#include <string>
#include <fstream>


namespace etas {

namespace vrte {

namespace dia {

namespace example {

namespace logtransferapp {

//! This class implements the following:
//! 1. RequestFileTransfer: to read and delete a file.
//! 2. TransferData: to transfer the data contained in the file to the client.
//! 3. TransferExit: to end the transfer of the data.
class LogTransferApp
   : public ara::diag::GenericUDSService
{
public:
   //! Constructor
   LogTransferApp( const ara::core::StringView& f_context );


   virtual ara::core::Future<OperationOutput> HandleMessage( std::uint8_t sid, ara::core::Span<const std::uint8_t> request_data,
                                                             const ara::diag::MetaInfo& meta_info,
                                                             ara::diag::CancellationHandler cancellation_handler ) override;


private:
   static void addU32ToVector( const std::uint32_t f_value, ara::core::Vector<uint8_t>& f_vector );

   //! Name of the file which is storing the logging
   std::string m_filePathAndName;

   //! Size of the file "m_filepathandname"
   std::size_t m_fileLength { 0U };

   //! File pointer to read and compute the size of "m_filepathandname"
   std::ifstream m_fileHandleRead;

   //! File pointer to write "m_filepathandname"
   std::ofstream m_fileHandleWrite;

   //! Boolean variable which tells if the user has requested a RequestFileTransfer UDS service
   bool m_requestFileTransferReceived { false };

   //! Boolean variable which tells if the user has requested to write a file
   bool m_writeFile = false;

   //! Boolean variable which tells if the user has requested to read a file
   bool m_readFile = false;
};

} // namespace logtransferapp

} // namespace example

} // namespace dia

} // namespace vrte

} // namespace etas

#endif // EXAMPLE_LOGTRANSFERAPP_SRC_LOGTRANSFERAPP_H_INCLUDED
